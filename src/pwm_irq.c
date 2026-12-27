#include "pwm_irq.h"
#include "interrupt.h"
#include "gpio.h"
#include "arithmetic.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define FRC1_LOAD REG32(0x60000600u)
#define FRC1_CTRL REG32(0x60000608u)
#define FRC1_INT  REG32(0x6000060Cu)

#define TIMER_ENABLE (1u << 7)
#define TIMER_DIV16  (1u << 2)

#define EDGE_INT_ENABLE REG32(0x3FF00004u)
#define FRC1_EDGE_ENABLE (1u << 1)

#define PERIOD_TICKS 5000u
#define IRQ_MASK (1u << FRC1_INTERRUPT)

static uint32_t pwm_pin;
static uint32_t on_level;
static uint32_t off_level;

static volatile uint32_t on_ticks;
static volatile uint32_t off_ticks;
static volatile uint32_t phase;

void pwm_irq_emergency_stop(void)
{
    ets_isr_mask(IRQ_MASK);

    FRC1_CTRL = 0;
    FRC1_INT = 0;

    gpio_write(5u, 0);
    gpio_write(4u, 0);
}

static void timer_isr(void *arg, void *frame)
{
    (void)arg;
    (void)frame;

    FRC1_INT = 0;

    if (phase)
    {
        gpio_write(pwm_pin, off_level);
        phase = 0;
        FRC1_LOAD = off_ticks;
    }
    else
    {
        gpio_write(pwm_pin, on_level);
        phase = 1;
        FRC1_LOAD = on_ticks;
    }
}

void pwm_irq_init(uint32_t pin, uint32_t active_low)
{
    ets_isr_mask(IRQ_MASK);

    FRC1_CTRL = 0;
    FRC1_INT = 0;

    pwm_pin = pin;
    on_level = active_low ? 0u : 1u;
    off_level = active_low ? 1u : 0u;

    gpio_write(pin, off_level);
    gpio_set_output(pin);

    ets_isr_attach(FRC1_INTERRUPT, timer_isr, 0);

    EDGE_INT_ENABLE |= FRC1_EDGE_ENABLE;
}

void pwm_irq_set(uint32_t duty)
{
    ets_isr_mask(IRQ_MASK);

    FRC1_CTRL = 0;
    FRC1_INT = 0;

    if (duty == 0u)
    {
        gpio_write(pwm_pin, off_level);
        return;
    }

    if (duty >= 100u)
    {
        gpio_write(pwm_pin, on_level);
        return;
    }

    on_ticks = umul32(duty, 50u);
    off_ticks = PERIOD_TICKS - on_ticks;

    phase = 1;
    gpio_write(pwm_pin, on_level);

    FRC1_CTRL = TIMER_ENABLE | TIMER_DIV16;
    FRC1_LOAD = on_ticks;

    ets_isr_unmask(IRQ_MASK);
}

void pwm_irq_stop(void)
{
    pwm_irq_set(0);
}

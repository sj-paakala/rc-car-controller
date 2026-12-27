#include "watchdog.h"
#include "uart.h"
#include "shell.h"
#include "motor.h"
#include "hbridge.h"
#include "safety_timer.h"

void main(void)
{
    watchdog_feed();
    uart_init();

    hbridge_init();
    motor_init();
    safety_timer_init();

    uart_puts("\r\nNikko RC Controller v0.0.7\r\n");
    uart_puts("Bidirectional motor control\r\n");
    uart_puts("Type help for available commands.\r\n\r\n");

    shell_run();
}

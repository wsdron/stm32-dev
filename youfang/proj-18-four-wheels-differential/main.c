#include "bsp_SysTick.h"
#include "main.h"
#include "Motor.h"
#include "OLED.h"
#include "command.h"
#include "bsp_usart.h"
#include "stm32f10x.h" // Device header
#include <stddef.h>
#include <string.h>

/*
 * Converts value (0..999) into buf as a NUL-terminated decimal string.
 * buf must have space for at least 4 bytes (3 digits + '\0').
 * Returns true on success, false if buf is NULL or buf_size < 4.
 * If value > 999, clamps to "999" (change to your preferred overflow behavior).
 */
bool u16_to_str3(uint16_t value, char *buf, uint8_t buf_size) {
    if (buf == NULL || buf_size < 4) {
        return false;
    }

    if (value > 999) {
        value = 999;
    }

    char tmp[3];
    int i = 0;

    do {
        tmp[i++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value > 0);

    int out = 0;
    while (i > 0) {
        buf[out++] = tmp[--i];
    }
    buf[out] = '\0';

    return true;
}

int main(void)
{
    /* Initialize systick to 1ms, enable its interrupt */
    SysTick_Init();

    Motor_Init();

    USART_Config();

    OLED_Init();
    OLED_ShowString(1, 1, "App running");
    OLED_ShowString(3, 1,"cmd:");

    while (1)
    {

        static uint32_t system_time = 0u;
        uint32_t system_time_previous = 0u;

        system_time_previous = system_time;
        system_time = systick_get_tick();

        // check if any uart msg received every 100ms
        if (!(system_time % TASK_RATE) && (system_time_previous % TASK_RATE))
        {
            // indicate the status of app software
            Usart_SendByte(DEBUG_USARTx, 'A');

            //Usart_SendString(DEBUG_USARTx, "heart_beat_1sec\r\n");

            char uart_buff[32] = {0};
            uint8_t uart_buff_size = 0u;

            if(usart_get_buffer(uart_buff, &uart_buff_size))
            {
                OLED_ShowString(2, 1, uart_buff);
            }
            else
            {
                OLED_ShowString(2, 1,"empty buffer");
            }

            // vehicle control
            static vehicle_mode command_prev = vehicle_mode_undefined;
            vehicle_mode command = vehicle_mode_undefined;

            command = vehicle_command_detection(uart_buff);

            if (command != command_prev)
            {
                char clear[12] = "            ";
                OLED_ShowString(3, 5, clear);
                char command_str[32] = {0};
                get_command_value(command, command_str);
                OLED_ShowString(3, 5, command_str);
            }
            command_prev  = command;

            if (vehicle_mode_go == command)
            {
                Car_Forward(100);
            }
            else if (vehicle_mode_turn_left == command)
            {
                steer_by_angle(-5);
            }
            else if (vehicle_mode_turn_right == command)
            {
                steer_by_angle(5);
            }
            else if (vehicle_mode_stop == command)
            {
                Car_Stop();
                steer_reset();
            }

            char steer_angle_char[] = "000";
            u16_to_str3(get_steer_angle(), steer_angle_char, strlen(steer_angle_char));
            OLED_ShowString(4, 1, steer_angle_char);

            // OTA request detection
            char target[] = "reset";

            // Call the function, passing the string and its length (excluding
            // the null terminator)
            bool found = uart_check_contains_flash(target, sizeof(target) - 1);

            if (found)
            {
                Car_Stop();

                // Trigger the software reset
                NVIC_SystemReset();
            }
            else
            {
                usart_reset_buffer_cursor();
            }

            usart_reset_buffer_cursor();
        }
    }
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "driver/uart.h"



//----------------------------------------------------------------
// Inicialización del UART
//----------------------------------------------------------------

#define UART_NUM UART_NUM_1
#define TXD_PIN        21
#define RXD_PIN        20
#define RX_BUFFER_SIZE 1024

void uart_init()
{
    uart_config_t config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_param_config(UART_NUM, &config);
    uart_set_pin(UART_NUM, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_NUM, RX_BUFFER_SIZE, 0, 0, NULL, 0);
}

//----------------------------------------------------------------
// Función principal
//----------------------------------------------------------------

void app_main() {

    uart_init();

    uint8_t data[RX_BUFFER_SIZE];
    char line[128];
    int idx = 0;

    printf("Esperando datos...\n");

    while (1) {
        int length  = uart_read_bytes(UART_NUM, data, RX_BUFFER_SIZE, pdMS_TO_TICKS(100));

        for (int i = 0; i < length ; i++) {
            char c = data[i];

            if (c == '\n') {
                // Terminar string
                line[idx] = '\0';

                // Parsear CSV
                float v1, v2, v3;
                sscanf(line, "%f,%f,%f", &v1, &v2, &v3);

                printf("Voltajes recibidos: %.3f | %.3f | %.3f\n", v1, v2, v3);

                idx = 0; // reiniciar buffer de línea
            }
            else if (idx < sizeof(line) - 1) {
                line[idx++] = c;
            }
        }
    }
}

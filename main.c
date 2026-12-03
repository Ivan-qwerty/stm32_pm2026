#include "stm32f10x.h"

void UART_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;
    GPIOA->CRH &= ~(GPIO_CRH_MODE9 | GPIO_CRH_CNF9);
    GPIOA->CRH |= GPIO_CRH_MODE9_0 | GPIO_CRH_CNF9_1;
    GPIOA->CRH &= ~(GPIO_CRH_MODE10 | GPIO_CRH_CNF10);
    GPIOA->CRH |= GPIO_CRH_CNF10_1;
    GPIOA->ODR |= GPIO_ODR_ODR10;
    USART1->BRR = (39 << 4) | 1; 
    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void UART_Write(uint8_t data) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = data;
}

uint8_t UART_Read(void) {
    while (!(USART1->SR & USART_SR_RXNE));
    return USART1->DR;
}

void UART_Print(char *str) {
    while (*str) {
        UART_Write(*str++);
    }
}

void UART_PrintInt(int num) {
    char buf[16];
    int i = 0;
    int is_negative = 0;

    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    if (num == 0) {
        UART_Write('0');
        return;
    }
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    if (is_negative) {
        buf[i++] = '-';
    }
    while (i > 0) {
        UART_Write(buf[--i]);
    }
}

int main(void) {
    UART_Init();
    UART_Print("UART Calculator Ready.\r\n");
    UART_Print("Enter expression (e.g., 5+3):\r\n");

    char buffer[32];
    uint8_t idx = 0;

    while (1) {
        char c = UART_Read();
        UART_Write(c);

        if (idx >= 3 || c == '\r' || c == '\n') {
            if (idx > 0) {
                int a = 0, b = 0;
                char op = 0;
                int i = 0;
                int result = 0;
                int error = 0;
                
                while (idx > 0 && (buffer[idx-1] == '\r' || buffer[idx-1] == '\n' || buffer[idx-1] == ' ')) {
                    idx--;
                }
                buffer[idx] = '\0';
                
                //UART_Print("DEBUG BUF: [");
                //UART_Print(buffer);
                //UART_Print("]\r\n");
                
                while (buffer[i] >= '0' && buffer[i] <= '9') {
                    a = a * 10 + (buffer[i] - '0');
                    i++;
                }
                while (buffer[i] == ' ') i++;
                
                if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/') {
                    op = buffer[i];
                    i++;
                } else {
                    error = 2; 
                }
                while (buffer[i] == ' ') i++;
                
                while (buffer[i] >= '0' && buffer[i] <= '9') {
                    b = b * 10 + (buffer[i] - '0');
                    i++;
                }

                if (error != 2) {
                    switch (op) {
                        case '+': result = a + b; break;
                        case '-': result = a - b; break;
                        case '*': result = a * b; break;
                        case '/': 
                            if (b != 0) result = a / b; 
                            else error = 1; 
                            break;
                        default: error = 2; break;
                    }
                }

                if (error == 0) {
                    UART_Print("= ");
                    UART_PrintInt(result);
                    UART_Print("\r\n");
                } else if (error == 1) {
                    UART_Print("Error: Division by zero\r\n");
                } else {
                    UART_Print("Error: Unknown operator\r\n");
                }
            }
            idx = 0;
            UART_Print("Enter expression:\r\n");
        } 
        else if (idx < 31) {
            buffer[idx++] = c;
        }
    }
}
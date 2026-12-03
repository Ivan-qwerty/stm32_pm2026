#include "stm32f10x.h"


volatile uint32_t delay_val = 500000; 


void delay(volatile uint32_t count) {
    while(count--) {
        __NOP();
    }
}


int main(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13);
    GPIOC->CRH |= GPIO_CRH_MODE13_0;
    GPIOC->CRH &= ~(GPIO_CRH_CNF14 | GPIO_CRH_MODE14);
    GPIOC->CRH |= GPIO_CRH_CNF14_1; 
    GPIOC->ODR |= GPIO_ODR_ODR14;
    GPIOC->CRH &= ~(GPIO_CRH_CNF15 | GPIO_CRH_MODE15);
    GPIOC->CRH |= GPIO_CRH_CNF15_1;
    GPIOC->ODR |= GPIO_ODR_ODR15;


    while(1) {
        if (!(GPIOC->IDR & GPIO_IDR_IDR14)) { 
            delay(100000);
            if (!(GPIOC->IDR & GPIO_IDR_IDR14)) {
                if (delay_val > 10000) {
                    delay_val /= 2;
                }
                while (!(GPIOC->IDR & GPIO_IDR_IDR14));
            }
        }


        if (!(GPIOC->IDR & GPIO_IDR_IDR15)) {
            delay(100000);
            if (!(GPIOC->IDR & GPIO_IDR_IDR15)) {
                if (delay_val < 5000000) {
                    delay_val *= 2;
                }
                while (!(GPIOC->IDR & GPIO_IDR_IDR15));
            }
        }


        GPIOC->ODR ^= GPIO_ODR_ODR13;
        delay(delay_val);
    }
}
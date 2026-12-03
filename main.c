#include "stm32f10x.h"


#define CS_LOW()   (GPIOA->ODR &= ~GPIO_ODR_ODR4)
#define CS_HIGH()  (GPIOA->ODR |= GPIO_ODR_ODR4)
#define DC_CMD()   (GPIOA->ODR &= ~GPIO_ODR_ODR1)
#define DC_DATA()  (GPIOA->ODR |= GPIO_ODR_ODR1)
#define RES_LOW()  (GPIOA->ODR &= ~GPIO_ODR_ODR0)
#define RES_HIGH() (GPIOA->ODR |= GPIO_ODR_ODR0)


volatile uint8_t counter = 0;


const uint8_t font_digits[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E},
    {0x00, 0x42, 0x7F, 0x40, 0x00},
    {0x42, 0x61, 0x51, 0x49, 0x46},
    {0x21, 0x41, 0x45, 0x4B, 0x31},
    {0x18, 0x14, 0x12, 0x7F, 0x10},
    {0x27, 0x45, 0x45, 0x45, 0x39},
    {0x3C, 0x4A, 0x49, 0x49, 0x30},
    {0x01, 0x71, 0x09, 0x05, 0x03},
    {0x36, 0x49, 0x49, 0x49, 0x36},
    {0x06, 0x49, 0x49, 0x29, 0x1E}
};


void delay(volatile uint32_t count) {
    while(count--) __NOP();
}


void SPI1_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_SPI1EN;
    GPIOA->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0 | GPIO_CRL_MODE1 | GPIO_CRL_CNF1 | GPIO_CRL_MODE4 | GPIO_CRL_CNF4);
    GPIOA->CRL |= (GPIO_CRL_MODE0_0 | GPIO_CRL_MODE1_0 | GPIO_CRL_MODE4_0);
    GPIOA->CRL &= ~(GPIO_CRL_MODE5 | GPIO_CRL_CNF5 | GPIO_CRL_MODE7 | GPIO_CRL_CNF7);
    GPIOA->CRL |= (GPIO_CRL_MODE5 | GPIO_CRL_CNF5_1 | GPIO_CRL_MODE7 | GPIO_CRL_CNF7_1);
    SPI1->CR1 = SPI_CR1_CPOL | SPI_CR1_CPHA | SPI_CR1_MSTR | SPI_CR1_BR | SPI_CR1_SSM | SPI_CR1_SSI | SPI_CR1_SPE;
}


void SPI1_Write(uint8_t data) {
    while(!(SPI1->SR & SPI_SR_TXE));
    SPI1->DR = data;
}


void display_cmd(uint8_t cmd) {
    CS_LOW(); DC_CMD(); SPI1_Write(cmd); CS_HIGH();
}


void display_data(uint8_t data) {
    CS_LOW(); DC_DATA(); SPI1_Write(data); CS_HIGH();
}


void SSD1306_Init(void) {
    RES_LOW(); delay(10000); RES_HIGH(); delay(10000);
    display_cmd(0xAE); display_cmd(0x20); display_cmd(0x00); display_cmd(0xB0);
    display_cmd(0xC8); display_cmd(0x00); display_cmd(0x10); display_cmd(0x40);
    display_cmd(0x81); display_cmd(0x7F); display_cmd(0xA1); display_cmd(0xA6);
    display_cmd(0xA8); display_cmd(0x3F); display_cmd(0xA4); display_cmd(0xD3);
    display_cmd(0x00); display_cmd(0xD5); display_cmd(0x80); display_cmd(0xD9);
    display_cmd(0xF1); display_cmd(0xDA); display_cmd(0x12); display_cmd(0xDB);
    display_cmd(0x40); display_cmd(0x8D); display_cmd(0x14); display_cmd(0xAF);
}


void Draw_Digit(uint8_t num) {
    for (uint8_t page = 0; page < 8; page++) {
        display_cmd(0xB0 + page);
        display_cmd(0x00);
        display_cmd(0x10);
        for (uint8_t col = 0; col < 128; col++) {
            display_data(0x00);
        }
    }
    

    display_cmd(0xB2);
    display_cmd(61 & 0x0F);
    display_cmd(0x10 | (61 >> 4));
    

    for (uint8_t i = 0; i < 5; i++) {
        display_data(font_digits[num][i]);
    }
}


void TIM1_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
    TIM1->PSC = 7199;
    TIM1->ARR = 9999;
    TIM1->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM1_UP_IRQn);
    TIM1->CR1 |= TIM_CR1_CEN;
}


void TIM1_UP_IRQHandler(void) {
    if (TIM1->SR & TIM_SR_UIF) {
        TIM1->SR &= ~TIM_SR_UIF;
        counter++;
        if (counter > 9) counter = 0;
        Draw_Digit(counter);
    }
}


int main(void) {
    SPI1_Init();
    SSD1306_Init();
    Draw_Digit(0);
    TIM1_Init();


    while(1) {
        __NOP();
    }
}
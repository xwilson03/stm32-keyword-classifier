#include "stm32f411xe.h"

extern "C" {

[[noreturn]]
void start() {

    // Enable GPIOC clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    (void) RCC->AHB1ENR;

    // Set LED (pin 13) mode to output (01)
    GPIOC->MODER &= ~GPIO_MODER_MODE13_1;
    GPIOC->MODER |=  GPIO_MODER_MODE13_0;

    // Set LED output type to push/pull (0)
    GPIOC->OTYPER &= ~GPIO_OTYPER_OT13;

    // Cycle LED
    while(true) {
        GPIOC->ODR ^= GPIO_ODR_OD13;

        uint32_t timer = 0;
        uint32_t period = 1'000'000;
        while (timer++ < period) __asm volatile ("nop");
    }
}

} // extern "C"

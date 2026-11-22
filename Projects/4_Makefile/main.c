//  1: Define base address for peripherals
#define PERIPH_BASE        (0x40000000UL)
//  2: Offset for AHB1 peripheral bus
#define AHB1PERIPH_OFFSET  (0x00020000UL)
//  3: Base address for AHB1 peripherals
#define AHB1PERIPH_BASE    (PERIPH_BASE + AHB1PERIPH_OFFSET)
//  4: Offset for GPIOA
#define GPIOA_OFFSET       (0x0000UL)
#define GPIOC_OFFSET       (0x0800UL)
//  5: Base address for GPIOA
#define GPIOA_BASE         (AHB1PERIPH_BASE + GPIOA_OFFSET)
#define GPIOC_BASE           (AHB1PERIPH_BASE + GPIOC_OFFSET)
//  6: Offset for RCC
#define RCC_OFFSET         (0x3800UL)
//  7: Base address for RCC
#define RCC_BASE           (AHB1PERIPH_BASE + RCC_OFFSET)
//  8: Offset for AHB1EN register
#define AHB1EN_R_OFFSET    (0x30UL)
//  9: Address of AHB1EN register
#define RCC_AHB1EN_R  (*(volatile unsigned int *)(RCC_BASE +  AHB1EN_R_OFFSET))
//  10: Offset for mode register
#define MODE_R_OFFSET      (0x00UL)
//  11: Address of GPIOA mode register
#define GPIOA_MODE_R  (*(volatile unsigned int *)(GPIOA_BASE + MODE_R_OFFSET))
#define GPIOC_MODE_R  (*(volatile unsigned int *)(GPIOC_BASE + MODE_R_OFFSET))
//  12: Offset for output data register
#define OD_R_OFFSET   (0x14UL)
#define ID_R_OFFSET   (0x10UL)
//  13: Address of GPIOA output data register
#define GPIOA_OD_R    (*(volatile unsigned int *)(GPIOA_BASE +  OD_R_OFFSET))
#define GPIOC_OD_R    (*(volatile unsigned int *)(GPIOC_BASE +  OD_R_OFFSET))
#define GPIOC_ID_R    (*(volatile unsigned int *)(GPIOC_BASE +  ID_R_OFFSET))
//  14: Bit mask for enabling GPIOA (bit 0)
#define GPIOAEN       (1U<<0)
#define GPIOCEN       (1U<<2)
//  15: Bit mask for GPIOA pin 5
#define PIN5          (1U<<5)
#define PC13          (1U<<13)
//  16: Alias for PIN5 representing LED pin
#define LED_PIN       PIN5
#define USER_BUTTON   PC13





int main(){
    RCC_AHB1EN_R |= GPIOAEN;
    RCC_AHB1EN_R |= GPIOCEN;


    GPIOA_MODE_R |= (1U<<10);  //  19: Set bit 10 to 1
    GPIOA_MODE_R &= ~(1U<<11); //  20: Set bit 11 to 0
    GPIOC_MODE_R &= ~(1U<<26); // Set bit 26 to 0

    GPIOC_MODE_R &= ~(1U<<27); // Set bit 27 to 0


    while(1){
                if(!(GPIOC_ID_R & USER_BUTTON)){
                    GPIOA_OD_R |= LED_PIN;
                }else{
        
                    GPIOA_OD_R &= ~LED_PIN;
                }
        
            }
       
    
}


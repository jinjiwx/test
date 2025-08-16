#include "stm32f10x.h"                  // Device header
void Delay

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
  
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_ResetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4); 

    int ledState = 0;

    while(1)
    { 


    GPIO_ResetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4);  


    
//327489237423

        if (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0)) 
        {
            GPIO_SetBits(GPIOA, GPIO_Pin_0); 
        }
        
        if (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)) 
        {
            GPIO_ResetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4); 
            if (ledState < 4) {
                ledState++;
            } else {
                ledState = 0;
            }
            GPIO_SetBits(GPIOA, ~(1 << ledState)); 
        }
        
        if (!GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_2)) 
        {
            GPIO_ResetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4); 
            if (ledState > 0) {
                ledState--;
            } else {
                ledState = 4;
            }
            GPIO_SetBits(GPIOA, ~(1 << ledState)); 
        }
        
        Delay(); 
    }
}
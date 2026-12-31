#include "ch32fun.h"
#include <stdio.h>

#define PIN_D_POS   PC6
#define PIN_D_NEG   PC7

int main()
{
	SystemInit();

	funGpioInitAll(); // Enable GPIOs
	
	funPinMode( PIN_D_POS, GPIO_Speed_10MHz | GPIO_CNF_IN_PUPD );
	funPinMode( PIN_D_NEG, GPIO_Speed_10MHz | GPIO_CNF_OUT_OD );

	while(1)
	{
		funDigitalWrite( PIN_D_NEG, FUN_HIGH );
        if ( funDigitalRead( PIN_D_POS ) == 1U)
        {
            printf("good HIGH\n\r");
        }
        else
        {
            printf("bad LOW\n\r");
        }

		Delay_Ms( 250 );

		funDigitalWrite( PIN_D_NEG, FUN_LOW );
        if ( funDigitalRead( PIN_D_POS ) == 1U)
        {
            printf("bad HIGH\n\r");
        }
        else
        {
            printf("good LOW\n\r");
        }

		Delay_Ms( 250 );
	}
}

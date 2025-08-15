/*
 * _7_SEG.c
 *
 * Created: 19/04/2025 04:54:28 م
 *  Author: Hager
 */ 


#include "std_types.h"
#include "std_macros.h"
#include "GPIO.h"
#include "GPIO_PRIVATE.h"
#define CC

void SEVEN_SEG_INIT(uint8 port)
{
	GPIO_SET_PORT_DIR(port, GPIO_PORT_OUTPUT);
}

void SEVEN_SEG_WRITE(uint8 port, uint8 num)  
{
	#ifdef CC
		uint8 num_arr[]= {0X3F, 0X06, 0X5B, 0X4F, 0X66, 0X6D, 0X7D, 0X47, 0X7F, 0X6F}; // common cathode
	#else 
		uint8 num_arr[]= {~0X3F, ~0X06, ~0X5B, ~0X4F, ~0X66, ~0X6D, ~0X7D, ~0X47, ~0X7F, ~0X6F}; // common anode
	#endif
	GPIO_WRITE_PORT(port, num_arr[num]);
}

/*
void SEVEN_SEG_WRITE_CC(uint8 port, uint8 num)  // common cathode
{
	uint8 num_arr[]= {0X3F, 0X06, 0X5B, 0X4F, 0X66, 0X6D, 0X7D, 0X47, 0X7F, 0X6F};
	GPIO_WRITE_PORT(port, num_arr[num]);	
}

void SEVEN_SEG_WRITE_CA(uint8 port, uint8 num)  // common anode
{
	uint8 num_arr[]= {~0X3F, ~0X06, ~0X5B, ~0X4F, ~0X66, ~0X6D, ~0X7D, ~0X47, ~0X7F, ~0X6F};
	GPIO_WRITE_PORT(port, num_arr[num]);
}
*/


/** BCD 7 Segmant (low nibble) **/
void BCD_7_SEG_INIT_LOW_NIBBLE(uint8 port)
{
	GPIO_SET_PIN_DIR(port, GPIO_PIN0, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN1, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN2, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN3, GPIO_PIN_OUTPUT);
}

void BCD_7_SEG_WRITE_LOW_NIBBLE(uint8 port, uint8 val)
{
	GPIO_WRITE_LOW_NIBBLE(port, val);
}

/** BCD 7 Segmant (High nibble) **/
void BCD_7_SEG_INIT_HIGH_NIBBLE(uint8 port)
{
	GPIO_SET_PIN_DIR(port, GPIO_PIN0, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN1, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN2, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(port, GPIO_PIN3, GPIO_PIN_OUTPUT);
}

void BCD_7_SEG_WRITE_HIGH_NIBBLE(uint8 port, uint8 val)
{
	GPIO_WRITE_HIGH_NIBBLE(port, val);
}



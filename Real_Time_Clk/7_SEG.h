/*
 * _7_SEG.h
 *
 * Created: 19/04/2025 04:55:28 م
 *  Author: Hager
 */ 


#ifndef 7_SEG_H_
#define 7_SEG_H_

void SEVEN_SEG_INIT(uint8 port);
void SEVEN_SEG_WRITE(uint8 port, uint8 num);
/*
void SEVEN_SEG_WRITE_CC(uint8 port, uint8 num);
void SEVEN_SEG_WRITE_CA(uint8 port, uint8 num);
*/

void BCD_7_SEG_INIT_LOW_NIBBLE(uint8 port);
void BCD_7_SEG_WRITE_LOW_NIBBLE(uint8 port, uint8 val);
void BCD_7_SEG_INIT_HIGH_NIBBLE(uint8 port);
void BCD_7_SEG_WRITE_HIGH_NIBBLE(uint8 port, uint8 val);

#endif /* 7_SEG_H_ */
/*
 * evon_lib_bitop.c
 *
 *  Created on: 2022. 5. 16.
 *      Author: EVERON
 */



#include <egtn_lib_bitop.h>

uint8_t EGTN_LIB_BITOP_ext_u16_to_u8one(uint16_t var, uint16_t offset)
{
	uint16_t data;
	data = ((var >> (offset * 8)) & 0xff);
	return (uint8_t)data;
}

uint8_t EGTN_LIB_BITOP_ext_u32_to_u8one(uint32_t var, uint16_t offset)
{
	uint32_t data;
	data = ((var >> (offset * 8)) & 0xff);
	return (uint8_t)data;
}

uint16_t EGTN_LIB_BITOP_combi_u8two_to_u16(uint8_t msb, uint8_t lsb)
{
	uint16_t temp;
	uint16_t b1 = (uint16_t)msb;
	uint16_t b2 = (uint16_t)lsb;

	temp = ( (b1 << 8) | b2 );

	return temp;
}

uint32_t EGTN_LIB_BITOP_combi_u8four_to_u32(uint8_t m_b1, uint8_t m_b2, uint8_t m_b3, uint8_t m_b4)
{
	uint32_t temp;
	uint32_t b1 = (uint32_t)m_b1;
	uint32_t b2 = (uint32_t)m_b2;
	uint32_t b3 = (uint32_t)m_b3;
	uint32_t b4 = (uint32_t)m_b4;

	temp = ( ((b1 << 24) & 0xFF000000) | ((b2 << 16) & 0x00FF0000) | ((b3 << 8) & 0x0000FF00) | (b4 & 0x000000FF) );

	return temp;
}

short EGTN_LIB_BITOP_bcd_to_short(short bcd)
{
	return bcd ? (EGTN_LIB_BITOP_bcd_to_short(bcd >> 4) * 10) + (bcd & 0x0f) : 0;
}

unsigned int EGTN_LIB_BITOP_bcd_to_uint(unsigned int bcd)
{
	return bcd ? (EGTN_LIB_BITOP_bcd_to_uint(bcd >> 4) * 10) + (bcd & 0x0f) : 0;
}





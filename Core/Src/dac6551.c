#include "dac6551.h"

static inline void cs_low(dac6551_t *d) { HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_RESET); }
static inline void cs_high(dac6551_t *d) { HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET); }


void dac6551_init(dac6551_t *d) {
	// CS intialized high to not communicate
	cs_high(d);

	// First write: 0 V
	dac6551_write_code(d, 0);

}


HAL_StatusTypeDef dac6551_write_code(dac6551_t *d, uint16_t code)
{
	// Clamp to 12-bit
	// TODO: Code to clamp to 12-bit
	uint32_t frame = 0;
	if (code > 4095) {
		code = 4095;
	}

	// Frame layout (24 bits total):
	// [23:18] = 000000 (don’t care)
	// [17:16] = PD1:PD0 (00 = normal)
	// [15:0] = data (MSB first)
	// We'll place our 12-bit code into the low 12 bits of the 16-bit data field.

	// TODO: code to bit shift to match the expected frame layout
	frame |= ((uint32_t)code << 4);
	uint8_t ar[3] = {0, 0, 0};
	ar[0] = (uint8_t)((frame >> 16) & 0xFF);
	ar[1] = (uint8_t)((frame >> 8) & 0xFF);
	ar[2] = (uint8_t)(frame & 0xFF);


	// TODO: code to call HAL_SPI_Transmit()
	HAL_StatusTypeDef status;
	cs_low(d);
	status = HAL_SPI_Transmit(d->hspi, ar, 3, HAL_MAX_DELAY);
	cs_high(d);

	return status;
}


HAL_StatusTypeDef dac6551_set_mv(dac6551_t *d, uint32_t mv)
{
	// TODO: code to set d->vref_mv to function argument
	uint32_t VREF = d->vref_mv;
	uint32_t code;

	// TODO: convert mv request to bits
	if (mv > VREF){
		mv = VREF;
	}

	code = ((mv*4095)/VREF);

	// TODO: call dac6551_write_code(d, (uint16_t)code)
	return dac6551_write_code(d, (uint16_t)code);
}

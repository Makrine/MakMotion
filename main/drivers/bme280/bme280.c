#include "bme280.h"
#include <stdio.h>

// temperature
unsigned short dig_T1;
signed short dig_T2;
signed short dig_T3;

// pressure
unsigned short dig_P1;
signed short dig_P2;
signed short dig_P3;
signed short dig_P4;
signed short dig_P5;
signed short dig_P6;
signed short dig_P7;
signed short dig_P8;
signed short dig_P9;

// humidity
unsigned char dig_H1;
signed short dig_H2;
unsigned char dig_H3;
signed short dig_H4;
signed short dig_H5;
signed char dig_H6;

BME280_S32_t t_fine;

int bme280_init(bme280_t *dev) {
	if (dev == NULL) {
        return -1;
    }

	uint8_t id;
    bme280_get_id(dev, &id);
	if(id != ID_VAL_OK) {
		return -1;
	}
    uint8_t ctrl_hum = 0x01; 
    uint8_t ctrl_meas = 0x27; 
    uint8_t config = 0xA0; 
    dev->write(dev->handle, REG_CTRL_HUM, &ctrl_hum, 1);
    dev->write(dev->handle, REG_CTRL_MEAS, &ctrl_meas, 1);
    dev->write(dev->handle, REG_CONFIG, &config, 1);

	// get compensation values
	// temperature
	uint8_t digt1_l, digt1_m;
    dev->read(dev->handle, REG_DIG_T1_L, &digt1_l, 1);
	dev->read(dev->handle, REG_DIG_T1_H, &digt1_m, 1);
	dig_T1 = ((unsigned short)digt1_l) | ((unsigned short)digt1_m << 8);

	uint8_t dig2_l, dig2_m;
    dev->read(dev->handle, REG_DIG_T2_L, &dig2_l, 1);
	dev->read(dev->handle, REG_DIG_T2_H, &dig2_m, 1);
	dig_T2 = (int16_t)((dig2_m << 8) | dig2_l);

	uint8_t dig3_l, dig3_m;
    dev->read(dev->handle, REG_DIG_T3_L, &dig3_l, 1);
	dev->read(dev->handle, REG_DIG_T3_H, &dig3_m, 1);
	dig_T3 = (int16_t)((dig3_m << 8) | dig3_l);

	// pressure
	uint8_t dig_p1_l, dig_p1_m;
    dev->read(dev->handle, REG_DIG_P1_L, &dig_p1_l, 1);
	dev->read(dev->handle, REG_DIG_P1_H, &dig_p1_m, 1);
	dig_P1 = ((unsigned short)dig_p1_l) | ((unsigned short)dig_p1_m << 8);

	uint8_t dig_p2_l, dig_p2_m;
    dev->read(dev->handle, REG_DIG_P2_L, &dig_p2_l, 1);
	dev->read(dev->handle, REG_DIG_P2_H, &dig_p2_m, 1);
	dig_P2 = (int16_t)((dig_p2_m << 8) | dig_p2_l);

	uint8_t dig_p3_l, dig_p3_m;
    dev->read(dev->handle, REG_DIG_P3_L, &dig_p3_l, 1);
	dev->read(dev->handle, REG_DIG_P3_H, &dig_p3_m, 1);
	dig_P3 = (int16_t)((dig_p3_m << 8) | dig_p3_l);

	uint8_t dig_p4_l, dig_p4_m;
    dev->read(dev->handle, REG_DIG_P4_L, &dig_p4_l, 1);
	dev->read(dev->handle, REG_DIG_P4_H, &dig_p4_m, 1);
	dig_P4 = (int16_t)((dig_p4_m << 8) | dig_p4_l);

	uint8_t dig_p5_l, dig_p5_m;
    dev->read(dev->handle, REG_DIG_P5_L, &dig_p5_l, 1);
	dev->read(dev->handle, REG_DIG_P5_H, &dig_p5_m, 1);
	dig_P5 = (int16_t)((dig_p5_m << 8) | dig_p5_l);

	uint8_t dig_p6_l, dig_p6_m;
    dev->read(dev->handle, REG_DIG_P6_L, &dig_p6_l, 1);
	dev->read(dev->handle, REG_DIG_P6_H, &dig_p6_m, 1);
	dig_P6 = (int16_t)((dig_p6_m << 8) | dig_p6_l);

	uint8_t dig_p7_l, dig_p7_m;
    dev->read(dev->handle, REG_DIG_P7_L, &dig_p7_l, 1);
	dev->read(dev->handle, REG_DIG_P7_H, &dig_p7_m, 1);
	dig_P7 = (int16_t)((dig_p7_m << 8) | dig_p7_l);

	uint8_t dig_p8_l, dig_p8_m;
    dev->read(dev->handle, REG_DIG_P8_L, &dig_p8_l, 1);
	dev->read(dev->handle, REG_DIG_P8_H, &dig_p8_m, 1);
	dig_P8 = (int16_t)((dig_p8_m << 8) | dig_p8_l);

	uint8_t dig_p9_l, dig_p9_m;
    dev->read(dev->handle, REG_DIG_P9_L, &dig_p9_l, 1);
	dev->read(dev->handle, REG_DIG_P9_H, &dig_p9_m, 1);
	dig_P9 = (int16_t)((dig_p9_m << 8) | dig_p9_l);
	

	// humidity
	uint8_t dig_h1;
    dev->read(dev->handle, REG_DIG_H1, &dig_h1, 1);
	dig_H1 = (unsigned char)dig_h1;

	uint8_t dig_h2_l, dig_h2_m;
    dev->read(dev->handle, REG_DIG_H2_L, &dig_h2_l, 1);
	dev->read(dev->handle, REG_DIG_H2_H, &dig_h2_m, 1);
	dig_H2 = (int16_t)((dig_h2_m << 8) | dig_h2_l);

	uint8_t dig_h3;
    dev->read(dev->handle, REG_DIG_H3, &dig_h3, 1);
	dig_H3 = (unsigned char)dig_h3;

	uint8_t dig_h4_h, dig_h4_l;
    dev->read(dev->handle, REG_DIG_H4_H, &dig_h4_h, 1);
	dev->read(dev->handle, REG_DIG_H4_L, &dig_h4_l, 1);
	dig_H4 = (int16_t)((dig_h4_h << 4) | (dig_h4_l & 0b00001111));

	uint8_t dig_h5_h;
    dev->read(dev->handle, REG_DIG_H5, &dig_h5_h, 1);
	dig_H5 = (int16_t)((dig_h5_h << 4) | (dig_h4_l  >> 4));

	uint8_t dig_h6;
    dev->read(dev->handle, REG_DIG_H6, &dig_h6, 1);
	dig_H6 = (char)dig_h6;

	return 0;
}

int bme280_reset(bme280_t *dev) {
    uint8_t reset_value = RESET_VAL;
    return dev->write(dev->handle, REG_RESET, &reset_value, 1);
}

int bme280_get_id(bme280_t *dev, uint8_t *id) {
    return dev->read(dev->handle, REG_ID, id, 1);
}


int bme280_status(bme280_t *dev, uint8_t *status) {
	return dev->read(dev->handle, REG_STATUS, status, 1);
}

BME280_S32_t BME280_compensate_T_int32(BME280_S32_t adc_T)
{
	BME280_S32_t var1, var2, T;
	var1 = ((((adc_T>>3) - ((BME280_S32_t)dig_T1<<1))) * ((BME280_S32_t)dig_T2)) >> 11;
	var2 = (((((adc_T>>4) - ((BME280_S32_t)dig_T1)) * ((adc_T>>4) - ((BME280_S32_t)dig_T1)))
	>> 12) *
	((BME280_S32_t)dig_T3)) >> 14;
	t_fine = var1 + var2;
	T = (t_fine * 5 + 128) >> 8;
	return T;
}

BME280_U32_t BME280_compensate_P_int64(BME280_S32_t adc_P)
{
	BME280_S64_t var1, var2, p;
	var1 = ((BME280_S64_t)t_fine) - 128000;
	var2 = var1 * var1 * (BME280_S64_t)dig_P6;
	var2 = var2 + ((var1*(BME280_S64_t)dig_P5)<<17);
	var2 = var2 + (((BME280_S64_t)dig_P4)<<35);
	var1 = ((var1 * var1 * (BME280_S64_t)dig_P3)>>8) + ((var1 * (BME280_S64_t)dig_P2)<<12);
	var1 = (((((BME280_S64_t)1)<<47)+var1))*((BME280_S64_t)dig_P1)>>33;
	if (var1 == 0)
	{
		return 0; // avoid exception caused by division by zero
	}
	p = 1048576-adc_P;
	p = (((p<<31)-var2)*3125)/var1;
	var1 = (((BME280_S64_t)dig_P9) * (p>>13) * (p>>13)) >> 25;
	var2 = (((BME280_S64_t)dig_P8) * p) >> 19;
	p = ((p + var1 + var2) >> 8) + (((BME280_S64_t)dig_P7)<<4);
	return (BME280_U32_t)p;
}

BME280_U32_t bme280_compensate_H_int32(BME280_S32_t adc_H)
{
	BME280_S32_t v_x1_u32r;
	v_x1_u32r = (t_fine - ((BME280_S32_t)76800));
	v_x1_u32r = (((((adc_H << 14) - (((BME280_S32_t)dig_H4) << 20) - (((BME280_S32_t)dig_H5) *
	v_x1_u32r)) + ((BME280_S32_t)16384)) >> 15) * (((((((v_x1_u32r *
	((BME280_S32_t)dig_H6)) >> 10) * (((v_x1_u32r * ((BME280_S32_t)dig_H3)) >> 11) +
	((BME280_S32_t)32768))) >> 10) + ((BME280_S32_t)2097152)) * ((BME280_S32_t)dig_H2) +
	8192) >> 14));
	v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) *
	((BME280_S32_t)dig_H1)) >> 4));
	v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);
	return (BME280_U32_t)(v_x1_u32r>>12);
}

bme280_data_t bme280_readVal(bme280_t *dev) {
 	bme280_data_t data = {-1, -1, -1};

	// temp
	uint8_t msb_t, lsb_t, xlsb_t;
    dev->read(dev->handle, REG_TEMP, &msb_t, 1);
    dev->read(dev->handle, REG_TEMP+1, &lsb_t, 1);
    dev->read(dev->handle, REG_TEMP+2, &xlsb_t, 1);

	int32_t adc_T = ((int32_t)msb_t << 12) | ((int32_t)lsb_t << 4) | ((xlsb_t >> 4) & 0x0F);

	// humidity
	uint8_t msb_h, lsb_h;
    dev->read(dev->handle, REG_HUM, &msb_h, 1);
    dev->read(dev->handle, REG_HUM+1, &lsb_h, 1);

	int32_t adc_H = ((int32_t)msb_h << 8) | lsb_h;

	// pressure
	uint8_t msb_p, lsb_p, xlsb_p;
    dev->read(dev->handle, REG_PRESS, &msb_p, 1);
    dev->read(dev->handle, REG_PRESS+1, &lsb_p, 1);
    dev->read(dev->handle, REG_PRESS+2, &xlsb_p, 1);
	int32_t adc_P = ((int32_t)msb_p << 12) | ((int32_t)lsb_p << 4) | ((xlsb_p >> 4) & 0x0F);

	BME280_S32_t temperature = BME280_compensate_T_int32(adc_T);
	BME280_U32_t humidity = bme280_compensate_H_int32(adc_H);
	BME280_U32_t pressure = BME280_compensate_P_int64(adc_P);

	float temp_C = temperature / 100.0;
	float hum_perc = humidity / 1024.0;
	float press_hpa = pressure / 256.0 / 100.0;;
	
	data.humidity = hum_perc;
	data.temp = temp_C;
	data.pressure = press_hpa;

 	return data;
}
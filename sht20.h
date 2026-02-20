

#ifndef _sht20_h_
#define _sht20_h_

#define SHT20_ADDR 0x40

int SHT20_is_conected();
void SHT20_SoftReset();
float SHT20_ReadTemperature();
float SHT20_ReadHumidity();

#endif
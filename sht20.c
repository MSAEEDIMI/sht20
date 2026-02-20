#include "sht20.h"

void SHT20_SoftReset() {
    I2C1_Start();
    I2C1_Wr(SHT20_ADDR << 1);
    I2C1_Wr(0xFE);
    I2C1_Stop();
    Delay_ms(20);
}


int SHT20_is_conected(){
    I2C1_Start();
    if(I2C1_Wr(SHT20_ADDR << 1)){
         I2C1_Stop();
         return 0;
    }
    I2C1_Stop();
    return 1;
}

unsigned int SHT20_ReadTempRaw() {
    unsigned int raw;
    unsigned char msb, lsb;


    I2C1_Start();
    I2C1_Wr(SHT20_ADDR << 1);
    I2C1_Wr(0xF3);
    I2C1_Stop();

    Delay_ms(85);

    I2C1_Start();
    I2C1_Wr((SHT20_ADDR << 1) | 1);
    msb = I2C1_Rd(1);
    lsb = I2C1_Rd(0);
    I2C1_Stop();

    raw = ((unsigned int)msb << 8) | lsb;
    raw &= 0xFFFC;

    return raw;
}
float SHT20_ReadTemperature() {
    unsigned int raw;
    float temp;

    raw = SHT20_ReadTempRaw();
    temp = -46.8 + (175.72 * raw) / 65536.0;

    return temp;
}

unsigned int SHT20_ReadHumRaw() {
    unsigned int raw;
    unsigned char msb, lsb;

    I2C1_Start();
    I2C1_Wr(SHT20_ADDR << 1);
    I2C1_Wr(0xF5);
    I2C1_Stop();

    Delay_ms(30);

    I2C1_Start();
    I2C1_Wr((SHT20_ADDR << 1) | 1);
    msb = I2C1_Rd(1);
    lsb = I2C1_Rd(0);
    I2C1_Stop();

    raw = ((unsigned int)msb << 8) | lsb;
    raw &= 0xFFFC;

    return raw;
}
float SHT20_ReadHumidity() {
    unsigned int raw;
    float hum;

    raw = SHT20_ReadHumRaw();
    hum = -6.0 + (125.0 * raw) / 65536.0;

    return hum;
}


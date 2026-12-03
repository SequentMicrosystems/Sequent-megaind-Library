#include "SM_MEGAIND.h"

#define SM_MEGAIND_OK 0
#define SM_MEGAIND_VOLT_TO_MILIVOLT 1000
#define SM_MEGAIND_OD_PWM_SCALE 100
#define SM_MEGAIND_OWB_TEMP_SCALE 100.0
#define SM_MEGAIND_OD4_FREQ_HZ 6400 // fixed, reported by megaind-rpi odfrd for channel 4

SM_MEGAIND::SM_MEGAIND(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_MEGAIND_HW_I2C_BASE_ADD + stack;
	_detected = false;
	_wire = wire;
}

bool SM_MEGAIND::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_MEGAIND_HW_I2C_BASE_ADD + _stack;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_REVISION_MAJOR, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_MEGAIND::isAlive()
{
	return _detected;
}

/*
 ***************** Opto-isolated inputs ****************************
 */
bool SM_MEGAIND::readOpto(uint8_t channel)
{
	uint8_t val = 0;

	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_OPTO_IN_VAL, &val))
		return false;
	return (val & (1 << (channel - 1))) != 0;
}

int SM_MEGAIND::readOpto()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_OPTO_IN_VAL, &val))
		return -1;
	return val;
}

long SM_MEGAIND::readOptoCount(uint8_t channel)
{
	uint16_t val = 0;

	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return -1;
	if (SM_MEGAIND_OK
		!= readWord(SM_MEGAIND_MEM_OPTO_COUNT1 + 2 * (channel - 1), &val))
		return -1;
	return val;
}

bool SM_MEGAIND::resetOptoCount(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return false;
	return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_OPTO_CH_CONT_RESET, channel);
}

bool SM_MEGAIND::writeOptoEdge(uint8_t channel, uint8_t edge)
{
	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return false;
	if (edge > SM_MEGAIND_EDGE_BOTH)
		return false;
	if (!writeMask(SM_MEGAIND_MEM_OPTO_RISING_ENABLE, channel,
		(edge & SM_MEGAIND_EDGE_RISING) != 0))
		return false;
	return writeMask(SM_MEGAIND_MEM_OPTO_FALLING_ENABLE, channel,
		(edge & SM_MEGAIND_EDGE_FALLING) != 0);
}

int SM_MEGAIND::readOptoEdge(uint8_t channel)
{
	int rising = 0;
	int falling = 0;

	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return -1;
	rising = readMask(SM_MEGAIND_MEM_OPTO_RISING_ENABLE, channel);
	if (rising < 0)
		return -1;
	falling = readMask(SM_MEGAIND_MEM_OPTO_FALLING_ENABLE, channel);
	if (falling < 0)
		return -1;
	return rising + falling * 2;
}

long SM_MEGAIND::readOptoFrequency(uint8_t channel)
{
	uint16_t val = 0;

	if (channel < 1 || channel > SM_MEGAIND_OPTO_CH_NO)
		return -1;
	if (SM_MEGAIND_OK
		!= readWord(SM_MEGAIND_MEM_OPTO_FREQ1 + 2 * (channel - 1), &val))
		return -1;
	return val;
}

/*
 ***************** Open-drain outputs ****************************
 */
bool SM_MEGAIND::writeOD(uint8_t channel, bool val)
{
	if (channel < 1 || channel > SM_MEGAIND_OD_CH_NO)
		return false;
	if (val)
		return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_RELAY_SET, channel);
	return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_RELAY_CLR, channel);
}

bool SM_MEGAIND::readOD(uint8_t channel)
{
	uint8_t val = 0;

	if (channel < 1 || channel > SM_MEGAIND_OD_CH_NO)
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RELAY_VAL, &val))
		return false;
	return (0x01 & (val >> (channel - 1))) != 0;
}

int SM_MEGAIND::readOD()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RELAY_VAL, &val))
		return -1;
	return 0x0f & val;
}

bool SM_MEGAIND::writeODPwm(uint8_t channel, float duty)
{
	if (channel < 1 || channel > SM_MEGAIND_OD_CH_NO)
		return false;
	if (duty < 0 || duty > 100)
		return false;
	return val16Set(SM_MEGAIND_MEM_OD_PWM1, channel, SM_MEGAIND_OD_PWM_SCALE, duty);
}

float SM_MEGAIND::readODPwm(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_OD_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	return val16Get(SM_MEGAIND_MEM_OD_PWM1, channel, SM_MEGAIND_OD_PWM_SCALE);
}

bool SM_MEGAIND::writeODFrequency(uint8_t channel, uint16_t freq)
{
	if (channel < 1 || channel > SM_MEGAIND_OD_FREQ_CH_NO)
		return false;
	if (freq < 10 || freq > 64000)
		return false;
	return SM_MEGAIND_OK
		== writeWord(SM_MEGAIND_MEM_OD1_FREQ + 2 * (channel - 1), freq);
}

long SM_MEGAIND::readODFrequency(uint8_t channel)
{
	uint16_t val = 0;

	if (channel < 1 || channel > SM_MEGAIND_OD_CH_NO)
		return -1;
	if (channel == SM_MEGAIND_OD_CH_NO)
		return SM_MEGAIND_OD4_FREQ_HZ;
	if (SM_MEGAIND_OK
		!= readWord(SM_MEGAIND_MEM_OD1_FREQ + 2 * (channel - 1), &val))
		return -1;
	return val;
}

/*
 ***************** LEDs (bits 4..7 of the open-drain register) ************
 */
bool SM_MEGAIND::writeLed(uint8_t led, bool val)
{
	if (led < 1 || led > SM_MEGAIND_LED_CH_NO)
		return false;
	if (val)
		return SM_MEGAIND_OK
			== writeByte(SM_MEGAIND_MEM_RELAY_SET, led + SM_MEGAIND_OD_CH_NO);
	return SM_MEGAIND_OK
		== writeByte(SM_MEGAIND_MEM_RELAY_CLR, led + SM_MEGAIND_OD_CH_NO);
}

bool SM_MEGAIND::writeLed(uint8_t val)
{
	uint8_t rVal = 0;

	if (val > 15)
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RELAY_VAL, &rVal))
		return false;
	rVal = (rVal & 0x0f) | (val << SM_MEGAIND_OD_CH_NO);
	return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_RELAY_VAL, rVal);
}

bool SM_MEGAIND::readLed(uint8_t led)
{
	uint8_t val = 0;

	if (led < 1 || led > SM_MEGAIND_LED_CH_NO)
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RELAY_VAL, &val))
		return false;
	return (0x01 & (val >> (led - 1 + SM_MEGAIND_OD_CH_NO))) != 0;
}

int SM_MEGAIND::readLed()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RELAY_VAL, &val))
		return -1;
	return 0x0f & (val >> SM_MEGAIND_OD_CH_NO);
}

/*
 ***************** Analog outputs ****************************
 */
bool SM_MEGAIND::write0_10VOut(uint8_t channel, float volt)
{
	if (channel < 1 || channel > SM_MEGAIND_U_OUT_CH_NO)
		return false;
	if (volt < -10 || volt > 10)
		return false;
	return val16Set(SM_MEGAIND_MEM_U0_10_OUT_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT, volt);
}

float SM_MEGAIND::read0_10VOut(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_U_OUT_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	return val16Get(SM_MEGAIND_MEM_U0_10_OUT_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT);
}

bool SM_MEGAIND::write4_20mAOut(uint8_t channel, float mA)
{
	if (channel < 1 || channel > SM_MEGAIND_I_OUT_CH_NO)
		return false;
	if (mA < 0 || mA > 20)
		return false;
	return val16Set(SM_MEGAIND_MEM_I4_20_OUT_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT, mA);
}

float SM_MEGAIND::read4_20mAOut(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_I_OUT_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	return val16Get(SM_MEGAIND_MEM_I4_20_OUT_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT);
}

/*
 ***************** Analog inputs ****************************
 */
float SM_MEGAIND::read0_10VIn(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	writeVInRange(channel, SM_MEGAIND_IN_RANGE_0_10V); // error skipped, as in megaind-rpi
	return val16Get(SM_MEGAIND_MEM_U0_10_IN_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT);
}

float SM_MEGAIND::readPm10VIn(uint8_t channel)
{
	float val = 0;

	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	writeVInRange(channel, SM_MEGAIND_IN_RANGE_PM_10V); // error skipped, as in megaind-rpi
	val = val16Get(SM_MEGAIND_MEM_U_PM_10_IN_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT);
	if (val == (float)SM_MEGAIND_ANALOG_ERROR)
		return SM_MEGAIND_ANALOG_ERROR;
	return val - 10; // the card reports the value offset by +10V
}

float SM_MEGAIND::read4_20mAIn(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_I_IN_CH_NO)
		return SM_MEGAIND_ANALOG_ERROR;
	return val16Get(SM_MEGAIND_MEM_I4_20_IN_VAL1, channel,
		SM_MEGAIND_VOLT_TO_MILIVOLT);
}

bool SM_MEGAIND::writeVInRange(uint8_t channel, uint8_t range)
{
	uint8_t val = 0;
	uint8_t newVal = 0;

	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return false;
	if (range > SM_MEGAIND_IN_RANGE_PM_10V)
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_PM_IN_SW, &val))
		return false;
	if (range == SM_MEGAIND_IN_RANGE_0_10V)
		newVal = val & ~(1 << (channel - 1));
	else
		newVal = val | (1 << (channel - 1));
	if (newVal == val)
		return true; // already set, no write needed
	return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_PM_IN_SW, newVal);
}

int SM_MEGAIND::readVInRange(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return -1;
	return readMask(SM_MEGAIND_MEM_PM_IN_SW, channel);
}

/*
 ***************** Calibration ****************************
 * One 4 byte write: value (16 bits), calibration channel id, key.
 */
bool SM_MEGAIND::calib0_10VIn(uint8_t channel, float volt)
{
	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return false;
	if (volt < 0 || volt > 10)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_0_10V_IN_START_ID - 1,
		(uint16_t)ceil(volt * SM_MEGAIND_VOLT_TO_MILIVOLT),
		SM_MEGAIND_CALIBRATION_KEY);
}

bool SM_MEGAIND::calib4_20mAIn(uint8_t channel, float mA)
{
	if (channel < 1 || channel > SM_MEGAIND_I_IN_CH_NO)
		return false;
	if (mA < 4 || mA > 20)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_4_20mA_IN_START_ID - 1,
		(uint16_t)ceil(mA * SM_MEGAIND_VOLT_TO_MILIVOLT),
		SM_MEGAIND_CALIBRATION_KEY);
}

bool SM_MEGAIND::calib0_10VOut(uint8_t channel, float volt)
{
	if (channel < 1 || channel > SM_MEGAIND_U_OUT_CH_NO)
		return false;
	if (volt < -10 || volt > 10)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_0_10V_OUT_START_ID - 1,
		(uint16_t)(int16_t)ceil(volt * SM_MEGAIND_VOLT_TO_MILIVOLT),
		SM_MEGAIND_CALIBRATION_KEY);
}

bool SM_MEGAIND::calib4_20mAOut(uint8_t channel, float mA)
{
	if (channel < 1 || channel > SM_MEGAIND_I_OUT_CH_NO)
		return false;
	if (mA < 4 || mA > 20)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_4_20mA_OUT_START_ID - 1,
		(uint16_t)ceil(mA * SM_MEGAIND_VOLT_TO_MILIVOLT),
		SM_MEGAIND_CALIBRATION_KEY);
}

bool SM_MEGAIND::calibReset0_10VIn(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_U_IN_CH_NO)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_0_10V_IN_START_ID - 1, 0,
		SM_MEGAIND_RESET_CALIBRATION_KEY);
}

bool SM_MEGAIND::calibReset4_20mAIn(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_I_IN_CH_NO)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_4_20mA_IN_START_ID - 1, 0,
		SM_MEGAIND_RESET_CALIBRATION_KEY);
}

bool SM_MEGAIND::calibReset0_10VOut(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_U_OUT_CH_NO)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_0_10V_OUT_START_ID - 1, 0,
		SM_MEGAIND_RESET_CALIBRATION_KEY);
}

bool SM_MEGAIND::calibReset4_20mAOut(uint8_t channel)
{
	if (channel < 1 || channel > SM_MEGAIND_I_OUT_CH_NO)
		return false;
	return calibWrite(channel + SM_MEGAIND_CAL_4_20mA_OUT_START_ID - 1, 0,
		SM_MEGAIND_RESET_CALIBRATION_KEY);
}

int SM_MEGAIND::readCalibrationStatus()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_CALIB_STATUS, &val))
		return -1;
	return val;
}

/*
 ***************** 1-Wire bus ****************************
 */
bool SM_MEGAIND::owbScan()
{
	return SM_MEGAIND_OK
		== writeByte(SM_MEGAIND_MEM_1WB_START_SEARCH, SM_MEGAIND_OWB_START_SEARCH_KEY);
}

int SM_MEGAIND::owbGetSensorCount()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_1WB_DEV, &val))
		return -1;
	return val;
}

float SM_MEGAIND::owbGetTemperature(uint8_t sensor)
{
	uint8_t count = 0;
	int16_t raw = 0;

	if (sensor < 1 || sensor > SM_MEGAIND_OWB_SENS_CNT)
		return -273;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_1WB_DEV, &count))
		return -273;
	if (sensor > count)
		return -273;
	if (SM_MEGAIND_OK
		!= readSWord(SM_MEGAIND_MEM_1WB_T1 + (sensor - 1) * SM_MEGAIND_OWB_TEMP_SIZE_B,
			&raw))
		return -273;
	return raw / SM_MEGAIND_OWB_TEMP_SCALE;
}

bool SM_MEGAIND::owbGetRomCode(uint8_t sensor, uint8_t *romCode)
{
	uint8_t count = 0;

	if (romCode == NULL)
		return false;
	if (sensor < 1 || sensor > SM_MEGAIND_OWB_SENS_CNT)
		return false;
	// select the sensor, then check the number of connected sensors
	if (SM_MEGAIND_OK != writeByte(SM_MEGAIND_MEM_1WB_ROM_CODE_IDX, sensor - 1))
		return false;
	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_1WB_DEV, &count))
		return false;
	if (sensor > count)
		return false;
	return SM_MEGAIND_OK
		== readBuff(SM_MEGAIND_MEM_1WB_ROM_CODE, romCode,
			SM_MEGAIND_OWB_ROM_CODE_SIZE_B);
}

/*
 ***************** RTC ****************************
 * Registers: year (two digits), month, day, hour, minute, second;
 * the set block ends with the command register that takes the key.
 */
bool SM_MEGAIND::writeRTC(uint16_t year, uint8_t month, uint8_t day,
	uint8_t hour, uint8_t minute, uint8_t second)
{
	uint8_t buff[7];

	if (year >= 2000)
		year -= 2000;
	if (year > 99)
		return false;
	if (month < 1 || month > 12)
		return false;
	if (day < 1 || day > 31)
		return false;
	if (hour > 23)
		return false;
	if (minute > 59)
		return false;
	if (second > 59)
		return false;
	buff[0] = (uint8_t)year;
	buff[1] = month;
	buff[2] = day;
	buff[3] = hour;
	buff[4] = minute;
	buff[5] = second;
	buff[6] = SM_MEGAIND_CALIBRATION_KEY;
	return SM_MEGAIND_OK == writeBuff(SM_MEGAIND_RTC_SET_YEAR_ADD, buff, 7);
}

bool SM_MEGAIND::readRTC(uint16_t *year, uint8_t *month, uint8_t *day,
	uint8_t *hour, uint8_t *minute, uint8_t *second)
{
	uint8_t buff[6];

	if (year == NULL || month == NULL || day == NULL || hour == NULL
		|| minute == NULL || second == NULL)
		return false;
	if (SM_MEGAIND_OK != readBuff(SM_MEGAIND_RTC_YEAR_ADD, buff, 6))
		return false;
	*year = 2000 + buff[0];
	*month = buff[1];
	*day = buff[2];
	*hour = buff[3];
	*minute = buff[4];
	*second = buff[5];
	return true;
}

/*
 ***************** Board info and diagnostics ****************************
 */
bool SM_MEGAIND::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_MEGAIND_OK != readBuff(SM_MEGAIND_MEM_REVISION_MAJOR, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

int SM_MEGAIND::readCpuTemperature()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_DIAG_TEMPERATURE, &val))
		return -273;
	return val;
}

float SM_MEGAIND::readPowerVoltage()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_DIAG_24V, &val))
		return -1;
	return val / 1000.0;
}

float SM_MEGAIND::readHostVoltage()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_DIAG_5V, &val))
		return -1;
	return val / 1000.0;
}

float SM_MEGAIND::readBatteryVoltage()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_DIAG_3V, &val))
		return -1;
	return val / 1000.0;
}

bool SM_MEGAIND::saveSettings()
{
	return SM_MEGAIND_OK
		== writeWord(SM_MEGAIND_MEM_SAVE_PARAM, SM_MEGAIND_PARAM_SAVE_KEY);
}

/*
 ***************** Watchdog ****************************
 */
bool SM_MEGAIND::wdtReload()
{
	return SM_MEGAIND_OK
		== writeByte(SM_MEGAIND_MEM_WDT_RESET_ADD, SM_MEGAIND_WDT_RESET_SIGNATURE);
}

bool SM_MEGAIND::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_MEGAIND_OK == writeWord(SM_MEGAIND_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_MEGAIND::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_MEGAIND::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_MEGAIND_OK
		== writeWord(SM_MEGAIND_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_MEGAIND::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_MEGAIND::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_MEGAIND_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_MEGAIND_OK
		== writeDWord(SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_MEGAIND::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_MEGAIND_OK
		!= readDWord(SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_MEGAIND::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_MEGAIND_OK != readWord(SM_MEGAIND_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_MEGAIND::wdtClearResetCount()
{
	return SM_MEGAIND_OK
		== writeByte(SM_MEGAIND_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_MEGAIND_WDT_RESET_COUNT_SIGNATURE);
}

/*
 ***************** RS485 ****************************
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_MEGAIND::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (mode > 1)
		return false;
	if (mode == 0)
	{
		// megaind-rpi stores these defaults when the port is disabled
		baud = 9600;
		parity = 0;
		stopBits = 1;
		address = 1;
	}
	else
	{
		if (baud > 920600 || baud < 1200)
			return false;
		if (stopBits < 1 || stopBits > 2)
			return false;
		if (parity > 2)
			return false;
		if (address < 1)
			return false;
	}
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_MEGAIND_OK == writeBuff(SM_MEGAIND_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_MEGAIND::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_MEGAIND_OK != readBuff(SM_MEGAIND_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

bool SM_MEGAIND::writeRS485DirCtrl(bool enable)
{
	return SM_MEGAIND_OK == writeByte(SM_MEGAIND_MEM_RPI_RTS_EN, enable ? 1 : 0);
}

int SM_MEGAIND::readRS485DirCtrl()
{
	uint8_t val = 0;

	if (SM_MEGAIND_OK != readByte(SM_MEGAIND_MEM_RPI_RTS_EN, &val))
		return -1;
	return val ? 1 : 0;
}

/*
 ***************** Register helpers ****************************
 */
bool SM_MEGAIND::writeMask(uint8_t add, uint8_t channel, bool val)
{
	uint8_t rVal = 0;

	if (SM_MEGAIND_OK != readByte(add, &rVal))
		return false;
	if (val)
		rVal |= 1 << (channel - 1);
	else
		rVal &= ~(1 << (channel - 1));
	return SM_MEGAIND_OK == writeByte(add, rVal);
}

int SM_MEGAIND::readMask(uint8_t add, uint8_t channel)
{
	uint8_t rVal = 0;

	if (SM_MEGAIND_OK != readByte(add, &rVal))
		return -1;
	return (rVal & (1 << (channel - 1))) != 0 ? 1 : 0;
}

// Signed 16 bits value scaled by "scale", as megaind-rpi val16Set()
bool SM_MEGAIND::val16Set(uint8_t baseAdd, uint8_t channel, float scale,
	float val)
{
	int16_t raw = (int16_t)ceil(val * scale);

	return SM_MEGAIND_OK == writeWord(baseAdd + 2 * (channel - 1), (uint16_t)raw);
}

// Signed 16 bits value divided by "scale", as megaind-rpi val16Get()
float SM_MEGAIND::val16Get(uint8_t baseAdd, uint8_t channel, float scale)
{
	int16_t raw = 0;

	if (SM_MEGAIND_OK != readSWord(baseAdd + 2 * (channel - 1), &raw))
		return SM_MEGAIND_ANALOG_ERROR;
	return (float)raw / scale;
}

bool SM_MEGAIND::calibWrite(uint8_t calCh, uint16_t raw, uint8_t key)
{
	uint8_t buff[4];

	buff[0] = (uint8_t)(raw & 0xff);
	buff[1] = (uint8_t)(raw >> 8);
	buff[2] = calCh;
	buff[3] = key;
	return SM_MEGAIND_OK == writeBuff(SM_MEGAIND_MEM_CALIB_VALUE, buff, 4);
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 * The longest transfer is 8 bytes, well inside the 32 bytes AVR Wire buffer.
 */
int SM_MEGAIND::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_MEGAIND::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_MEGAIND::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_MEGAIND::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_MEGAIND::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_MEGAIND::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_MEGAIND::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_MEGAIND::readSWord(uint8_t add, int16_t *value)
{
	uint16_t val = 0;

	if (value == NULL)
		return -1;
	if (0 != readWord(add, &val))
		return -1;
	*value = (int16_t)val;
	return 0;
}

int SM_MEGAIND::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}

/*!
 * @file SM_MEGAIND.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Industrial Automation 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/industrial-automation-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the megaind-rpi driver:
 *   https://github.com/SequentMicrosystems/megaind-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_MEGAIND__
#define __SM_MEGAIND__

#include <Arduino.h>
#include <Wire.h>

#define SM_MEGAIND_UI_VAL_SIZE 2
#define SM_MEGAIND_OWB_SENS_CNT 16
#define SM_MEGAIND_OWB_TEMP_SIZE_B 2
#define SM_MEGAIND_OWB_ROM_CODE_SIZE_B 8

#define SM_MEGAIND_OPTO_CH_NO 4
#define SM_MEGAIND_OD_CH_NO 4
#define SM_MEGAIND_LED_CH_NO 4
#define SM_MEGAIND_U_OUT_CH_NO 4
#define SM_MEGAIND_I_OUT_CH_NO 4
#define SM_MEGAIND_U_IN_CH_NO 4
#define SM_MEGAIND_I_IN_CH_NO 4
#define SM_MEGAIND_OD_FREQ_CH_NO 3 // channel 4 has a fixed PWM frequency

#define SM_MEGAIND_HW_I2C_BASE_ADD 0x50

#define SM_MEGAIND_CALIBRATION_KEY 0xaa
#define SM_MEGAIND_RESET_CALIBRATION_KEY 0x55
#define SM_MEGAIND_WDT_RESET_SIGNATURE 0xca
#define SM_MEGAIND_WDT_RESET_COUNT_SIGNATURE 0x55
#define SM_MEGAIND_WDT_MAX_OFF_INTERVAL_S 4147200UL // 48 days
#define SM_MEGAIND_OWB_START_SEARCH_KEY 0xaa
#define SM_MEGAIND_PARAM_SAVE_KEY 0x7a5e

// Value returned by the analog read functions on error (out of the register range)
#define SM_MEGAIND_ANALOG_ERROR (-1000.0)

// Opto input counter edges, see writeOptoEdge()
#define SM_MEGAIND_EDGE_NONE 0
#define SM_MEGAIND_EDGE_RISING 1
#define SM_MEGAIND_EDGE_FALLING 2
#define SM_MEGAIND_EDGE_BOTH 3

// Voltage input ranges, see writeVInRange()
#define SM_MEGAIND_IN_RANGE_0_10V 0
#define SM_MEGAIND_IN_RANGE_PM_10V 1

// Calibration status, see readCalibrationStatus()
#define SM_MEGAIND_CAL_IN_PROGRESS 0
#define SM_MEGAIND_CAL_DONE 1
#define SM_MEGAIND_CAL_ERROR 2

// Calibration channel ids, from megaind-rpi CAL_CH_START_ID
#define SM_MEGAIND_CAL_0_10V_OUT_START_ID 1
#define SM_MEGAIND_CAL_4_20mA_OUT_START_ID 5
#define SM_MEGAIND_CAL_0_10V_IN_START_ID 9
#define SM_MEGAIND_CAL_4_20mA_IN_START_ID 17

enum
{
	SM_MEGAIND_MEM_RELAY_VAL = 0, // bits 0..3: open-drain outputs, bits 4..7: LEDs
	SM_MEGAIND_MEM_RELAY_SET,
	SM_MEGAIND_MEM_RELAY_CLR,
	SM_MEGAIND_MEM_OPTO_IN_VAL,

	SM_MEGAIND_MEM_U0_10_OUT_VAL1,
	SM_MEGAIND_MEM_U0_10_OUT_VAL2 = SM_MEGAIND_MEM_U0_10_OUT_VAL1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U0_10_OUT_VAL3 = SM_MEGAIND_MEM_U0_10_OUT_VAL2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U0_10_OUT_VAL4 = SM_MEGAIND_MEM_U0_10_OUT_VAL3 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_OUT_VAL1 = SM_MEGAIND_MEM_U0_10_OUT_VAL4 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_OUT_VAL2 = SM_MEGAIND_MEM_I4_20_OUT_VAL1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_OUT_VAL3 = SM_MEGAIND_MEM_I4_20_OUT_VAL2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_OUT_VAL4 = SM_MEGAIND_MEM_I4_20_OUT_VAL3 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD_PWM1 = SM_MEGAIND_MEM_I4_20_OUT_VAL4 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD_PWM2 = SM_MEGAIND_MEM_OD_PWM1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD_PWM3 = SM_MEGAIND_MEM_OD_PWM2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD_PWM4 = SM_MEGAIND_MEM_OD_PWM3 + SM_MEGAIND_UI_VAL_SIZE,

	SM_MEGAIND_MEM_U0_10_IN_VAL1 = SM_MEGAIND_MEM_OD_PWM4 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U0_10_IN_VAL2 = SM_MEGAIND_MEM_U0_10_IN_VAL1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U0_10_IN_VAL3 = SM_MEGAIND_MEM_U0_10_IN_VAL2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U0_10_IN_VAL4 = SM_MEGAIND_MEM_U0_10_IN_VAL3 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U_PM_10_IN_VAL1 = SM_MEGAIND_MEM_U0_10_IN_VAL4 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U_PM_10_IN_VAL2 = SM_MEGAIND_MEM_U_PM_10_IN_VAL1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U_PM_10_IN_VAL3 = SM_MEGAIND_MEM_U_PM_10_IN_VAL2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_U_PM_10_IN_VAL4 = SM_MEGAIND_MEM_U_PM_10_IN_VAL3 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_IN_VAL1 = SM_MEGAIND_MEM_U_PM_10_IN_VAL4 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_IN_VAL2 = SM_MEGAIND_MEM_I4_20_IN_VAL1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_IN_VAL3 = SM_MEGAIND_MEM_I4_20_IN_VAL2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_I4_20_IN_VAL4 = SM_MEGAIND_MEM_I4_20_IN_VAL3 + SM_MEGAIND_UI_VAL_SIZE,

	SM_MEGAIND_MEM_CALIB_VALUE = 60,
	SM_MEGAIND_MEM_CALIB_CHANNEL = SM_MEGAIND_MEM_CALIB_VALUE + 2,
	SM_MEGAIND_MEM_CALIB_KEY, //set calib point 0xaa; reset calibration on the channel 0x55
	SM_MEGAIND_MEM_CALIB_STATUS,
	SM_MEGAIND_MODBUS_SETINGS_ADD = 65, //5 bytes
	SM_MEGAIND_RTC_YEAR_ADD = 70,
	SM_MEGAIND_RTC_MONTH_ADD,
	SM_MEGAIND_RTC_DAY_ADD,
	SM_MEGAIND_RTC_HOUR_ADD,
	SM_MEGAIND_RTC_MINUTE_ADD,
	SM_MEGAIND_RTC_SECOND_ADD,
	SM_MEGAIND_RTC_SET_YEAR_ADD,
	SM_MEGAIND_RTC_SET_MONTH_ADD,
	SM_MEGAIND_RTC_SET_DAY_ADD,
	SM_MEGAIND_RTC_SET_HOUR_ADD,
	SM_MEGAIND_RTC_SET_MINUTE_ADD,
	SM_MEGAIND_RTC_SET_SECOND_ADD,
	SM_MEGAIND_RTC_CMD_ADD,
	SM_MEGAIND_MEM_WDT_RESET_ADD,
	SM_MEGAIND_MEM_WDT_INTERVAL_SET_ADD,
	SM_MEGAIND_MEM_WDT_INTERVAL_GET_ADD = SM_MEGAIND_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_MEGAIND_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_MEGAIND_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_MEGAIND_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_MEGAIND_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_MEGAIND_MEM_WDT_RESET_COUNT_ADD = SM_MEGAIND_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_MEGAIND_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_MEGAIND_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_MEGAIND_MEM_OPTO_RISING_ENABLE = SM_MEGAIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4,
	SM_MEGAIND_MEM_OPTO_FALLING_ENABLE,
	SM_MEGAIND_MEM_OPTO_CH_CONT_RESET,
	SM_MEGAIND_MEM_OPTO_COUNT1,
	SM_MEGAIND_MEM_OPTO_COUNT2 = SM_MEGAIND_MEM_OPTO_COUNT1 + 2,
	SM_MEGAIND_MEM_OPTO_COUNT3 = SM_MEGAIND_MEM_OPTO_COUNT2 + 2,
	SM_MEGAIND_MEM_OPTO_COUNT4 = SM_MEGAIND_MEM_OPTO_COUNT3 + 2,
	SM_MEGAIND_MEM_DIAG_TEMPERATURE = 0x72,
	SM_MEGAIND_MEM_DIAG_24V,
	SM_MEGAIND_MEM_DIAG_24V_1,
	SM_MEGAIND_MEM_DIAG_5V,
	SM_MEGAIND_MEM_DIAG_5V_1,
	SM_MEGAIND_MEM_RPI_RTS_EN,

	SM_MEGAIND_MEM_REVISION_MAJOR = 0x78,
	SM_MEGAIND_MEM_REVISION_MINOR,
	SM_MEGAIND_MEM_PM_IN_SW,

	SM_MEGAIND_MEM_DIAG_3V = 145,
	SM_MEGAIND_MEM_DIAG_3V_1,
	SM_MEGAIND_MEM_1WB_DEV,
	// 148..149: I2C_MEM_1WB_TEMP_ALL, not used by the RPi driver
	SM_MEGAIND_MEM_1WB_ROM_CODE_IDX = SM_MEGAIND_MEM_1WB_DEV + 1 + SM_MEGAIND_OWB_TEMP_SIZE_B,
	SM_MEGAIND_MEM_1WB_ROM_CODE, //rom code 64 bits
	SM_MEGAIND_MEM_1WB_ROM_CODE_END = SM_MEGAIND_MEM_1WB_ROM_CODE + 7,
	SM_MEGAIND_MEM_OPTO_FREQ1,
	SM_MEGAIND_MEM_OPTO_FREQ2 = SM_MEGAIND_MEM_OPTO_FREQ1 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OPTO_FREQ3 = SM_MEGAIND_MEM_OPTO_FREQ2 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OPTO_FREQ4 = SM_MEGAIND_MEM_OPTO_FREQ3 + SM_MEGAIND_UI_VAL_SIZE,

	// 0xaa..0xac: CPU reset and HSI registers, not used by this library
	SM_MEGAIND_MEM_1WB_START_SEARCH = 0xad,
	SM_MEGAIND_MEM_1WB_T1,
	SM_MEGAIND_MEM_1WB_T16 = SM_MEGAIND_MEM_1WB_T1 + SM_MEGAIND_OWB_SENS_CNT * SM_MEGAIND_OWB_TEMP_SIZE_B,
	SM_MEGAIND_MEM_OD1_FREQ = SM_MEGAIND_MEM_1WB_T16 + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD2_FREQ = SM_MEGAIND_MEM_OD1_FREQ + SM_MEGAIND_UI_VAL_SIZE,
	SM_MEGAIND_MEM_OD3_FREQ = SM_MEGAIND_MEM_OD2_FREQ + SM_MEGAIND_UI_VAL_SIZE,

	SM_MEGAIND_MEM_SAVE_PARAM = 254,
};

/*!
 * @brief SM_MEGAIND class
 */
class SM_MEGAIND
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_MEGAIND(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence by reading the firmware version register.
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Read one opto-isolated input state
	 * @param channel - input number 1..4 as printed on the card
	 * @return true if the input is energised, false if not or on error
	 */
	bool readOpto(uint8_t channel);

	/*!
	 * @brief Read all opto-isolated inputs as a bitmap (bit0 = input 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readOpto();

	/*!
	 * @brief Read the transitions counter of one opto input.
	 *        Count edges are selected with writeOptoEdge().
	 * @param channel - input number 1..4
	 * @return counter value [0..65535] or -1 on error
	 */
	long readOptoCount(uint8_t channel);

	/*!
	 * @brief Reset the transitions counter of one opto input
	 * @param channel - input number 1..4
	 * @return Returns true if successful
	 */
	bool resetOptoCount(uint8_t channel);

	/*!
	 * @brief Select which edges the counter of one opto input counts
	 * @param channel - input number 1..4
	 * @param edge - SM_MEGAIND_EDGE_NONE, SM_MEGAIND_EDGE_RISING,
	 *        SM_MEGAIND_EDGE_FALLING or SM_MEGAIND_EDGE_BOTH
	 * @return Returns true if successful
	 */
	bool writeOptoEdge(uint8_t channel, uint8_t edge);

	/*!
	 * @brief Read which edges the counter of one opto input counts
	 * @param channel - input number 1..4
	 * @return 0: none, 1: rising, 2: falling, 3: both or -1 on error
	 */
	int readOptoEdge(uint8_t channel);

	/*!
	 * @brief Read the frequency of the signal applied to one opto input
	 * @param channel - input number 1..4
	 * @return frequency in Hz or -1 on error
	 */
	long readOptoFrequency(uint8_t channel);

	/*!
	 * @brief Turn one open-drain output fully on or off
	 * @param channel - output number 1..4
	 * @param val - true: on
	 * @return Returns true if successful
	 */
	bool writeOD(uint8_t channel, bool val);

	/*!
	 * @brief Read the digital state of one open-drain output
	 * @param channel - output number 1..4
	 * @return true if on, false if off or on error
	 */
	bool readOD(uint8_t channel);

	/*!
	 * @brief Read the digital state of all open-drain outputs as a bitmap (bit0 = output 1)
	 * @return the bitmap [0..15] or -1 on error
	 */
	int readOD();

	/*!
	 * @brief Set the PWM duty cycle of one open-drain output
	 * @param channel - output number 1..4
	 * @param duty - duty cycle in percent [0..100], resolution 0.01%
	 * @return Returns true if successful
	 */
	bool writeODPwm(uint8_t channel, float duty);

	/*!
	 * @brief Read the PWM duty cycle of one open-drain output
	 * @param channel - output number 1..4
	 * @return duty cycle in percent or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float readODPwm(uint8_t channel);

	/*!
	 * @brief Set the PWM frequency of one open-drain output.
	 *        Frequencies above 6400 Hz are supported by recent firmware, use with caution.
	 * @param channel - output number 1..3 (channel 4 has a fixed frequency)
	 * @param freq - frequency in Hz [10..64000]
	 * @return Returns true if successful
	 */
	bool writeODFrequency(uint8_t channel, uint16_t freq);

	/*!
	 * @brief Read the PWM frequency of one open-drain output
	 * @param channel - output number 1..4 (channel 4 always returns 6400)
	 * @return frequency in Hz or -1 on error
	 */
	long readODFrequency(uint8_t channel);

	/*!
	 * @brief Turn one LED on or off
	 * @param led - LED number 1..4
	 * @param val - true: on
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t led, bool val);

	/*!
	 * @brief Set all LEDs as a bitmap (bit0 = LED 1). The open-drain outputs are not changed.
	 * @param val - the bitmap [0..15]
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t val);

	/*!
	 * @brief Read one LED state
	 * @param led - LED number 1..4
	 * @return true if on, false if off or on error
	 */
	bool readLed(uint8_t led);

	/*!
	 * @brief Read all LEDs as a bitmap (bit0 = LED 1)
	 * @return the bitmap [0..15] or -1 on error
	 */
	int readLed();

	/*!
	 * @brief Set one 0-10V output
	 * @param channel - output number 1..4
	 * @param volt - voltage in volts [-10..10], resolution 1mV
	 * @return Returns true if successful
	 */
	bool write0_10VOut(uint8_t channel, float volt);

	/*!
	 * @brief Read the value set on one 0-10V output
	 * @param channel - output number 1..4
	 * @return voltage in volts or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float read0_10VOut(uint8_t channel);

	/*!
	 * @brief Set one 4-20mA output
	 * @param channel - output number 1..4
	 * @param mA - current in milliamps [0..20], resolution 1uA
	 * @return Returns true if successful
	 */
	bool write4_20mAOut(uint8_t channel, float mA);

	/*!
	 * @brief Read the value set on one 4-20mA output
	 * @param channel - output number 1..4
	 * @return current in milliamps or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float read4_20mAOut(uint8_t channel);

	/*!
	 * @brief Read one 0-10V input. The channel is switched to the 0-10V range first,
	 *        as the RPi driver does.
	 * @param channel - input number 1..4
	 * @return voltage in volts or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float read0_10VIn(uint8_t channel);

	/*!
	 * @brief Read one +/-10V input. The channel is switched to the +/-10V range first,
	 *        as the RPi driver does. The value is valid only if the channel
	 *        jumper on the card is set for +/-10V.
	 * @param channel - input number 1..4
	 * @return voltage in volts [-10..10] or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float readPm10VIn(uint8_t channel);

	/*!
	 * @brief Read one 4-20mA input
	 * @param channel - input number 1..4
	 * @return current in milliamps or SM_MEGAIND_ANALOG_ERROR on error
	 */
	float read4_20mAIn(uint8_t channel);

	/*!
	 * @brief Select the range of one voltage input
	 * @param channel - input number 1..4
	 * @param range - SM_MEGAIND_IN_RANGE_0_10V or SM_MEGAIND_IN_RANGE_PM_10V
	 * @return Returns true if successful
	 */
	bool writeVInRange(uint8_t channel, uint8_t range);

	/*!
	 * @brief Read the range of one voltage input
	 * @param channel - input number 1..4
	 * @return SM_MEGAIND_IN_RANGE_0_10V, SM_MEGAIND_IN_RANGE_PM_10V or -1 on error
	 */
	int readVInRange(uint8_t channel);

	/*!
	 * @brief Calibrate one 0-10V input at the voltage applied now. Calibrate in
	 *        2 points at least 5V apart. Warning: a wrong value miscalibrates the card.
	 * @param channel - input number 1..4
	 * @param volt - the voltage applied to the input [0..10]
	 * @return Returns true if the calibration point was sent, check readCalibrationStatus()
	 */
	bool calib0_10VIn(uint8_t channel, float volt);

	/*!
	 * @brief Calibrate one 4-20mA input at the current applied now. Calibrate in
	 *        2 points at least 10mA apart. Warning: a wrong value miscalibrates the card.
	 * @param channel - input number 1..4
	 * @param mA - the current applied to the input [4..20]
	 * @return Returns true if the calibration point was sent, check readCalibrationStatus()
	 */
	bool calib4_20mAIn(uint8_t channel, float mA);

	/*!
	 * @brief Calibrate one 0-10V output at the voltage measured now on it. Calibrate in
	 *        2 points at least 5V apart. Warning: a wrong value miscalibrates the card.
	 * @param channel - output number 1..4
	 * @param volt - the voltage measured on the output [-10..10]
	 * @return Returns true if the calibration point was sent, check readCalibrationStatus()
	 */
	bool calib0_10VOut(uint8_t channel, float volt);

	/*!
	 * @brief Calibrate one 4-20mA output at the current measured now on it. Calibrate in
	 *        2 points at least 10mA apart. Warning: a wrong value miscalibrates the card.
	 * @param channel - output number 1..4
	 * @param mA - the current measured on the output [4..20]
	 * @return Returns true if the calibration point was sent, check readCalibrationStatus()
	 */
	bool calib4_20mAOut(uint8_t channel, float mA);

	/*!
	 * @brief Reset the calibration of one 0-10V input to the factory default
	 * @param channel - input number 1..4
	 * @return Returns true if the command was sent, check readCalibrationStatus()
	 */
	bool calibReset0_10VIn(uint8_t channel);

	/*!
	 * @brief Reset the calibration of one 4-20mA input to the factory default
	 * @param channel - input number 1..4
	 * @return Returns true if the command was sent, check readCalibrationStatus()
	 */
	bool calibReset4_20mAIn(uint8_t channel);

	/*!
	 * @brief Reset the calibration of one 0-10V output to the factory default
	 * @param channel - output number 1..4
	 * @return Returns true if the command was sent, check readCalibrationStatus()
	 */
	bool calibReset0_10VOut(uint8_t channel);

	/*!
	 * @brief Reset the calibration of one 4-20mA output to the factory default
	 * @param channel - output number 1..4
	 * @return Returns true if the command was sent, check readCalibrationStatus()
	 */
	bool calibReset4_20mAOut(uint8_t channel);

	/*!
	 * @brief Read the status of the last calibration command.
	 *        Wait about 100 ms after the command, as the RPi driver does.
	 * @return SM_MEGAIND_CAL_IN_PROGRESS, SM_MEGAIND_CAL_DONE, SM_MEGAIND_CAL_ERROR
	 *         (other values are unknown states) or -1 on error
	 */
	int readCalibrationStatus();

	/*!
	 * @brief Start a 1-Wire bus scan for connected temperature sensors
	 * @return Returns true if successful
	 */
	bool owbScan();

	/*!
	 * @brief Read the number of sensors found by the last 1-Wire bus scan
	 * @return sensors count [0..16] or -1 on error
	 */
	int owbGetSensorCount();

	/*!
	 * @brief Read the temperature of one 1-Wire bus sensor
	 * @param sensor - sensor number 1..16, must not exceed owbGetSensorCount()
	 * @return temperature in degrees Celsius (0.01 resolution), -273 on error
	 */
	float owbGetTemperature(uint8_t sensor);

	/*!
	 * @brief Read the 64 bits ROM code of one 1-Wire bus sensor
	 * @param sensor - sensor number 1..16, must not exceed owbGetSensorCount()
	 * @param romCode - array of 8 bytes, romCode[0] is the least significant byte
	 * @return Returns true if successful
	 */
	bool owbGetRomCode(uint8_t sensor, uint8_t *romCode);

	/*!
	 * @brief Set the card real time clock
	 * @param year - 2000..2099 or 0..99
	 * @param month - 1..12
	 * @param day - 1..31
	 * @param hour - 0..23
	 * @param minute - 0..59
	 * @param second - 0..59
	 * @return Returns true if successful
	 */
	bool writeRTC(uint16_t year, uint8_t month, uint8_t day, uint8_t hour,
		uint8_t minute, uint8_t second);

	/*!
	 * @brief Read the card real time clock
	 * @param year - pointer to store the year (2000 + the two digit year)
	 * @param month - pointer to store the month 1..12
	 * @param day - pointer to store the day 1..31
	 * @param hour - pointer to store the hour 0..23
	 * @param minute - pointer to store the minute 0..59
	 * @param second - pointer to store the second 0..59
	 * @return Returns true if successful
	 */
	bool readRTC(uint16_t *year, uint8_t *month, uint8_t *day, uint8_t *hour,
		uint8_t *minute, uint8_t *second);

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card CPU temperature
	 * @return temperature in degrees Celsius, -273 on error
	 */
	int readCpuTemperature();

	/*!
	 * @brief Read the card power supply (24V input) voltage
	 * @return voltage in volts, negative on error
	 */
	float readPowerVoltage();

	/*!
	 * @brief Read the 5V supply voltage provided to the host on the 40 pin connector
	 * @return voltage in volts, negative on error
	 */
	float readHostVoltage();

	/*!
	 * @brief Read the RTC backup battery voltage
	 * @return voltage in volts, negative on error
	 */
	float readBatteryVoltage();

	/*!
	 * @brief Save all settings in the card flash. Needs firmware 4.14 or newer;
	 *        older firmware saves the settings automatically.
	 * @return Returns true if successful
	 */
	bool saveSettings();

	/*!
	 * @brief Reload the card watchdog timer and enable the watchdog if it is disabled
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..4147200] (48 days)
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has repowered the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        With mode 0 the other parameters are ignored and the card stores
	 *        9600 baud, 1 stop bit, no parity, address 1, as the RPi driver does.
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..920600]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: even, 2: odd
	 * @param address - Modbus slave address [1..255]
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @param mode - pointer to store the mode (0: disabled, 1: Modbus RTU)
	 * @param baud - pointer to store the baud rate
	 * @param stopBits - pointer to store the stop bits
	 * @param parity - pointer to store the parity (0: none, 1: even, 2: odd)
	 * @param address - pointer to store the Modbus slave address
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

	/*!
	 * @brief Enable/disable the RS485 transceiver direction control by the host
	 *        GPIO17 (pin 11 of the 40 pin connector)
	 * @param enable - true: the host controls the direction
	 * @return Returns true if successful
	 */
	bool writeRS485DirCtrl(bool enable);

	/*!
	 * @brief Read if the RS485 direction is controlled by the host GPIO17
	 * @return 1: enabled, 0: disabled or -1 on error
	 */
	int readRS485DirCtrl();

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool writeMask(uint8_t add, uint8_t channel, bool val);
	int readMask(uint8_t add, uint8_t channel);
	bool val16Set(uint8_t baseAdd, uint8_t channel, float scale, float val);
	float val16Get(uint8_t baseAdd, uint8_t channel, float scale);
	bool calibWrite(uint8_t calCh, uint16_t raw, uint8_t key);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readSWord(uint8_t add, int16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
};

#endif //__SM_MEGAIND__

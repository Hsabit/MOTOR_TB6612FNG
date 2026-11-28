//
// Created by federicomaniglio on 12/12/25.
//
// Maintanance takeover on 28/11/26. New library maintaner: Hsabit
//


#ifndef MOTOR_TB6612FNG_TB6612FNGMOTORS_H
#define MOTOR_TB6612FNG_TB6612FNGMOTORS_H
#include <cstdint>


class TB6612FNGmotors {
private:

    // These are default values for ESP32 ONLY. Made for convenience for me Hsabit!
    int STBY = -1; // Default GPIO4 - Standby pin (needs to be set to HIGH to enable the driver) - NEED TO BE SURE IT'S WIRED OR NOT

    // Motor A
    int AIN1 = 14; // Default GPIO14 - Motor A direction control pin
    int AIN2 = 12; // Default GPIO12 - Motor A direction control pin
    int PWMA = 13; // Default GPIO13 - Motor A speed control pin

    // Motor B
    int BIN1 = 17; // Default GPIO17 - Motor B direction control pin
    int BIN2 = 18; // Default GPIO18 - Motor B direction control pin
    int PWMB = 16; // Default GPIO16 - Motor B speed control pin

    // PWM parameters (ESP32 ONLY)
    uint32_t PWM_FREQ = 5000; // 5 KHz - standard frequency for motors
    uint8_t PWM_RESOLUTION = 8; // 8 bit (0-255)

    uint32_t PWM_MAX_VALUE = 255;

    void initializePins() const;

public:
    // Default constructor
    TB6612FNGmotors();

    // Constructor without STBY
    TB6612FNGmotors(int ain1, int ain2, int pwma, int bin1, int bin2, int pwmb);

    // Advanced constructor with STBY pin and optional custom PWM configuration (ESP32 ONLY)
    TB6612FNGmotors(int pin_stby, int ain1, int ain2, int pwma, int bin1, int bin2, int pwmb,
                    uint32_t pwm_freq = 5000, uint8_t pwm_resolution = 8);

    void enableDriver() const;

    void disableDriver() const;

    void stopMotorA() const;

    void stopMotorB() const;

    void forwardMotorA(uint32_t motorPowerPWM = 180) const;

    void backwardMotorA(uint32_t motorPowerPWM = 180) const;

    void forwardMotorB(uint32_t motorPowerPWM = 180) const;

    void backwardMotorB(uint32_t motorPowerPWM = 180) const;

    void stopMotors() const;

    void forwardMotors(uint32_t motorPowerPWM = 180, bool oppositePolarity = false) const;

    void backwardMotors(uint32_t motorPowerPWM = 180, bool oppositePolarity = false) const;

    void motorBrake_A() const;

    void motorBrake_B() const;

    void motorBrake() const;
};

#endif //MOTOR_TB6612FNG_TB6612FNGMOTORS_H

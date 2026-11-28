//
// Created by federicomaniglio on 12/12/25.
//
// Maintanance takeover on 28/11/26. New library maintaner: Hsabit
//
#include <Arduino.h>

#include "../include/TB6612FNGmotors.h"

void TB6612FNGmotors::initializePins() const {
    pinMode(AIN1, OUTPUT);
    pinMode(AIN2, OUTPUT);
    pinMode(BIN1, OUTPUT);
    pinMode(BIN2, OUTPUT);
    if (STBY != -1) pinMode(STBY, OUTPUT);
    #if defined(ESP32)
        // PWM configuration for ESP32 V3.0+ PWM
        ledcAttach(PWMA, PWM_FREQ, PWM_RESOLUTION);
        ledcAttach(PWMB, PWM_FREQ, PWM_RESOLUTION);
    #else
        pinMode(PWMA, OUTPUT);
        pinMode(PWMB, OUTPUT);
    #endif
}

// Costruttore di default
TB6612FNGmotors::TB6612FNGmotors()
    : STBY(4) { // Default to pin 4 or GPIO 4
    initializePins();
}

// Costruttore senza STBY
TB6612FNGmotors::TB6612FNGmotors(const int ain1, const int ain2, const int pwma,
                                 const int bin1, const int bin2, const int pwmb)
    : AIN1(ain1), AIN2(ain2), PWMA(pwma),
      BIN1(bin1), BIN2(bin2), PWMB(pwmb) {
    initializePins();
}

// Costruttore avanzato con configurazione PWM personalizzata
TB6612FNGmotors::TB6612FNGmotors(const int pin_stby, 
                                 const int ain1, const int ain2, const int pwma,
                                 const int bin1, const int bin2, const int pwmb,
                                 const uint32_t pwm_freq, const uint8_t pwm_resolution)
    : STBY(pin_stby),
      AIN1(ain1), AIN2(ain2), PWMA(pwma),
      BIN1(bin1), BIN2(bin2), PWMB(pwmb),
      PWM_FREQ(pwm_freq), PWM_RESOLUTION(pwm_resolution), PWM_MAX_VALUE((1 << pwm_resolution) - 1) {
    initializePins();
}

void TB6612FNGmotors::enableDriver() const {
    if (STBY != -1) digitalWrite(STBY, HIGH);
}

void TB6612FNGmotors::disableDriver() const {
    if (STBY != -1) digitalWrite(STBY, LOW);
}

void TB6612FNGmotors::stopMotorA() const {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, LOW);
    #if defined(ESP32)
        ledcWrite(PWMA, 0);
    #else
        analogWrite(PWMA, 0);
    #endif
}

void TB6612FNGmotors::stopMotorB() const {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, LOW);
    #if defined(ESP32)
        ledcWrite(PWMB, 0);
    #else
        analogWrite(PWMB, 0);
    #endif
}

void TB6612FNGmotors::forwardMotorA(const uint32_t motorPowerPWM) const {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    #if defined(ESP32)
        ledcWrite(PWMA, motorPowerPWM);
    #else
        analogWrite(PWMA, motorPowerPWM);
    #endif
}

void TB6612FNGmotors::backwardMotorA(const uint32_t motorPowerPWM) const {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    #if defined(ESP32)
        ledcWrite(PWMA, motorPowerPWM);
    #else
        analogWrite(PWMA, motorPowerPWM);
    #endif
}

void TB6612FNGmotors::forwardMotorB(const uint32_t motorPowerPWM) const {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    #if defined(ESP32)
        ledcWrite(PWMB, motorPowerPWM);
    #else
        analogWrite(PWMB, motorPowerPWM);
    #endif
}

void TB6612FNGmotors::backwardMotorB(const uint32_t motorPowerPWM) const {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    #if defined(ESP32)
        ledcWrite(PWMB, motorPowerPWM);
    #else
        analogWrite(PWMB, motorPowerPWM);
    #endif
}

void TB6612FNGmotors::stopMotors() const {
    this->stopMotorA();
    this->stopMotorB();
}

void TB6612FNGmotors::forwardMotors(const uint32_t motorPowerPWM, const bool oppositePolarity) const {
    if (oppositePolarity) {
        this->backwardMotorA(motorPowerPWM);
        this->forwardMotorB(motorPowerPWM);
    } else {
        this->forwardMotorA(motorPowerPWM);
        this->forwardMotorB(motorPowerPWM);
    }
}

void TB6612FNGmotors::backwardMotors(uint32_t motorPowerPWM, bool oppositePolarity) const {
    if (oppositePolarity) {
        this->backwardMotorB(motorPowerPWM);
        this->forwardMotorA(motorPowerPWM);
    } else {
        this->backwardMotorB(motorPowerPWM);
        this->backwardMotorA(motorPowerPWM);
    }
}

void TB6612FNGmotors::motorBrake_A() const {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, HIGH);
    #if defined(ESP32)
        ledcWrite(PWMA, PWM_MAX_VALUE);
    #else
        analogWrite(PWMA, PWM_MAX_VALUE);
    #endif
}
void TB6612FNGmotors::motorBrake_B() const {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, HIGH);
    #if defined(ESP32)
        ledcWrite(PWMB, PWM_MAX_VALUE);
    #else
        analogWrite(PWMB, PWM_MAX_VALUE);
    #endif
}

void TB6612FNGmotors::motorBrake() const {
    this->motorBrake_A();
    this->motorBrake_B();
}

/**
 * @file main.cpp
 * @author Ilia Salaur (salaur.ilie@gmail.com)
 * @brief Small and compact blinky with adjustable blinking frequency
 * @version 1
 * @date 2025-09-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include <Arduino.h>

#define LED_PIN 2
#define POT_PIN A1

#define ADC_RESOLUTION_BITS 10
#define MIN_BLINK_TIME_MS 50    //100Hz (f = 1/T)
#define MAX_BLINK_TIME_MS 1000  //1Hz

void setup() 
{
  pinMode(LED_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);  //10Bit standard resolution => 0 to 1023

  digitalWrite(LED_PIN, LOW);
}

void loop() 
{
  static uint32_t tmr = 0;
  static bool ledState = 0;

  uint16_t potValue = analogRead(POT_PIN);

  uint16_t mappedValue = map(potValue, 0, 1 << ADC_RESOLUTION_BITS, MIN_BLINK_TIME_MS, MAX_BLINK_TIME_MS);
  mappedValue /= 2; //mappedValue itself is the period. Across one period, a "on" and "off" should occur

  if(millis() - tmr >= mappedValue)
  {
    tmr = millis(); //millis timer :)

    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }
}
/**************************************************************************************
*        ____                   _    _                       _
*       / __ \                 | |  | |                     | |
*      | |  | |_ __   ___ _ __ | |__| | ___  _ __ _ __   ___| |_
*      | |  | | '_ \ / _ \ '_ \|  __  |/ _ \| '__| '_ \ / _ \ __|
*      | |__| | |_) |  __/ | | | |  | | (_) | |  | | | |  __/ |_
*       \____/| .__/ \___|_| |_|_|  |_|\___/|_|  |_| |_|\___|\__|
*             | |
*             |_|
*   ----------------------------------------------------------------------------------
*   Copyright 2016-2027 OpenHornet
*
*   Licensed under the Apache License, Version 2.0 (the "License");
*   you may not use this file except in compliance with the License.
*   You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
*   Unless required by applicable law or agreed to in writing, software
*   distributed under the License is distributed on an "AS IS" BASIS,
*   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*   See the License for the specific language governing permissions and
*   limitations under the License.
*   ----------------------------------------------------------------------------------
*   Note: All other portions of OpenHornet not within the 'OpenHornet-Software'
*   GitHub repository is released under the Creative Commons Attribution -
*   Non-Commercial - Share Alike License. (CC BY-NC-SA 4.0)
*   ----------------------------------------------------------------------------------
*   This Project uses Doxygen as a documentation generator.
*   Please use Doxygen capable comments.
**************************************************************************************/
/**
* @file 2A7A1-STANDBY_ESP32_INSTR_MODULE
* @author Thib-O with the help of @Circuit, @BnepeThomas, @No1Sonuk, @Ulukaii, @Sandra
* @date 30.12.2026
* @version t.0.0.1 (tested with bus RS485)
* @brief Code for ESP32 standby controller to drive the standby the standby intrument panel (ALE input only).
*/
/**
* Check if we're on a Mega328 or Mega2560 and define the correct
* serial interface
*
*/
/*
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega2560__)
  #define DCSBIOS_IRQ_SERIAL ///< This enables interrupt-driven serial communication for DCS-BIOS. (Only used with the ATmega328P or ATmega2560 microcontrollers.)
#else
  #define DCSBIOS_DEFAULT_SERIAL ///< This enables the default serial communication for DCS-BIOS. (Used with all other microcontrollers than the ATmega328P or ATmega2560.)
#endif*/
#ifdef __AVR__
  #include <avr/power.h>
#endif

/**
* The Arduino pin that is connected to the
* RE and DE pins on the RS-485 transceiver.
*/
#define TXENABLE_PIN 5 ///< Sets TXENABLE_PIN to Arduino Pin 2
// #define UART1_SELECT ///< Selects UART1 on Arduino for serial communication

/**
* 32U4 now works as a slave only.   uncomment below to make this device a RS485 SLAVE
* Be sure to set slave address per INTERCONNECT
*/
#define DCSBIOS_RS485_SLAVE 5

/**
* If using a SERVO Motor (only used in Radar Altimeter) leave un-commented
* otherwise comment out to not include the SERVO.H library
*/
#define DCSBIOS_DISABLE_SERVO

// SAI-RWR-ALT BUTTONs/ENCODERs CONFIGURATION

#define SAI_TEST_BUTTON 16
#define SAI_SET_A 7
#define SAI_SET_B 14
#define SAI_CAGE_BUTTON 8
#define STBY_ALT_A 6
#define STBY_ALT_B 15
#define RWR_INTESITY A9

#include "DcsBios.h"
#include "Arduino.h"

//SAI
DcsBios::RotaryEncoder saiSet("SAI_SET", "-800", "+800", SAI_SET_A, SAI_SET_B);  // SAI ENCODER CONFIG

DcsBios::Switch2Pos saiCage("SAI_CAGE", SAI_CAGE_BUTTON);                       // SAI BUTTON ON ENCODER CONFIG

//RWR
DcsBios::PotentiometerEWMA<5, 256, 15> rwrRwrIntesity("RWR_RWR_INTESITY", RWR_INTESITY, true);

//ALTIMETER
DcsBios::RotaryEncoder stbyPressAlt("STBY_PRESS_ALT", "-800", "+800", STBY_ALT_A, STBY_ALT_B);

/**
 * @brief Initializes the standby instrument module with OLED displays, stepper motors, and DCS-BIOS communication
 * @see This function is called automatically by Arduino framework at startup
 */
void setup() {
  DcsBios::setup();
  pinMode(SAI_TEST_BUTTON, INPUT_PULLUP);
}

/**
 * @brief Main program loop that handles DCS-BIOS communication, stepper motor control, and OLED updates
 * @see This function is called continuously by Arduino framework after setup()
 */
void loop() {
  DcsBios::loop();

  static int lastSaiTestButtonState = -1;
  int currentState = digitalRead(SAI_TEST_BUTTON);
  if (currentState != lastSaiTestButtonState) {
    delay(50);
    /* LOGIC FOR NORMALLY CLOSED (NC):
     * Because the switch is "Closed" by default, the pin is LOW when untouched.
     * When you PRESS it, the circuit opens and the internal pull-up makes it HIGH.
     */
    if (currentState == HIGH) {
      // Logic HIGH = Button is Pressed/Open
      sendDcsBiosMessage("SAI_TEST_BTN", "1");
    } else {
      // Logic LOW = Button is Released/Closed
      sendDcsBiosMessage("SAI_TEST_BTN", "0");
    }

    lastSaiTestButtonState = currentState;
  }
}

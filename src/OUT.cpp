#ifndef OUT_h
#define OUT_h

#include <Arduino.h>
#include <Wire.h>
#include "../../lib/Adafruit_MCP4725/Adafruit_MCP4725.h"

#define GATE_PIN 7

#define REF_VOLTAGE 4.6

#define NOTE_VOLTAGE 0.0833333333 //1 nuta -> 1V/12
#define DAC_RESOLUTION 4096 //2^12
#define DAC_OFFSET 48 //nuta midi odpowiadająca 0V

class OUT
{
    Adafruit_MCP4725 dac;

public:
    void begin()
    {
        dac.begin(0x60);
        pinMode(GATE_PIN,OUTPUT);
        set_gate(false);
        set_dac(0);
    }

    void play_note(uint8_t note)
    {
        if(note >= DAC_OFFSET)
        {
            set_dac((NOTE_VOLTAGE * DAC_RESOLUTION / REF_VOLTAGE) * (note - DAC_OFFSET));
            set_gate(true);
        }               
    }

    void clear_note()
    {
        set_gate(false);
    }

private:
    void set_dac(uint16_t value)
    {
        dac.setVoltage(value, false);
    }
    void set_gate(bool state)
    {
        digitalWrite(GATE_PIN,state);
    }

};


#endif
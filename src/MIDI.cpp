#ifndef MIDI_h
#define MIDI_h

#include <Arduino.h>
#include <usbh_midi.h>
#include <usbhub.h>
#include "./Helpers/List.cpp"

#define SPEC_TRESHOLD 47

enum MIDI_command
{
    note = 144,
    pedal = 177,
    bend = 224
};


class MIDI
{
    USB usb;
    USBH_MIDI usb_midi;

public:
    List notes;
    List special;
    bool pedal;

    MIDI() : usb(), usb_midi(&usb){}

    void begin()
    {
        if (usb.Init() == -1) {
            Serial.println("USB error. Halted.");
            while (1);
        }
    }

    void read()
    {
        usb.Task();

        if ( usb_midi ) {
            MIDI_poll();
        }
    }

private:

    void MIDI_poll()
    {
        uint8_t buffer[ 3 ];
        pedal = false;
        if(usb_midi.RecvData(buffer) > 0)
        {
            switch (buffer[0])
            {
                case MIDI_command::note:
                //Serial.println(buffer[1]);
                    if(buffer[2] > 0)
                    {
                        addPressed(buffer[1]);
                    }else
                    {
                        removePressed(buffer[1]);
                    }
                    break;

                case MIDI_command::pedal:
                    pedal = true;
                    break;
                
                default:
                    break;
            }
        }
        
    }

    void addPressed(uint8_t keyNum)
    {
        if(keyNum > SPEC_TRESHOLD)
        {
            notes.add(keyNum);
        }else
        {
            special.add(keyNum);
        }
    }

    void removePressed(uint8_t keyNum)
    {
        if(keyNum > SPEC_TRESHOLD)
        {
            notes.remove(keyNum);
        }else
        {
            special.remove(keyNum);
        }
    }
};

#endif
#ifndef LED_h
#define LED_h

#include <Adafruit_NeoPixel.h>
#include "./Helpers/List.cpp"
#include "Sequence.cpp"

#define LED_PIN    6
#define LED_COUNT 16


class LED
{
    
Adafruit_NeoPixel strip;

public:
    LED() : strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800){}

    void begin()
    {
        strip.begin();
        strip.setBrightness(100);
        rainbow(1);
        strip.clear();
        strip.show();
    }

    void show()
    {
        strip.show();
    }

    void set_playing(List *notes)
    {
        strip.clear();
        for (uint8_t i = 0; i < notes->len; i++)
        {
            if(notes->data[i] >= 60 && notes->data[i] < 60 + LED_COUNT)
            {
                strip.setPixelColor(notes->data[i]-59, strip.Color(200,200,0));
            }
        }
        
    }

    void set_seq(Sequence *seq)
    {
        strip.clear();
        for (uint8_t i = 0; i < 16; i++)
        {
            if(seq->data[i] >= 0)
            {
                strip.setPixelColor(i, strip.Color(200,200,0));
            }
        }
        strip.setPixelColor(seq->position, strip.Color(0,200,200));
        
    }

    void set_pedal(bool pedal)
    {
        strip.setPixelColor(0, strip.Color(0,200,0));
    }

private:
    void rainbow(int wait) {
        for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
            strip.rainbow(firstPixelHue);
            strip.show();
            delay(wait);
        }
    }
};

#endif
#ifndef LED_h
#define LED_h

#include <Adafruit_NeoPixel.h>
#include "./Helpers/List.cpp"
#include "Sequence.cpp"

#define LED_PIN    6
#define LED_COUNT 16
#define MIDI_NOTE_OFFSET 36


class LED
{
    
Adafruit_NeoPixel strip;

public:
    LED() : strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800){}

    void begin()
    {
        strip.begin();
        strip.setBrightness(100);
        red_anim(100);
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
            if(notes->data[i] >= MIDI_NOTE_OFFSET)
            {
                int index = get_strip_index(notes->data[i]);
                if(isBlack(notes->data[i]-MIDI_NOTE_OFFSET)){
                    strip.setPixelColor(index, strip.Color(100,0,100));
                }else{
                    strip.setPixelColor(index, strip.Color(200,0,0));
                }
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
    void red_anim(int wait) {
        for(int i=0; i<48; i++) {
            for(int pixel=0; pixel<LED_COUNT; pixel++){
                strip.setPixelColor(pixel, strip.Color(Adafruit_NeoPixel::gamma8(255 - ( ( (pixel + i) % 16 ) * 16 )),0,0));
            }
            strip.show();
            delay(wait);
        }
    }

    bool isBlack(int midi_note){
        int note = midi_note%12;

        if( note == 1 
         || note == 3
         || note == 6
         || note == 8
         || note == 10)
        {
            return true;   
        }
        
        return false;
    }

    int get_strip_index(int note){
        int index = (note-MIDI_NOTE_OFFSET)%24;

        for(int i=index; i>=0;i--)
        {
            if(isBlack(i)) index--;
        }

        if(index == 7) index++;

        return index;
    }
};

#endif
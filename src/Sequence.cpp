#ifndef SEQ_h
#define SEQ_h

#include <Arduino.h>

class Sequence
{
public:
    uint8_t data[16];
    uint8_t position;
    uint8_t buffered_note;

    void buffer(uint8_t note)
    {
        buffered_note = note;
    }

    void step()
    {
        data[position++] = buffered_note;
        if(position >= 16)
            position = 0;
    }

    uint8_t play()
    {
        return data[position];
    }


};


#endif
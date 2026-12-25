#ifndef LIST_h
#define LIST_h

#include <Arduino.h>

class List
{
public:
    uint8_t len = 0;
    uint8_t data[10];

    
    void add(uint8_t val)
    {
        if(len < 10)
        {
            data[len++] = val;
        }
    }

    void remove(uint8_t val)
    {
        bool found = false;
        for (uint8_t i = 0; i < len; i++)
        {
            if(found == false && data[i] == val)
            {
                found = true;
                len--;
            }
            if(found == true)
            {
                data[i] = data[i+1];
            }
        }
        
    }
};



#endif
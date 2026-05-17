//key_converter.h
//This head file contains functions that convert PIN into master key.

#ifndef KEY_CONVERTER_H
#define KEY_CONVERTER_h

#include "data_manipulator.h"

/*
Expand a single digit into 8 bits.
7(data unit) + 1(odd parity)
*/
void expand_digit(unsigned char n, char * data);
/*
Expression: PIN(8 digits) => master key(char [64])
*/
void PIN2mk(int PIN, char * mk);

void expand_digit(unsigned char n, char * data)
{
    n *= 13;
    unsigned char mask = 1;
    for(int i = 0; i < 7; i++)
    {
        data[i] = n & mask;
        n >>= 1;
    }
    int odd = 0;
    for(int i = 0; i < 7; i++)
    {
        if(data[i])
        {
            odd = !odd;
        }
    }
    if(!odd)
    {
        data[7] = 1;
    }
}

void PIN2mk(int PIN, char * mk)
{
    char temp[8] = {};
    for(int i = 0; i < 8; i++)
    {
        expand_digit(PIN%10, temp);
        copy_data(temp, 8, mk + 8*i);
        PIN /= 10;
    }
}

#endif

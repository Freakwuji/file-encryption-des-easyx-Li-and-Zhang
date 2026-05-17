 //data_converter.h
//This file contains functions that convert num (data) into data (num).

#ifndef DATA_CONVERTER_H
#define DATA_CONVERTER_H

/*
num => data (char *)
*/
void num2data(unsigned long long * num, char * data, int n);
/*
data (char *) => num
*/
void data2num(char * data, int n, unsigned long long * num);

void num2data(unsigned long long * num, char * data, int n)
{
    unsigned long long mask = 1;
    for(int i = 0; i < n; i++)
    {
        data[i] = *num & mask;
        *num >>= 1;
    }
}

void data2num(char * data, int n, unsigned long long * num)
{
    *num = 0;
    for(int i = 0; i < n; i++)
    {
        *num ^= ((unsigned long long) data[i]) << i;
    }
}

#endif
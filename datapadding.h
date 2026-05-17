#ifndef DATAPADDING_H
#define DATAPADDING_H

#include <stdio.h>
#include <string.h>

/*
Fill buffer.
Method: add a single 1
len(Byte)
*/
void DataFilling(int len, unsigned long long *buffer)
{ 
    unsigned long long fill = ((unsigned long long) 1) << (len*8);
    *buffer += fill;
}
#endif
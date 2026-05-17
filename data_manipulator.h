//data_manipulator.h
//This head file contains functions that manipulate data.

#ifndef DATA_MANIPULATE_H
#define DATA_MANIPULATE_H

/*
Copy the first n digits from *num1 to *num2.
*/
void copy_data(char * num1, int n, char * num2);
/*
Expression: num1[i] XOR num2[i] => num3[i].
*/
void xor_data(char * num1, char * num2, int n, char * num3);
/*
Expression: *num1 => Rotate Left for k digits => *num2.
*/
void rotateL(char * num1, int n, int k, char * num2);

void copy_data(char * num1, int n, char * num2)
{
    for(int i = 0; i < n; i++)
    {
        num2[i] = num1[i];
    }
}

void xor_data(char * num1, char * num2, int n, char * num3)
{
    for(int i = 0; i < n; i++)
    {
        num3[i] = (num1[i] || num2[i]) && ((! num1[i]) || (! num2[i]));
    }
}

void rotateL(char * num1, int n, int k, char * num2)
{
    for(int i = 0; i < n; i++)
    {
        num2[i] = num1[(i+k)%n];
    }
}

#endif

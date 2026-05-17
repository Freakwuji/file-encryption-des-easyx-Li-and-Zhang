//K.h
//This head file contains functions to generate subkeys.

#ifndef K_H
#define K_H

#include "data_manipulator.h"

const int Pchoice1_table[56] =
{
    56, 48, 40, 32, 24, 16,  8,  0,
    57, 49, 41, 33, 25, 17,  9,  1,
    58, 50, 42, 34, 26, 18, 10,  2,
    59, 51, 43, 35, 62, 54, 46, 38,
    30, 22, 14,  6, 61, 53, 45, 37,
    29, 21, 13,  5, 60, 52, 44, 36,
    28, 20, 12,  4, 27, 19, 11,  3
};
const int Pchoice2_table[48] =
{
    13, 16,	10,	23,  0,  4,  2,	27,
    14,  5, 20,	 9, 22,	18,	11,  3,
    25,	 7, 15,  6,	26,	19, 12,	 1,
    40,	51,	30,	36,	46,	54, 29,	39,
	50,	44, 32,	47, 43,	48,	38,	55,
	33,	52, 45,	41,	49,	35,	28,	31
};

static char sk[16][48] = {};

/*
Expression: *num1 => Permuted Choice 1 => *num2.
WARNING: num1 != num2
*/
void Pchoice1(char * num1, char * num2);
/*
Expression: *num1 => Permuted Choice 2 => *num2.
WARNING: num1 != num2
*/
void Pchoice2(char * num1, char * num2);
/*
Expression: *mk => Generate subkeys => *sk[16].
*/
void generate_sk(char * mk);
/*
Expression: *sk[16] => Get subkeys => *num.
*/
void get_sk(int k, char * num);

void Pchoice1(char * num1, char * num2)
{
    for(int i = 0; i < 56; i++)
    {
        num2[i] = num1[Pchoice1_table[i]];
    }
}

void Pchoice2(char * num1, char * num2)
{
    for(int i = 0; i < 48; i++)
    {
        num2[i] = num1[Pchoice2_table[i]];
    }
}

void generate_sk(char * mk)
{
    char c[17][28] = {}, d[17][28] = {}; //c[i] is higher than d[i]
    char temp[56] = {};
    Pchoice1(mk, temp);
    copy_data(temp, 28, c[0]);
    copy_data(temp+28, 28, d[0]);
    for(int i = 0; i < 16; i++)
    {
        if(i == 0 || i == 1 || i == 8 || i == 15)
        {
            rotateL(c[i], 28, 1, c[i+1]);
            rotateL(d[i], 28, 1, d[i+1]);
        }
        else
        {
            rotateL(c[i], 28, 2, c[i+1]);
            rotateL(d[i], 28, 2, d[i+1]);
        }
        copy_data(c[i+1], 28, temp);
        copy_data(d[i+1], 28, temp+28);
        Pchoice2(temp, sk[i]);
    }
    printf("");
}

void get_sk(int k, char * num)
{
    copy_data(sk[k], 48, num);
}

#endif

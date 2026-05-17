//DES.h
//This head file contains DES functions (encryption and decryption).

#ifndef DES_H
#define DES_H

#include "IP.h"
#include "K.h"
#include "F.h"
#include "data_manipulator.h"

/*
DES encryption:
    num1: plain text
    k: master key
    num2: cipher text
*/
void encryption(char * num1, char * k, char * num2);
/*
DES decryption:
    num1: cipher text
    k: master key
    num2: plain text
*/
void decryption(char * num1, char * k, char * num2);

void encryption(char * num1, char * k, char * num2)
{
    generate_sk(k);
    char temp1[64] = {};
    char temp2[32] = {};
    char tempk[48] = {};
    char L[16][32] = {};
    char R[16][32] = {};
    char L16[32] = {};
    char R16[32] = {};

    initialP(num1, temp1);
    copy_data(temp1, 32, L[0]);
    copy_data(temp1+32, 32, R[0]);

    for(int i = 0; i < 15; i++)
    {
        copy_data(R[i], 32, L[i+1]);
        get_sk(i, tempk);
        rf(R[i], tempk, temp2);
        xor_data(L[i], temp2, 32, R[i+1]);
    }
    copy_data(R[15], 32, R16);
    get_sk(15, tempk);
    rf(R[15], tempk, temp2);
    xor_data(L[15], temp2, 32, L16);

    copy_data(L16, 32, temp1);
    copy_data(R16, 32, temp1+32);
    inverseP(temp1, num2);
}

void decryption(char * num1, char * k, char * num2)
{
    generate_sk(k);
    char temp1[64] = {};
    char temp2[32] = {};
    char tempk[48] = {};
    char L[16][32] = {};
    char R[16][32] = {};
    char L16[32] = {};
    char R16[32] = {};

    initialP(num1, temp1);
    copy_data(temp1, 32, L[0]);
    copy_data(temp1+32, 32, R[0]);

    for(int i = 0; i < 15; i++)
    {
        copy_data(R[i], 32, L[i+1]);
        get_sk(15-i, tempk);
        rf(R[i], tempk, temp2);
        xor_data(L[i], temp2, 32, R[i+1]);
    }
    copy_data(R[15], 32, R16);
    get_sk(0, tempk);
    rf(R[15], tempk, temp2);
    xor_data(L[15], temp2, 32, L16);

    copy_data(L16, 32, temp1);
    copy_data(R16, 32, temp1+32);
    inverseP(temp1, num2);
}

#endif
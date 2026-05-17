//debug_helper.h
//This head file contains functions that help debug this project.

#ifndef DEBUG_HELPER_H
#define DEBUG_HELPER_H

/*
Print n digits: 4 digits per section, 4 sections per row.
*/
void print_digits(char * num, int n);
/*
Print n digits in hex: 4 digits per section.
WARNING: n%4 == 0
*/
void print_hex(char * num, int n);
/*
Turn num around.
*/
void reverse(char * num, int n);

void print_digits(char * num, int n)
{
    printf("DATA>>\n");
    for(int i = 0; i < n; i++)
    {
        printf("%d", num[i]);
        if(i%4 == 3)
        {
            printf(" ");
        }
        if(i%16 == 15)
        {
            printf("\n");
        }
    }
    if(n%16 != 0)
    {
        printf("\n");
    }
    printf(">>END\n");
}

void print_hex(char * num, int n)
{
    printf("DATA>> ");
    for(int i = 3; i < n; i += 4)
    {
        printf("%X", num[i-3]*8 + num[i-2]*4 + num[i-1]*2 + num[i]);
        if(i%16 == 15)
        {
            printf(" ");
        }
    }
    if(n%16 == 0)
    {
        printf("\b");
    } 
    printf(" >>END\n");
}

void reverse(char * num, int n)
{
    char temp;
    for(int i = 0; i <= n/2; i++)
    {
        temp = *(num+i);
        *(num+i) = *(num+n-1-i);
        *(num+n-1-i) = temp;
    }
}

#endif

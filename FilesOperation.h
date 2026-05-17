#ifndef _FLIESOPERATION_H_
#define _FLIESOPERATION_H_
#include <stdio.h>
#include <string.h>

char* Operation(char* s)
{
    int length = strlen(s);
    char *temp;
    if (s[length - 1] == '\n')
    {
        temp = &s[length - 1];
        *temp = '\0';
        length--;
    }
    for (int i = 0; i < length; i++)
    {
        if (s[i] == '\\')
        {
            temp = &s[i]; // 应该指向当前反斜杠的位置
            *temp = '/'; // 将反斜杠替换为正斜杠
        }
        // 检查当前字符是否为双引号，如果是，则将后面的字符前移一位，覆盖双引号
        if (s[i] == '\"')
        {
            for (int j = i; j < length; j++)
            {
                s[j] = s[j + 1]; // 直接操作原字符串，不需要temp
            }
            length--; // 减少字符串长度，因为已经去除了双引号
            i--;      // 重新检查当前位置，因为可能有新的字符移入
        }
    }
    temp = &s[length]; // 确保新字符串以空字符结尾
    *temp = '\0';
    return s;
}
#endif
    
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "DES.h"
#include "FliesView.h"
#include "FilesOperation.h"
#include "debug_helper.h"
#include "datapadding.h"
#include "data_converter.h"
#include "key_converter.h"
//引用的头文件

char paddingbuffer[64],k[64];
//预备好的补位数据块和密钥的定义
char block[64], enblock[64];
//数据块和加密后的数据块
unsigned long long buffer64[1];
//64位数据块
int i,password;
//循环变量和密码

int main()
{
    paddingbuffer[0] = 1;
    Files Geo;
    //文件相关数据
    Geo = View();
    //通过可视化窗口函数获取文件相关数据
    strcpy(Geo.s, Operation(Geo.s)); 
    // 文件地址名字处理
    sscanf(Geo.pin,"%d", &password);
    //密码处理，将字符串转换为整数
    PIN2mk(password, k);
    //将密码转换为64位密钥
    struct stat statbuf ;
    stat(Geo.s, &statbuf);
    //获取文件大小
    size_t size = statbuf.st_size;
    FILE *fp = fopen(Geo.s, "rb");
    //打开文件

    if (fp == NULL)
    {
        perror("Fail to open the files");
        printf("The wrong input is %s", Geo.s);
        return 1;
    }
    //文件打开失败的情况

    size_t datacount, datawrite;
    //数据读取和写入的实际元素大小

    FILE *temp = fopen("AfterOperation.txt", "wb+");
    //进行操作后的文件

    if (temp == NULL)
    {
        perror("Fail to open the temporary files");
        return 1;
    }
    //文件打开失败的情况

    switch (Geo.flag)
    {
        case 1:
            for(i = 0; i < size/8; i++)
            {
                datacount=fread(buffer64, sizeof(char), 8, fp);         //读取文件，8个字符为一组
                num2data(buffer64, block, 64);                          //将64位数据块转换为字符数组
                encryption(block, k, enblock);                          //加密
                data2num(enblock, 64, buffer64);                        //将加密后的数据块转换为64位数据块
                datawrite=fwrite(buffer64, sizeof(char), 8, temp);      //将加密后的数据块写入文件 
            }

            if(size%8 == 0)
            //如果文件大小为8的倍数，将预备好的数据块加密后写入文件
            {
                encryption(paddingbuffer, k, enblock);
                data2num(enblock, 64, buffer64);
                datawrite=fwrite(buffer64, sizeof(char), 8, temp);
            }
            else
            //如果文件大小不为8的倍数，需要进行数据补位
            {
                *buffer64 = 0;
                datacount=fread(buffer64, sizeof(char), size%8 , fp);
                DataFilling(size%8,buffer64);
                //数据补位
                num2data(buffer64, block, 64);
                encryption(block, k, enblock);
                data2num(enblock, 64, buffer64);
                datawrite=fwrite(buffer64, sizeof(char), 8, temp);
            }
            break;

        case 2:
            //解密，操作同上
            for(i = 0; i < size/8-1; i++)
            {
                datacount=fread(buffer64, sizeof(char), 8, fp);
                num2data(buffer64, enblock, 64);
                decryption(enblock, k, block);
                data2num(block, 64, buffer64);
                datawrite=fwrite(buffer64, sizeof(char), 8, temp);
            }

            datacount=fread(buffer64, sizeof(char), 8, fp);
            num2data(buffer64, enblock, 64);
            decryption(enblock, k, block);
            //解密
            i = 63;
            for( ; i >= 0; i--)
            {
                if(block[i] == 1)
                {
                    break;
                }
            }
            //找到补位的位置，忽略补位数据
            data2num(block, 64, buffer64);
            datawrite=fwrite(buffer64, sizeof(char), i/8, temp);
            break;

        default:
            break;
    }

    fclose(fp);
    fclose(temp);
    //关闭文件

    fp = NULL;
    temp = NULL;
    //文件指针置空
    
    return 0;
}
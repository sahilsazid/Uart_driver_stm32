#include<stdio.h>

#include"uart.h"

int main()
{
    while(1)
    {
        if(receiveUart() >0){
            transmitUart(54);
        }

    }
}
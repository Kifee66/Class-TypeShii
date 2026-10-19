#include <stdio.h>
int main()
{
    int count=1;

    printf("%-5s %-10s %-10s\n", "N", "Square", "Cube");

    while(count<=20)
    {

        int square=count*count;
        int cube=count*count*count;


    printf("%-5d %-10d %-10d\n", count,square,cube);

    count=count+1;
    }
    return 0;
}
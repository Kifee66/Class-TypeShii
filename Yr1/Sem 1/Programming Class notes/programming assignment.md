



# &nbsp;               GROUP NAME:CODESLAYER



## GROUP MEMBERS                     ADMISSION

1. **Taybah Rajab                                                             CIT-223-002/2025**
2. **Fridah Sang                                                              CIT-223-051/2025**
3. **Michael Kiberenge                                                        CIT-223-004/2025**
4. **Gikundi Samuel                                                           CIT-223-036/2025**





3\.**A PROGRAM THAT COMPUTES SQUARES AND CUBES OF NUMBERS OF THE FIRST 20 INTEGERS**

\#include <stdio.h>

int main()

{

&nbsp;   int count=1;



&nbsp;   printf("%-5s %-10s %-10s\\n", "N", "Square", "Cube");



&nbsp;   while(count<=20)

&nbsp;   {



&nbsp;       int square=count\*count;

&nbsp;       int cube=count\*count\*count;





&nbsp;   printf("%-5d %-10d %-10d\\n", count,square,cube);



&nbsp;   count=count+1;

&nbsp;   }

&nbsp;   return 0;

}















4\.**PROGRAM TO GENERATE PRIME NUMBERS**

\#include <stdio.h>

int main()

{

&nbsp;   int start,end,x,y,isprime;

&nbsp;    printf("Enter the starting range x: ");

&nbsp;    scanf("%d",\&start);



&nbsp;    printf("Enter the ending range y: ");

&nbsp;    scanf("%d",\&end);



&nbsp;    printf("Prime numbers between %d and %d are: \\n",start,end);



&nbsp;    for(x=start; x<=end; x++)

&nbsp;    {

&nbsp;      if(x<2)continue;

&nbsp;      isprime=1;



&nbsp;      for(y=2; y\*y<=x; y++)

&nbsp;      {

&nbsp;          if(x%y==0)

&nbsp;          {

&nbsp;              isprime=0;

&nbsp;              break;

&nbsp;          }

&nbsp;      }

&nbsp;      if(isprime)

&nbsp;      {

&nbsp;          printf("%d",x);

&nbsp;          printf("\\n");

&nbsp;      }

&nbsp;    }



&nbsp;   return 0;

}









5\.**A PROGRAM THAT DISPLAYS ALL LEAP YEARS BETWEEN 2000 AND 2050**

\#include <stdio.h>

int main()

{

&nbsp;   int count=2000;



&nbsp;   for(count>=2000;count<=2050;)

&nbsp;   {

&nbsp;      if(count%4==0)



&nbsp;         {



&nbsp;          printf("Leap year:%d\\n",count);

&nbsp;           count=count+4;

&nbsp;         }



&nbsp;   }

&nbsp;   return 0;

}











6a,

\#include <stdio.h>

int main()

{

&nbsp;   int count=2000;



&nbsp;   for(count>=2000;count<=2050;)

&nbsp;   {

&nbsp;      if(count%4==0)



&nbsp;         {



&nbsp;          printf("Leap year:%d\\n",count);

&nbsp;           count=count+4;

&nbsp;         }



&nbsp;   }

&nbsp;   return 0;

}











6b,

\#include <stdio.h>

int main()

{

&nbsp;   int i;

&nbsp;   int j;

&nbsp;for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=1; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;   for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=3; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");



&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=5; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=7; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=9; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=9; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=7; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");







&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=5; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=3; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");





&nbsp;    for(i=1; i<2; i++)

&nbsp;   {

&nbsp;       for(j=1; j<=1; j++)

&nbsp;           printf("\*");

&nbsp;   }

&nbsp;   printf("\\n");









&nbsp;   return 0;

}











6c,

\#include <stdio.h>



int main() {

&nbsp;   int rows;



&nbsp;   printf("Enter number of rows: ");

&nbsp;   scanf("%d", \&rows);



&nbsp;   for (int i = 1; i <= rows; i++) {



&nbsp;       // Print spaces

&nbsp;       for (int j = 1; j <= rows - i; j++) {

&nbsp;           printf(" ");

&nbsp;       }



&nbsp;       // Print stars

&nbsp;       for (int k = 1; k <= (2 \* i - 1); k++) {

&nbsp;           printf("\*");

&nbsp;       }



&nbsp;       // Move to next line

&nbsp;       printf("\\n");

&nbsp;   }



&nbsp;   return 0;

}




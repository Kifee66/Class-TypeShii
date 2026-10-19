#include <stdio.h>
int main()
{
    int start,end,x,y,isprime;
     printf("Enter the starting range x: ");
     scanf("%d",&start);

     printf("Enter the ending range y: ");
     scanf("%d",&end);

     printf("Prime numbers between %d and %d are: \n",start,end);

     for(x=start; x<=end; x++)
     {
       if(x<2)continue;
       isprime=1;

       for(y=2; y*y<=x; y++)
       {
           if(x%y==0)
           {
               isprime=0;
               break;
           }
       }
       if(isprime)
       {
           printf("%d",x);
           printf("\n");
       }
     }

    return 0;
}


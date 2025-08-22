//Precedence of Arithmetic operators
/*#include <stdio.h>

int main ()
{
int result = 10 + 5 * 2;

printf("Result:%d\n",result);

return 0;
} */

//Parentheses to alter precedence
/*#include<stdio.h>

int main()
{
    int result=(10+5)*2;

    printf("Result:%d\n",result);

    return 0;
}*/

//associativity of assignment operators
#include <stdio.h>

int main()
{
    int a=5, b=10, c;
    c=a=b;

    printf("a: %d, b:%d,c:%d\n",a,b,c);

    return 0;
}

#include <stdio.h>
/*void greet(); // function declaration

int main(){
    greet();// function call
return 0;
}

//function definition
void greet(){
    printf("hello there!");
}*/
float circle(float x);
float rectangle(float l, float b);
float square(float l);
float triangle(float b, float h);

int main(){
   float area= circle(4)/2 +rectangle(12,8) ;
   printf("Area of shape 1: %.2f\n", area);

    return 0;
}
//for circle
 float circle(float x){
    float pi=3.1432;
    return pi*x*x;
 }
//for square
float square(float l){
    return l*l;
}
//for rectangle
float rectangle(float l, float b){
    return l*b;
}
 //for triangle
 float triangle(float b, float h){;
return 0.5*b*h;
 }

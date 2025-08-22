/*Name: Eugene Godfirst Akpalu
Index:7262223
Programme: Computer Enginnering
*/

#include <stdio.h>

int main(){

float weight;
float height;
float bmi;

    puts("Hello, User!");

    printf("What is your Weight ? ");
    scanf("%f", &weight);
    puts("Your weight is:");
    printf("Weight: %.2f kg\n", weight);


    printf("What is your height (m)? ");
    scanf("%f", &height);
    puts("Your height is:");
    printf("Height: %.2f m\n", height);


    bmi= weight / (height * height);
    printf("Your BMI is: %f \n", bmi);



    printf("Examples of programming languages: \n");
    printf("1. Java \n");
    printf("2. C++ \n");
    printf("What other language do you know?");



    return 0;
}

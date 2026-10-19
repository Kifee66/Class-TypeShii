#include <stdio.h>
#include <stdbool.h>

int main() {

    // 1. Declare an int type variable name intNumber and assign it a value of 30.
    int intNumber = 30;

    // 2. Declare a float type variable name floatNumber.
    float floatNumber;

    // 3. Declare a double type variable name doubleNumber.
    double doubleNumber;

    // 4. Declare a bool type variable name boolean and assign it a value of true.
    bool boolean = true;

    // 5. Declare a char type variable name charName and assign it a value of u.
    char charName = 'u';

    // 6. Declare the variables c, thisIsAVariable, q76354 and number to be of type int.
    int c, thisIsAVariable, q76354, number;

    // 9. Declare the variables x, y, z and result to be of type int (in separate statements).
    int x;
    int y;
    int z;
    int result;

    // 7. Prompt the user to enter an integer.
    printf("Enter an integer: ");

    // 8. Read an integer from the user and store it in integer variable age.
    int age;
    scanf("%d", &age);

    // 10. Prompt the user to enter three integers.
    printf("Enter three integers: ");

    // 11. Read three integers and store them in x, y and z.
    scanf("%d %d %d", &x, &y, &z);

    // 12. Compute the product of x, y and z, and assign it to result.
    result = x * y * z;

    // 13. Print "The product is " followed by the value of result.
    printf("The product is %d\n", result);

    return 0;
}

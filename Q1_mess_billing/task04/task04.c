#include <stdio.h>
#include <stddef.h>
#include "mess.h"

int main(void)
{
    printf("sizeof(char)       = %zu\n", sizeof(char));
    printf("sizeof(int)        = %zu\n", sizeof(int));
    printf("sizeof(float)      = %zu\n", sizeof(float));
    printf("sizeof(double)     = %zu\n", sizeof(double));
    printf("sizeof(MealRecord) = %zu\n\n", sizeof(MealRecord));
    printf("offsetof(id)   = %zu\n", offsetof(MealRecord, id));
    printf("offsetof(name) = %zu\n", offsetof(MealRecord, name));
    printf("offsetof(meal) = %zu\n", offsetof(MealRecord, meal));
    printf("offsetof(qty)  = %zu\n", offsetof(MealRecord, qty));
    printf("offsetof(rate) = %zu\n", offsetof(MealRecord, rate));
    return 0;
}

#include <stdio.h>
#include <stddef.h>

typedef struct { int id; char name[30]; char meal; int qty; float rate; } Original;
typedef struct { char name[30]; int id; char meal; int qty; float rate; } NameFirst;
typedef struct { char meal; int id; char name[30]; int qty; float rate; } MealFirst;
typedef struct { int id; int qty; float rate; char name[30]; char meal; } WideFirst;

#define ROW(T, label) do {                                                   \
    size_t used = sizeof(int) * 2 + sizeof(float) + 30 + 1;                  \
    printf("%-36s %6zu %8zu\n", label, sizeof(T), sizeof(T) - used);         \
} while (0)

int main(void)
{
    printf("%-36s %6s %8s\n", "Member order", "sizeof", "padding");
    ROW(Original,  "id, name, meal, qty, rate (ours)");
    ROW(NameFirst, "name, id, meal, qty, rate");
    ROW(MealFirst, "meal, id, name, qty, rate");
    ROW(WideFirst, "id, qty, rate, name, meal");
    printf("\nLeast padding (tie): original order and id, qty, rate, name, meal\n");
    printf("Both are %zu bytes with 1 padding byte.\n", sizeof(WideFirst));
    return 0;
}

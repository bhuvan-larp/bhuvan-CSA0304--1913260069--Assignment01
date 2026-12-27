#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void)
{
    printf("%-7s %5s %22s %22s\n", "Type", "Size", "Min", "Max");
    printf("%-7s %5zu %22d %22d\n", "char", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("%-7s %5zu %22d %22d\n", "short", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("%-7s %5zu %22d %22d\n", "int", sizeof(int), INT_MIN, INT_MAX);
    printf("%-7s %5zu %22ld %22ld\n", "long", sizeof(long), LONG_MIN, LONG_MAX);
    printf("%-7s %5zu %22e %22e\n", "float", sizeof(float), FLT_MIN, FLT_MAX);
    printf("%-7s %5zu %22e %22e\n", "double", sizeof(double), DBL_MIN, DBL_MAX);
    printf("(float/double Min = smallest positive normalised value)\n\n");

    unsigned char c = UCHAR_MAX;
    unsigned int u = UINT_MAX;
    printf("unsigned char %u + 1 -> ", c);
    c = (unsigned char)(c + 1);
    printf("%u\n", c);
    printf("unsigned int  %u + 1 -> %u\n", u, u + 1u);
    return 0;
}

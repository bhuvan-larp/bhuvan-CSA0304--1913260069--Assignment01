#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned char c = 255;
    c = (unsigned char)(c + 1);
    unsigned int u = UINT_MAX;
    u = u + 1u;
    volatile double a = 0.1, b = 0.2, t = 0.3;
    volatile float fa = 0.1f, fb = 0.2f, ft = 0.3f;
    volatile double ds = a + b;
    volatile float fs = fa + fb;
    printf("unsigned char 255 + 1       = %u\n", c);
    printf("unsigned int UINT_MAX + 1   = %u\n", u);
    printf("double: 0.1 + 0.2 == 0.3 ?  %s\n", ds == t ? "true" : "false");
    printf("        0.1 + 0.2 = %.20f\n        0.3       = %.20f\n", ds, (double)t);
    printf("float : 0.1f + 0.2f == 0.3f ?  %s\n", fs == ft ? "true" : "false");
    printf("        0.1f + 0.2f = %.20f\n        0.3f        = %.20f\n",
           (double)fs, (double)ft);
    return 0;
}

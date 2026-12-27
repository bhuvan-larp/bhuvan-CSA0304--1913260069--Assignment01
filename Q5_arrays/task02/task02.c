#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int R, C;
    FILE *f = fopen("inputs/seats.txt", "r");
    if (!f || fscanf(f, "%d %d", &R, &C) != 2 || R <= 0 || C <= 0) return 1;
    int *s = malloc((size_t)R * (size_t)C * sizeof *s);
    if (!s) return 1;
    for (int i = 0; i < R * C; i++)
        if (fscanf(f, "%d", &s[i]) != 1 || (s[i] != 0 && s[i] != 1)) return 1;
    fclose(f);

    printf("Seats (%d x %d) with row totals:\n", R, C);
    for (int i = 0; i < R; i++) {
        int t = 0;
        for (int j = 0; j < C; j++) { printf("%2d", s[i * C + j]); t += s[i * C + j]; }
        printf("  | %d\n", t);
    }
    printf("Column totals:");
    for (int j = 0; j < C; j++) {
        int t = 0;
        for (int i = 0; i < R; i++) t += s[i * C + j];
        printf(" %d", t);
    }
    printf("\n\nTranspose (%d x %d):\n", C, R);
    for (int j = 0; j < C; j++) {
        for (int i = 0; i < R; i++) printf("%2d", s[i * C + j]);
        printf("\n");
    }
    free(s);
    return 0;
}

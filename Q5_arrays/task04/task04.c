#include "arrays.h"

static void show(const char *what, const Sparse *s)
{
    printf("%s (%d x %d, %d non-zeros)\n  row col val\n", what, s->rows, s->cols, s->n);
    for (int i = 0; i < s->n; i++)
        printf("  %3d %3d %3d\n", s->t[i].r, s->t[i].c, s->t[i].v);
}

int main(void)
{
    int R, C, r, c, v;
    FILE *f = fopen("inputs/grid.txt", "r");
    if (!f || fscanf(f, "%d %d", &R, &C) != 2 || R <= 0 || C <= 0) return 1;
    int *full = calloc((size_t)R * (size_t)C, sizeof *full);
    int *back = malloc((size_t)R * (size_t)C * sizeof *back);
    if (!full || !back) return 1;
    while (fscanf(f, "%d %d %d", &r, &c, &v) == 3)
        if (r >= 0 && r < R && c >= 0 && c < C) full[r * C + c] = v;
    fclose(f);

    Sparse a, t;
    if (sp_from_full(&a, full, R, C) || sp_transpose(&a, &t)) return 1;
    show("Triplet form", &a);
    show("Transpose", &t);
    sp_to_full(&a, back);
    int same = 1;
    for (int i = 0; i < R * C; i++) same &= back[i] == full[i];
    printf("Triplet -> full matrix equals the original: %s\n", same ? "yes" : "NO");
    free(full); free(back); free(a.t); free(t.t);
    return 0;
}

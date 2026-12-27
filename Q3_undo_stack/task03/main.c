/* main.c of the editor: uses only stack.h. */
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "inputs/edits.txt";
    FILE *f = fopen(path, "r");
    char line[64];
    long actions = 0, pushes = 0, pops = 0;
    if (!f) { perror(path); return 1; }
    Stack *s = st_create();
    if (!s) { fclose(f); return 1; }

    while (fgets(line, sizeof line, f)) {
        int code, n, x;
        if (sscanf(line, " U %d", &n) == 1) {
            for (int i = 0; i < n && st_pop(s, &x) == ST_OK; i++) pops++;
        } else if (sscanf(line, "%d", &code) == 1) {
            if (st_push(s, code) != ST_OK) break;
            pushes++;
            if (++actions % 1000 == 0) {
                st_peek(s, &x);
                printf("After %5ld actions: size=%5zu top=%d\n",
                       actions, st_size(s), x);
            }
        }
    }
    fclose(f);
    printf("Pushes=%ld  successful pops=%ld  final size=%zu\n",
           pushes, pops, st_size(s));
    printf("Check pushes - pops == final size: %s\n",
           (size_t)(pushes - pops) == st_size(s) ? "PASS" : "FAIL");
#ifndef NO_DESTROY
    st_destroy(s);
#endif
    return 0;
}

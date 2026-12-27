/* Checks that stack.h compiles on its own and guards against double inclusion. */
#include <stdio.h>
#include "stack.h"
#include "stack.h"

int main(void)
{
    printf("stack.h included twice: compiled without errors\n");
    printf("Status codes: ST_OK=%d ST_EMPTY=%d ST_NOMEM=%d ST_NULL=%d\n",
           ST_OK, ST_EMPTY, ST_NOMEM, ST_NULL);
    return 0;
}

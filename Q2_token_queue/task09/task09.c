#include "driver.h"

int main(int argc, char **argv)
{
    return run_script(argc > 1 ? argv[1] : "inputs/ops.txt");
}

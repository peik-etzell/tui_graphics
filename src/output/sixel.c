#include "output/mesh.h"

#include <stdio.h>

void sixel_print(int w, int h, Color *sixels)
{
    puts("v");
    const char sixel[] = "\033P1;0;0q"
                         "#1!!!"
                         "\033\\";
    fwrite(sixel, sizeof(sixel) - 1, 1, stdout);
    fflush(stdout);
    puts("^");
}

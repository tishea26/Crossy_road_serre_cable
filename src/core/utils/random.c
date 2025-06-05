#include <stdlib.h>
#include <time.h>

#include "random.h"

int crossy_randint(int start, int end) {
    return rand() % (end - start + 1) + start;
}

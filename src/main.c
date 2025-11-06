"#include <stdio.h>
#include "pool.h"

static void work(void* arg) { int* v = arg; *v += 1; }

int main() {
    Pool* p = pool_create(2);
    int values[4] = {0};
    for (int i = 0; i < 4; i++) pool_submit(p, work, &values[i]);
    pool_wait(p);
    pool_destroy(p);
    for (int i = 0; i < 4; i++) if (values[i] != 1) return 1;
    printf("done\n"); return 0;
}
"
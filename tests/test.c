"#include <stdio.h>
#include "../src/pool.h"

static void inc(void* a) { int* x = a; *x = *x + 1; }

int main() {
    Pool* p = pool_create(2);
    int x = 0;
    for (int i = 0; i < 10; i++) pool_submit(p, inc, &x);
    pool_wait(p);
    pool_destroy(p);
    if (x != 10) { printf("FAIL x=%d\n", x); return 1; }
    printf("PASS\n"); return 0;
}
"
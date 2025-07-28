"#pragma once
#include <stddef.h>
typedef void (*TaskFn)(void* arg);
typedef struct Pool Pool;
Pool* pool_create(size_t n);
void pool_submit(Pool* p, TaskFn fn, void* arg);
void pool_wait(Pool* p);
void pool_destroy(Pool* p);
"
"#include "pool.h"
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct Task { TaskFn fn; void* arg; struct Task* next; } Task;
struct Pool { pthread_t* workers; size_t n; Task* head; Task* tail; pthread_mutex_t lock; pthread_cond_t cond; int stop; };

static void* worker(void* arg) {
    Pool* p = arg;
    while (1) {
        pthread_mutex_lock(&p->lock);
        while (!p->head && !p->stop) pthread_cond_wait(&p->cond, &p->lock);
        if (p->stop && !p->head) { pthread_mutex_unlock(&p->lock); break; }
        Task* t = p->head; p->head = t->next; if (!p->head) p->tail = NULL;
        pthread_mutex_unlock(&p->lock);
        t->fn(t->arg); free(t);
    }
    return NULL;
}

Pool* pool_create(size_t n) {
    Pool* p = calloc(1, sizeof(Pool));
    p->workers = malloc(n * sizeof(pthread_t));
    p->n = n;
    pthread_mutex_init(&p->lock, NULL);
    pthread_cond_init(&p->cond, NULL);
    for (size_t i = 0; i < n; i++) pthread_create(&p->workers[i], NULL, worker, p);
    return p;
}

void pool_submit(Pool* p, TaskFn fn, void* arg) {
    Task* t = malloc(sizeof(Task));
    t->fn = fn; t->arg = arg; t->next = NULL;
    pthread_mutex_lock(&p->lock);
    if (p->tail) { p->tail->next = t; p->tail = t; } else { p->head = p->tail = t; }
    pthread_cond_signal(&p->cond);
    pthread_mutex_unlock(&p->lock);
}

void pool_wait(Pool* p) {
    pthread_mutex_lock(&p->lock);
    while (p->head) pthread_cond_wait(&p->cond, &p->lock);
    pthread_mutex_unlock(&p->lock);
}

void pool_destroy(Pool* p) {
    pthread_mutex_lock(&p->lock); p->stop = 1; pthread_cond_broadcast(&p->cond); pthread_mutex_unlock(&p->lock);
    for (size_t i = 0; i < p->n; i++) pthread_join(p->workers[i], NULL);
    pthread_mutex_destroy(&p->lock); pthread_cond_destroy(&p->cond);
    free(p->workers); free(p);
}
"
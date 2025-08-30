#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define LEFT 4000000
#define RIGHT 5000000
#define NUM_THREADS 5


static int num = 0; // 0表示无任务，等待上游任务下发 ＞0表示有任务，-1表示退出
static pthread_mutex_t mutex_num = PTHREAD_MUTEX_INITIALIZER;


static void* thread_func(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex_num);
        while (num == 0) {
            pthread_mutex_unlock(&mutex_num);
            // sleep(1);
            sched_yield(); // 主动放弃CPU
            pthread_mutex_lock(&mutex_num);
        }

        if (num == -1) {
            pthread_mutex_unlock(&mutex_num);
            break;
        }

        int mark = 1;
        int th_num = num;
        num = 0;
        pthread_mutex_unlock(&mutex_num);
        for (int j = 2; j < th_num/2; j++) {
            if (th_num % j == 0) {
                mark = 0;
                break;
            }
        }
        if (mark) {
            printf("[thread-%d]%d is a primer.\n", (int)arg, th_num); 
        }
    }
    pthread_exit(NULL);
}


int main() {

    pthread_t tid[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        int err = pthread_create(tid+i, NULL, thread_func, NULL);
        if (err) {
            fprintf(stderr, "Error creating thread %s\n", strerror(err));
            exit(1);
        }
    }

    for (int i = LEFT; i < RIGHT; i++) {
        pthread_mutex_lock(&mutex_num);
        while (num != 0) {
            pthread_mutex_unlock(&mutex_num);
            // sleep(1);
            sched_yield(); // 主动放弃CPU
            pthread_mutex_lock(&mutex_num);
        }
        // 任务下发
        num = i;
        pthread_mutex_unlock(&mutex_num);
    }

    pthread_mutex_lock(&mutex_num);
    while (num!= 0) {
        pthread_mutex_unlock(&mutex_num);
        // sleep(1);
        sched_yield(); // 主动放弃CPU
        pthread_mutex_lock(&mutex_num);
    }
    // 任务下发
    num = -1;
    pthread_mutex_unlock(&mutex_num);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(tid[i], NULL);
    }

    pthread_mutex_destroy(&mutex_num);
    exit(0);
}

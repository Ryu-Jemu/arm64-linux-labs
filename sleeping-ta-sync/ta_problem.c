#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#ifndef NUM_STUDENTS
#define NUM_STUDENTS     5
#endif
#ifndef NUM_CHAIRS
#define NUM_CHAIRS       3
#endif
#ifndef PROGRAMMING_TIME
#define PROGRAMMING_TIME 20
#endif
#ifndef HELP_TIME
#define HELP_TIME        5
#endif

sem_t student_waiting;
sem_t ta_ready;
pthread_mutex_t mutex;

int waiting = 0;

void *ta_thread(void *arg) {
    (void)arg;
    while (1) {
        printf("[TA] Sleeping state ......... (자는 중)\n");
        fflush(stdout);

        sem_wait(&student_waiting);

        pthread_mutex_lock(&mutex);
        waiting--;
        printf("[TA] 깨어남! helping state 시작 (대기 의자: %d/%d)\n",
               waiting, NUM_CHAIRS);
        fflush(stdout);
        pthread_mutex_unlock(&mutex);

        sem_post(&ta_ready);
        sleep(HELP_TIME);

        printf("[TA] 교류 완료 -> Sleeping state 복귀\n");
        fflush(stdout);
    }
    return NULL;
}

void *student_thread(void *arg) {
    int id = *(int *)arg;
    free(arg);

    while (1) {
        printf("  [Student %d] Programming state ... (%d초간 프로그래밍)\n",
               id, PROGRAMMING_TIME);
        fflush(stdout);
        sleep(PROGRAMMING_TIME);

        printf("  [Student %d] 프로그래밍 과제 도움 필요 -> TA에게 이동\n", id);
        fflush(stdout);

        pthread_mutex_lock(&mutex);
        if (waiting < NUM_CHAIRS) {
            waiting++;
            printf("  [Student %d] Ask-for-Help state - 의자에 앉아 대기 "
                   "(대기 의자: %d/%d)\n", id, waiting, NUM_CHAIRS);
            fflush(stdout);
            sem_post(&student_waiting);
            pthread_mutex_unlock(&mutex);

            sem_wait(&ta_ready);
            printf("  [Student %d] TA와 1:1 교류 시작 (5초)\n", id);
            fflush(stdout);
            sleep(HELP_TIME);
            printf("  [Student %d] 교류 완료 -> Programming state 복귀\n", id);
            fflush(stdout);
        } else {
            printf("  [Student %d] 의자 만석(%d/%d) -> Programming state 복귀\n",
                   id, waiting, NUM_CHAIRS);
            fflush(stdout);
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}

int main(void) {
    pthread_t ta;
    pthread_t students[NUM_STUDENTS];

    sem_init(&student_waiting, 0, 0);
    sem_init(&ta_ready, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    printf("===== Sleeping TA Problem 시작 "
           "(학생 %d명 / 의자 %d개 / 프로그래밍 %d초 / 교류 %d초) =====\n",
           NUM_STUDENTS, NUM_CHAIRS, PROGRAMMING_TIME, HELP_TIME);
    fflush(stdout);

    pthread_create(&ta, NULL, ta_thread, NULL);

    for (int i = 0; i < NUM_STUDENTS; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&students[i], NULL, student_thread, id);
    }

    for (int i = 0; i < NUM_STUDENTS; i++)
        pthread_join(students[i], NULL);
    pthread_join(ta, NULL);

    sem_destroy(&student_waiting);
    sem_destroy(&ta_ready);
    pthread_mutex_destroy(&mutex);
    return 0;
}

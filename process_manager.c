// process_manager.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include "process_manager.h"

#define NUM_PER_PRODUCER 5
#define DEFAULT_NUM_PAIRS 2

// producer child
static void producer(int write_fd, int start, int count) {
    printf("Producer (PID: %d) starting...\n", getpid());
    for (int i = 0; i < count; i++) {
        int value = start + i;
        write(write_fd, &value, sizeof(value));
        printf("Producer: Sent number %d\n", value);
    }
    printf("Producer: Finished sending %d numbers\n", count);
    close(write_fd);
    _exit(0);
}

// consumer child
static void consumer(int read_fd) {
    printf("Consumer (PID: %d) starting...\n", getpid());
    int sum = 0, value;
    while (read(read_fd, &value, sizeof(value)) > 0) {
        sum += value;
        printf("Consumer: Received %d, running sum: %d\n", value, sum);
    }
    printf("Consumer: Final sum: %d\n", sum);
    close(read_fd);
    _exit(0);
}

// option 1
int run_basic_demo(void) {
    printf("\nStarting basic producer-consumer demonstration...\n");
    printf("Parent process (PID: %d) creating children...\n", getpid());

    int fd[2];
    pipe(fd);

    pid_t prod = fork();
    if (prod == 0) { close(fd[0]); producer(fd[1], 1, NUM_PER_PRODUCER); }
    printf("Created producer child (PID: %d)\n", prod);

    pid_t cons = fork();
    if (cons == 0) { close(fd[1]); consumer(fd[0]); }
    printf("Created consumer child (PID: %d)\n", cons);

    close(fd[0]); close(fd[1]);

    int status;
    waitpid(prod, &status, 0);
    printf("Producer child (PID: %d) exited with %d\n", prod, WEXITSTATUS(status));
    waitpid(cons, &status, 0);
    printf("Consumer child (PID: %d) exited with %d\n", cons, WEXITSTATUS(status));
    return 0;
}

// option 2
int run_multiple_pairs(void) {
    printf("\nRunning multiple producer-consumer pairs...\n");
    printf("Parent creating %d pairs...\n\n", DEFAULT_NUM_PAIRS);

    pid_t pids[DEFAULT_NUM_PAIRS * 2];
    int idx = 0;

    for (int i = 0; i < DEFAULT_NUM_PAIRS; i++) {
        printf("=== Pair %d ===\n", i+1);
        int fd[2];
        pipe(fd);
        int start = i * NUM_PER_PRODUCER + 1;

        pid_t p = fork();
        if (p == 0) { close(fd[0]); producer(fd[1], start, NUM_PER_PRODUCER); }
        pids[idx++] = p;

        pid_t c = fork();
        if (c == 0) { close(fd[1]); consumer(fd[0]); }
        pids[idx++] = c;

        close(fd[0]); close(fd[1]);
    }

    int status;
    for (int i = 0; i < idx; i++) {
        waitpid(pids[i], &status, 0);
        printf("Child (PID: %d) exited with %d\n", pids[i], WEXITSTATUS(status));
    }
    return 0;
}

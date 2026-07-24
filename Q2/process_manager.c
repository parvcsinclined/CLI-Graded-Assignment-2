#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define NUM_CHILDREN 3

int main() {
    pid_t pids[NUM_CHILDREN];
    int i;

    for (i = 0; i < NUM_CHILDREN; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("Fork failed");
            exit(1);
        }
        else if (pids[i] == 0) {
            printf("Child process %d created with PID %d\n", i + 1, getpid());
            sleep(10);
            printf("Child %d finished work\n", i + 1);
            exit(0);
        }
    }

    printf("\nParent process (PID %d) monitoring children...\n", getpid());

    for (i = 0; i < NUM_CHILDREN; i++) {
        int status;
        pid_t result;
        int elapsed = 0;
        int timeout = 5;

        while (elapsed < timeout) {
            result = waitpid(pids[i], &status, WNOHANG);
            if (result == pids[i]) {
                printf("Child %d (PID %d) exited normally.\n", i + 1, pids[i]);
                break;
            }
            sleep(1);
            elapsed++;
        }

        if (elapsed >= timeout) {
            printf("Child %d (PID %d) unresponsive. Sending SIGTERM...\n", i + 1, pids[i]);
            kill(pids[i], SIGTERM);
            sleep(1);

            result = waitpid(pids[i], &status, WNOHANG);
            if (result == 0) {
                printf("Child %d still alive. Sending SIGKILL...\n", i + 1);
                kill(pids[i], SIGKILL);
                waitpid(pids[i], &status, 0);
            }
        }
    }

    printf("\nAll children handled. No zombies remain.\n");
    return 0;
}

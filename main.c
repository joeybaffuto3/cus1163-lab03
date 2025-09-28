// main.c
#include <stdio.h>
#include <stdlib.h>
#include "process_manager.h"

static void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int main(void) {
    for (;;) {
        printf("\n==== Lab 3: Basic Process Management and IPC ====\n");
        printf("1) Basic producer-consumer demo\n");
        printf("2) Multiple producer-consumer pairs\n");
        printf("3) Exit\n");
        printf("Select an option: ");
        fflush(stdout);

        int choice = 0;
        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            continue;
        }

        switch (choice) {
            case 1:
                run_basic_demo();
                break;
            case 2:
                run_multiple_pairs();
                break;
            case 3:
                return 0;
            default:
                break;
        }
    }
}

#include "kernel/types.h"
#include "user/user.h"

int 
main(void) 
{
    int fd_p2c[2];
    int fd_c2p[2];
    if (pipe(fd_p2c) != 0 || pipe(fd_c2p) != 0) {
        fprintf(2, "pingpong: fails on creating pipe \n");
        exit(1);
    }
    int pid;
    pid = fork();

    if (pid == -1) {
        fprintf(2, "pingpong: fails on forking \n");
        exit(1);
    }
    

    // child process
    if (pid == 0) {
        close(fd_p2c[1]);
        close(fd_c2p[0]);
        char r;
        if (read(fd_p2c[0], &r, 1) != 1) {
            fprintf(2, "pingpong-child: fails on reading bytes from parent \n");
            exit(1);
        }
        close(fd_p2c[0]);

        char next = r + 1;
        // printf("%d: received ping - %c \n", getpid(), next);
        printf("%d: received ping\n", getpid());

        if (write(fd_c2p[1], &next, 1) != 1) {
            fprintf(2, "pingpong-child: fails on writing to parent fd \n");
            exit(1);
        }
        close(fd_c2p[1]);
    
        exit(0);
    }

    close(fd_p2c[0]);
    close(fd_c2p[1]);

    // parent process
    char c = 'a';

    if (write(fd_p2c[1], &c, 1) != 1) {
        fprintf(2, "pingpong-parent: fails on writing to child fd \n");
        exit(1);
    }
    close(fd_p2c[1]);
    char r;
    if (read(fd_c2p[0], &r, 1) != 1) {
        fprintf(2, "pingpong-parent: fails on reading bytes from child \n");
        exit(1);
    }
    close(fd_c2p[0]);
    // printf("%d: received pong - %c\n", getpid(), c);
    printf("%d: received pong\n", getpid());
    
    wait(0);
    exit(0);
}
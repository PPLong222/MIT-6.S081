#include "kernel/types.h"
#include "user/user.h"

__attribute__((noreturn)) 
void sieve(int left_fd_r)
{
    int prime;
    if (read(left_fd_r, &prime, sizeof(int)) != sizeof(int))
    {
        close(left_fd_r);
        exit(0);
    }

    printf("prime %d\n", prime);

    int next_fd[2];
    if (pipe(next_fd) < 0)
    {
        fprintf(2, "primes: fails on pipe\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "primes: fails on forking\n");
        exit(1);
    }

    // child process
    if (pid == 0)
    {
        close(left_fd_r);
        close(next_fd[1]);
        sieve(next_fd[0]);
        exit(0);
    }
    // parent process
    close(next_fd[0]);

    int cur;
    while (read(left_fd_r, &cur, sizeof(int)) == sizeof(int))
    {
        if (cur % prime > 0)
        {
            write(next_fd[1], &cur, sizeof(int));
        }
    }

    close(left_fd_r);
    close(next_fd[1]);
    wait(0);
    exit(0);
}

int main(void)
{
    int fd[2];

    if (pipe(fd) < 0)
    {
        fprintf(2, "primes: fails on pipe\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "primes: fails on fork\n");
        exit(1);
    }

    // child process
    if (pid == 0)
    {
        close(fd[1]);
        sieve(fd[0]);
        exit(1);
    }

    // parent process
    close(fd[0]);
    for (int i = 2; i < 35; i++)
    {
        write(fd[1], &i, sizeof(int));
    }
    close(fd[1]);

    wait(0);
    exit(0);
}
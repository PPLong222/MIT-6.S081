#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/param.h"

int main(int argc, char *argv[]) {
    char **args = malloc(MAXARG * sizeof(char *));
    int arg_size = 0;

    for (int i = 1; i < argc; i++) {
        args[arg_size] = malloc((strlen(argv[i]) + 1) * sizeof(char));
        strcpy(args[arg_size++], argv[i]);
    }

    char buf[64];
    int len = 0;
    char cur;
    
    while(read(0, &cur, sizeof(char)) == sizeof(char)) {
        if (cur == '\n') {
            buf[len++] = '\0';
            args[arg_size] = malloc(len * sizeof(char));
            strcpy(args[arg_size++], buf);
            len = 0;
            continue;
        }
        buf[len++] = cur;
    }

    if (len > 0) {
        buf[len++] = '\0';
        args[arg_size] = malloc(len * sizeof(char));
        strcpy(args[arg_size++], buf);
    }

    args[arg_size] = 0;

    int pid = fork();
    if (pid == -1 ) {
        fprintf(2, "xargs: fails on fork\n");
        exit(1);
    }
    
    if (pid == 0) {
        if (exec(argv[1], args) == -1) {
            printf("xargs: fails on exec\n");
            exit(1);
        }
    } else {
        wait(0);
    }

    exit(0);
}
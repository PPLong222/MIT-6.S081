#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(2, "sleep: usage: sleep <ticks> \n");
        exit(1);
    }

    int tick = atoi(argv[1]);
    
    if (tick < 0) {
        fprintf(2, "sleep: ticks must be non-negative \n");
        exit(1);
    }
    
    sleep(tick);

    exit(0);
}
#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
#include "kernel/fs.h"

void find(char *path, char *name) {
    int fd;
    if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        exit(1);
    }
    struct stat st;

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        exit(1);
    }
    
    if (st.type == T_FILE || st.type == T_DEVICE) {
        const char *base = path + strlen(path);
        while (base > path && *(base - 1) != '/') base--;
        if (strcmp(base, name) == 0) {
            printf("%s\n", path);
        }
        close(fd);
        return;
    }

    if (st.type == T_DIR) {
        char buf[512];
        char *p;
        struct dirent dt;

        if (strlen(path) + 1 + DIRSIZ + 1 > 512) {
            fprintf(2, "find: path too long\n", path);
            close(fd);
            return;
        }

        strcpy(buf, path);
        p = buf + strlen(buf);

        if (p == buf || *(p - 1) != '/') {
            *p++ = '/';
        }
        
        while (read(fd, &dt, sizeof(dt)) == sizeof(dt)) {
            if (dt.inum == 0) continue;
            if (strcmp(dt.name, ".") == 0 || strcmp(dt.name, "..") == 0) continue;
            
            memmove(p, dt.name, DIRSIZ);
            p[DIRSIZ] = 0;
            
            find(buf, name);
        }
    }
    close(fd);
}

int main(int argc, char *argv[])
{   
    if (argc > 3 || argc == 1) {
        fprintf(2, "find: usage: find <dir> <name>\n");
        exit(1);
    }

    if (argc == 2) {
        find(".", argv[1]);
        exit(0);
    }
    
    find(argv[1], argv[2]);
    exit(0);
}
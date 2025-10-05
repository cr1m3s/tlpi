#include <fcntl.h>
#include <stdio.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[]){
    int flags, accessMode, fd;

    if (argc != 2)
        errExit("provide one filename.");

    fd = open(argv[1], O_TRUNC);
    flags = fcntl(fd, O_CREAT);
    if (flags == -1)
        errExit("fcntl");
    
    if (flags & O_SYNC)
        printf("writes are synchronized\n");
    
    accessMode = flags & O_ACCMODE;
    if (accessMode == O_WRONLY || accessMode == O_RDWR)
        printf("file writable.\n");
}
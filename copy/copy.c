#include <sys/stat.h>
#include <fcntl.h>
#include "tlpi_hdr.h"
#include <stdbool.h>
#include <stddef.h>

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

/* works on any type of file (regular files, terminals, etc...)*/
static bool is_all_zeros(const char *buf, size_t len) {
    const char *p = buf;
    while (len >= sizeof(size_t)) {
        if (*(const size_t *)p != 0)
            return false;
        p += sizeof(size_t);
        len -= sizeof(size_t);
    }
    while (len--) {
        if (*p++)
            return false;
    }
    return true;
}


int main(int argc, char *argv[]){

    int inputFd, outputFd, openFlags;
    mode_t filePerms;
    ssize_t numRead;
    char buf[BUF_SIZE];

    if (argc != 3 || strcmp(argv[1], "--help") == 0)
        usageErr("%s old-file new-file\n", argv[0]);
        
    inputFd = open(argv[1], O_RDONLY);
    if (inputFd == -1)
        errExit("opening file %s", argv[1]);
    
    openFlags = O_CREAT | O_WRONLY | O_TRUNC;
    filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;

    outputFd = open(argv[2], openFlags, filePerms);
    if (outputFd == -1)
        errExit("openning file %s", argv[2]);

    while ((numRead = read(inputFd, buf, BUF_SIZE)) > 0) {
        if (is_all_zeros(buf, numRead)) {
            if (lseek(outputFd, numRead, SEEK_CUR) == -1)
                errExit("lseek failed");
        } else {
            if (write(outputFd, buf, numRead) != numRead)
                fatal("write() return error or partial write occurred");
        }
    }
    
    if (numRead == -1)
        errExit("read");
    
    if (close(inputFd) == -1)
        errExit("close input");
    if (close(outputFd) == -1)
        errExit("close output");

    exit(EXIT_SUCCESS);
}

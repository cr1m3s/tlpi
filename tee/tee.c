#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "tlpi_hdr.h"

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

int main(int argc, char * argv[]) {
    
    int outputFd, openFlags, appendMode;
    mode_t filePerms;
    ssize_t numRead;
    char *filename;
    char buf[BUF_SIZE];

    appendMode = 0;
    filename = argv[1];

    if (argc == 2)
        filename = argv[1];
    else if (argc == 3 && strcmp(argv[1], "-a") == 0) {
        appendMode = 1;
        filename = argv[2];
    } 
    else if (argc == 3 && strcmp(argv[1], "-a") != 0)
        usageErr("%s [-a] new-file\n", argv[0]);        
    
    openFlags = O_CREAT | O_WRONLY | (appendMode ? O_APPEND : O_TRUNC);
    filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;

    outputFd = open(filename, openFlags, filePerms);
    if (outputFd == -1)
        errExit("opening file %s", filename);

    while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0){
        if (write(STDOUT_FILENO, buf, numRead) != numRead)
            fatal("write() return error when write to stdout");
    
        if (write(outputFd, buf, numRead) != numRead)
            fatal("write() return error or partial write occured");
    }

    if (numRead == -1)
        errExit("read");

    if (close(outputFd) == -1)
        errExit("close output");

    exit(EXIT_SUCCESS);
}
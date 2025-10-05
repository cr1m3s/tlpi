#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]){
    int fd_log;

    fd_log = open("log.txt", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd_log < 0){
        perror("open");
        return 1;
    }

    if (dup2(fd_log, STDOUT_FILENO) < 0){
        perror("dup2 stdout");
        return 1;
    }
    if (dup2(fd_log, STDERR_FILENO) < 0){
        perror("dup2 stderr");
        return 1;
    }                                    
    
    close(fd_log);

    printf("hello from out\n");
    fprintf(stderr, "Hello from err.\n");

    return 0;
}
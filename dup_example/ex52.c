#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>

int main(int argc, char * argv[]){
    int fd, beginning;

    fd = open(argv[1], O_WRONLY | O_APPEND);
    if (fd == -1){
        perror("open");
        return 1;
    }

    beginning = lseek(fd, 0, SEEK_SET) == -1;
    printf("%d\n", beginning);
    if (beginning == -1){
        perror("lseek");
        return 1;
    };
    
    if (write(fd, "\nNot Giovanni.", 14) == -1){
        perror("write");
        return 1;
    };

    close(fd);
    return 0;
}
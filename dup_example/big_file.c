#define _LARGEFILE64_SOURCE
#define _FILE_OFFSET_BITS 64

#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[]){
    int fd;
    off_t off;

    off = 9223372036854775807;
    fd = open(argv[1], O_CREAT, 0644);
    ftruncate(fd, off);

    close(fd);
}
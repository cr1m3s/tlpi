#include <stdio.h>
#include <gnu/libc-version.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

int main(void){
	printf("Hello world: %s\n", gnu_get_libc_version());

	int fd = open("not_exist", 0, 'r');
//	if (fd == -1){
//		perror("open");
//		exit(EXIT_FAILURE);
//	}

	for (int i = 0; i < 134; i++){
		printf("%d: %s\n", i, strerror(i));
	}

	printf("%d", errno);

	return 0;

}

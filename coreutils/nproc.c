// nproc.c - show cpu cores

#include <stdio.h>
#include <unistd.h>

int main(int argc) {
    if (argc != 1) {
	printf("This program shows how many CPU cores this machine has.\n");
	printf("See the man pages for more info.\n");
	return 1;
    }

    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    printf("%ld\n", cores);
    return 0;
}

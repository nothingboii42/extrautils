// arch.c - show machine architecture
#include <sys/utsname.h>
#include <stdio.h>

int main(int argc) {
    struct utsname arch;

    if (argc != 1) {
	printf("This program shows the architecture of your machine. (same as uname -m)\n");
	printf("See the man pages for more info.\n");
	return 1;
    }

    if (uname(&arch) != 0) {
	fprintf(stderr, "uname system call failed\n");
	return 1;
    }

    printf("%s\n", arch.machine);
    return 0;
}

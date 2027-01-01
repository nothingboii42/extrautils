// pwd.c - print working directory

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char pp[PATH_MAX];

    if (argc > 1 && strcmp(argv[1], "-p") == 0) {
        int status = system("echo $PWD");
        return status; // return status from system
    } else if (argc > 1 && strcmp(argv[1], "--help") == 0) {
	puts("Print out working directory");
	printf("usage: %s [options]\n", argv[0]);
	puts("    -p: Print the $PWD variable");
	puts("    --help: Print help");
	puts("This program ignores bad usage");
	return 0;
    }

    if (getcwd(pp, sizeof(pp)) != NULL) {
	printf("%s\n", pp);
    } else {
	perror("error");
	return 1;
    }

    return 0;
}

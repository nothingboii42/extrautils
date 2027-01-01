// sleep.c - wait a certain amount of seconds

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
	printf("usage: %s <seconds>\n", argv[0]);
	printf("Pause for a certain amount of seconds.\n");
	return 1;
    }

    int seconds = atoi(argv[1]);

    sleep(seconds);
    return 0;
}

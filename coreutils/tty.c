// tty.c - print out tty

#include <stdio.h>
#include <unistd.h>

int main(int argc) {
    if (argc != 1) {
	puts("Show what tty you are using right now");
	puts("See man pages for more info");
	return 1;
    }

    char *tty = ttyname(STDIN_FILENO);

    if (tty != NULL) {
	printf("%s\n", tty);
    } else {
	printf("not a tty\n");
	return 1;
    }

    return 0;
}

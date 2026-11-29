// this is basic code, this command doesnt have a usage

#include <stdio.h>

int main(int argc, char *argv[]) {
    while (1) {
	if (argc == 1) {
	    // no args
	    if (puts("y") == EOF) return 1;
	} else {
	    for (int i = 1; i < argc; i++) {
		if (fputs(argv[i], stdout) == EOF) return 1;
		if (i < argc - 1) {
		    if (putchar(' ') == EOF) return 1;
		}
	    }
	    putchar('\n');
	}
    }
}

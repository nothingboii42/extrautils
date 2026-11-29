#include <stdio.h>

int main(int argc) {
    if (argc != 1) {
	printf("This command clears your terminal screen.\n");
	printf("See man pages for more info.\n");
	return 1;
    }

    printf("\e[1;1H\e[2J");
    return 0;
}

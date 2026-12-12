// variables.c - create variables and set variables (not env variables)

#include <stdio.h>
#include <stdlib.h>

int set_variables(void) {
    if (setenv("PS4", "+", 1) != 0) {
	perror("setenv");
	printf("failed to set PS4 variable");
    }
}

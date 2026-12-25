// sh - a shell for extrautils

#include <stdio.h>
#include "shell.h"
#include <getopt.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// program name
char *name = NULL;

// options to use
int trace_mode = 0;
int login_mode = 0;
int verbose_mode = 0;

// this tells if we need a shell
int open_shell = 1;

void show_usage(void) {
    puts("    -c: execute command");
    puts("    -h, --help: show this help");
    puts("    -v, --verbose: print whats happening");
    puts("    -x: trace mode");
    puts("    -l, --login: login mode");
}

int main(int argc, char *argv[]) {
    name = argv[0];

    if (argc == 1) {
	spawn_shell();
    }

    int opt;
    int count;

    static struct option long_options[] = {
	{"verbose", no_argument,	0, 'v'},
	{"help", no_argument,		0, 'h'},
	{"login", no_argument,		0, 'l'},
	{0, 0, 0, 0}
    };

    // parse args
    while ((opt = getopt_long(argc, argv, "vhlcx", long_options, NULL)) != -1) {
	switch (opt) {
	    case 'v':
		verbose_mode = 1;
		break;
	    case 'x':
		trace_mode = 1;
		break;
	    case 'h':
		printf("usage: %s [options] <file>\n", argv[0]);
		show_usage();
	    case 'c':
		if (argv[2] == NULL) {
		    printf("no command was detected\n");
		    return 1;
		}

		pid_t pid = fork();
		if (pid < 0) {
		    fprintf(stderr,"%s: failed to fork", name);
		    exit(1);
		} else if (pid == 0) {
		    char *args[64] = {NULL}; // put NULL because its good
		    int i = 0;

		    if (argv == NULL) {
			fprintf(stderr, "%s: -c requires an command\n", name);
		        exit(2);
		    }

		    char *token = strtok(argv[2], " ");
		    while (token != NULL && i < 63) {
			args[i++] = token;
			token = strtok(NULL, " ");
		    }
		    args[i] = NULL;

		    // make sure there is no empty string
                    if (args == NULL) {
			exit(0);
		    }

		    execvp(args[0], args);
		    // if execvp returns, the command was not found
                    printf("%s: command not found: '%s'\n", name, args[0]);
                    exit(127);
                } else {
                    // parent process waits for command
                    wait(NULL);
               }
	    default:
		return 1;
	}
    }

    if (open_shell == 1) {
	spawn_shell();
    }

    return 0;
}

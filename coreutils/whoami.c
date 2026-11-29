#include <stdio.h>
#include <unistd.h>
#include <pwd.h>

int main(int argc) {
    uid_t id = geteuid();
    struct passwd *pwd = getpwuid(id);

    if (argc != 1) {
	printf("Show what user is running right now.\n");
	printf("See man pages for more info.\n");
	return 1;
    }

    if (pwd) {
	puts(pwd->pw_name);
    }

    return 0;
}

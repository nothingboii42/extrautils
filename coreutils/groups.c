// groups.c - show what group a user is in

#include <pwd.h>
#include <stdio.h>
#include <unistd.h>
#include <grp.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc) {
    if (argc != 1) {
	puts("This command prints what group a user is in.");
	puts("See the man page for more info.");
	return 1;
    }

    uid_t uid = geteuid();
    struct passwd *pw = getpwuid(uid);
    if (pw == NULL) {
	perror("getpwuid");
	return 1;
    }

    int ng = 0;
    getgrouplist(pw->pw_name, pw->pw_gid, NULL, &ng);

    gid_t *groups = malloc((size_t)ng * sizeof(gid_t));
    if (groups == NULL) {
	perror("malloc");
	return 1;
    }

    if (getgrouplist(pw->pw_name, pw->pw_gid, groups, &ng) == -1) {
	perror("getgrouplist");
	free(groups);
	return 1;
    }

    for (int i = 0; i < ng; i++) {
	struct group *gr = getgrgid(groups[i]);
	if (gr != NULL) {
	    printf("%s ", gr->gr_name);
	} else {
	    printf("%d ", groups[i]);
	}
    }
    printf("\n");
    free(groups);
    return 0;
}

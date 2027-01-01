# Happy New Year!!!

CC = gcc
CFLAGS = -Wall -Wextra -g -O2 -march=native -mtune=native -ftree-vectorize -Wconversion -Wdouble-promotion -Wshadow -Wformat=2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fstack-clash-protection -fsanitize=address -fPIE -pipe  -fsanitize=undefined

DESTDIR = /

SBINS = \
	init/init

SHOBJ = \
	obj/sh.o \
	obj/shell.o \
	obj/variables.o

BINS = \
	clear \
	pwd \
	sleep \
	whoami \
	echo \
	uname \
	arch \
	date \
	env \
	touch \
	sh \
	yes \
	lsblk \
	tty \
	groups \
	nproc

all: $(BINS)
$(BINS):
	mkdir -pv obj
	$(CC) $(CFLAGS) -c coreutils/touch.c -o touch.o
	$(CC) $(CFLAGS) -c extra/src/clear.c -o clear.o
	$(CC) $(CFLAGS) -c coreutils/pwd.c -o pwd.o
	$(CC) $(CFLAGS) -c coreutils/sleep.c -o sleep.o
	$(CC) $(CFLAGS) -c coreutils/whoami.c -o whoami.o
	$(CC) $(CFLAGS) -c coreutils/echo.c -o echo.o
	$(CC) $(CFLAGS) -c coreutils/uname.c -o uname.o
	$(CC) $(CFLAGS) -c coreutils/arch.c -o arch.o
	$(CC) $(CFLAGS) -c coreutils/date.c -o date.o
	$(CC) $(CFLAGS) -c coreutils/env.c -o env.o
	mv -fv *.o obj/
	$(CC) $(CFLAGS) obj/date.o -o date
	$(CC) $(CFLAGS) obj/arch.o -o arch
	$(CC) $(CFLAGS) obj/clear.o -o clear
	$(CC) $(CFLAGS) obj/pwd.o -o pwd
	$(CC) $(CFLAGS) obj/sleep.o -o sleep
	$(CC) $(CFLAGS) obj/whoami.o -o whoami
	$(CC) $(CFLAGS) obj/echo.o -o echo
	$(CC) $(CFLAGS) obj/uname.o -o uname
	gzip -vkf man/*.1
	$(CC) $(CFLAGS) -c shell/variables.c -o obj/variables.o
	$(CC) $(CFLAGS) obj/env.o -o env
	$(CC) $(CFLAGS) obj/touch.o -o touch
	$(CC) $(CFLAGS) -c init/init.c -o init.o
	$(CC) $(CFLAGS) -I./shell -c shell/sh.c -o sh.o
	$(CC) $(CFLAGS) -I./shell -c shell/shell.c -o shell.o
	mv -fv *.o obj/
	$(CC) $(CFLAGS) obj/init.o -o init/init
	$(CC) $(CFLAGS) $(SHOBJ) -o sh
	$(CC) $(CFLAGS) -c coreutils/yes.c -o obj/yes.o
	$(CC) $(CFLAGS) -c coreutils/tty.c -o obj/tty.o
	$(CC) $(CFLAGS) obj/yes.o -o yes
	$(CC) $(CFLAGS) obj/tty.o -o tty
	$(CC) $(CFLAGS) -c util-linux/lsblk.c -o obj/lsblk.o
	$(CC) $(CFLAGS) obj/lsblk.o -o lsblk
	$(CC) $(CFLAGS) -c coreutils/groups.c -o obj/groups.o
	$(CC) $(CFLAGS) obj/groups.o -o groups
	$(CC) $(CFLAGS) -c coreutils/nproc.c -o obj/nproc.o
	$(CC) $(CFLAGS) obj/nproc.o -o nproc

.PHONY: clean install
clean:
	rm -rfv obj/
	rm -fv *.o
	rm -fv $(BINS) $(SBINS)
	rm -fv man/*.gz

install:
	mkdir -p $(DESTDIR)/usr/bin
	mkdir -p $(DESTDIR)/usr/share/man/man1
	mkdir -p $(DESTDIR)/usr/sbin
	install -p -m 755 $(BINS) $(DESTDIR)/usr/bin
	install -p -m 755 $(SBINS) $(DESTDIR)/usr/sbin
	install -p -m 755 man/*.gz $(DESTDIR)/usr/share/man/man1
	mkdir -pv $(DESTDIR)/etc/init.d
	install -p -m 755 init/rcS $(DESTDIR)/etc/init.d
	cd $(DESTDIR) && ln -sf usr/bin bin
	cd $(DESTDIR) && ln -sf usr/sbin sbin
	ln -sf $(DESTDIR)/sbin/init $(DESTDIR)/sbin/reboot
	ln -sf $(DESTDIR)/sbin/init $(DESTDIR)/sbin/poweroff
	ln -sf $(DESTDIR)/sbin/init $(DESTDIR)/sbin/halt

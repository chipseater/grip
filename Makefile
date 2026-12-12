SRC = src/*.c

CFLAGS=-I./include -O3 -Wextra -Wall

build:
	gcc $(CFLAGS) ${SRC} -o grip

builddebug:
	gcc $(CFLAGS) -g ${SRC} -o grip

buildasan:
	gcc $(CFLAGS) -fsanitize=address,undefined ${SRC} -o grip

run:
	cat main.c | ./grip e

runlarge:
	cat /etc/services | ./grip e

test: grip
	cat /etc/services | ./grip $(PATTERN) > grip_test
	cat /etc/services | grep $(PATTERN) > grep_test
	diff grip_test grep_test | wc -l

SRC = src/*.c

CFLAGS=-I./include -O3 -Wextra -Wall

PATTERN="th"

build:
	gcc $(CFLAGS) ${SRC} -o grip

builddebug:
	gcc $(CFLAGS) -g ${SRC} -o grip

buildasan:
	gcc $(CFLAGS) -fsanitize=address,undefined ${SRC} -o grip

run:
	cat src/main.c | ./grip $(PATTERN)

runlarge:
	cat /etc/services | ./grip $(PATTERN)

runverylarge:
	cat test_largefile | ./grip $(PATTERN)

test: grip
	cat /etc/services | ./grip -c $(PATTERN) > grip_test
	cat /etc/services | grep -c $(PATTERN) > grep_test
	 [[ `diff grip_test grep_test | wc -l` -eq 0 ]] && echo Pass || echo Fail

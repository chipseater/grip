SRC = src/*.c

CFLAGS=-I./include -O3 -Wextra -Wall

PATTERN="th"
TESTFLAGS=-n

build:
	gcc $(CFLAGS) ${SRC} -o grip

builddebug:
	gcc $(CFLAGS) -g ${SRC} -o grip

buildasan:
	gcc $(CFLAGS) -fsanitize=address,undefined ${SRC} -o grip

run:
	cat src/main.c | ./grip $(TESTFLAGS) $(PATTERN)

runlarge:
	cat /etc/services | ./grip $(TESTFLAGS) $(PATTERN)

runverylarge:
	cat test_largefile | ./grip $(TESTFLAGS) $(PATTERN)

test: grip
	cat /etc/services | ./grip $(TESTFLAGS) $(PATTERN) > grip_test
	cat /etc/services | grep $(TESTFLAGS) $(PATTERN) > grep_test
	[[ `diff grip_test grep_test | wc -l` -eq 0 ]] && echo Pass || echo Fail

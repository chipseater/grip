SRC = main.c vector.c reader.c sv.c bmh.c

build:
	gcc -O3 -Wextra -Wall ${SRC} -o grip

builddebug:
	gcc -Wextra -Wall -g  ${SRC} -o grip

buildasan:
	gcc -Wextra -Wall -fsanitize=address,undefined ${SRC} -o grip

run:
	./grip

runlarge:
	cat /etc/services | ./grip e

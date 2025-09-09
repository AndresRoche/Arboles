FLAG = -Wall -Wextra -Werror -std=c++98 -O3

all: main clean

main:
	@g++ main.cpp -o arboles $(FLAG)
	@./arboles < entrada.txt
	
clean:
	@rm -f arboles

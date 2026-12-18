.PHONY: compil clean

clean:
	rm -r ./build/
	rm ./prod.elf
	rm ./tablet.txt
	rm ./*.dat

compil: ./build/ ./prod.elf

./build/:
	mkdir build

./prod.elf: ./build/3d-vec.o ./build/blocks.o ./build/const.o ./build/dp54.o ./build/k-vec.o ./build/main.o ./build/sost-vec.o
	gcc ./build/3d-vec.o ./build/blocks.o ./build/const.o ./build/dp54.o ./build/k-vec.o ./build/main.o ./build/sost-vec.o -lm -o prod.elf -Wall -Wextra -Werror -pedantic -O3

./build/3d-vec.o:
	gcc ./src/3d-vec.c -I./include -c -o ./build/3d-vec.o -Wall -Wextra -Werror -pedantic -O3

./build/blocks.o:
	gcc ./src/blocks.c -I./include -c -o ./build/blocks.o -Wall -Wextra -Werror -pedantic -O3

./build/const.o:
	gcc ./src/const.c -I./include -c -o ./build/const.o -Wall -Wextra -Werror -pedantic -O3

./build/dp54.o:
	gcc ./src/dp54.c -I./include -c -o ./build/dp54.o -Wall -Wextra -Werror -pedantic -O3

./build/k-vec.o:
	gcc ./src/k-vec.c -I./include -c -o ./build/k-vec.o -Wall -Wextra -Werror -pedantic -O3

./build/main.o:
	gcc ./src/main.c -I./include -c -o ./build/main.o -Wall -Wextra -Werror -pedantic -O3

./build/sost-vec.o:
	gcc ./src/sost-vec.c -I./include -c -o ./build/sost-vec.o -Wall -Wextra -Werror -pedantic -O3

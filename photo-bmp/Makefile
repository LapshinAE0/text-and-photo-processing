cw: main.o get_opt.o function.o
	gcc -g -o $@ $^ -lm

%.o: %.c
	gcc -g -c $<

clean:
	rm -f cw *.o

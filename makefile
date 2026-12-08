OBJ:=$(patsubst %.c,%.o, $(wildcard *.c))
mp3reader.exe: $(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe
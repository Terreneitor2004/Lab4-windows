CC = gcc
BIN = bin

all: $(BIN) $(BIN)\task1.exe $(BIN)\task2.exe $(BIN)\task3.exe $(BIN)\task4.exe $(BIN)\task5.exe

$(BIN):
	mkdir $(BIN)

$(BIN)\task1.exe: task1.c
	$(CC) task1.c -o $(BIN)\task1.exe

$(BIN)\task2.exe: task2.c
	$(CC) task2.c -o $(BIN)\task2.exe

$(BIN)\task3.exe: task3.c
	$(CC) task3.c -o $(BIN)\task3.exe

$(BIN)\task4.exe: task4.c
	$(CC) task4.c -o $(BIN)\task4.exe

$(BIN)\task5.exe: task5.c
	$(CC) task5.c -o $(BIN)\task5.exe

clean:
	del /Q $(BIN)\*.exe
CC = gcc
CFLAGS = -Wall -Wextra -g -pthread
TARGET = ta_problem

all: $(TARGET)

$(TARGET): ta_problem.c
	$(CC) $(CFLAGS) -o $(TARGET) ta_problem.c

# 빠른 확인용 (프로그래밍 2초 / 교류 1초)
fast: ta_problem.c
	$(CC) $(CFLAGS) -DPROGRAMMING_TIME=2 -DHELP_TIME=1 -o ta_fast ta_problem.c

clean:
	rm -f $(TARGET) ta_fast

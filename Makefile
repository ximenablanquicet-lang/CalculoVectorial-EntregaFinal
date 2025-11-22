TARGET = calculo_vectorial
SRC_DIR = src
INCLUDE_DIR = include

SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/integracion.c $(SRC_DIR)/densidades.c
OBJS = $(patsubst $(SRC_DIR)/%.c, $(SRC_DIR)/%.o, $(SRCS))

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I$(INCLUDE_DIR) -g
LDLIBS = -lm

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDLIBS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(INCLUDE_DIR)/%.h
	$(CC) $(CFLAGS) -c $< -o $@

$(SRC_DIR)/main.o: $(SRC_DIR)/main.c $(INCLUDE_DIR)/integracion.h $(INCLUDE_DIR)/densidades.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) resultados_calculo.csv

.PHONY: all clean


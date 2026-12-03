CC = gcc
CFLAGS = -Wall -Wextra -O2
LDLIBS = -lm

TARGET = programa
SRCS = main.c gerador_de_testes.c imagem.c t3-2939800-2933284-2939851.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

# Compilação padrão (linkagem dinâmica com -lm)
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDLIBS)

# Regra opcional para compilar estaticamente (usando libm.a)
static: $(OBJS)
	$(CC) -static $(OBJS) -o $(TARGET)_static $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_static

.PHONY: all static clean


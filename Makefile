CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra
SRCS = main.c utils.c song.c album.c playlist.c
OBJS = $(SRCS:.c=.o)
c_unplugged: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) c_unplugged

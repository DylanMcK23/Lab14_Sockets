CC=gcc
CFLAGS=-c -Wall -g
LDFLAGS=

SERVER_SOURCES=server.c bank.c logger.c
CLIENT_SOURCES=client.c
SOURCES=$(SERVER_SOURCES) $(CLIENT_SOURCES)

SERVER_OBJECTS=$(SERVER_SOURCES:.c=.o)
CLIENT_OBJECTS=$(CLIENT_SOURCES:.c=.o)

SERVER_EXECUTABLE=Server
CLIENT_EXECUTABLE=Client

all: $(SERVER_EXECUTABLE) $(CLIENT_EXECUTABLE)

$(SERVER_EXECUTABLE): $(SERVER_OBJECTS)
	$(CC) $(LDFLAGS) $(SERVER_OBJECTS) -o $@

$(CLIENT_EXECUTABLE): $(CLIENT_OBJECTS)
	$(CC) $(LDFLAGS) $(CLIENT_OBJECTS) -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@

# make the .d files that list what each .c file depends on
%.d: %.c
	$(CC) -MM $< > $@

-include $(SOURCES:.c=.d)

clean:
	rm -f *.o *.d $(SERVER_EXECUTABLE) $(CLIENT_EXECUTABLE)
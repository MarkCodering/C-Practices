CC := gcc
CFLAGS := -Wall -Wextra -pedantic -std=c11
CPPFLAGS := -Iinclude
LDLIBS := -lcurl

TARGET := main
SOURCES := src/main.c src/call_llm.c
HEADERS := include/call_llm.h

.PHONY: all clean clean-all install uninstall

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@ $(LDLIBS)

clean:
	rm -f $(TARGET)

clean-all: clean
	rm -rf *.dSYM

install: $(TARGET)
	install -D $(TARGET) /usr/local/bin/$(TARGET)

uninstall:
	rm -f /usr/local/bin/$(TARGET)
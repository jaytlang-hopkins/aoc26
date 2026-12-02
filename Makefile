SRCS	= $(wildcard *.c)
OBJDIR	= obj
PROGS	= $(SRCS:%.c=$(OBJDIR)/%)
CFLAGS	= -O2 -g -pedantic -Wall -Wextra -Werror
STAMP	= .stamp

ifdef SANITIZE
CFLAGS	+= -fsanitize=address,undefined,leak
endif

.PHONY: all clean stamp
all: stamp $(PROGS)

obj/%: %.c $(OBJDIR) $(STAMP)
	$(CC) $(CFLAGS) -o $@ $<

$(OBJDIR):
	mkdir $@

stamp:
	echo $(CFLAGS) > $(STAMP).new
	cmp -s $(STAMP) $(STAMP).new || cp $(STAMP).new $(STAMP)
	rm $(STAMP).new

clean:
	rm -rf $(OBJDIR)

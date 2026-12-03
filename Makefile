SRCS	= $(wildcard *.c)
OBJDIR	= obj
PROGS	= $(SRCS:%.c=$(OBJDIR)/%)
CFLAGS	= -O2 -g -pedantic -Wall -Wextra -Werror
STAMP	= .stamp

ifdef SANITIZE
CFLAGS	+= -fsanitize=address,undefined
endif

.PHONY: all clean force
all: $(PROGS)

$(OBJDIR)/%: %.c $(STAMP) | $(OBJDIR)
	$(CC) $(CFLAGS) -o $@ $<

$(OBJDIR):
	mkdir $@

$(STAMP): force
	echo $(CC) $(CFLAGS) > $(STAMP).new
	cmp -s $(STAMP) $(STAMP).new || cp $(STAMP).new $(STAMP)
	rm $(STAMP).new

clean:
	rm -rf $(OBJDIR)

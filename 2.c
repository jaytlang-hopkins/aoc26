/*
 * Advent of Code, Day 2
 * (c) Jay Lang, 2026
 */

#include <sys/types.h>

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define CHUNK_SIZE 4096

static size_t freq[6] = { 0 };
static void freq_store(int i) { freq[i]++; }

static size_t freq_emit(void) {
	/*
	 * This is, in effect, identical to the map/map_offset machinery below
	 * However it is elided heavily: we will always hit the wraparound case.
	 */
	int last = 6;
	size_t total = freq[0] * 6; freq[0] = 0;

	for (int i = 5; i > 0; i--) {
		if (freq[i] == 0) continue;

		/* 1. Make the jump */
		total += (size_t)(i - last + 6);
		last = i;

		/* 2. Count the rest */
		total += 6 * --freq[i];
		freq[i] = 0;
	}

	return total;
}


static int interpret(char c) {
	switch (c) {
	case 'r': return 0;
	case 'o': return 1;
	case 'y': return 2;
	case 'g': return 3;
	case 'b': return 4;
	case 'v': return 5;
	default:
		fprintf(stderr, "bad character %c\n", c);
		return -1;
	}
}

static int process_chunk(char *buffer, size_t buffer_size, size_t *sum_inout) {
	/* Shades of the mmap(2) trick, but it's tiny - so why bother? */
	static char map[] = { 6, 1, 2, 3, 4, 5, 6, 1, 2, 3, 4 };
	static int map_offset = 0;

	for (size_t i = 0; i < buffer_size; i++) {
		char advance = 0;
		int index = interpret(buffer[i]);

		if (index < 0) return 0;
		else freq_store(index);

		*sum_inout += advance = (map + map_offset)[index];
		map_offset -= advance;
		if (map_offset < 0) map_offset += 6;

	}

	return 1;
}

static int run(int fd) {
	char chunk[CHUNK_SIZE] = { 0 };
	size_t sum = 0;
	int expect_end = 0;

	for (;;) {
		ssize_t bytes_read = read(fd, chunk, CHUNK_SIZE);
		if (bytes_read < 0) {
			if (errno == EINTR) continue;
			fprintf(stderr, "read chunk: %s\n", strerror(errno));
			return 1;
		}

		if (bytes_read == 0) {
			printf("total distance: %zu\n", sum);
			printf("optimized distance: %zu\n", freq_emit());
			return 0;
		} else if (expect_end) {
			fprintf(stderr, "multiline input detected. get excommunicated\n");
			return 1;
		}

		if (chunk[bytes_read - 1] == '\n') {
			bytes_read--;
			expect_end = 1;
		}

		if (!process_chunk(chunk, bytes_read, &sum)) return 1;
	}
}


int main(int argc, char *argv[]) {
	int fd = STDIN_FILENO, status = 0;

	if (argc > 2) {
		fprintf(stderr, "usage: %s [filename]\n", argv[0] ? argv[0] : "2");
		exit(2);
	} else if (argc == 2) {
		fd = open(argv[1], O_RDONLY | O_CLOEXEC);
		if (fd == -1) {
			fprintf(stderr, "open %s: %s\n", argv[1], strerror(errno));
			exit(1);
		}
	}

	status = run(fd);
	
	(void)close(fd);
	return status;
}

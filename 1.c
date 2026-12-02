/*
 * Advent of Code, Day 1
 * (c) Jay Lang, 2026
 */

#include <sys/types.h>

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CHUNK_SIZE 4096

// 3 digit values from 100-999, inclusive.
static uint16_t aa[900] = { 0 };

static int process_chunk(char *buffer, size_t buffer_size) {
	if (buffer_size % 4 != 0) {
		fprintf(stderr, "bug: chunk of %zu (%% 4 != 0) bytes\n", buffer_size);
		return 0;
	}

	for (size_t lineno = 0; lineno < buffer_size / 4; lineno++) {
		int result = 0;
		char *c = buffer + lineno * 4;

		if (c[3] != '\n') {
			fprintf(stderr, "line %zu longer than 4 chars\n", lineno);
			return 0;
		}

		c[3] = '\0';
		result = atoi(c);
		if (result < 100 || result > 999) {
			fprintf(stderr, "line %zu: bad input %s\n", lineno, c);
			return 0;
		}

		aa[result - 100]++;
	}

	return 1;
}

static ssize_t read_chunk(int fd) {
	char buffer[CHUNK_SIZE] = { 0 };
	ssize_t buffer_size = 0;

	while (buffer_size < CHUNK_SIZE) {
		ssize_t bytes_read = read(fd, buffer + buffer_size, CHUNK_SIZE - buffer_size);

		switch (bytes_read) {
		case -1:
			if (errno == EINTR) continue;
			fprintf(stderr, "read: %s\n", strerror(errno));
			buffer_size = -1;
			/* fallthrough */
		case 0: goto postread;
		default: buffer_size += bytes_read;
		}
	}

postread:
	if (buffer_size <= 0) return buffer_size;
	else if (!process_chunk(buffer, buffer_size)) return -1;
	else return buffer_size;
}

static int p1(uint16_t challenge, uint16_t current) { return challenge > current; }
static int p2(uint16_t challenge, uint16_t current) {
	if (challenge == 0) return 0;
	else if (current == 0) return 1;
	else return challenge < current;
}

static size_t compute_best(int (*cond)(uint16_t, uint16_t)) {
	uint16_t top[6] = { 0 };
	size_t result = 0;

	for (int i = 100; i < 1000; i++) {
		uint16_t i_freq = aa[i - 100];
		int position = -1;

		if (cond(i_freq, top[5])) position = 3;
		if (cond(i_freq, top[3])) {
			position--;
			memcpy(top + 4, top + 2, 2 * sizeof(uint16_t));
		}
		if (cond(i_freq, top[1])) {
			position--;
			memcpy(top + 2, top, 2 * sizeof(uint16_t));
		}

		if (position-- > 0) {
			top[position * 2] = i;
			top[position * 2 + 1] = i_freq;
		}
	}

	for (int i = 0; i < 3; i++) {
		fprintf(stderr, "%s%u", (i == 0) ? "" : " * ", top[i * 2]);
	}
	result = top[0] * top[2] * top[4];
	fprintf(stderr, " = %zu\n", result);
	return result;
}

static int run(int fd) {
	/* phase one: input */
	ssize_t chunk_size = 0;
	size_t result = 0;

	do { chunk_size = read_chunk(fd); } while (chunk_size > 0);
	if (chunk_size < 0) return -1;

	result = compute_best(&p1);
	printf("part one: %zu\n", result);

	result = compute_best(&p2);
	printf("part two: %zu\n", result);
	return 0;
}

int main(int argc, char *argv[]) {
	int fd = STDIN_FILENO, status = 0;

	if (argc > 2) {
		fprintf(stderr, "usage: %s [filename]\n", argv[0] ? argv[0] : "1");
		exit(2);
	} else if (argc == 2) {
		fd = open(argv[1], O_RDONLY | O_CLOEXEC);
		if (fd == -1) {
			fprintf(stderr, "cannot open %s: %s", argv[1], strerror(errno));
			exit(1);
		}
	}

	status = run(fd);
	(void)close(fd);
	return status;
}

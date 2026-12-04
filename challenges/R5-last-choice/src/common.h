#ifndef DOOM_COMMON_H
#define DOOM_COMMON_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* Read one bounded line. A final CR is removed only when followed by LF. */
static int read_candidate(uint8_t out[128], size_t *length) {
    size_t n = 0;
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (n == 128) return 0;
        out[n++] = (uint8_t)c;
    }
    if (ferror(stdin)) return 0;
    if (c == '\n' && n && out[n - 1] == '\r') --n;
    *length = n;
    return 1;
}

static int valid_format(const uint8_t *s, size_t n, size_t payload_length) {
    if (n != payload_length + 6 || memcmp(s, "DOOM{", 5) || s[n - 1] != '}') return 0;
    for (size_t i = 5; i < n - 1; ++i) {
        if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= '0' && s[i] <= '9'))) return 0;
    }
    return 1;
}

static inline uint8_t rol8(uint8_t x, unsigned int n) {
    n &= 7u;
    if (!n) return x;
    return (uint8_t)(((unsigned int)x << n) | ((unsigned int)x >> (8u - n)));
}

static int options(int argc, char **argv, const char *title, int capture) {
    if (argc == 1) return -1;
    if (argc == 2 && !strcmp(argv[1], "--help")) {
        puts(title);
        puts("Linux x86-64; Ubuntu 24.04 or compatible. Offline executable.");
        printf("Usage: %s [--help%s]\n", argv[0], capture ? " | --capture" : "");
        puts("With no option, enter one case-sensitive DOOM{...} flag on standard input.");
        if (capture) puts("--capture displays the captured telemetry record as hexadecimal.");
        return 0;
    }
    fputs("Invalid option. Use --help.\n", stderr);
    return 2;
}

static int run_challenge(int (*check)(const uint8_t *, size_t), const char *success) {
    uint8_t candidate[128];
    size_t n = 0;
    int accepted = read_candidate(candidate, &n) && check(candidate, n);
    puts(accepted ? success : "Request refused.");
    return accepted ? 0 : 1;
}
#endif

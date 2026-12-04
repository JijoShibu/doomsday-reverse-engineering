#include "common.h"
#include "R2_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 24)) return 0;
    uint8_t expected[30];
    memcpy(expected, "DOOM{", 5);
    for (size_t i = 0; i < 8; ++i)
        memcpy(expected + 5 + i * 3, memory.fragments[memory.order[i]], 3);
    expected[29] = '}';
    return memcmp(s, expected, sizeof(expected)) == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Doombot's Broken Memory", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "BLACKSPIRE service route authenticated.");
}

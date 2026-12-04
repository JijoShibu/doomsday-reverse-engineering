#include "common.h"
#include "R1_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    uint8_t mismatch = 0;
    for (size_t i = 0; i < sizeof(encoded); ++i)
        mismatch |= (uint8_t)((s[i] ^ 0x5au) ^ encoded[i]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "Mark I Override", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Maintenance drone override accepted.");
}

#include "common.h"
#include "R4_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    const uint8_t *p = s + 5;
    uint8_t mismatch = 0;
    for (size_t group = 0; group < 4; ++group) {
        size_t j = group * 4;
        for (size_t k = 0; k < 4; ++k) {
            uint8_t value = (uint8_t)(p[j + k] + 2u * p[j + (k + 1) % 4]);
            mismatch |= (uint8_t)(value ^ rules.targets[j + k]);
        }
    }
    for (size_t k = 0; k < 4; ++k)
        mismatch |= (uint8_t)(p[k] ^ p[4 + k] ^ p[8 + k] ^ p[12 + k] ^ rules.cross[k]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Command That Must Be Refused", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "CONSENT safe-recovery command accepted.");
}

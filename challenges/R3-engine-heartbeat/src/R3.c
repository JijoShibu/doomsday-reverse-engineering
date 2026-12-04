#include "common.h"
#include "R3_data.h"

static void encode_record(const uint8_t message[64], uint8_t output[64]) {
    for (size_t i = 0; i < 64; ++i) {
        uint8_t added = (uint8_t)(message[i] + 17u * i + 43u);
        uint8_t rotated = rol8(added, (unsigned int)(i % 7) + 1u);
        output[(13 * i + 7) % 64] = rotated;
    }
}

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    const char prefix[] = "STATUS=INHABITED\nFLAG=";
    uint8_t record[64], output[64];
    memset(record, ' ', sizeof(record));
    memcpy(record, prefix, sizeof(prefix) - 1);
    memcpy(record + sizeof(prefix) - 1, s, n);
    record[sizeof(prefix) - 1 + n] = '\n';
    encode_record(record, output);
    uint8_t mismatch = 0;
    for (size_t i = 0; i < 64; ++i) mismatch |= (uint8_t)(output[i] ^ capture[i]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "--capture")) {
        for (size_t i = 0; i < sizeof(capture); ++i) printf("%02x", (unsigned int)capture[i]);
        putchar('\n');
        return 0;
    }
    int option = options(argc, argv, "The Engine's Heartbeat", 1);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Telemetry verified: the contained realities are inhabited.");
}

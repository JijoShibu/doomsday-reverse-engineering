#include "common.h"
#include "R5_data.h"

static int vm_run(const uint8_t *code, size_t size, const uint8_t *payload, size_t length) {
    uint8_t r[8] = {0};
    size_t pc = 0;
    int equal = 0;
    if (!size || size % 4) return 0;
    for (unsigned int steps = 0; steps < 4096; ++steps) {
        if (pc >= size / 4) return 0;
        const uint8_t *ins = code + pc * 4;
        uint8_t op = ins[0], a = ins[1], b = ins[2], c = ins[3];
        if (c) return 0;
        ++pc;
        switch (op) {
            case 0x11:
                if (a >= 8) return 0;
                r[a] = b; break;
            case 0x27:
                if (a >= 8 || b >= length) return 0;
                r[a] = payload[b]; break;
            case 0x35:
                if (a >= 8 || b >= 8) return 0;
                r[a] = r[b]; break;
            case 0x48:
                if (a >= 8 || b >= 8) return 0;
                r[a] = (uint8_t)(r[a] + r[b]); break;
            case 0x5c:
                if (a >= 8 || b >= 8) return 0;
                r[a] ^= r[b]; break;
            case 0x62:
                if (a >= 8 || b >= 8) return 0;
                r[a] = rol8(r[a], b); break;
            case 0x79:
                if (a >= 8 || b >= 8) return 0;
                equal = r[a] == r[b]; break;
            case 0x83:
            case 0x96: {
                size_t target = (size_t)a | ((size_t)b << 8);
                if (target >= size / 4) return 0;
                if (op == 0x96 || !equal) pc = target;
                break;
            }
            case 0xab:
                if (a > 1 || b) return 0;
                return a == 1;
            default: return 0;
        }
    }
    return 0;
}

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 24)) return 0;
    return vm_run(program, sizeof(program), s + 5, 24);
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Last Choice", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Release authorization accepted. The future is yours to choose.");
}

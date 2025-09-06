/* main.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "memtest.h"

/** Parse size like "1048576", "256K", "4M", "1G" (decimal); returns 0 on error */
static uint64_t parse_size_arg(const char* s) {
    char* end = NULL;
    uint64_t val = strtoull(s, &end, 0);
    if (s == end) return 0;

    if (*end == '\0') return val;
    if ((*end == 'K' || *end == 'k') && end[1] == '\0') return val * 1024ULL;
    if ((*end == 'M' || *end == 'm') && end[1] == '\0') return val * 1024ULL * 1024ULL;
    if ((*end == 'G' || *end == 'g') && end[1] == '\0') return val * 1024ULL * 1024ULL * 1024ULL;
    return 0; /* unsupported suffix */
}

/** Build argv array and call cmd_memtest(-a <addr> -s <size>) */
static int run_memtest_with(void* aligned_ptr, uint32_t size_bytes) {
    char addr_buf[32];
    char size_buf[32];

    /* print uintptr_t in hex (0x...) */
    snprintf(addr_buf, sizeof(addr_buf), "0x%" PRIxPTR, (uintptr_t)aligned_ptr);
    snprintf(size_buf, sizeof(size_buf), "%u", size_bytes);

    char* argv[] = { "memtest", "-a", addr_buf, "-s", size_buf, NULL };
    int argc = 5;

    /* (선택) 난수 초기화를 한 번만 전체 테스트 전에 수행하고 싶다면 여기에 넣어도 됩니다.
       현재 memtest_random() 안에서 srand(time(NULL))을 호출하므로 중복 초기화가 됩니다.
       일관된 랜덤 패턴을 원하면 memtest_random()의 srand를 제거하고, 여기서만 srand를 호출하세요. */
       /* srand((unsigned)time(NULL)); */

    return cmd_memtest(argc, argv);
}

/** Entry point: allocate heap buffer, 8B-align start, call cmd_memtest, free */
int main(int argc, char** argv) {
    /* 기본값: 1 MiB */
    uint64_t req_size = 1024ULL * 1024ULL;

    /* 사용법: ./memtest_app [size]  예) 1048576, 256K, 4M, 1G */
    if (argc >= 2) {
        uint64_t parsed = parse_size_arg(argv[1]);
        if (parsed == 0) {
            fprintf(stderr, "Usage: %s [size_bytes|sizeK|sizeM|sizeG]\n", argv[0]);
            return 1;
        }
        req_size = parsed;
    }

    /* 메모리 확보: 정렬 보정을 위해 +7 */
    const size_t align = 8;                 /* 최대 access 폭=8B 가정 */
    size_t alloc_size = (size_t)req_size + (align - 1);
    void* raw = malloc(alloc_size);
    if (!raw) {
        fprintf(stderr, "malloc(%zu) failed\n", alloc_size);
        return 2;
    }

    /* 8바이트 정렬 주소 계산 */
    uintptr_t raw_addr = (uintptr_t)raw;
    uintptr_t aligned_addr = (raw_addr + (align - 1)) & ~((uintptr_t)(align - 1));
    void* aligned_ptr = (void*)aligned_addr;

    /* 정렬 보정으로 시작 지점이 앞당겨지므로, 실제 유효 크기는 정렬로 깎인 만큼 줄여야 안전 */
    size_t usable = (size_t)req_size - (size_t)(aligned_addr - raw_addr);
    if (usable > req_size) usable = 0; /* overflow safety, practically won’t happen */
    if (usable == 0) {
        fprintf(stderr, "alignment adjustment left no usable bytes\n");
        free(raw);
        return 3;
    }

    /* cmd_memtest는 size 바이트 만큼을 8/16/32/64비트로 나눠 접근합니다.
       size가 2/4/8의 배수가 아니어도 내부에서 count = size/width 로 안전하게 처리됨. */
    int rc = run_memtest_with(aligned_ptr, (uint32_t)usable);

    free(raw);
    return (rc == 0) ? 0 : 4;
}


#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>  /* rand(), srand() */
#include <time.h>    /* time() */
#include "memtest.h"

// utility
static inline const char* width_name_u32(uint32_t access) {
    switch (access) {
    case 1: return "8-bit";
    case 2: return "16-bit";
    case 4: return "32-bit";
    case 8: return "64-bit";
    default: return "unknown";
    }
}
static inline int addr_hex_width(void) { return (int)(sizeof(uintptr_t) * 2); }

// test 
int32_t memtest_all0(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: {
        volatile uint8_t* ptr = (volatile uint8_t*)addr;
        for (i = 0; i < size; i++) ptr[i] = 0x00;
        for (i = 0; i < size; i++) {
            uint8_t r = ptr[i];
            if (r != 0x00) {
                failed = 1;
                printf("[%s, all0]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0x00, r);
            }
        }
        break;
    }
    case 2: {
        volatile uint16_t* ptr = (volatile uint16_t*)addr; count = size / 2;
        for (i = 0; i < count; i++) ptr[i] = 0x0000;
        for (i = 0; i < count; i++) {
            uint16_t r = ptr[i];
            if (r != 0x0000) {
                failed = 1;
                printf("[%s, all0]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0x0000, r);
            }
        }
        break;
    }
    case 4: {
        volatile uint32_t* ptr = (volatile uint32_t*)addr; count = size / 4;
        for (i = 0; i < count; i++) ptr[i] = 0x00000000UL;
        for (i = 0; i < count; i++) {
            uint32_t r = ptr[i];
            if (r != 0x00000000UL) {
                failed = 1;
                printf("[%s, all0]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long)0x00000000UL, (unsigned long)r);
            }
        }
        break;
    }
    case 8: {
        volatile uint64_t* ptr = (volatile uint64_t*)addr; count = size / 8;
        for (i = 0; i < count; i++) ptr[i] = 0x0000000000000000ULL;
        for (i = 0; i < count; i++) {
            uint64_t r = ptr[i];
            if (r != 0x0000000000000000ULL) {
                failed = 1;
                printf("[%s, all0]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)0x0000000000000000ULL,
                    (unsigned long long)r);
            }
        }
        break;
    }
    default:
        return -1;
    }

    return failed ? -1 : 0;
}

int32_t memtest_all1(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: {
        volatile uint8_t* ptr = (volatile uint8_t*)addr;
        for (i = 0; i < size; i++) ptr[i] = 0xFF;
        for (i = 0; i < size; i++) {
            uint8_t r = ptr[i];
            if (r != 0xFF) {
                failed = 1;
                printf("[%s, all1]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0xFF, r);
            }
        }
        break;
    }
    case 2: {
        volatile uint16_t* ptr = (volatile uint16_t*)addr; count = size / 2;
        for (i = 0; i < count; i++) ptr[i] = 0xFFFF;
        for (i = 0; i < count; i++) {
            uint16_t r = ptr[i];
            if (r != 0xFFFF) {
                failed = 1;
                printf("[%s, all1]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0xFFFF, r);
            }
        }
        break;
    }
    case 4: {
        volatile uint32_t* ptr = (volatile uint32_t*)addr; count = size / 4;
        for (i = 0; i < count; i++) ptr[i] = 0xFFFFFFFFUL;
        for (i = 0; i < count; i++) {
            uint32_t r = ptr[i];
            if (r != 0xFFFFFFFFUL) {
                failed = 1;
                printf("[%s, all1]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long)0xFFFFFFFFUL, (unsigned long)r);
            }
        }
        break;
    }
    case 8: {
        volatile uint64_t* ptr = (volatile uint64_t*)addr; count = size / 8;
        for (i = 0; i < count; i++) ptr[i] = 0xFFFFFFFFFFFFFFFFULL;
        for (i = 0; i < count; i++) {
            uint64_t r = ptr[i];
            if (r != 0xFFFFFFFFFFFFFFFFULL) {
                failed = 1;
                printf("[%s, all1]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)0xFFFFFFFFFFFFFFFFULL,
                    (unsigned long long)r);
            }
        }
        break;
    }
    default:
        return -1;
    }
    return failed ? -1 : 0;
}

int32_t memtest_allAA(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: {
        volatile uint8_t* ptr = (volatile uint8_t*)addr;
        for (i = 0; i < size; i++) ptr[i] = 0xAA;
        for (i = 0; i < size; i++) {
            uint8_t r = ptr[i];
            if (r != 0xAA) {
                failed = 1;
                printf("[%s, allAA]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0xAA, r);
            }
        }
        break;
    }
    case 2: {
        volatile uint16_t* ptr = (volatile uint16_t*)addr; count = size / 2;
        for (i = 0; i < count; i++) ptr[i] = 0xAAAA;
        for (i = 0; i < count; i++) {
            uint16_t r = ptr[i];
            if (r != 0xAAAA) {
                failed = 1;
                printf("[%s, allAA]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0xAAAA, r);
            }
        }
        break;
    }
    case 4: {
        volatile uint32_t* ptr = (volatile uint32_t*)addr; count = size / 4;
        for (i = 0; i < count; i++) ptr[i] = 0xAAAAAAAAUL;
        for (i = 0; i < count; i++) {
            uint32_t r = ptr[i];
            if (r != 0xAAAAAAAAUL) {
                failed = 1;
                printf("[%s, allAA]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long)0xAAAAAAAAUL, (unsigned long)r);
            }
        }
        break;
    }
    case 8: {
        volatile uint64_t* ptr = (volatile uint64_t*)addr; count = size / 8;
        for (i = 0; i < count; i++) ptr[i] = 0xAAAAAAAAAAAAAAAAULL;
        for (i = 0; i < count; i++) {
            uint64_t r = ptr[i];
            if (r != 0xAAAAAAAAAAAAAAAAULL) {
                failed = 1;
                printf("[%s, allAA]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)0xAAAAAAAAAAAAAAAAULL,
                    (unsigned long long)r);
            }
        }
        break;
    }
    default:
        return -1;
    }
    return failed ? -1 : 0;
}

int32_t memtest_all55(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: {
        uint8_t* ptr = (uint8_t*)addr;
        for (i = 0; i < size; i++) ptr[i] = 0x55;
        for (i = 0; i < size; i++) {
            uint8_t r = ptr[i];
            if (r != 0x55) {
                failed = 1;
                printf("[%s, all55]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0x55, r);
            }
        }
        break;
    }
    case 2: {
        uint16_t* ptr = (uint16_t*)addr; count = size / 2;
        for (i = 0; i < count; i++) ptr[i] = 0x5555;
        for (i = 0; i < count; i++) {
            uint16_t r = ptr[i];
            if (r != 0x5555) {
                failed = 1;
                printf("[%s, all55]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], 0x5555, r);
            }
        }
        break;
    }
    case 4: {
        uint32_t* ptr = (uint32_t*)addr; count = size / 4;
        for (i = 0; i < count; i++) ptr[i] = 0x55555555UL;
        for (i = 0; i < count; i++) {
            uint32_t r = ptr[i];
            if (r != 0x55555555UL) {
                failed = 1;
                printf("[%s, all55]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long)0x55555555UL, (unsigned long)r);
            }
        }
        break;
    }
    case 8: {
        uint64_t* ptr = (uint64_t*)addr; count = size / 8;
        for (i = 0; i < count; i++) ptr[i] = 0x5555555555555555ULL;
        for (i = 0; i < count; i++) {
            uint64_t r = ptr[i];
            if (r != 0x5555555555555555ULL) {
                failed = 1;
                printf("[%s, all55]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)0x5555555555555555ULL,
                    (unsigned long long)r);
            }
        }
        break;
    }
    default:
        return -1;
    }
    return failed ? -1 : 0;
}

int32_t memtest_random(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    /* 난수 초기화 (원한다면 외부에서 고정 시드 관리 가능) */
    srand((unsigned)time(NULL));

    switch (access)
    {
    case 1: { /* 8-bit */
        uint8_t* ptr = (uint8_t*)addr;
        uint8_t* pattern = (uint8_t*)malloc(size);
        if (!pattern) return -2;

        for (i = 0; i < size; i++) pattern[i] = (uint8_t)(rand() & 0xFF);
        for (i = 0; i < size; i++) ptr[i] = pattern[i];

        for (i = 0; i < size; i++) {
            uint8_t r = ptr[i], w = pattern[i];
            if (r != w) {
                failed = 1;
                printf("[%s, random]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
            }
        }
        free(pattern);
        break;
    }
    case 2: { /* 16-bit */
        uint16_t* ptr = (uint16_t*)addr;
        count = size / 2;
        uint16_t* pattern = (uint16_t*)malloc(count * sizeof(uint16_t));
        if (!pattern) return -2;

        for (i = 0; i < count; i++) pattern[i] = (uint16_t)(rand() & 0xFFFF);
        for (i = 0; i < count; i++) ptr[i] = pattern[i];

        for (i = 0; i < count; i++) {
            uint16_t r = ptr[i], w = pattern[i];
            if (r != w) {
                failed = 1;
                printf("[%s, random]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
            }
        }
        free(pattern);
        break;
    }
    case 4: { /* 32-bit */
        uint32_t* ptr = (uint32_t*)addr;
        count = size / 4;
        uint32_t* pattern = (uint32_t*)malloc(count * sizeof(uint32_t));
        if (!pattern) return -2;

        for (i = 0; i < count; i++) pattern[i] = (uint32_t)rand();
        for (i = 0; i < count; i++) ptr[i] = pattern[i];

        for (i = 0; i < count; i++) {
            uint32_t r = ptr[i], w = pattern[i];
            if (r != w) {
                failed = 1;
                printf("[%s, random]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long)w, (unsigned long)r);
            }
        }
        free(pattern);
        break;
    }
    case 8: { /* 64-bit */
        uint64_t* ptr = (uint64_t*)addr;
        count = size / 8;
        uint64_t* pattern = (uint64_t*)malloc(count * sizeof(uint64_t));
        if (!pattern) return -2;

        for (i = 0; i < count; i++)
            pattern[i] = ((uint64_t)rand() << 32) | (uint64_t)rand();
        for (i = 0; i < count; i++) ptr[i] = pattern[i];

        for (i = 0; i < count; i++) {
            uint64_t r = ptr[i], w = pattern[i];
            if (r != w) {
                failed = 1;
                printf("[%s, random]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)w, (unsigned long long)r);
            }
        }
        free(pattern);
        break;
    }
    default:
        return -1;
    }

    return failed ? -1 : 0;
}

int32_t memtest_walking1(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, bit, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: { /* 8-bit */
        uint8_t* ptr = (uint8_t*)addr;
        for (bit = 0; bit < 8; bit++) {
            uint8_t w = (uint8_t)(1U << bit);
            for (i = 0; i < size; i++) ptr[i] = w;
            for (i = 0; i < size; i++) {
                uint8_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking1]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
                }
            }
        }
        break;
    }
    case 2: { /* 16-bit */
        uint16_t* ptr = (uint16_t*)addr; count = size / 2;
        for (bit = 0; bit < 16; bit++) {
            uint16_t w = (uint16_t)(1U << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint16_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking1]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
                }
            }
        }
        break;
    }
    case 4: { /* 32-bit */
        uint32_t* ptr = (uint32_t*)addr; count = size / 4;
        for (bit = 0; bit < 32; bit++) {
            uint32_t w = (uint32_t)(1UL << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint32_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking1]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                        (unsigned long)w, (unsigned long)r);
                }
            }
        }
        break;
    }
    case 8: { /* 64-bit */
        uint64_t* ptr = (uint64_t*)addr; count = size / 8;
        for (bit = 0; bit < 64; bit++) {
            uint64_t w = (uint64_t)(1ULL << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint64_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking1]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                        (unsigned long long)w, (unsigned long long)r);
                }
            }
        }
        break;
    }
    default:
        return -1;
    }

    return failed ? -1 : 0;
}

int32_t memtest_walking0(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, bit, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: { /* 8-bit */
        volatile uint8_t* ptr = (volatile uint8_t*)addr;
        for (bit = 0; bit < 8; bit++) {
            uint8_t w = (uint8_t)~(uint8_t)(1U << bit);
            for (i = 0; i < size; i++) ptr[i] = w;
            for (i = 0; i < size; i++) {
                uint8_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking0]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
                }
            }
        }
        break;
    }
    case 2: { /* 16-bit */
        volatile uint16_t* ptr = (volatile uint16_t*)addr; count = size / 2;
        for (bit = 0; bit < 16; bit++) {
            uint16_t w = (uint16_t)~(uint16_t)(1U << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint16_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking0]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
                }
            }
        }
        break;
    }
    case 4: { /* 32-bit */
        volatile uint32_t* ptr = (volatile uint32_t*)addr; count = size / 4;
        for (bit = 0; bit < 32; bit++) {
            uint32_t w = (uint32_t)~(uint32_t)(1UL << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint32_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking0]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                        (unsigned long)w, (unsigned long)r);
                }
            }
        }
        break;
    }
    case 8: { /* 64-bit */
        volatile uint64_t* ptr = (volatile uint64_t*)addr; count = size / 8;
        for (bit = 0; bit < 64; bit++) {
            uint64_t w = (uint64_t)~(uint64_t)(1ULL << bit);
            for (i = 0; i < count; i++) ptr[i] = w;
            for (i = 0; i < count; i++) {
                uint64_t r = ptr[i];
                if (r != w) {
                    failed = 1;
                    printf("[%s, walking0]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                        wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                        (unsigned long long)w, (unsigned long long)r);
                }
            }
        }
        break;
    }
    default:
        return -1;
    }

    return failed ? -1 : 0;
}

int32_t memtest_address_as_data(uintptr_t addr, uint32_t size, uint32_t access)
{
    uint32_t i, count;
    int failed = 0;
    const char* wn = width_name_u32(access);
    const int ahex = addr_hex_width();

    switch (access)
    {
    case 1: { /* 8-bit */
        volatile uint8_t* ptr = (volatile uint8_t*)addr;
        for (i = 0; i < size; i++)
            ptr[i] = (uint8_t)(uintptr_t)&ptr[i];

        for (i = 0; i < size; i++) {
            uint8_t w = (uint8_t)(uintptr_t)&ptr[i];
            uint8_t r = ptr[i];
            if (r != w) {
                failed = 1;
                printf("[%s, addr_as_data]  A 0x%0*llX  |  W: 0x%02X  |  R: 0x%02X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
            }
        }
        break;
    }
    case 2: { /* 16-bit */
        volatile uint16_t* ptr = (volatile uint16_t*)addr; count = size / 2;
        for (i = 0; i < count; i++)
            ptr[i] = (uint16_t)(uintptr_t)&ptr[i];

        for (i = 0; i < count; i++) {
            uint16_t w = (uint16_t)(uintptr_t)&ptr[i];
            uint16_t r = ptr[i];
            if (r != w) {
                failed = 1;
                printf("[%s, addr_as_data]  A 0x%0*llX  |  W: 0x%04X  |  R: 0x%04X\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i], w, r);
            }
        }
        break;
    }
    case 4: { /* 32-bit */
        volatile uint32_t* ptr = (volatile uint32_t*)addr; count = size / 4;
        for (i = 0; i < count; i++)
            ptr[i] = (uint32_t)(uintptr_t)&ptr[i];

        for (i = 0; i < count; i++) {
            uint32_t w = (uint32_t)(uintptr_t)&ptr[i];
            uint32_t r = ptr[i];
            if (r != w) {
                failed = 1;
                printf("[%s, addr_as_data]  A 0x%0*llX  |  W: 0x%08lX  |  R: 0x%08lX\n",
                    wn, ahex, (unsigned long)w, (unsigned long)r);
            }
        }
        break;
    }
    case 8: { /* 64-bit */
        volatile uint64_t* ptr = (volatile uint64_t*)addr; count = size / 8;
        for (i = 0; i < count; i++)
            ptr[i] = (uint64_t)(uintptr_t)&ptr[i];

        for (i = 0; i < count; i++) {
            uint64_t w = (uint64_t)(uintptr_t)&ptr[i];
            uint64_t r = ptr[i];
            if (r != w) {
                failed = 1;
                printf("[%s, addr_as_data]  A 0x%0*llX  |  W: 0x%016llX  |  R: 0x%016llX\n",
                    wn, ahex, (unsigned long long)(uintptr_t) & ptr[i],
                    (unsigned long long)w, (unsigned long long)r);
            }
        }
        break;
    }
    default:
        return -1; /* Unsupported access size */
    }

    return failed ? -1 : 0;
}

// cmd
int32_t cmd_memtest(int argc, char** argv)
{
    uintptr_t addr = 0;
    uint32_t size = 0;
    uint32_t widths[] = { 1, 2, 4, 8 };
    const char* width_names[] = { "8-bit", "16-bit", "32-bit", "64-bit" };
    int i;

    /* 옵션 파싱 */
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-a") == 0 && (i + 1) < argc) {
            addr = (uintptr_t)strtoull(argv[++i], NULL, 0);
        }
        else if (strcmp(argv[i], "-s") == 0 && (i + 1) < argc) {
            size = (uint32_t)strtoul(argv[++i], NULL, 0);
        }
        else {
            printf("Unknown option: %s\n", argv[i]);
            return -1;
        }
    }

    /* 필수 인자 확인 */
    if (addr == 0 || size == 0) {
        printf("Usage: memtest -a <start_addr> -s <size>\n");
        return -1;
    }

    /* 테스트 시작 헤더 */
    printf("=== Memory Test Start ===\n\n");
    printf("Project  : %s\n", PROJECT_NAME);
    printf("Platform : %s\n", PLATFORM_NAME);
    printf("Address  : 0x%llX\n", (unsigned long long)addr);
    printf("Size     : %u bytes\n", size);
    printf("\n");

    /* 폭별 순차 테스트 */
    for (int w = 0; w < 4; w++) {
        int fail = 0;

        if (memtest_all0(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_all1(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_allAA(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_all55(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_random(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_walking1(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_walking0(addr, size, widths[w]) != 0) fail = 1;
        if (memtest_address_as_data(addr, size, widths[w]) != 0) fail = 1;

        printf("%-6s test : %s\n", width_names[w], fail ? "FAIL" : "PASS");
    }

    printf("\n=== Memory Test End ===\n");
    return 0;
}

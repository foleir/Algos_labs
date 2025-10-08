#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#include "lab8.h"

void test_convert_to_dec(void) {
    printf("=== Testing convert_to_dec ===\n");

    long long res;

    res = convert_to_dec("101", 2);
    printf("convert_to_dec(\"101\", 2) = %lld (expected 5)\n", res);
    assert(res == 5);

    res = convert_to_dec("-1A", 16);
    printf("convert_to_dec(\"-1A\", 16) = %lld (expected -26)\n", res);
    assert(res == -26);

    res = convert_to_dec("Z", 36);
    printf("convert_to_dec(\"Z\", 36) = %lld (expected 35)\n", res);
    assert(res == 35);

    res = convert_to_dec("123", 5);
    printf("convert_to_dec(\"123\", 5) = %lld (expected 38)\n", res);
    assert(res == 38);

    res = convert_to_dec("2", 2);
    printf("convert_to_dec(\"2\", 2) = %lld (expected 0, invalid digit)\n", res);
    assert(res == 0);

    res = convert_to_dec("G", 10);
    printf("convert_to_dec(\"G\", 10) = %lld (expected 0, invalid digit)\n", res);
    assert(res == 0);

    res = convert_to_dec("1", 1);
    printf("convert_to_dec(\"1\", 1) = %lld (expected -1, base out of range)\n", res);
    assert(res == -1);

    printf("=== convert_to_dec passed ===\n\n");
}

void test_convert_from_dec(void) {
    printf("=== Testing convert_from_dec ===\n");

    char buf[70];

    convert_from_dec(255, 16, buf, sizeof(buf));
    printf("convert_from_dec(255, 16) = %s (expected FF)\n", buf);
    assert(strcmp(buf, "FF") == 0);

    convert_from_dec(-42, 10, buf, sizeof(buf));
    printf("convert_from_dec(-42, 10) = %s (expected -42)\n", buf);
    assert(strcmp(buf, "-42") == 0);

    convert_from_dec(35, 36, buf, sizeof(buf));
    printf("convert_from_dec(35, 36) = %s (expected Z)\n", buf);
    assert(strcmp(buf, "Z") == 0);

    convert_from_dec(0, 2, buf, sizeof(buf));
    printf("convert_from_dec(0, 2) = %s (expected 0)\n", buf);
    assert(strcmp(buf, "0") == 0);

    printf("=== convert_from_dec passed ===\n\n");
}

int main(void) {
    test_convert_to_dec();
    test_convert_from_dec();
    printf("All unit tests passed!\n");
    return 0;
}
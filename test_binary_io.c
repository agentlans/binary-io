/**
 * @file test_binary_io.c
 * @brief Comprehensive test suite for binary I/O library
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "buffer_io.h"
#include "endianness.h"

#define TEST_BUFFER_SIZE 1024
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RED   "\x1b[31m"
#define ANSI_COLOR_RESET "\x1b[0m"

static int tests_passed = 0;
static int tests_failed = 0;

void report_test(const char* test_name, int passed) {
    if (passed) {
        printf(ANSI_COLOR_GREEN "[PASS]" ANSI_COLOR_RESET " %s\n", test_name);
        tests_passed++;
    } else {
        printf(ANSI_COLOR_RED "[FAIL]" ANSI_COLOR_RESET " %s\n", test_name);
        tests_failed++;
    }
}

/* Test buffer_read function */
void test_buffer_read(void) {
    FILE* fp;
    uint8_t buffer[TEST_BUFFER_SIZE];
    size_t bytes_read;
    int result;
    
    /* Create test file */
    fp = fopen("test_read.bin", "wb");
    assert(fp != NULL);
    const char* test_data = "Hello, World!";
    fwrite(test_data, 1, strlen(test_data), fp);
    fclose(fp);
    
    /* Test normal read */
    fp = fopen("test_read.bin", "rb");
    assert(fp != NULL);
    result = buffer_read(fp, buffer, strlen(test_data), &bytes_read);
    report_test("buffer_read: normal read", 
                result == BUFFER_SUCCESS && bytes_read == strlen(test_data) &&
                memcmp(buffer, test_data, strlen(test_data)) == 0);
    
    /* Test EOF condition */
    result = buffer_read(fp, buffer, 100, &bytes_read);
    report_test("buffer_read: EOF detection", result == BUFFER_EOF && bytes_read == 0);
    fclose(fp);
    
    /* Test NULL parameter validation */
    result = buffer_read(NULL, buffer, 10, &bytes_read);
    report_test("buffer_read: NULL file pointer", result == BUFFER_ERROR);
    
    fp = fopen("test_read.bin", "rb");
    result = buffer_read(fp, NULL, 10, &bytes_read);
    report_test("buffer_read: NULL buffer", result == BUFFER_ERROR);
    
    result = buffer_read(fp, buffer, 10, NULL);
    report_test("buffer_read: NULL bytes_read", result == BUFFER_ERROR);
    fclose(fp);
    
    remove("test_read.bin");
}

/* Test buffer_write function */
void test_buffer_write(void) {
    FILE* fp;
    uint8_t buffer[TEST_BUFFER_SIZE];
    size_t bytes_written;
    int result;
    
    const char* test_data = "Test Write Data";
    size_t data_len = strlen(test_data);
    
    /* Test normal write */
    fp = fopen("test_write.bin", "wb");
    assert(fp != NULL);
    result = buffer_write(fp, (const uint8_t*)test_data, data_len, &bytes_written);
    report_test("buffer_write: normal write", 
                result == BUFFER_SUCCESS && bytes_written == data_len);
    fclose(fp);
    
    /* Verify written data */
    fp = fopen("test_write.bin", "rb");
    assert(fp != NULL);
    size_t read_size = fread(buffer, 1, data_len, fp);
    report_test("buffer_write: data integrity", 
                read_size == data_len && memcmp(buffer, test_data, data_len) == 0);
    fclose(fp);
    
    /* Test NULL parameter validation */
    result = buffer_write(NULL, (const uint8_t*)test_data, data_len, &bytes_written);
    report_test("buffer_write: NULL file pointer", result == BUFFER_ERROR);
    
    fp = fopen("test_write.bin", "wb");
    result = buffer_write(fp, NULL, data_len, &bytes_written);
    report_test("buffer_write: NULL buffer", result == BUFFER_ERROR);
    
    result = buffer_write(fp, (const uint8_t*)test_data, 0, &bytes_written);
    report_test("buffer_write: zero size", result == BUFFER_ERROR);
    fclose(fp);
    
    remove("test_write.bin");
}

/* Test endianness detection */
void test_get_host_endianness(void) {
    endian_t endian = get_host_endianness();
    report_test("get_host_endianness: valid detection", 
                endian == ENDIAN_LITTLE || endian == ENDIAN_BIG);
    
    /* Test caching - should return same value */
    endian_t endian2 = get_host_endianness();
    report_test("get_host_endianness: cached result", endian == endian2);
}

/* Test byte swapping */
void test_swap_endianness(void) {
    /* Test 16-bit swap */
    uint16_t val16 = 0x1234;
    uint16_t expected16 = 0x3412;
    swap_endianness(&val16, sizeof(val16));
    report_test("swap_endianness: 16-bit swap", val16 == expected16);
    
    /* Test 32-bit swap */
    uint32_t val32 = 0x12345678;
    uint32_t expected32 = 0x78563412;
    swap_endianness(&val32, sizeof(val32));
    report_test("swap_endianness: 32-bit swap", val32 == expected32);
    
    /* Test 64-bit swap */
    uint64_t val64 = 0x123456789ABCDEF0ULL;
    uint64_t expected64 = 0xF0DEBC9A78563412ULL;
    swap_endianness(&val64, sizeof(val64));
    report_test("swap_endianness: 64-bit swap", val64 == expected64);
    
    /* Test NULL safety */
    swap_endianness(NULL, 10);
    report_test("swap_endianness: NULL pointer safety", 1);
    
    /* Test zero size safety */
    uint32_t val = 0x12345678;
    swap_endianness(&val, 0);
    report_test("swap_endianness: zero size safety", val == 0x12345678);
}

/* Test endianness conversion */
void test_convert_endianness(void) {
    uint32_t val = 0x12345678;
    uint32_t original = val;
    
    /* Test little to big conversion */
    convert_endianness(&val, sizeof(val), ENDIAN_LITTLE, ENDIAN_BIG);
    report_test("convert_endianness: little to big", val == 0x78563412);
    
    /* Test big to little conversion */
    convert_endianness(&val, sizeof(val), ENDIAN_BIG, ENDIAN_LITTLE);
    report_test("convert_endianness: big to little", val == original);
    
    /* Test no-op when same endianness */
    val = original;
    convert_endianness(&val, sizeof(val), ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("convert_endianness: same endianness no-op", val == original);
    
    /* Test UNKNOWN endianness no-op */
    val = original;
    convert_endianness(&val, sizeof(val), ENDIAN_UNKNOWN, ENDIAN_BIG);
    report_test("convert_endianness: UNKNOWN source no-op", val == original);
    
    /* Test NULL safety */
    convert_endianness(NULL, sizeof(val), ENDIAN_LITTLE, ENDIAN_BIG);
    report_test("convert_endianness: NULL pointer safety", 1);
}

/* Test copy_bytes function */
void test_copy_bytes(void) {
    uint8_t source[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    uint8_t dest[8];
    size_t offset = 0;
    int result;
    
    /* Test normal copy */
    result = copy_bytes(source, &offset, 4, dest, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: normal copy", 
                result == 1 && offset == 4 &&
                memcmp(dest, source, 4) == 0);
    
    /* Test sequential copies */
    result = copy_bytes(source, &offset, 4, dest + 4, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: sequential copy", 
                result == 1 && offset == 8 &&
                memcmp(dest + 4, source + 4, 4) == 0);
    
    /* Test with endianness conversion */
    uint32_t src_val = 0x12345678;
    uint32_t dst_val;
    offset = 0;
    result = copy_bytes(&src_val, &offset, sizeof(src_val), &dst_val, 
                       ENDIAN_LITTLE, ENDIAN_BIG);
    report_test("copy_bytes: with endianness conversion", 
                result == 1 && dst_val == 0x78563412);
    
    /* Test NULL parameter validation */
    offset = 0;
    result = copy_bytes(NULL, &offset, 4, dest, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: NULL source", result == 0);
    
    result = copy_bytes(source, NULL, 4, dest, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: NULL offset", result == 0);
    
    result = copy_bytes(source, &offset, 4, NULL, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: NULL destination", result == 0);
    
    result = copy_bytes(source, &offset, 0, dest, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: zero size", result == 0);
    
    /* Test overflow protection */
    offset = SIZE_MAX;
    result = copy_bytes(source, &offset, 1, dest, ENDIAN_LITTLE, ENDIAN_LITTLE);
    report_test("copy_bytes: overflow protection", result == 0);
}

int main(void) {
    printf("\n=== Binary I/O Library Test Suite ===\n\n");
    
    printf("Testing buffer_io functions...\n");
    test_buffer_read();
    test_buffer_write();
    
    printf("\nTesting endianness functions...\n");
    test_get_host_endianness();
    test_swap_endianness();
    test_convert_endianness();
    test_copy_bytes();
    
    printf("\n=== Test Summary ===\n");
    printf(ANSI_COLOR_GREEN "Passed: %d" ANSI_COLOR_RESET "\n", tests_passed);
    if (tests_failed > 0) {
        printf(ANSI_COLOR_RED "Failed: %d" ANSI_COLOR_RESET "\n", tests_failed);
    }
    printf("Total:  %d\n\n", tests_passed + tests_failed);
    
    return tests_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

/**
 * @file endianness.c
 * @brief Implementation of endianness detection and conversion utilities
 */

#include "endianness.h"
#include <string.h>
#include <stdatomic.h>

/* Atomic variable to cache host endianness (thread-safe) */
static atomic_int host_endian_atomic = ATOMIC_VAR_INIT(ENDIAN_UNKNOWN);

endian_t get_host_endianness(void) {
    /* Check if endianness has already been detected */
    int cached = atomic_load(&host_endian_atomic);
    if (cached != ENDIAN_UNKNOWN) {
        return (endian_t)cached;
    }
    
    /* Atomic compare-exchange to ensure only one thread performs detection */
    int expected = ENDIAN_UNKNOWN;
    if (atomic_compare_exchange_strong(&host_endian_atomic, &expected, ENDIAN_UNKNOWN)) {
        /* Detect endianness by examining byte order of 0x0102 */
        uint16_t test = 0x0102;
        uint8_t first_byte = ((uint8_t*)&test)[0];
        
        /* If first byte is 0x02, we're little-endian; otherwise big-endian */
        endian_t detected = (first_byte == 0x02) ? ENDIAN_LITTLE : ENDIAN_BIG;
        
        /* Store the detected endianness atomically */
        atomic_store(&host_endian_atomic, detected);
        return detected;
    }
    
    /* Another thread completed detection while we were waiting */
    return (endian_t)atomic_load(&host_endian_atomic);
}

void swap_endianness(void* data, size_t size) {
    if (data == NULL || size == 0) {
        return;
    }
    
    uint8_t* bytes = (uint8_t*)data;
    size_t i = 0;
    
    /* Process 64-bit chunks first for maximum efficiency */
    for (; i + 8 <= size; i += 8) {
        uint64_t* val64 = (uint64_t*)(bytes + i);
        *val64 = __builtin_bswap64(*val64);
    }
    
    /* Process remaining 32-bit chunk if present */
    if (i + 4 <= size) {
        uint32_t* val32 = (uint32_t*)(bytes + i);
        *val32 = __builtin_bswap32(*val32);
        i += 4;
    }
    
    /* Process remaining 16-bit chunk if present */
    if (i + 2 <= size) {
        uint16_t* val16 = (uint16_t*)(bytes + i);
        *val16 = __builtin_bswap16(*val16);
    }
    
    /* Note: Any remaining single byte is already in correct order */
}

void convert_endianness(void* data, size_t size, 
                       endian_t src_endian, endian_t dst_endian) {
    /* Validate parameters and check if conversion is needed */
    if (data == NULL || size == 0 || 
        src_endian == ENDIAN_UNKNOWN || dst_endian == ENDIAN_UNKNOWN ||
        src_endian == dst_endian) {
        return;
    }
    
    /* Swap bytes only when converting between different endianness */
    if ((src_endian == ENDIAN_LITTLE && dst_endian == ENDIAN_BIG) ||
        (src_endian == ENDIAN_BIG && dst_endian == ENDIAN_LITTLE)) {
        swap_endianness(data, size);
    }
}

int copy_bytes(const void* data, size_t* start, size_t size, 
               void* output, 
               endian_t data_endianness, endian_t output_endianness) {
    /* Validate all required parameters */
    if (data == NULL || start == NULL || output == NULL || size == 0) {
        return 0;
    }
    
    /* Check for offset overflow */
    if (SIZE_MAX - *start < size) {
        return 0;
    }
    
    /* Calculate source pointer */
    const uint8_t* src_ptr = ((const uint8_t*)data) + *start;
    
    /* Copy raw bytes to destination */
    memmove(output, src_ptr, size);
    
    /* Resolve endianness (use host endianness if ENDIAN_UNKNOWN) */
    endian_t src_endian = (data_endianness == ENDIAN_UNKNOWN) ? 
                          get_host_endianness() : data_endianness;
    endian_t dst_endian = (output_endianness == ENDIAN_UNKNOWN) ? 
                          get_host_endianness() : output_endianness;
    
    /* Convert endianness in-place if needed */
    convert_endianness(output, size, src_endian, dst_endian);
    
    /* Advance offset on success */
    *start += size;
    return 1;
}

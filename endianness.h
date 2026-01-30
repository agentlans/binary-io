/**
 * @file endianness.h
 * @brief Endianness detection and conversion utilities
 * 
 * Provides comprehensive byte order handling including host endianness detection,
 * byte swapping, and conversion between different endianness formats.
 * Thread-safe with atomic detection caching.
 */

#ifndef ENDIANNESS_H
#define ENDIANNESS_H

#include <stdint.h>
#include <stddef.h>

/**
 * @brief Endianness type enumeration
 */
typedef enum {
    ENDIAN_UNKNOWN = 0,  /**< Undefined endianness (before detection) */
    ENDIAN_LITTLE,       /**< Little-endian (LSB first, e.g., x86/x64) */
    ENDIAN_BIG           /**< Big-endian (MSB first, e.g., network order) */
} endian_t;

/**
 * @brief Returns the host system's endianness (thread-safe).
 * 
 * Detects endianness by examining byte order of a known 16-bit value (0x0102).
 * Result is cached atomically for subsequent calls, making this function very
 * efficient after the first invocation.
 * 
 * @return ENDIAN_LITTLE on little-endian systems (most x86/x64/ARM),
 *         ENDIAN_BIG on big-endian systems (some embedded/network processors),
 *         ENDIAN_UNKNOWN if detection fails (should never occur in practice)
 */
endian_t get_host_endianness(void);

/**
 * @brief Swaps byte order of multi-byte integer values in-place.
 * 
 * Efficiently reverses byte order for aligned 16/32/64-bit integers.
 * Processes data in largest possible chunks (64-bit, then 32-bit, then 16-bit).
 * Safe to call with size=0 (no-op).
 * 
 * @param data Pointer to data to swap (must be suitably aligned for chunk size)
 * @param size Total size in bytes to swap
 * 
 * @note For best performance, ensure data is properly aligned for the size:
 *       - 16-bit swaps require 2-byte alignment
 *       - 32-bit swaps require 4-byte alignment  
 *       - 64-bit swaps require 8-byte alignment
 */
void swap_endianness(void* data, size_t size);

/**
 * @brief Converts endianness of data between specified formats (in-place).
 * 
 * Performs byte order conversion when source and destination endianness differ.
 * No operation performed if endianness values match or are invalid.
 * Safe to call with size=0 or NULL data (no-op).
 * 
 * @param data Pointer to data to convert
 * @param size Size in bytes
 * @param src_endian Source endianness format
 * @param dst_endian Destination endianness format
 * 
 * @note This is a no-op if:
 *       - size is 0
 *       - data is NULL
 *       - Either endianness is ENDIAN_UNKNOWN
 *       - src_endian equals dst_endian
 */
void convert_endianness(void* data, size_t size, 
                       endian_t src_endian, endian_t dst_endian);

/**
 * @brief Copies data with automatic endianness conversion.
 * 
 * Copies specified bytes from source buffer to destination with optional
 * endianness conversion. Updates source offset on success. If endianness
 * is specified as ENDIAN_UNKNOWN, host endianness is used automatically.
 * 
 * @param data Source buffer (must not be NULL)
 * @param start Input/output offset in source buffer (updated on success, must not be NULL)
 * @param size Number of bytes to copy (must be > 0)
 * @param output Destination buffer (must not be NULL)
 * @param data_endianness Endianness of source data (ENDIAN_UNKNOWN = host endianness)
 * @param output_endianness Endianness for output data (ENDIAN_UNKNOWN = host endianness)
 * 
 * @return 1 on success (data copied and start offset updated),
 *         0 on failure (NULL parameters, size=0, or offset overflow)
 * 
 * @note The start offset is only updated on successful copy.
 *       Overflow check prevents advancing start beyond SIZE_MAX.
 */
int copy_bytes(const void* data, size_t* start, size_t size, 
               void* output, 
               endian_t data_endianness, endian_t output_endianness);

#endif /* ENDIANNESS_H */

/**
 * @file buffer_io.h
 * @brief Buffered I/O operations for binary file handling
 * 
 * Provides safe, buffered reading and writing operations with consistent
 * error handling and status reporting.
 */

#ifndef BUFFER_IO_H
#define BUFFER_IO_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Return codes for buffer operations */
#define BUFFER_SUCCESS  0
#define BUFFER_EOF      1
#define BUFFER_ERROR    2

/**
 * @brief Reads up to max_bytes from input_file into output_buffer.
 * 
 * Safely reads binary data with proper error handling. Sets bytes_read_out
 * to the actual number of bytes read, which may be less than max_bytes on
 * EOF or error conditions.
 * 
 * @param input_file      Input file stream (must not be NULL)
 * @param output_buffer   Destination buffer (must not be NULL) 
 * @param max_bytes       Maximum bytes to read
 * @param bytes_read_out  Receives actual bytes read (must not be NULL)
 * @return BUFFER_SUCCESS on successful read of all requested bytes,
 *         BUFFER_EOF if fewer bytes read (end of file reached),
 *         BUFFER_ERROR on NULL parameters or I/O error
 */
int buffer_read(FILE* input_file, uint8_t* output_buffer, 
                size_t max_bytes, size_t* bytes_read_out);

/**
 * @brief Writes size bytes from input_buffer to output_file.
 * 
 * Safely writes binary data with proper error handling. Sets bytes_written_out
 * to the actual number of bytes written.
 * 
 * @param output_file       Output file stream (must not be NULL)
 * @param input_buffer      Source buffer (must not be NULL)
 * @param size              Number of bytes to write (must be > 0)
 * @param bytes_written_out Receives actual bytes written (can be NULL)
 * @return BUFFER_SUCCESS on successful write of all bytes,
 *         BUFFER_EOF if fewer bytes written (disk full or similar),
 *         BUFFER_ERROR on NULL parameters, size==0, or I/O error
 */
int buffer_write(FILE* output_file, const uint8_t* input_buffer, 
                 size_t size, size_t* bytes_written_out);

#endif /* BUFFER_IO_H */

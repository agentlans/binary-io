/**
 * @file buffer_io.c
 * @brief Implementation of buffered I/O operations
 */

#include "buffer_io.h"

int buffer_read(FILE* input_file, uint8_t* output_buffer, 
                size_t max_bytes, size_t* bytes_read_out) {
    /* Validate all required parameters */
    if (input_file == NULL || output_buffer == NULL || bytes_read_out == NULL) {
        if (bytes_read_out != NULL) {
            *bytes_read_out = 0;
        }
        return BUFFER_ERROR;
    }
    
    /* Perform the read operation */
    *bytes_read_out = fread(output_buffer, 1, max_bytes, input_file);
    
    /* Check for I/O errors */
    if (ferror(input_file)) {
        clearerr(input_file);
        return BUFFER_ERROR;
    }
    
    /* Return EOF if we read fewer bytes than requested */
    return (*bytes_read_out < max_bytes) ? BUFFER_EOF : BUFFER_SUCCESS;
}

int buffer_write(FILE* output_file, const uint8_t* input_buffer, 
                 size_t size, size_t* bytes_written_out) {
    /* Initialize output parameter if provided */
    if (bytes_written_out != NULL) {
        *bytes_written_out = 0;
    }
    
    /* Validate required parameters */
    if (output_file == NULL || input_buffer == NULL || size == 0) {
        return BUFFER_ERROR;
    }
    
    /* Perform the write operation */
    size_t bytes_written = fwrite(input_buffer, 1, size, output_file);
    
    /* Update output parameter */
    if (bytes_written_out != NULL) {
        *bytes_written_out = bytes_written;
    }
    
    /* Check for I/O errors */
    if (ferror(output_file)) {
        clearerr(output_file);
        return BUFFER_ERROR;
    }
    
    /* Return EOF if we wrote fewer bytes than requested */
    return (bytes_written < size) ? BUFFER_EOF : BUFFER_SUCCESS;
}

# Binary I/O Library

A small, thread-safe C library for **buffered binary file I/O** and **endianness handling**, designed with safety, consistency, and portability in mind.

## Highlights

* Thread-safe endianness detection
* Safer buffered binary reads and writes
* Consistent error handling
* Explicit, documented APIs
* Minimal dependencies (C11 + POSIX)

## Features

### Buffered I/O (`buffer_io.h`)

* Safe buffered **reading** and **writing**
* Unified return codes (`BUFFER_SUCCESS`, `BUFFER_EOF`, `BUFFER_ERROR`)
* Null-safe parameter validation
* Predictable behaviour across platforms

### Endianness Utilities (`endianness.h`)

* Automatic, thread-safe host endianness detection
* Efficient byte-order swapping (64/32/16-bit chunks)
* Conversion between little-endian and big-endian formats
* Copy helpers with automatic endianness conversion

## API Overview

### Buffered I/O

```c
int buffer_read(FILE* input_file,
                uint8_t* output_buffer,
                size_t max_bytes,
                size_t* bytes_read_out);
```

Reads up to `max_bytes` into `output_buffer`.

**Returns:**

* `BUFFER_SUCCESS`
* `BUFFER_EOF`
* `BUFFER_ERROR`

```c
int buffer_write(FILE* output_file,
                 const uint8_t* input_buffer,
                 size_t size,
                 size_t* bytes_written_out);
```

Writes `size` bytes from `input_buffer`.

**Returns:**

* `BUFFER_SUCCESS`
* `BUFFER_EOF`
* `BUFFER_ERROR`

### Endianness

```c
endian_t get_host_endianness(void);
```

Returns one of:

* `ENDIAN_LITTLE`
* `ENDIAN_BIG`
* `ENDIAN_UNKNOWN`

```c
void swap_endianness(void* data, size_t size);
```

Reverses byte order in-place for multi-byte values.

```c
void convert_endianness(void* data,
                        size_t size,
                        endian_t src_endian,
                        endian_t dst_endian);
```

Converts data between endianness formats.

```c
int copy_bytes(const void* data,
               size_t* offset,
               size_t size,
               void* output,
               endian_t data_endianness,
               endian_t output_endianness);
```

Copies `size` bytes from `data + *offset` to `output`, converting endianness as needed.
Updates `offset` on success.

## Getting Started

### Build

```bash
make
```

Build artifacts:

* `libbinaryio.a` - static library
* `test_binary_io` - test executable

### Run Tests

```bash
make test
```

### Clean

```bash
make clean
```

### Install (optional)

```bash
make install
```

## Usage Examples

### Reading Binary Data

```c
#include "buffer_io.h"

FILE* fp = fopen("data.bin", "rb");
uint8_t buffer[1024];
size_t bytes_read;

int rc = buffer_read(fp, buffer, sizeof(buffer), &bytes_read);

if (rc == BUFFER_SUCCESS) {
    printf("Read %zu bytes\n", bytes_read);
} else if (rc == BUFFER_EOF) {
    printf("EOF after %zu bytes\n", bytes_read);
} else {
    fprintf(stderr, "Read error\n");
}

fclose(fp);
```

### Writing Binary Data

```c
#include "buffer_io.h"

FILE* fp = fopen("output.bin", "wb");
uint8_t data[] = {0x01, 0x02, 0x03, 0x04};
size_t bytes_written;

if (buffer_write(fp, data, sizeof(data), &bytes_written) == BUFFER_SUCCESS) {
    printf("Wrote %zu bytes\n", bytes_written);
}

fclose(fp);
```

### Detecting Endianness

```c
#include "endianness.h"

if (get_host_endianness() == ENDIAN_LITTLE) {
    puts("Little-endian system");
}
```

### Endianness Conversion

```c
#include "endianness.h"

uint32_t value = 0x12345678;
convert_endianness(&value, sizeof(value),
                   ENDIAN_LITTLE, ENDIAN_BIG);
// value == 0x78563412
```

### Copying with Endianness Conversion

```c
#include "endianness.h"

uint8_t source[] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
uint32_t dest;
size_t offset = 0;

if (copy_bytes(source, &offset, sizeof(dest),
               &dest, ENDIAN_BIG, ENDIAN_UNKNOWN)) {
    printf("Value: 0x%08X\n", dest);
}
```

## Design Goals

### Safety

* Strict parameter validation
* Offset overflow protection
* Predictable failure modes

### Consistency

* Unified naming and return codes
* Documented behaviour for all APIs

### Performance

* Chunked byte swapping (64/32/16-bit)
* Cached endianness detection using atomics

### Structure

* Clean separation of I/O and endianness logic
* Headers declare APIs; sources implement them
* Comprehensive test coverage

## Requirements

* C11 compiler (`stdatomic.h` required)
* POSIX-compatible system
* GCC or Clang (for `__builtin_bswap*` intrinsics)

## Licence

MIT Licence

Provided as-is for educational and commercial use.


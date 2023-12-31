# Data Compression — Assignment 1: LZ77

C++ implementation of the **LZ77 sliding window compression algorithm** with both compression and decompression support.

## How it works

**Compression:**
- Reads a string from the user and slides a search window (up to 10,000 characters) alongside a lookahead buffer
- For each position, finds the longest match between the lookahead and the search window
- Encodes each match as a tag `<position, length, nextChar>` and writes all tags to `compressed_file.txt`

**Decompression:**
- Parses a string of LZ77 tags in `<p,l,c>` format
- Reconstructs the original string by back-referencing the output buffer at the given position and length
- Handles run-length style repetitions where `length > position`
- Writes the decompressed result to `decompressed_file.txt`

## Build & Run
```bash
mkdir build && cd build
cmake .. && make
./data_compression_a1
```

**Menu:**
```
1-) Compress
2-) Decompress
3-) Exit
```

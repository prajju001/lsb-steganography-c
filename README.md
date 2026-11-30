# LSB Image Steganography — Data Hiding in BMP Images Using C

A C-based image steganography application that implements Least Significant Bit (LSB) encoding and decoding to conceal secret files within BMP images.

This project explores bitwise operations, binary file handling, data representation, and modular programming in C.

## Overview

LSB Steganography is a technique used to conceal information within digital images by modifying the least significant bits of image data.

This project implements an encoding and decoding mechanism that embeds secret file contents into a BMP image. The hidden information can subsequently be extracted to reconstruct the original file.

The application also embeds metadata such as a magic string, secret file extension, and file size, allowing the decoder to identify and reconstruct the hidden file.

## Features

### 1. LSB Encoding
- Embeds secret file contents into a BMP image.
- Uses the least significant bit of each image byte to store secret data.
- Processes secret data from the least significant bit to the most significant bit.
- Preserves the remaining bits of the image data.

### 2. LSB Decoding
- Extracts hidden information from an encoded BMP image.
- Reconstructs the original secret file contents.
- Uses embedded metadata to determine the file extension and message size.

### 3. Magic String Verification
- Embeds a predefined magic string (`#*`) into the image.
- Verifies the magic string during decoding.
- Helps identify whether the input image contains data encoded using this implementation.

### 4. Metadata Encoding
The following information is embedded into the image:

- Magic string (`#*`).
- Secret file extension length.
- Secret file extension.
- Secret file size.
- Actual secret file contents.

### 5. Supported Secret File Formats

The application supports encoding and decoding the following file types:

| Extension | File Type |
|---|---|
| `.txt` | Text file |
| `.c` | C source file |
| `.sh` | Shell script |

### 6. Automatic File Reconstruction
- Recovers the original file extension from the encoded image.
- Reconstructs the secret file using the decoded contents.
- Uses `default.bmp` as the default encoded image filename.
- Uses `message` as the default decoded filename prefix.

## Technologies and Concepts

| Category | Technologies / Concepts |
|---|---|
| Programming Language | C |
| Operating System | Linux |
| Compiler | GCC |
| Steganography Technique | Least Significant Bit (LSB) |
| Bit Manipulation | Bitwise AND, OR, shifts |
| File Handling | `fopen()`, `fread()`, `fwrite()`, `fseek()`, `ftell()` |
| Data Representation | Binary data and bytes |
| Data Structures | Structures and enumerations |
| Programming Design | Modular Programming |

## Project Structure

```text
proj2_steganography/
├── include/
│   ├── common.h
│   ├── decode.h
│   ├── encode.h
│   └── types.h
├── src/
│   ├── main.c
│   ├── encode.c
│   └── decode.c
├── tests/
│   ├── image1.bmp
│   ├── image2.bmp
│   └── secret_msg.txt
├── .gitignore
└── README.md
```

## Compilation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/prajju001/lsb-steganography-c
cd https://github.com/prajju001/lsb-steganography-c
```

### 2. Compile the source files

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 -g -Iinclude src/*.c -o steganography
```

### 3. Run the application

The application supports two operations: encoding (`-e`) and decoding (`-d`).

### Encoding

```bash
./steganography -e <source_image.bmp> <secret_file> [destination_image.bmp]
```

Example:

```bash
./steganography -e tests/image1.bmp tests/secret_msg.txt
```

If the destination filename is not specified, the encoded image is saved as:

```text
default.bmp
```

You can also specify a destination:

```bash
./steganography -e tests/image1.bmp tests/secret_msg.txt stego_image.bmp
```

### Decoding

```bash
./steganography -d <encoded_image.bmp> [message_filename]
```

Example:

```bash
./steganography -d default.bmp
```

If the output filename is not specified, the decoded file is saved using `message` as its filename prefix, with the original extension recovered from the encoded image.

For example:

```text
message.txt
```

## Example Workflow

**Encoding:**

```bash
./steganography -e tests/image1.bmp tests/secret_msg.txt
```

**Decoding:**

```bash
./steganography -d default.bmp
```

**Verify the recovered file:**

```bash
cmp tests/secret_msg.txt message.txt
```

If `cmp` produces no output, the original and recovered files are identical.

*Example filenames assume the default output settings.*

## Learning Outcomes

Through this project, I explored:

- Understanding the Least Significant Bit steganography technique.
- Manipulating individual bits using bitwise operators.
- Encoding and decoding data at the byte level.
- Working with binary files in C.
- Reading and writing image and secret file data.
- Designing metadata-based encoding and decoding mechanisms.
- Using structures and enumerations for modular application design.
- Implementing file validation and error handling.
- Separating functionality into independent source and header files.

## Future Improvements

- More robust BMP image format handling.
- Improved capacity validation and boundary checking.
- Enhanced input validation and error handling.
- Improved memory and file resource management.
- Support for additional secret file formats.
- Additional testing with different image dimensions and file sizes.

## Author

**Prajwal**

Electronics and Communication Engineer | C Programming | Linux System Programming

---

*This project was developed to explore bit-level data manipulation and understand the practical implementation of image steganography using C.*
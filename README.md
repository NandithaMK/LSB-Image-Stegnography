# LSB Image Steganography

**Implementation of image steganography using the Least Significant Bit (LSB) technique in C.**

## Project Description

LSB Image Steganography is a C programming project that demonstrates how text data can be hidden inside a BMP image using the Least Significant Bit (LSB) technique.

The project is organized into separate encoding and decoding modules. It uses an input image (`beautiful.bmp`), a secret text file (`secret.txt`), and an output image (`stego.bmp`) as part of its project files.

The objective is to understand image-based data hiding through C programming, file handling, and bit-level data manipulation.

## Project Structure

```text
LSB-Image-Steganography/
│
├── 4-SkeletonCode/
│   ├── beautiful.bmp
│   ├── common.h
│   ├── decode.c
│   ├── decode.h
│   ├── encode.c
│   ├── encode.h
│   ├── main.c
│   ├── secret.txt
│   ├── stego.bmp
│   └── types.h
│
└── README.md
```

## Modules

### 1. Encoding Module
- Implemented in `encode.c` and declared in `encode.h`.
- Responsible for the data encoding functionality.

### 2. Decoding Module
- Implemented in `decode.c` and declared in `decode.h`.
- Responsible for the data decoding functionality.

### 3. Main Module
- `main.c` serves as the main program entry point.

### 4. Common Header Files
- `common.h` contains shared declarations.
- `types.h` contains project data type definitions.

## Input and Output Files

| File | Purpose |
|---|---|
| `beautiful.bmp` | Input BMP image |
| `secret.txt` | Text file containing secret information |
| `stego.bmp` | Output stego image |

## Technology Used

- **Programming Language:** C
- **Image Format:** BMP
- **Core Concept:** Least Significant Bit (LSB) Steganography
- **Programming Concepts:** File Handling, Pointers, Structures, Bitwise Operations
- **Version Control:** Git and GitHub

## Applications

- Information hiding
- Confidential data communication
- Digital media security
- Data privacy

## Learning Outcomes

- Understanding the fundamentals of image steganography.
- Working with image and text files in C.
- Implementing modular programming using header and source files.
- Understanding bit-level data manipulation.
- Gaining practical experience with encoding and decoding concepts.



---

**Project:** LSB Image Steganography  
**Language:** C

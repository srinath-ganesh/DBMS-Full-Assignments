# Storage Manager

## Overview
This project implements a **page-based storage manager** for a database system. Its primary goal is to abstract low-level file I/O by treating files as collections of fixed-size blocks (pages). This abstraction provides higher-level database components with simple functions for reading, writing, and managing pages without dealing directly with disk operations.

All operations return standardized return codes (`RC`) defined in `dberror.h`, ensuring consistent error handling across the system.

---

## Core Concepts
The solution is built around two key data structures defined in `storage_mgr.h`:

- **SM_FileHandle**  
  Represents an open page file and stores metadata such as the file name, total number of pages, and the current page position. The `mgmtInfo` field is used internally to store bookkeeping information (in this case, a `FILE*` pointer).

- **SM_PageHandle**  
  Defined as `char*`, this is a memory buffer that represents a single page. All read and write operations work with buffers of size `PAGE_SIZE`.

This design allows sequential and random page access, ensures file growth when needed, and provides clear error handling when invalid operations are attempted.

---

## Code Structure
The project is modular and organized as follows:

| File             | Description                                      |
|------------------|--------------------------------------------------|
| README.md        | Project description                              |
| Makefile         | Build automation (creates `test_assign1`)        |
| dberror.c        | Error handling implementation                    |
| dberror.h        | Error codes and `PAGE_SIZE` definition           |
| storage_mgr.c    | Storage manager implementation                   |
| storage_mgr.h    | Storage manager interface and data structures    |
| test_assign1_1.c | Provided test cases                              |
| test_helper.h    | Testing helper macros                            |



### Implementation Details
- **File Management**
  - `createPageFile`: Creates a new file with a single empty page.
  - `openPageFile`: Opens an existing file and initializes its handle.
  - `closePageFile`: Closes an open file and releases resources.
  - `destroyPageFile`: Deletes a page file from disk.

- **Page I/O**
  - `readBlock`: Reads a specific page into memory.
  - `writeBlock`: Writes a memory buffer to a specific page.
  - Relative operations (`readFirstBlock`, `readNextBlock`, `readCurrentBlock`, `readPreviousBlock`, `readLastBlock`) simplify navigation based on the current page position.

- **File Growth**
  - `appendEmptyBlock`: Adds a new, empty page at the end of the file.
  - `ensureCapacity`: Ensures a file has at least a specified number of pages, expanding it if necessary.

---

## Testing
The project includes a test file `test_assign1_1.c` with sample test cases for all major functions.

To build and run:
```bash
make
./test_assign1

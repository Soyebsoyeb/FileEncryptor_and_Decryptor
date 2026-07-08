# 🔐 FileEncryptor_and_Decryptor

**Parallel Encryption and Decryption System**

A robust C++ implementation of encryption and decryption mechanisms using parallel processing techniques. This project demonstrates advanced system programming concepts including process management, task queuing, and file I/O operations with a focus on efficiency and performance.

---

## 📋 Overview

This project implements a sophisticated file encryption/decryption system that processes entire directories using a task queue architecture. It features intelligent file state detection, preventing double encryption/decryption, and supports batch processing of multiple files.

---

## 🌟 Key Features

- **Intelligent Processing** — Automatically detects file state (encrypted/decrypted) and applies the appropriate action
- **Task Queue Architecture** — Manages encryption/decryption tasks using a FIFO queue
- **Batch Processing** — Process entire directories at once
- **Configurable Encryption** — Uses environment-based configuration for encryption keys
- **Smart File Handling** — Prevents double encryption/decryption
- **Serialization Support** — Tasks can be serialized for storage/transmission
- **Robust Error Handling** — Comprehensive error handling for file operations

---

## 🏗️ Architecture

### Directory Structure

```
FileEncryptor_and_Decryptor/
├── src/
│   └── app/
│       ├── encryptDecrypt/
│       │   ├── Cryption.hpp
│       │   ├── Cryption.cpp
│       │   └── CryptionMain.cpp
│       ├── fileHandling/
│       │   ├── IO.hpp
│       │   ├── IO.cpp
│       │   └── ReadEnv.cpp
│       └── processes/
│           ├── ProcessManagement.hpp
│           ├── ProcessManagement.cpp
│           └── Task.hpp
├── main.cpp
├── Makefile
├── .env
└── test/
```

### Component Breakdown

| Component | File | Purpose |
|---|---|---|
| Main | `main.cpp` | User input & orchestration |
| Process Management | `ProcessManagement.cpp` | Task queue management |
| Task | `Task.hpp` | Work unit definition |
| IO | `IO.cpp` | File operations |
| Cryption | `Cryption.cpp` | Encryption/decryption |
| ReadEnv | `ReadEnv.cpp` | Configuration loading |

---

## 🔄 Program Flow

```
1. USER RUNS PROGRAM
   ↓
2. main() EXECUTES
   ├── Asks for directory path
   ├── Asks for action (ENCRYPT/DECRYPT)
   ↓
3. VALIDATES DIRECTORY
   ├── Checks if directory exists
   ├── Checks if it's a valid directory
   ↓
4. SCANS DIRECTORY
   ├── Iterates through all files recursively
   ├── Creates IO object for each file
   ├── Opens file stream
   ↓
5. CREATES TASKS
   ├── Determines action (ENCRYPT/DECRYPT)
   ├── Creates Task object with:
   │   ├── File stream
   │   ├── Action
   │   └── File path
   ├── Submits task to queue
   ↓
6. PROCESS MANAGEMENT
   ├── executeTasks() called
   ├── Processes tasks from queue (FIFO)
   ├── For each task:
   │   ├── Prints task info
   │   └── Calls executeCryption()
   ↓
7. CRYPTION EXECUTION
   ├── Parses task string
   ├── Determines action
   ├── Reads encryption key from .env
   ├── Performs XOR encryption/decryption
   └── Writes result back to file
   ↓
8. COMPLETION
   └── Program exits
```

---

## 🚀 Getting Started

### Prerequisites

- C++17 or higher
- GCC/G++ compiler
- Make build system
- Linux/Unix environment (for `fork()` and system calls)

### Installation

```bash
# Clone the repository
git clone <repo-url>
cd FileEncryptor_and_Decryptor

# Build the project
make clean
make

# Verify build
ls -la encrypt_decrypt cryption
```

### Configuration

The encryption key is stored in the `.env` file:

```bash
# View current key
cat .env

# Change encryption key
echo "YourNewSecureKey" > .env
```

---

## 💻 Usage

### Method 1: Batch Processing (`encrypt_decrypt`)

Process all files in a directory at once:

```bash
./encrypt_decrypt
```

Follow the prompts:

```
Enter the directory path: ./test
Enter the action (encrypt/decrypt): ENCRYPT
```

### Method 2: Single File Processing (`cryption`)

Process individual files:

```bash
# Encrypt a file
./cryption encrypt input.txt output.enc

# Decrypt a file
./cryption decrypt output.enc output.txt
```

### Examples

```bash
# Create test files
echo "Secret message" > test/file1.txt
echo "Confidential data" > test/file2.txt

# Encrypt all files in test directory
./encrypt_decrypt
Enter the directory path: ./test
Enter the action (encrypt/decrypt): ENCRYPT

# Verify encryption
cat test/file1.txt  # Shows encrypted content

# Decrypt all files
./encrypt_decrypt
Enter the directory path: ./test
Enter the action (encrypt/decrypt): DECRYPT

# Verify decryption
cat test/file1.txt  # Shows original content
```

---

## 🔐 Encryption Mechanism

### XOR Encryption

The program uses XOR encryption with a key from `.env`:

```cpp
// Encryption
char encrypted = plaintext ^ key;

// Decryption (same operation)
char decrypted = ciphertext ^ key;
```

### Key Management

- Key stored in `.env` file
- Can be changed without recompilation
- Same key required for encryption and decryption

> ⚠️ **Warning:** XOR encryption is for educational purposes only and should not be used to protect sensitive data in production systems.

---

## 🧠 Design Patterns Used

| Pattern | Implementation |
|---|---|
| Queue Pattern | Task management in `ProcessManagement` |
| Factory Pattern | Task creation from serialized data |
| Strategy Pattern | Encryption algorithm selection |
| RAII | Automatic resource management |
| Singleton | Implicit in `ProcessManagement` |

---

## 🔧 Build System

### Makefile Commands

```bash
make        # Build the project
make clean  # Remove object files and executables
make run    # Run the main program
```

### Compilation Flags

- `-std=c++17` — C++17 standard
- `-g` — Debug symbols
- `-Wall` — All warnings
- `-I` — Include directories

---

## 🧪 Testing

Test files can be added to the `test/` directory and processed using either the batch (`encrypt_decrypt`) or single-file (`cryption`) executables described above.

---

## 📄 License

Add your license information here.

## 🤝 Contributing

Contributions, issues, and feature requests are welcome. Feel free to check the issues page if you want to contribute.

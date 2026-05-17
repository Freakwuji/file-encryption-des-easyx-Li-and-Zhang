# DES File Encryption Tool

> A C++ file encryption/decryption tool based on DES algorithm with EasyX GUI.

## 🚀 Features

- 🔐 DES algorithm implementation (full module breakdown)
- 🖥️ Windows GUI using **EasyX** graphics library
- 📁 Encrypt & decrypt arbitrary files in binary mode
- 🧩 Modular design: IP, F-function, key generation, data padding, etc.
- 🧪 Tested with standard DES test vectors

## 📸 Screenshots

*(You can replace these with your own screenshots from the report)*

| Plaintext | Ciphertext | Decrypted |
|-----------|------------|-----------|
| (Place your `media/image1.png`) | (Place your `media/image2.png`) | (Place your `media/image3.png`) |

## ⚙️ Build & Run

### Requirements

- Windows OS
- **Visual Studio** (recommended) or **MinGW** with GCC/G++
- [EasyX Graphics Library](https://easyx.cn/) (for GUI)
- C++17 compatible compiler

## Usage

1. Run the executable.
2. Use the GUI to select a file.
3. Choose **Encrypt** or **Decrypt**.
4. The result will be saved in the same directory as `_encrypted.dat` or `_decrypted.dat`.

> **Note:** Currently only supports filenames in English. The output file location is fixed to the current directory.

## 🧩 Module Structure

| Module | Description |
|--------|-------------|
| `DES.h` | Main DES orchestrator |
| `IP.h` | Initial & inverse permutation |
| `K.h` | Round key generation |
| `F.h` | Round F-function |
| `data_padding.h` | PKCS#7-like padding |
| `OpenGUI.h` | Windows file dialog integration |
| `FilesViews.h` | EasyX GUI layout |

## 👥 Team Members

- **Li** – GUI & file operations
- **Zhang** – DES core algorithm & testing

## 🙏 Acknowledgements

- DES implementation reference & test vectors from online resources
- EasyX graphics library

## ⚠️ Limitations

- Filenames with non-English characters are not fully supported.
- Output file path is currently fixed (cannot be chosen by user).

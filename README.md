# 🎵 MP3 Tag Editor (View & Edit ID3 Tags)

A command-line **MP3 Tag Editor written in C** that allows you to view and edit ID3v2 metadata such as **Title, Artist, Album, Year, Genre, and Comments**.

The program features:

* **Help Mode**
* **View MP3 Tags Mode**
* **Edit MP3 Tags Mode**
* **Argument validation & error handling**
* **Modular C structure with Makefile**

## 📌 Features

### ✔ View Mode

Displays metadata from an MP3 file: ./mp3_output -v sample.mp3

### ✔ Edit Mode

Modify specific ID3 tags:

| Option | Tag  | Description |
| ------ | ---- | ----------- |
| `-t`   | TIT2 | Title       |
| `-a`   | TPE1 | Artist      |
| `-A`   | TALB | Album       |
| `-y`   | TYER | Year        |
| `-g`   | TCON | Genre       |
| `-c`   | COMM | Comment     |

Example: ./mp3_output -e -t "New Title" sample.mp3

### ✔ Help Mode

Shows usage instructions: ./mp3_output --help

This project was built to practice:

* Low-level **binary file handling** in C
* Understanding **ID3v2 tag structure**
* Safe **command-line argument parsing**
* Modular C programming across multiple files
* Writing a **Makefile** for larger C projects

It demonstrates strong system-level programming fundamentals useful for **embedded**, **firmware**, and **tooling** development.

## 📁 Project Structure

Thanks for sharing the folder structure screenshot! Based on your actual files, here’s the **updated project structure** for your README.md:

├── main.c
├── mp3_edit.c
├── mp3_edit.h
├── mp3_view.c
├── mp3_view.h
├── mp3_operations.h
├── types.h
├── Makefile
├── README.md
├── mp3_output      (compiled executable)
└── SAMPLE.mp3

**File descriptions:**

* **main.c**                  → Handles argument parsing, selects mode (view/edit/help).
* **mp3_edit.c / mp3_edit.h** → Functions to edit MP3 tags.
* **mp3_view.c / mp3_view.h** → Functions to view MP3 tags.
* **mp3_operations.h**        → Common operations for reading/writing MP3 data.
* **types.h**                 → Structs and type definitions used across the project.
* **Makefile**                → Build rules for compiling the project.
* **mp3_output**              → Compiled executable.
* **SAMPLE.mp3**              → Example MP3 file for testing.

## 🛠 Build Instructions

Compile using Makefile: make

This builds the executable: ./mp3_output

## 🔧 Usage Summary

| Mode         | Command Example                            |
| ------------ | ------------------------------------------ |
| Help         | `./mp3_output --help`                      |
| View Tags    | `./mp3_output -v file.mp3`                 |
| Edit Title   | `./mp3_output -e -t "New Title" file.mp3`  |
| Edit Artist  | `./mp3_output -e -a "New Artist" file.mp3` |
| Edit Album   | `./mp3_output -e -A "New Album" file.mp3`  |
| Edit Year    | `./mp3_output -e -y "2024" file.mp3`       |
| Edit Genre   | `./mp3_output -e -g "Pop" file.mp3`        |
| Edit Comment | `./mp3_output -e -c "Note here" file.mp3`  |


## ⚠️ Error Handling

The program safely validates:

* Argument count before accessing `argv[]`
* `.mp3` file extension
* Valid edit options (`-t`, `-a`, `-A`, `-y`, `-g`, `-c`)
* Mode options (`-v`, `-e`, `--help`)
* Null file pointers (prevents segmentation faults)

When input is incorrect, the program prints clear and friendly error messages along with usage hints.

## 📚 Learning Outcomes

Through this project you learn:

* How MP3 ID3 tags are stored and parsed
* Binary file operations (`fread`, `fwrite`, file offsets)
* Argument parsing in C using `argc`, `argv`
* Modular program design with `.c` + `.h` files
* Write a working Makefile for multi-file compilation

## 🤝 Contributions

Feel free to open **issues**, suggest improvements, or submit **pull requests**.

## 📜 License — MIT License

This project is distributed under the **MIT License**.

MIT License

Copyright (c) 2025 Nakka Varshini

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the “Software”), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.


# 🛡️ Virus Removal Tool - HTM.Redlof.A & Win32.Chir.B (HTML)

![Tool Screenshot](screens/virus-removal-win32.chir.b-01.png)

**Author:** Abdullah Ibne Alam <br/>
**Version:** 1.0.0 <br/>
**Date:** February 17, 2003 <br/>
**Language:** C (Turbo C++ / BGI Graphics)   <br/>

---

## ⚙️ Overview

This is a historic, standalone **C** program (early 2000s) that scans and removes infections of **HTM.Redlof.A** and **Win32.Chir.B** from HTML/HTM and EXE files. The compiled output is an `.exe` that runs in **BGI graphics mode** and provides a graphical interface (mouse + keyboard) for selecting drives and performing scans.

The project is provided for archival, educational, and historical purposes - it demonstrates how lightweight antivirus utilities were built in the early 2000s using plain C and the Borland Graphics Interface.

---

## 🧩 Key Behavior & Features

- 🔎 **Automatic scanning** of files (HTML/HTM and executables) in the working directory or selected drives.
- 🧰 **Built-in cleaning logic** attempts to remove injected malicious HTML/JS/VBScript while preserving original content where possible.
- 🖱️ **Graphical UI (BGI)**: runs in a graphical console window (BGI), supports both **mouse** and **keyboard** controls for options and navigation.
- 🧾 **Simple console/log-style status panels** inside the GUI show scanned/affected/cleaned file counts.

---

## 🖼 Screenshots

| Main Window | Option | Scanning | Result |
|:-----------:|:--------:|:--------:|:------:|
| ![Main Window](screens/virus-removal-win32.chir.b-01.png) | ![Scanning](screens/virus-removal-win32.chir.b-04.png) | ![Scanning](screens/virus-removal-win32.chir.b-05.png) | ![Result](screens/virus-removal-win32.chir.b-06.png) |

---


## 🧑‍💻 Build from Source (historical notes)
This project was written for early 2000s compilers that support BGI (Turbo C++ / Borland C). <br />
To run this project, you can **build and execute it using Turbo C++ inside DOSBox or DOSBox-X**.

### 🧱 Requirements

- **Turbo C++** (recommended version 3.0 or 3.1)
- **DOSBox** or **DOSBox-X**

Example (historical):
- Compile with Turbo C++ (set BGI path to `BGI` drivers) and produce `antivir.exe`.

> Note: Building with modern compilers will require adapting or replacing the BGI graphics calls (BGI is not available in standard modern toolchains).

---

## 🦠 About the Target Viruses

### 🧾 HTM.Redlof.A
A file-infecting virus that embeds malicious VBScript into HTML and HTM files.
It propagates by injecting itself into web pages and system startup folders.

### 💻 Win32.Chir.B (HTML)
A worm-like virus that infects executable files and can spread through email attachments and removable media.
It can modify HTML files on infected systems, embedding self-replicating malicious code.

---

## 📦 Repository Layout

```
/virus-removal-win32.chir.b
│
├── src/
│   └── antivir.cpp            # Main C source (BGI graphics)
│
├── screens/
│   ├── virus-removal-win32.chir.b-01.png
│   ├── virus-removal-win32.chir.b-04.png
│   ├── virus-removal-win32.chir.b-05.png
│   └── virus-removal-win32.chir.b-06.png
│
└── README.md
```
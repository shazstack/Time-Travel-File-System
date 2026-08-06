# Time Travel File System

## 📌 Project Overview
This project implements a simplified version of a **Time-Travel File System** in C++ without using STL’s built-in `pair` or `priority_queue`. Instead, custom implementations of `pair` and a heap-based priority queue are provided.

It supports:
- Creating files
- Writing data into files
- Taking snapshots (versions)
- Rolling back to previous versions
- Viewing stored file versions
- Showing all files with metadata
- Exiting the system

---

## 🛠️ Compilation & Execution

### Prerequisites
- Linux/MacOS terminal (or WSL on Windows)
- `g++` compiler supporting C++17

### Steps

1. **Open terminal** (Linux/MacOS).
2. **Navigate to the project directory** (where `filesystem.cpp`, `run.sh`, and `README.md` are located):
   ```bash
   cd TimeTravelFileSystem   # or the folder name you extracted
   ```
3. **Give permission to run the script (first time only):**
   ```bash
   chmod +x run.sh
   ```
4. **Run the script to compile and start the program:**
   ```bash
   ./run.sh
   ```
5. **Enter commands at runtime** (stdin), e.g.:
   ```
   CREATE file1
   WRITE file1 Hello
   SNAPSHOT
   SHOW file1
   EXIT
   ```

---

## Commands and Usage

### 1. CREATE
```
CREATE <filename>
```
Creates a new file in the system.
- If the file already exists → shows error.

### 2. READ
```
READ <filename>
```
Displays the current content of the file.

### 3. INSERT
```
INSERT <filename> <text>
```
Appends `<text>` to the file’s current content.

### 4. UPDATE
```
UPDATE <filename> <text>
```
Replaces the entire file content with `<text>`.

### 5. SNAPSHOT
```
SNAPSHOT <filename> <message>
```
Marks the current version of the file as a snapshot, storing a message and timestamp.

### 6. ROLLBACK
```
ROLLBACK <filename> [versionID]
```
- Without versionID → roll back to parent version.
- With versionID → roll back to that specific saved version (if it exists).

### 7. HISTORY
```
HISTORY <filename>
```
Displays all snapshots of the file along with version IDs, messages, and timestamps.

### 8. RECENT
```
RECENT FILES
```
Lists files in the order of most recent modification.

### 9. BIGGEST
```
BIGGEST TREES
```
Lists files sorted by number of versions (largest first).

### 10. Invalid Command Handling
Any unrecognized command prints:
```
Unknown command: <command>
```

---

## Example Session
```
CREATE notes
INSERT notes Hello
INSERT notes World
READ notes
SNAPSHOT notes First save
HISTORY notes
UPDATE notes NewContent
READ notes
ROLLBACK notes 0
READ notes
RECENT FILES
BIGGEST TREES
```

Possible Output (approx.):
```
HelloWorld
Snapshots of file:
Version 0 | Message: Initial Snapshot | Time: ...
Version 1 | Message: First save | Time: ...
NewContent
HelloWorld
Recent Files (latest first):
notes
Biggest Trees (by versions):
notes | Versions: 3
```

---

## Internal Design
- **Pair struct**: Custom implementation to store key-value pairs.
- **PriorityQueue**: Custom max-heap for sorting by timestamps/versions.
- **HashMaps**: Custom `StringHashMap` and `IntHashMap` used for mapping filenames and version IDs.
- **TreeNode**: Represents a version of a file (stores content, parent-child relationship, timestamps, and message).
- **File class**: Manages versions of a single file (read, insert, update, snapshot, rollback, history).
- **FileSystem class**: Manages multiple files, supports commands like CREATE, RECENT, BIGGEST.

---

## Limitations
1. Rollback is limited to parent or a given version ID, finer undo steps are not supported.  
2. Files cannot be deleted once created; only cleared when program exits.  
3. Snapshots always store full content instead of differences, which can waste memory.  
4. Data is not saved permanently; everything is lost after program termination.  
5. System is designed for small-scale demo use, not optimized for large data or concurrency.  

---

## Possible Improvements
- Make HashMap dynamic so it resizes as data grows (to reduce collisions).  
- Use smart pointers instead of raw pointers for safer memory management.  
- Replace custom Pair/PriorityQueue with STL equivalents for reliability.  
- Allow every `INSERT`/`UPDATE` to create a new version automatically.  
- Add filters in `HISTORY` (by date or keyword) to improve navigation.  
- Implement persistence so file versions survive program restarts.  
- Add concurrency safety (locks or thread-safe data structures).  

---

## Submission Info
- This project is designed to be compiled and run from the terminal.
- Commands are taken from **stdin** exactly as specified.
- Deliverables: `filesystem.cpp`, `run.sh`, and this README.


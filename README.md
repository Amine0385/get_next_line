# get_next_line — README

## 🧾 Introduction

**get_next_line** is a C function whose job is to read from a file descriptor **line by line**, returning **one line per call** until there is no more data.

This project trains you on:

* Working with **static variables**
* Managing **buffers** efficiently
* Handling **file descriptors**
* Implementing your own read loop
* Avoiding memory leaks and edge-case failures

---

## 📌 Function Prototype

```c
char *get_next_line(int fd);
```

* **fd** → File descriptor
* **Return value** → A malloc'd string containing a full line (with `\n` if present). Returns `NULL` at EOF or on error.

---

## 🗂️ Files You Must Implement

* `get_next_line.c`
* `get_next_line.h`
* `get_next_line_utils.c`

If bonus:

* handling multiple FDs → one static storage **per FD**

---

## 🧙 How It Works (Concept)

### 1. **Static storage**

A static `char *` keeps leftover text after extracting a line.

### 2. **Reading in chunks**

You read repeatedly using `read(fd, buffer, BUFFER_SIZE)` until:

* You find a `\n` **or**
* EOF is reached

### 3. **Extracting the line**

Take everything **up to and including** the first `\n`.

### 4. **Updating the static storage**

Keep everything **after** the `\n` for the next call.

### 5. **Return the line**

If no data → return `NULL`.

---

## ⚠️ Edge Cases to Handle

* `fd < 0` or `BUFFER_SIZE <= 0`
* `read()` returns `-1`
* EOF with leftovers (return them)
* EOF with no data → return `NULL`
* Multiple successive newlines
* Very long lines (> BUFFER_SIZE)

---

## 🔄 Example Usage

```c
int fd = open("text.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)))
{
    printf("%s", line);
    free(line);
}
close(fd);
```

---

## 🧪 Bonus Objectives

* Handle **multiple file descriptors** using:

  ```c
  static char *saved[1024];
  ```
* Read from `stdin` (fd = 0)
* Manage memory with zero leaks

---

## 🧼 Common Mistakes to Avoid

❌ Returning stack memory
❌ Forgetting to free leftovers on error
❌ Infinite loop when `read()` returns 0
❌ Not handling `\n` properly

---

## ✅ Good Practices

* Always check return values
* Build your own `ft_strjoin`, `ft_strlen`, `ft_strchr`
* Write clean, readable code
* Test with multiple files and different BUFFER_SIZE

---

## 🧨 Debug Tips

* Print buffer content during development
* Force edge cases: empty files, no newlines, huge lines
* Use valgrind to detect leaks

---

## 🏁 Conclusion

The **get_next_line** project teaches you how to:

* Control **memory management**
* Use **static variables**
* Understand **file reading** deeply
* Prepare for bigger projects like **pipex** and **minishell**

Mastering it gives you a solid foundation for everything that involves reading streams of data.

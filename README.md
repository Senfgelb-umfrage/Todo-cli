# Todo

## Overview

Todo-cli is a small command-line todo list application written in C++. It lets you create and view tasks, remove one or more tasks by index, and save the current list to disk.

The program displays a menu and reads user input from the terminal. Todos are loaded from `data/todos.txt` when the program starts and are saved back to that file when the user selects **Save and Exit**.

## Features

- Create a todo with a non-empty message
- View all current todos with their indices
- Remove one or multiple todos using comma-separated indices
- Load todos from a text file automatically
- Save todos to a text file before exiting
- Validate menu choices, todo messages, and removal indices

## Project Structure

```text
Todo/
├── src/
│   └── todo.cpp       # Application source code
├── data/
│   └── todos.txt      # Persistent todo entries
├── todo               # Compiled executable
└── README.md
```

## Requirements

- A C++ compiler with C++11 support or newer
- A Linux-style terminal that supports the `clear` command

## Build

From the project root, compile the application with:

```sh
g++ -std=c++11 src/todo.cpp -o todo
```

## Run

From the project root, run:

```sh
./todo
```

## Usage

When the program starts, choose an option from the menu:

1. **Create Todo** — Enter a message to add it to the list.
2. **Remove Todo** — Enter one or more zero-based indices, such as `0,2,4`.
3. **View Todos** — Display the current todo list.
4. **Save and Exit** — Write the todos to `data/todos.txt` and close the program.

Each line in `data/todos.txt` represents one todo. The file is a plain-text list, so it can be edited manually while the program is not running.

# Repository Guidelines

## Project Structure & Module Organization

This repository contains a small Linux TCP socket programming exercise. `server.c` implements the threaded server, and `client.c` connects to it and sends standard input. `CMakeLists.txt` defines separate `server` and `client` executables. The course handout, `Lab_9_-_Socket_Programming_Course_Hub .md`, describes the requirements and sample output. There are no separate test or asset directories.

## Build, Test, and Development Commands

Build from the repository root with CMake:

```sh
cmake -S . -B build
cmake --build build
```

Run `./build/server` in one terminal, then run `./build/client` in another; type messages into the client and end input with Ctrl-D. The server listens on port 8000. There is no automated test suite. For a quick manual check, connect more than one client and confirm message totals increase correctly and each client can disconnect independently.

## Coding Style & Naming Conventions

Use C11-compatible, readable code and keep socket and thread handling explicit. Follow the two-space indentation used in `server.c` and `CMakeLists.txt`; use `snake_case` for functions, variables, and struct members, and uppercase names for macros such as `BUF_SIZE`. Check return values for system calls and protect shared counters with the provided mutexes. Keep changes focused on the lab requirements; `client.c` is described by the handout as starter code that should not need changes.

## Testing Guidelines

No test framework or coverage requirement is configured. Validate changes by rebuilding with `cmake --build build` and exercising the client/server interaction locally. Check concurrent clients, message counts, and clean client disconnects when changing thread or socket code.

## Commit & Pull Request Guidelines

Recent commits use short, plain summaries (for example, “Lab7 submission” and “Add files via upload”); no stricter convention is established. Use a concise imperative summary describing the change. In a pull request, explain the behavior changed and include the build command and manual scenarios checked. Include terminal output when it helps demonstrate concurrent handling.

## Security & Configuration

The client targets `127.0.0.1` and both programs use port `8000`. Keep local testing on trusted interfaces, and avoid committing credentials or machine-specific configuration. If changing the port or bind address, update the client and server consistently.

# Multithreaded HTTP Server (C++)

A multithreaded HTTP server built from scratch in C++, as a learning project 
covering networking fundamentals, socket programming, HTTP, and concurrency.

## Overview

This project is built incrementally, learning each concept before implementing it.
Built using the POSIX sockets API (Linux/macOS).

## Progress

### Phase 1 – Networking Fundamentals
- [x] IP addresses
- [x] Ports
- [x] DNS
- [x] TCP vs UDP
- [x] Client/server architecture
- [x] Three-way handshake

### Phase 2 – HTTP
- [x] HTTP request structure (method, path, version, headers)
- [x] HTTP response structure (status line, headers, body)
- [x] Explored real requests using `curl -v`

### Phase 3 – Socket Programming
- [x] `socket()` – create a socket
- [x] `bind()` – attach socket to IP + port
- [x] `listen()` – mark socket ready for connections
- [x] `accept()` – accept an incoming client connection

### Phase 4 – Build an HTTP Server
- [x] `read()` – read raw HTTP request from client
- [x] `write()` – send a valid HTTP response back
- [ ] Loop `accept()` to handle multiple sequential clients (not just one, then exit)
- [ ] Make `Content-Length` dynamic instead of hardcoded
- [ ] Parse the request (extract method, path, headers properly)
- [ ] Route based on path (e.g. serve different responses for `/` vs `/about`)
- [ ] Handle basic error cases (e.g. 404 for unknown paths)

### Phase 5 – Multithreading
- [ ] Spawn a thread per client connection
- [ ] Thread pool (fixed number of worker threads instead of unlimited spawning)
- [ ] Mutexes / thread safety for shared resources
- [ ] Basic logging across threads

### Phase 6 – Polish (optional)
- [ ] Serve static files
- [ ] Configuration file (e.g. port number, thread pool size)
- [ ] Proper logging system
- [ ] Unit tests
- [ ] CMake build system
- [ ] Docker
- [ ] GitHub Actions (CI)
- [ ] Require an API key header on requests
- [ ] Reject requests with missing/invalid keys (401 Unauthorized)
- [ ] Store valid keys (simple in-memory list to start)

## How to run

\`\`\`bash
g++ src/server.cpp -o server
./server
\`\`\`

Then, in a separate terminal:

\`\`\`bash
curl http://localhost:8080
\`\`\`

Or visit `http://localhost:8080` in a browser.

## What I've learned so far

- How IP addresses and ports identify machines and applications on a network
- The client/server model and the role of HTTP as a shared protocol
- How TCP establishes reliable connections via the three-way handshake
- How to create, bind, and listen on a socket using the POSIX API
- How `accept()` generates a dedicated socket per client
- How to read raw bytes off a socket and construct/send a valid HTTP response
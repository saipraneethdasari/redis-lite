# Redis-Lite

A lightweight Redis-inspired concurrent key-value store implemented in
C++17 on Linux.

The project focuses on systems programming concepts including TCP
networking, multithreading, synchronization, memory management,
persistence, TTL expiration, and performance measurement.

## Features

- TCP server using POSIX sockets
- Simple text protocol
- Thread-pool based request handling
- Thread-safe sharded hash map
- Per-shard mutexes for concurrent access
- SET / GET / DEL commands
- TTL support
- Background TTL cleanup
- Append-only file (AOF) persistence
- Persistence recovery during startup
- Runtime metrics
- Concurrent benchmark client

## Supported Commands

```text
SET key value
SET key value EX seconds

GET key

DEL key

TTL key

STATS
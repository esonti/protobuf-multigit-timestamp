# Protobuf Multi-Git Timestamp Service (C++)

A C++ gRPC service that provides timestamp functionality for the protobuf-multigit-poc project.

## Features

- Current timestamp retrieval
- Formatted timestamp strings
- Timezone support
- gRPC server implementation

## Dependencies

- gRPC/protobuf
- Protocol buffer definitions from `protobuf-multigit-protos`
- Standard C++ libraries

## Building

```bash
# Install dependencies (macOS with Homebrew)
brew install grpc protobuf

# Generate protobuf code
buf generate

# Build the service
mkdir build && cd build
cmake ..
make
```

## Running

```bash
./build/timestamp_server
```

The server runs on `localhost:50051` by default.

## Code Generation

This repository uses buf to generate C++ code from the shared proto definitions in the `protobuf-multigit-protos` repository.

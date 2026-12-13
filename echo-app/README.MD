# Echo App – Boost.Asio TCP Client/Server

A C++17 TCP client/server application built using **Boost.Asio**.

The project demonstrates asynchronous network communication using independent client and server processes, with CMake-based configuration and optional GoogleTest integration.

## Project Structure

```text
echo-app/
├── CMakeLists.txt
├── build.sh
├── cmake/
│   └── CommonConfig.cmake
├── client/
│   ├── CMakeLists.txt
│   └── source/
│       └── client.cpp
├── server/
│   ├── CMakeLists.txt
│   └── source/
│       └── server.cpp
├── tests/
├── tools/
│   └── googletest/
└── README.md
```

## Requirements

- CMake >= 3.20
- C++17 compatible compiler (GCC or Clang)
- Boost libraries (System component)
- Linux environment

For optional unit testing:
- GoogleTest (included under `tools/googletest`)

### Install dependencies (Ubuntu / WSL)

```bash
sudo apt update
sudo apt install build-essential cmake libboost-dev libboost-system-dev
```

## Build

The easiest way to build the project is using the provided `build.sh` script.

Make the script executable:

```bash
chmod +x build.sh
```

Run it:

```bash
./build.sh
```

The script performs the following steps:

1. Removes previous `build` and `bin` directories.
2. Configures the CMake project in Release mode.
3. Builds the client and server using all available CPU cores.
4. Runs the registered tests.
5. Installs the executables into the `bin/` directory.

### build.sh

```bash
#!/bin/bash

# Clean previous build
rm -rf build bin

# Configure
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DDEMO_INSTALL_BIN=bin \
    -DCMAKE_INSTALL_PREFIX="$PWD"

# Build
cmake --build build -j$(nproc)

# Run tests
ctest --test-dir build --output-on-failure

# Install
cmake --install build
```

After a successful build, the executables are available in:

```text
bin/
├── client
└── server
```

**Note:** The script runs CTest, but tests must be enabled in the CMake configuration (`DEMO_BUILD_TESTS=ON`) to build and register GoogleTest tests.

## Build Configuration

The project uses CMake options to control which executables are built.

| Option | Default | Description |
|---|---|---|
| `BUILD_CLIENT` | ON | Build the TCP client |
| `BUILD_SERVER` | ON | Build the TCP server |
| `AV_BUILD_TESTS` | OFF | Enable GoogleTest integration |
| `DEMO_INSTALL_BIN` | Empty | Installation directory for executables |

## Manual Build

If you prefer to configure and build manually:

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

## Build Individual Applications

Build only the server:

```bash
cmake -S . -B build-server \
    -DBUILD_CLIENT=OFF \
    -DBUILD_SERVER=ON

cmake --build build-server -j$(nproc)
```

Build only the client:

```bash
cmake -S . -B build-client \
    -DBUILD_CLIENT=ON \
    -DBUILD_SERVER=OFF

cmake --build build-client -j$(nproc)
```

## Run

### 1. Start the server

```bash
./bin/server
```

The server listens on the configured TCP port (default: `5555`).

### 2. Start the client

In another terminal:

```bash
./bin/client
```

![](images/echo_app.png)

### 3. Test using Netcat

You can also test the server without the C++ client:

```bash
nc localhost 5555
```
![](images/nc.png)

Enter messages to test the TCP communication.

## Technologies

- **C++17** – Modern C++ language features.
- **Boost.Asio** – Asynchronous TCP networking.
- **CMake** – Build system and target configuration.
- **GoogleTest** – Unit testing framework.
- **Linux** – Process management, sockets, file descriptors and debugging.
# Mini-VectorForge

A modular, file-backed vector storage and similarity search engine built using **C++17 and Object-Oriented Programming**.

Mini-VectorForge stores fixed-dimensional numerical vectors, supports multiple distance metrics, performs Top-K similarity searches, and reconstructs its state from an append-only event log.

## Features

- **Vector Storage:** Store vectors using unique IDs with fixed dimensionality.
- **Insert and Update:** Insert new vectors or update existing vectors.
- **Deletion:** Delete vectors using their IDs.
- **Multiple Distance Metrics:**
  - L2 (Euclidean) distance
  - Cosine distance
  - Dot-product-based distance
- **Top-K Search:** Retrieve the K closest vectors in ascending score order.
- **Runtime Metric Selection:** Switch between distance metrics without restarting the application.
- **Event Logging:** Record insertions and deletions in an append-only log.
- **Recovery:** Reconstruct the vector store by replaying logged events.
- **Search Observer:** Optionally inspect visited vector IDs and their scores during search.
- **Modular Design:** Separate storage, metrics, search algorithms, logging, and engine responsibilities.

## Project Structure

```text
Mini-VectorForge/
├── include/
│   └── vectorforge/
│       ├── vector_store.hpp
│       ├── distance_metric.hpp
│       ├── search.hpp
│       ├── event_logger.hpp
│       ├── vector_forge.hpp
│       └── console_search_observer.hpp
├── src/
│   ├── vector_store.cpp
│   ├── distance_metric.cpp
│   ├── search.cpp
│   ├── event_logger.cpp
│   ├── vector_forge.cpp
│   └── main.cpp
├── tests/
│   ├── test_vector_store.cpp
│   ├── test_distance_metric.cpp
│   ├── test_search.cpp
│   ├── test_event_logger.cpp
│   ├── test_vector_forge.cpp
│   ├── test_recovery.cpp
│   └── test_search_observer.cpp
├── data/
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Technologies

- C++17
- Standard Template Library (STL)
- CMake
- GCC / MinGW
- CTest

## Build Instructions

### Prerequisites

- C++17-compatible compiler
- CMake 3.16 or newer
- MinGW Makefiles support on Windows

### Configure the project

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
    -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe"
```

### Build

```powershell
cmake --build build
```

### Run the application

```powershell
.\build\vectorforge.exe
```

## CLI Commands

The application supports the following commands:

| Command | Description |
|---|---|
| `INSERT <id> <v1> ... <vn>` | Insert or update a vector |
| `DELETE <id>` | Delete a vector |
| `SEARCH <k> <q1> ... <qn>` | Find the K closest vectors |
| `METRIC <name>` | Change the distance metric |
| `RECOVER` | Rebuild the vector store from the event log |
| `HELP` | Display available commands |
| `QUIT` | Exit the application |

Supported metric names: `l2`, `cosine`, and `dot`.

### Example

For a three-dimensional vector store:

```text
INSERT A 1 2 3
INSERT B 4 5 6
INSERT C 1 1 1

SEARCH 2 1 2 3

METRIC cosine

SEARCH 2 1 2 3

DELETE B

RECOVER

QUIT
```

## Search Metrics

All metrics are represented as scores where **a lower score indicates a closer match**.

| Metric | Score |
|---|---|
| L2 | Euclidean distance |
| Cosine | 1 − cosine similarity |
| Dot | Negative dot product |

The cosine metric rejects zero vectors because cosine similarity is undefined for them.

## Testing

The project includes seven test suites covering its main components.

Run all tests using:

```powershell
ctest --test-dir build --output-on-failure
```

Test coverage includes:

- Vector insertion, update, deletion, and validation.
- Distance metric calculations.
- Top-K search and result ordering.
- Event logging and sequence numbering.
- Engine operations.
- Recovery from event logs.
- Search observer notifications.

## Design and OOP Concepts

The project demonstrates several object-oriented programming concepts:

- **Encapsulation:** Internal storage and implementation details are separated behind class interfaces.
- **Abstraction:** Distance metrics and search algorithms are represented through abstract interfaces.
- **Inheritance and Polymorphism:** Different metric and search implementations share common interfaces.
- **Composition:** The main engine combines storage, logging, metrics, and search components.
- **RAII:** File resources are managed through object lifetimes.
- **Smart Pointers:** `std::unique_ptr` manages dynamically selected strategies.
- **Strategy Pattern:** Distance metrics and search algorithms can be replaced at runtime.

## Future Improvements

Potential extensions include:

- More efficient Top-K selection using a heap.
- Additional distance metrics.
- Persistent vector indexing.
- More extensive automated tests.
- Configurable vector dimensionality through the CLI.

## Author

Developed as an Object-Oriented Programming project using C++17.
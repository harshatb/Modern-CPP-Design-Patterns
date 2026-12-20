# Smart pointers and design patterns • C++20

Each example is a separate program from the supplied study notes. Start with **factory** to see ADASFactory create ACCService and AEBService. Then try **observer** to watch ACCController unsubscribe before the last speed update. Compare **proxy** (service access) with **adapter** (interface translation).

## Windows • VS Code and PowerShell

Open this folder in VS Code. Use Visual Studio 2022 or newer with Desktop development with C++ and a compatible CMake. These paths assume the Visual Studio generator.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --parallel 4
.\build\Release\factory.exe
.\build\Release\observer.exe
.\build\Release\thread_pool.exe
Push-Location build
ctest -C Release --output-on-failure
Pop-Location
~~~

To build only one example after configuring, use its target name from the table.

~~~powershell
cmake --build build --config Release --target state
.\build\Release\state.exe
~~~

## Linux • GCC with C++20 support

~~~sh
cmake -S . -B build
cmake --build build -j 4
./build/factory
(cd build && ctest --output-on-failure)
~~~

## Compare the examples

The reference files contain the extracted listings with PDF page numbers and page breaks removed. The page column gives the starting PDF page. The runnable copies preserve the original names and examples. C++20 enables jthread. Each target has its own main, so avoid compiling all source files into one executable.

| PDF page | CMake target and source | Extracted listing |
|---|---|---|
| 3 | [solid](src/solid.cpp) | [PDF text](reference/solid.txt) |
| 8 | [inheritance](src/inheritance.cpp) | [PDF text](reference/inheritance.txt) |
| 8 | [association](src/association.cpp) | [PDF text](reference/association.txt) |
| 9 | [aggregation](src/aggregation.cpp) | [PDF text](reference/aggregation.txt) |
| 10 | [composition](src/composition.cpp) | [PDF text](reference/composition.txt) |
| 11 | [unique_ptr_demo](src/unique_ptr_demo.cpp) | [PDF text](reference/unique_ptr_demo.txt) |
| 14 | [shared_ptr_demo](src/shared_ptr_demo.cpp) | [PDF text](reference/shared_ptr_demo.txt) |
| 18 | [weak_ptr_demo](src/weak_ptr_demo.cpp) | [PDF text](reference/weak_ptr_demo.txt) |
| 19 | [singleton](src/singleton.cpp) | [PDF text](reference/singleton.txt) |
| 20 | [factory](src/factory.cpp) | [PDF text](reference/factory.txt) |
| 23 | [event](src/event.cpp) | [PDF text](reference/event.txt) |
| 25 | [method](src/method.cpp) | [PDF text](reference/method.txt) |
| 26 | [field](src/field.cpp) | [PDF text](reference/field.txt) |
| 28 | [observer](src/observer.cpp) | [PDF text](reference/observer.txt) |
| 32 | [strategy](src/strategy.cpp) | [PDF text](reference/strategy.txt) |
| 33 | [facade](src/facade.cpp) | [PDF text](reference/facade.txt) |
| 35 | [object_pool](src/object_pool.cpp) | [PDF text](reference/object_pool.txt) |
| 37 | [state](src/state.cpp) | [PDF text](reference/state.txt) |
| 39 | [producer_consumer](src/producer_consumer.cpp) | [PDF text](reference/producer_consumer.txt) |
| 41 | [camera](src/camera.cpp) | [PDF text](reference/camera.txt) |
| 43 | [vehicle_inputs](src/vehicle_inputs.cpp) | [PDF text](reference/vehicle_inputs.txt) |
| 46 | [odd_even](src/odd_even.cpp) | [PDF text](reference/odd_even.txt) |
| 48 | [adapter](src/adapter.cpp) | [PDF text](reference/adapter.txt) |
| 50 | [builder](src/builder.cpp) | [PDF text](reference/builder.txt) |
| 52 | [proxy](src/proxy.cpp) | [PDF text](reference/proxy.txt) |
| 55 | [vector_demo](src/vector_demo.cpp) | [PDF text](reference/vector_demo.txt) |
| 58 | [thread_pool](src/thread_pool.cpp) | [PDF text](reference/thread_pool.txt) |
| 61 | [single_writer](src/single_writer.cpp) | [PDF text](reference/single_writer.txt) |

## Changes for the build

- Replaced GCC-specific bits/stdc++.h with standard headers via standard.hpp. Added explicit deque and cstdlib includes where used.
- Added iostream, namespace setup and short main functions to the four relationship fragments. The aggregation driver calls the external Sensor directly after constructing EVTSystem.
- Rejoined a wrapped comment in camera.cpp so the word input is part of the comment.
- The vector example follows the [reference cited in the notes](https://stackoverflow.com/questions/5159061/implementation-of-vector-in-c). Review attribution and reuse terms before public redistribution.

CTest runs the demonstrations as smoke tests. It checks exit status and timeout. Thread output order, addresses and generated values may vary. These teaching implementations have limitations. For example, the custom shared pointer uses a plain reference count, and the custom vector owns a raw allocation without safe copy operations. Avoid sharing that count across threads or copying the vector.

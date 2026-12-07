author: [jakseluz](https://github.com/jakseluz)
# GDPRCleaner

is a console tool (CLI) which operates on text/ CSV/ log files and searches them for personal data such as: e-mails, PESELs, IP addresses and then hashes them, to finally generate a report on what has been hidden (using an external json library).

It also uses the Boost library in order to parse command arguments efficiently.

## Usage
1. Clone the repository
    ```bash
    git clone https://github.com/jakseluz/GDPRCleaner.git
    cd GDPRCleaner
    ```
2. Build the project
    ```bash
    cmake -S . -B build -G Ninja
    cmake --build build
    ```
3. Run the GDPRCleaner with '-h' option to get info about its other options
    ```bash
    ./build/GDPRCleaner -h
    ```
## Tests
(how to run them)\

After the project is built, run:
```bash
./build/unit_tests
```
or
```bash
ctest --test-dir build --output-on-failure
```
or (if you want to run specific tests, where 'validators' is the name of a test case):
```bash
./build/unit_tests "[validators]"
```

## Used tools
- C++ (20/23)
    - modules (C++20)
    - string_views (C++17)
    - ranges algorithm (C++20)
    - regex
    - filesystem (C++17)
- CMake
- Boost.Program_options -> parses cli arguments and automatically generates required ones
- Catch2 -> tests
- nlohmann/json -> saves the final report

# AI use
**no code was generated and just copied without understanding**
- to get an idea for a simple project **(just to fit the project requirements and to have more time for the thesis project)**
- to construct the [Cmake file](./CMakeLists.txt)
- to plan the implementation with its details
- fragments of code responsible for dealing with directories
- code for calculating hashes and report generating
- debugging (including a story about a Polish character inside the project directory path :P)
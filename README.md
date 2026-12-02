# GDPRCleaner

is a console tool (CLI) which operates on text/ CSV/ log files and searches them for personal data such as: e-mails, phone numbers, PESELs, IP addresses, credit card details, and then hashes them, to finally generate a report on what has been hidden.

It uses a JSON file containing rules (handled by an external library), as well as the Boost library in order to parse command arguments efficiently.

More: TBA soon.


## Used tools
- C++
- CMake
- nlohmann/json -> reads rules file and saves the final report
- Boost.Program_options -> parses cli arguments and automatically generates required ones
- Catch2 -> tests

# AI use
- to get an idea for a simple project
- to construct the [Cmake file](./CMakeLists.txt)
- to plan the implementation
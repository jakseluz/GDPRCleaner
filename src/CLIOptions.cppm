module;

#include <filesystem>
#include <string>

export module CLIOptions;

export struct CLIOptions {
    std::filesystem::path input_path = "examples/";
    std::filesystem::path output_path = "outputs/";
    std::filesystem::path config_path = "config.json";
    std::filesystem::path report_path = "report.json";
    std::string mode = "mask"; // "mask" | "hash"
};
module;

#include <string_view>
#include <filesystem>

namespace fs = std::filesystem;

export module cleaner;

export bool is_valid_pesel(std::string_view pesel_number);
export bool is_valid_ipv4(std::string_view ipv4);
export std::string anonymise_text(std::string_view original_text);
export bool anonymise(fs::path& input_path, fs::path& output);
export bool anonymise_file(fs::path input_path, fs::path output_file);
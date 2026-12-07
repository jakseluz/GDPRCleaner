module;

#include <string_view>
#include <filesystem>
#include <format>

namespace fs = std::filesystem;

export module cleaner;

export struct HashStrategy{
    std::string salt;

    std::string operator()(std::string_view data) const {
        std::size_t h1 = std::hash<std::string_view>{}(data);
        std::size_t h2 = std::hash<std::string_view>{}(salt);
        std::size_t combined = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));

        return std::format("[HASH:{:016x}]", combined);
    }
};

export struct Config{
    // bool mask_pesel = true;
    // bool mask_email = true;
    // bool mask_ipv4 = true;
    std::string mode = "hash"; // "mask" albo "hash"
    std::string salt = "shrek";
};

export Config load_config(const fs::path& config_path);
export bool is_valid_pesel(std::string_view pesel_number);
export bool is_valid_ipv4(std::string_view ipv4);
export std::string anonymise_text(std::string_view original_text);
export bool anonymise(fs::path& input_path, fs::path& output, std::string_view mode);
export bool anonymise_file(fs::path input_path, fs::path output_file);
module;

#include <string_view>

export module cleaner;

export bool is_valid_pesel(std::string_view pesel_number);
export bool is_valid_ipv4(std::string_view ipv4);
export std::string anonymise(std::string_view original_text);
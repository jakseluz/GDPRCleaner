module;

#include <string_view>

export module cleaner;

export bool validatePESEL(std::string_view pesel_number);
export bool validateIPv4(std::string_view ipv4);
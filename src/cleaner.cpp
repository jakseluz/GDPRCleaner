module;

#include <iostream>
#include <string_view>
#include <string>
#include <ranges>
#include <algorithm>
#include <regex>
#include <charconv>

module cleaner;

bool validatePESEL(std::string_view pesel_number){
    if(pesel_number.size() != 11){
        return false;
    }

    bool numbers = std::ranges::all_of(pesel_number, [](unsigned char c){
        return std::isdigit(c);
    });
    if (!numbers){
        return false;
    }

    int weights[] = {1, 3, 7, 9, 1, 3, 7, 9, 1, 3, 1};
    int sum = 0;
    for(int i = 0; i < 11; i++){
        sum += weights[i] * pesel_number[i];
    }
    return sum % 10 == 0;
}


bool validateIPv4(std::string_view ipv4){
    std::regex r(R"(\b(?:\d{1,3}\.){3}\d{1,3}\b)");
    if(!std::regex_match(ipv4.begin(), ipv4.end(), r)){
        return false;
    }
    for(auto c: ipv4 | std::views::split('.')){
        int number{};
        std::string_view part(c.begin(), c.end());
        std::from_chars(part.data(), part.data() + part.size(), number);
        if(number < 0 || number > 255){
            return false;
        }
        if(part.size() > 1 && part.front() == '0'){
            return false;
        }
    }
    return true;
}

std::string anonymise(std::string_view original_text){
    std::string result{};
    result.reserve(original_text.size());
    
    std::regex r(R"(([\w!#\$%&'*+-/=?\^{|}]+@[A-Za-z.-]+\.[A-Za-z]{2,})|(\b(?:\d{1,3}\.){3}\d{1,3}\b)|(\b\d{11}\b))");

    using SvRegexIt = std::regex_iterator<std::string_view::const_iterator>;
    SvRegexIt it(original_text.begin(), original_text.end(), r);

    return "";
}
module;

#include <iostream>
#include <string_view>
#include <string>
#include <ranges>
#include <algorithm>
#include <regex>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <functional>
#include <nlohmann/json.hpp>
#include <vector>

namespace fs = std::filesystem;
using json = nlohmann::json;

module cleaner;


std::string hash_value(std::string_view value, std::string_view salt) {
    std::size_t h1 = std::hash<std::string_view>{}(value);
    std::size_t h2 = std::hash<std::string_view>{}(salt);
    std::size_t combined = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));

    return std::format("[HASH:{:016x}]", combined);
}


bool is_valid_pesel(std::string_view pesel_number){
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
        sum += weights[i] * (pesel_number[i] - '0');
    }
    return sum % 10 == 0;
}


bool is_valid_ipv4(std::string_view ipv4){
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

std::string apply_anonim(std::string mask, std::string_view mode, std::string_view value){
    if(mode == "hash"){
        return hash_value(value, "shrek");
    }
    return mask;
}

std::string anonymise_text(std::string_view original_text, FileStat& stat, std::string_view mode){
    std::string result{};
    result.reserve(original_text.size());
    
    std::regex r(R"(([\w!#\$%&'*+-/=?\^{|}]+@[A-Za-z.-]+\.[A-Za-z]{2,})|(\b(?:\d{1,3}\.){3}\d{1,3}\b)|(\b\d{11}\b))"); // e-mail, IPv4, PESEL

    using SvRegexIt = std::regex_iterator<std::string_view::const_iterator>;
    SvRegexIt it(original_text.begin(), original_text.end(), r);
    auto end = SvRegexIt();

    auto last_pos = original_text.begin();

    for(SvRegexIt i = it; i != end; i++){
        /*std::match_results<std::string_view::const_iterator>*/const auto& match = *i;
        result.append(last_pos, match[0].first);

        if(match[1].matched){
            std::string_view candidate(match[1].first, match[1].second);
            result.append(apply_anonim("[e-mail]", mode, candidate));
            ++stat.email_count;
        }
        else if(match[2].matched){
            std::string_view candidate(match[2].first, match[2].second);
            if(is_valid_ipv4(candidate)){
                result.append(apply_anonim("[IPv4]", mode, candidate));
                ++stat.ipv4_count;
            }else{
                result.append(candidate);
            }
        }else if(match[3].matched){
            std::string_view candidate(match[3].first, match[3].second);
            if(is_valid_pesel(candidate)){
                result.append(apply_anonim("[PESEL]", mode, candidate));
                ++stat.pesel_count;
            }else{
                result.append(candidate);
            }
        }

        last_pos = match[0].second;
    }

    result.append(last_pos, original_text.end());

    return result;
}


ScanReport anonymise(fs::path& input_path, fs::path& output_path, std::string_view mode){
    if(!fs::exists(input_path)){
        throw std::runtime_error("Invalid input path!");
    }

    fs::path canonical_in = fs::weakly_canonical(input_path);
    fs::path canonical_out = fs::weakly_canonical(output_path);

    auto [in_end, out_pos] = std::mismatch(
        canonical_in.begin(), canonical_in.end(),
        canonical_out.begin(), canonical_out.end()
    );
    if (in_end == canonical_in.end()) {
        throw std::runtime_error("The output catalogue cannot be located inside the input catalogue!");
    }

    std::vector<fs::path> files_to_process;

    for(const auto& entry: fs::recursive_directory_iterator(
            input_path, fs::directory_options::skip_permission_denied)){
        if(entry.is_regular_file()){
            files_to_process.push_back(entry.path());
        }
    }

    ScanReport report{};

    for(const auto& input_file: files_to_process){
        fs::path relative_path = fs::relative(input_file, input_path);
        
        fs::path output_file = output_path / relative_path;

        // mkdir -p
        if(output_file.has_parent_path()){
            fs::create_directories(output_file.parent_path());
        }

        std::cout << "Processing file: " << input_file << " -> " << output_file << std::endl;

        FileStat stat;
        stat.filename = input_file.filename().string();

        anonymise_file(input_file, output_file, stat, mode);

        report.total_files_processed++;
        report.total_pesel += stat.pesel_count;
        report.total_email += stat.email_count;
        report.total_ipv4  += stat.ipv4_count;
        report.files.push_back(std::move(stat));
    }

    return report;
}


bool anonymise_file(fs::path input_path, fs::path output_path, FileStat& stat, std::string_view mode){
    std::ifstream in(input_path, std::ios::binary);

    if(!in.is_open()){
        throw std::runtime_error("Cannot open the file: " + input_path.string());
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();


    std::string cleaned = anonymise_text(content, stat, mode);

    
    std::ofstream out(output_path, std::ios::binary);
    if(!out.is_open()){
        throw std::runtime_error("Cannot save the file: " + output_path.string());
    }
    out << cleaned;

    return false;
}

void save_report(const ScanReport& report, const fs::path& output_report_path){
    nlohmann::json j;

    j["summary"] = {
        {"files_processed", report.total_files_processed},
        {"total_anonymized", report.total_pesel + report.total_email + report.total_ipv4},
        {"by_type", {
            {"pesel", report.total_pesel},
            {"email", report.total_email},
            {"ipv4",  report.total_ipv4}
        }}
    };

    j["files"] = nlohmann::json::array();
    for (const auto& f : report.files) {
        j["files"].push_back({
            {"file",  f.filename},
            {"pesel", f.pesel_count},
            {"email", f.email_count},
            {"ipv4",  f.ipv4_count}
        });
    }

    std::ofstream out(output_report_path);
    if (!out.is_open()) {
        throw std::runtime_error("Nie mozna zapisac raportu: " + output_report_path.string());
    }

    out << j.dump(4) << '\n';
}
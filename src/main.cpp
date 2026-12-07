module;

#include <iostream>
#include <filesystem>
#include <boost/program_options.hpp>

import CLIOptions;
import cleaner;

namespace po = boost::program_options;
namespace fs = std::filesystem;

int main(int argc, char* argv[]){
    CLIOptions options;
    std::string method = "mask";

    po::options_description desc("GDPRCleaner is meant to anonimize some data inside the text files\nCommand options:");
    desc.add_options()
        ("help,h", "Prints this help message")
        ("input,i", po::value<fs::path>(&options.input_path)->required(), "Path to the input catalogue")
        ("output,o", po::value<fs::path>(&options.output_path)->required(), "Path to the output catalogue")
        ("report,r", po::value<fs::path>(&options.report_path)->default_value("report.json"), "JSON output report")
        ("mode,m", po::value<std::string>(&options.mode)->default_value("mask"), "Replacing mode (mask/ hash)");

    po::variables_map vm;
    try{
        po::store(po::parse_command_line(argc, argv, desc), vm);
        
        if(vm.count("help")){
            std::cout << desc << std::endl;
            return 0;
        }

        po::notify(vm);

        if(vm.count("mode")){
            method = vm["mode"].as<std::string>();
        }

    } catch (const po::error& e){
        std::cerr << "Invalid command: " << e.what() << std::endl << std::endl << desc << std::endl;
        return 1;
    }

    try{
        ScanReport report = anonymise(options.input_path, options.output_path, method);

        if(vm.count("report")){
            save_report(report, options.report_path);
        }
    }catch(const std::exception& e){
        std::cerr << "Serious problem: " << e.what() << std::endl;
        return 1;
    }


    
    std::cout << "GDPRCleaner says \"H-E-L-L-O!\"" << std::endl;

    return 0;
}
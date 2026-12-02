#include <iostream>
#include <filesystem>
#include <boost/program_options.hpp>

namespace po = boost::program_options;
namespace fs = std::filesystem;

int main(int argc, char* argv[]){
    po::options_description desc("GDPRCleaner is meant to anonimize some data inside the text files\nCommand options:");
    desc.add_options()
        ("help,h", "Prints this help message");
        //("input,i", po::value<fs::path>());

    po::variables_map vm;
    try{
        po::store(po::parse_command_line(argc, argv, desc), vm);
        
        if(vm.count("help")){
            std::cout << desc << std::endl;
            return 0;
        }
    } catch (const po::error& e){
        std::cerr << "Invalid command: " << e.what() << std::endl << std::endl << desc << std::endl;
        return 1;
    }

    
    
    std::cout << "GDPRCleaner says \"H-E-L-L-O!\"" << std::endl;

    return 0;
}
#include "CLI/CLI.hpp"
#include <CLI/CLI.hpp>

#include <compare>
#include <iostream>
#include <string>

int main(int argc, char **argv) {
    CLI::App app{"Genshin Artifact Engine"};
    app.set_version_flag("-V,--version", GI_VERSION);


    // Stuff starts here
    CLI11_PARSE(app, argc, argv);
    
    std::cout << app.get_name();
}

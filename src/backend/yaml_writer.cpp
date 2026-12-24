#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "yaml_writer_shared_lib.h"
#include <yaml-cpp/yaml.h>

void yaml_mutator(const char path, winuxColors color_args[], unsigned int size_of_winux_arr) 
{

    std::string buffer;

    std::string buffer_color;

    YAML::Node yaml_config_file = YAML::LoadFile(path);

    for (int i = 0; i < size_of_winux_arr; i++) {
        
        std::stringstream ss (color_args[i]->path);
        while (std::getline(ss,buffer,'.')) {
            
        }
    }

}
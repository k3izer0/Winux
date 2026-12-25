#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "yaml_writer_shared_lib.h"
#include <yaml-cpp/yaml.h>

void yaml_mutator(const char path[], winuxColors color_args[], unsigned int size_of_winux_arr) 
{

    std::string buffer;

    std::string buffer_color;

    YAML::Node yaml_config_file;

    try{
    
        yaml_config_file = YAML::LoadFile(path);
        
    }
    catch(YAML::Exception) {
        return;
    }
    

    
    int check_if_stream_has_ended;
    
    for (int i = 0; i < size_of_winux_arr; i++) {
        
        YAML::Node current_node = yaml_config_file;
        std::stringstream ss (color_args[i].path);

        while (std::getline(ss,buffer,'.')) {

        check_if_stream_has_ended = ss.peek();

        if(check_if_stream_has_ended == EOF) {
            if(!current_node[buffer].IsDefined()) {
                //needa debug message here later on
                //might remove this check , depends on what I will use this mutator for.
                return;
            }
            current_node[buffer] = color_args[i].value;
            break;
        }
        
        if(!current_node.IsMap()) {
            //needa debug message here later on
            return;
        }
        
        current_node = current_node[buffer];
        }
    }

    std::ofstream final_output_of_yaml_file(path);

    final_output_of_yaml_file << yaml_config_file;

}
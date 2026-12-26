#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "yaml_writer_shared_lib.h"
#include <yaml-cpp/yaml.h>
#include "log.h"
#include "init_logger.h"

void yaml_mutator(const char path[], winuxColors color_args[], unsigned int size_of_winux_arr) 
{

    init_logger();

    log_info("debugger for C++ yaml mutator was successfully initilized!");

    std::string buffer;

    std::string buffer_color;

    YAML::Node yaml_config_file;

    try{

        yaml_config_file = YAML::LoadFile(path);

    }
    catch(YAML::Exception) {
        log_error("could not find the path to the yaml file");
        return;
    }

    int check_if_stream_has_ended;

    for (int i = 0; i < size_of_winux_arr; i++) {

        YAML::Node current_node = yaml_config_file;
        std::stringstream ss (color_args[i].path);

        while (std::getline(ss,buffer,'.')) {

            check_if_stream_has_ended = ss.peek();

            if(check_if_stream_has_ended == EOF) {

                if(current_node.IsMap()) {
                    if(!current_node[buffer].IsDefined()) {
                        log_error("the variable 'current_node' is not defined");
                        return;
                    }

                    current_node[buffer] = color_args[i].value;
                }
                else if (current_node.IsSequence()) {
                    int index = std::stoi(buffer);
                    current_node[index] = color_args[i].value;
                }

                break;
            }

            else if (current_node.IsMap()) {
                current_node = current_node[buffer];
            }
            else if (current_node.IsSequence()) {
                log_info("info for developer: 'current_node.IsSequence()' statements was reached");
                int index = std::stoi(buffer);
                current_node = current_node[index];
            }
        }
    }

    std::ofstream final_output_of_yaml_file(path);

    final_output_of_yaml_file << yaml_config_file;

}
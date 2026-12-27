#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <exception>
#include "yaml_writer_shared_lib.h"
#include <yaml-cpp/yaml.h>
#include "log.h"

void yaml_mutator(const char path[], winuxColors color_args[], unsigned int size_of_winux_arr)
{
    log_info("C++ YAML mutator initialized!");

    std::string buffer;
    YAML::Node yaml_config_file;

    try {
        yaml_config_file = YAML::LoadFile(path);
    }
    catch (const YAML::Exception&) {
        log_error("could not find or load the YAML file");
        return;
    }

    int check_if_stream_has_ended;

    for (unsigned int i = 0; i < size_of_winux_arr; i++) {

        YAML::Node current_node = yaml_config_file;
        std::stringstream ss(color_args[i].path);

        while (std::getline(ss, buffer, '.')) {

            check_if_stream_has_ended = ss.peek();

            if (check_if_stream_has_ended == EOF) {

                if (current_node.IsMap()) {

                    if (!current_node[buffer].IsDefined()) {
                        log_error("YAML map key does not exist");
                        return;
                    }

                    current_node[buffer] = color_args[i].value;
                }
                
                else if (current_node.IsSequence()) {

                    try {
                        int index = std::stoi(buffer);

                        if (index < 0 ||
                            static_cast<std::size_t>(index) >= current_node.size()) {
                            log_error("YAML sequence index is out of range");
                            return;
                        }

                        current_node[index] = color_args[i].value;
                    }
                    catch (const std::exception&) {
                        log_error("invalid YAML sequence index");
                        return;
                    }
                }

                else {
                    log_error("final YAML node is neither a map nor a sequence");
                    return;
                }

                break;
            }

            else if (current_node.IsMap()) {

                YAML::Node next_node = current_node[buffer];

                if (!next_node.IsDefined()) {
                    log_error("YAML map key does not exist");
                    return;
                }

                current_node.reset(next_node);
            }

            else if (current_node.IsSequence()) {

                try {
                    int index = std::stoi(buffer);

                    if (index < 0 ||
                        static_cast<std::size_t>(index) >= current_node.size()) {
                        log_error("YAML sequence index is out of range");
                        return;
                    }

                    YAML::Node next_node = current_node[index];
                    current_node.reset(next_node);
                }
                catch (const std::exception&) {
                    log_error("invalid YAML sequence index");
                    return;
                }
            }

            else {
                log_error("cannot navigate further into this YAML node");
                return;
            }
        }
    }

    std::ofstream final_output_of_yaml_file(path);

    if (!final_output_of_yaml_file.is_open()) {
        log_error("could not open YAML output file");
        return;
    }

    final_output_of_yaml_file << yaml_config_file;
    final_output_of_yaml_file.close();

    if (!final_output_of_yaml_file) {
        log_error("failed to write YAML output");
        return;
    }

    log_info("YAML configuration successfully updated");
}

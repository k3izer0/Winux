#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "yaml_writer_shared_lib.h"
#include <yaml-cpp/yaml.h>

void yaml_mutator(const char path, winuxColors color_args[], unsigned int size_of_winux_arr) 
{

    YAML::Node yaml_config_file = YAML::LoadFile(path);

}
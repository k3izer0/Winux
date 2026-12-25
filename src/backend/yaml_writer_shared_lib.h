#ifndef yaml_writer_shared_lib_h
#define yaml_writer_shared_lib_h

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
 
 const char *path;
 const char *value;

}winuxColors;

void yaml_mutator(const char path[], winuxColors color_args[], unsigned int size_of_winux_arr);

#ifdef __cplusplus
}
#endif

#endif
#ifndef theme_writer_h
#define theme_writer_h

void write_into_terminal(char path_of_json[]);

void write_into_oh_my_posh(char path_of_json[]);

extern char tacky_borders[256];
extern char terminal[256];
extern char cava[256];
extern char oh_my_posh[256];

#endif
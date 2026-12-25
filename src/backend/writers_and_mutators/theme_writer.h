#ifndef theme_writer_h
#define theme_writer_h

void write_into_terminal(char path_of_json[]);

void write_into_oh_my_posh(char path_of_json[]);

void write_theme();

void write_into_tacky_borders(char path_of_tacky[]);

extern char tacky_borders[512];
extern char terminal[512];
extern char cava[512];
extern char oh_my_posh[512];

#endif
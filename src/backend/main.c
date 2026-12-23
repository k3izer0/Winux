#include <stdio.h>
#include "run_matugen.h"
#include "theme_writer.h"
#include "init_logger.h"

int main()
{
    init_logger();

    write_theme();

    write_into_oh_my_posh(oh_my_posh);
    write_into_terminal(terminal);

    return 0;
}
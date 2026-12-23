#include <stdio.h>
#include "run_matugen.h"
#include "theme_writer.h"
#include "init_logger.h"

int main()
{
    init_logger();

    write_into_oh_my_posh(terminal);
    write_into_terminal(oh_my_posh);

    return 0;
}
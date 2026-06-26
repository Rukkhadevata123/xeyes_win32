#include <windows.h>

#include "app.h"

int WINAPI wWinMain(HINSTANCE instance,
                    HINSTANCE previous_instance,
                    PWSTR command_line,
                    int show_command)
{
    (void)previous_instance;
    (void)command_line;
    return RunApp(instance, show_command);
}

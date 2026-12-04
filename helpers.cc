#include "helpers.h"

bool
parse_cli_args (int* part, const String** file_path, Arena* arena, int argc, char** argv)
{
    if (argc != 3)
    {
        return false;
    }

    const String* part_string = string_create (arena, argv[1]);
    if (part_string == NULL)
    {
        return false;
    }
    char part_char;
    if (not string_get (&part_char, part_string, 0))
    {
        return false;
    }

    if (part_char == '1')
    {
        *part = 1;
    }
    else if (part_char == '2')
    {
        *part = 2;
    }
    else
    {
        return false;
    }

    const String* path_string = string_create (arena, argv[2]);
    if (path_string == NULL)
    {
        return false;
    }
    *file_path = path_string;

    return true;
}

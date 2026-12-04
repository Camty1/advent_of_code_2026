#include <stdio.h>

#include "helpers.h"
#include "utils.h"

bool
char_to_pos (int* pos, char character)
{
    switch (character)
    {
    case 'r':
        *pos = 0;
        break;
    case 'o':
        *pos = 1;
        break;
    case 'y':
        *pos = 2;
        break;
    case 'g':
        *pos = 3;
        break;
    case 'b':
        *pos = 4;
        break;
    case 'v':
        *pos = 5;
        break;
    default:
        return false;
    }
    return true;
}

bool
part_one (int* result, const String* string)
{
    if (string == NULL)
    {
        return false;
    }

    *result = 0;
    int current_pos = 0;
    for (size_t i = 0; i < string->size; i++)
    {
        char current_char;
        if (not string_get (&current_char, string, i))
        {
            return false;
        }
        int next_pos = 0;
        if (not char_to_pos (&next_pos, current_char))
        {
            return false;
        }
        int step = 0;
        if (next_pos > current_pos)
        {
            step = next_pos - current_pos;
        }
        else
        {
            step = next_pos - current_pos + 6;
        }
        *result += step;
        current_pos = next_pos;
    }
    return true;
}

bool
part_two (int* result, const String* string)
{
    if (string == NULL)
    {
        return false;
    }

    Arena* arena = arena_create (1028);
    if (arena == NULL)
    {
        return false;
    }

    Array* count_array = array_create_type (arena, 6, int);
    if (count_array == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < string->size; i++)
    {
        char current_char;
        if (not string_get (&current_char, string, i))
        {
            return false;
        }

        int pos;
        if (not char_to_pos (&pos, current_char))
        {
            return false;
        }

        int* count_ptr = (int*)array_get (count_array, pos);
        if (count_ptr == NULL)
        {
            return false;
        }
        *count_ptr = (*count_ptr) + 1;
    }

    int i = 0;
    bool first = true;
    *result = 0;
    int previous = 0;
    while (first or i != 0)
    {
        i = ((i % 6) + 6) % 6;
        if (first)
        {
            first = false;
        }

        int* count_ptr = (int*)array_get (count_array, i);
        if (*count_ptr)
        {
            if (previous == 0 and i != 0)
            {
                previous = 6;
            }
            *result = (*result) + i - previous + 6 * (*count_ptr);
            previous = i;
        }
        i--;
    }

    arena_free (arena);
    return true;
}

int
main (int argc, char** argv)
{
    Arena* arena = arena_create (4 * 1028 * 1028);
    if (arena == NULL)
    {
        return 1;
    }

    int part;
    const String* file_path;
    if (not parse_cli_args (&part, &file_path, arena, argc, argv))
    {
        return 1;
    }

    char* path_c_str = string_c_str (arena, file_path);
    if (path_c_str == NULL)
    {
        return 1;
    }

    FILE* file = fopen (path_c_str, "r");
    if (file == NULL)
    {
        return 1;
    }

    const String* file_string = string_file_read (arena, file);
    fclose (file);
    if (file_string == NULL)
    {
        return 1;
    }
    const String* stripped_string = string_strip (arena, file_string);

    if (stripped_string == NULL)
    {
        return 1;
    }

    if (part == 1)
    {
        int result;
        if (not part_one (&result, stripped_string))
        {
            return 1;
        }
        printf ("%d\n", result);
    }
    else if (part == 2)
    {
        int result;
        if (not part_two (&result, stripped_string))
        {
            return 1;
        }
        printf ("%d\n", result);
    }

    arena_free (arena);
    return 0;
}

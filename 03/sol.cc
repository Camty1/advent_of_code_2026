#include "helpers.h"
#include "utils.h"

#include <stdio.h>

bool
part_one (int* result, List* rows)
{
    if (rows == NULL)
    {
        return false;
    }

    size_t num_rows = rows->size;
    const String* first_row = (const String*)list_get (rows, 0);
    if (first_row == NULL)
    {
        return false;
    }

    *result = 0;
    size_t num_cols = first_row->size;
    for (size_t row_idx = 0; row_idx < num_rows; row_idx++)
    {
        const String* row = (const String*)list_get (rows, row_idx);
        if (row == NULL)
        {
            return false;
        }

        for (size_t col_idx = 0; col_idx < num_cols; col_idx++)
        {
            char upper_left;
            if (not string_get (&upper_left, row, col_idx))
            {
                return false;
            }

            if (upper_left != '#')
            {
                continue;
            }

            size_t step = 1;
            while (row_idx + step < num_rows and col_idx + step < num_cols)
            {
                char upper_right;
                if (not string_get (&upper_right, row, col_idx + step))
                {
                    return false;
                }
                if (upper_right == '#')
                {
                    const String* other_row = (const String*)list_get (rows, row_idx + step);
                    if (other_row == NULL)
                    {
                        return false;
                    }

                    char lower_left;
                    if (not string_get (&lower_left, other_row, col_idx))
                    {
                        return false;
                    }

                    char lower_right;
                    if (not string_get (&lower_right, other_row, col_idx + step))
                    {
                        return false;
                    }

                    if (lower_left == '#' and lower_right == '#')
                    {
                        *result = (*result) + 1;
                    }
                }

                step++;
            }
        }
    }
    return true;
}

bool
part_two (int* result, List* rows)
{
    if (rows == NULL)
    {
        return false;
    }

    size_t num_rows = rows->size;
    const String* first_row = (const String*)list_get (rows, 0);
    if (first_row == NULL)
    {
        return false;
    }

    *result = 0;
    size_t num_cols = first_row->size;
    for (size_t row_idx = 0; row_idx < num_rows; row_idx++)
    {
        for (size_t col_idx = 0; col_idx < num_cols; col_idx++)
        {
            size_t row_steps = num_rows - row_idx;
            size_t col_steps = num_cols - col_idx;
            size_t num_steps = row_steps < col_steps ? row_steps : col_steps;
            for (size_t step = 1; step < num_steps; step++)
            {
                for (size_t rotation = 0; rotation < step; rotation++)
                {
                    size_t upper_left_row_idx = row_idx;
                    size_t upper_left_col_idx = col_idx + rotation;
                    const String* upper_left_row
                        = (const String*)list_get (rows, upper_left_row_idx);
                    if (upper_left_row == NULL)
                    {
                        return false;
                    }

                    char upper_left;
                    if (not string_get (&upper_left, upper_left_row, upper_left_col_idx))
                    {
                        return false;
                    }

                    if (upper_left != '#')
                    {
                        continue;
                    }

                    size_t upper_right_row_idx = row_idx + rotation;
                    size_t upper_right_col_idx = col_idx + step;
                    const String* upper_right_row
                        = (const String*)list_get (rows, upper_right_row_idx);
                    if (upper_right_row == NULL)
                    {
                        return false;
                    }

                    char upper_right;
                    if (not string_get (&upper_right, upper_right_row, upper_right_col_idx))
                    {
                        return false;
                    }

                    if (upper_right != '#')
                    {
                        continue;
                    }

                    size_t lower_left_row_idx = row_idx + step - rotation;
                    size_t lower_left_col_idx = col_idx;
                    const String* lower_left_row
                        = (const String*)list_get (rows, lower_left_row_idx);
                    if (lower_left_row == NULL)
                    {
                        return false;
                    }

                    char lower_left;
                    if (not string_get (&lower_left, lower_left_row, lower_left_col_idx))
                    {
                        return false;
                    }

                    if (lower_left != '#')
                    {
                        continue;
                    }

                    size_t lower_right_row_idx = row_idx + step;
                    size_t lower_right_col_idx = col_idx + step - rotation;
                    const String* lower_right_row
                        = (const String*)list_get (rows, lower_right_row_idx);
                    if (lower_right_row == NULL)
                    {
                        return false;
                    }

                    char lower_right;
                    if (not string_get (&lower_right, lower_right_row, lower_right_col_idx))
                    {
                        return false;
                    }

                    if (lower_right != '#')
                    {
                        continue;
                    }

                    *result = (*result) + 1;
                }
            }
        }
    }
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
    List* split_list = string_split (arena, stripped_string, '\n');

    if (part == 1)
    {
        int result;
        if (not part_one (&result, split_list))
        {
            return 1;
        }
        printf ("%d\n", result);
    }
    else if (part == 2)
    {
        int result;
        if (not part_two (&result, split_list))
        {
            return 1;
        }
        printf ("%d\n", result);
    }

    arena_free (arena);
    return 0;
}

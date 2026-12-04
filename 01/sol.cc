#include <stdio.h>

#include "helpers.h"
#include "utils.h"

bool
part_one (int* result, List* int_list)
{
    Arena* arena = arena_create (1028 * 1028);
    if (arena == NULL)
    {
        return false;
    }
    int max_val = 0;
    for (size_t i = 0; i < int_list->size; i++)
    {
        int* val_ptr = (int*)list_get (int_list, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr > max_val)
        {
            max_val = *val_ptr;
        }
    }

    Array* count_array = array_create_type (arena, max_val + 1, int);

    for (size_t i = 0; i < int_list->size; i++)
    {
        int* val_ptr = (int*)list_get (int_list, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr < 0)
        {
            return false;
        }

        int* val_count = (int*)array_get (count_array, *val_ptr);
        if (val_count == NULL)
        {
            return false;
        }

        *val_count = (*val_count) + 1;
    }

    int first = 0;
    int second = 0;
    int third = 0;
    int first_idx = 0;
    int second_idx = 0;
    int third_idx = 0;
    for (size_t i = 0; i < count_array->size; i++)
    {
        int* val_ptr = (int*)array_get (count_array, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr > first)
        {
            third = second;
            second = first;
            first = *val_ptr;

            third_idx = second_idx;
            second_idx = first_idx;
            first_idx = i;
        }
        else if (*val_ptr > second)
        {
            third = second;
            second = *val_ptr;

            third_idx = second_idx;
            second_idx = i;
        }
        else if (*val_ptr > third)
        {
            third = *val_ptr;

            third_idx = i;
        }
    }

    *result = first_idx * second_idx * third_idx;
    return true;
}

bool
part_two (int* result, List* int_list)
{
    Arena* arena = arena_create (1028 * 1028);
    if (arena == NULL)
    {
        return false;
    }
    int max_val = 0;
    for (size_t i = 0; i < int_list->size; i++)
    {
        int* val_ptr = (int*)list_get (int_list, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr > max_val)
        {
            max_val = *val_ptr;
        }
    }

    Array* count_array = array_create_type (arena, max_val + 1, int);

    for (size_t i = 0; i < int_list->size; i++)
    {
        int* val_ptr = (int*)list_get (int_list, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr < 0)
        {
            return false;
        }

        int* val_count = (int*)array_get (count_array, *val_ptr);
        if (val_count == NULL)
        {
            return false;
        }

        *val_count = (*val_count) + 1;
    }

    int first = count_array->size;
    int second = count_array->size;
    int third = count_array->size;
    int first_idx = 0;
    int second_idx = 0;
    int third_idx = 0;
    for (size_t i = 0; i < count_array->size; i++)
    {
        int* val_ptr = (int*)array_get (count_array, i);
        if (val_ptr == NULL)
        {
            return false;
        }

        if (*val_ptr == 0)
        {
            continue;
        }

        if (*val_ptr < first)
        {
            third = second;
            second = first;
            first = *val_ptr;

            third_idx = second_idx;
            second_idx = first_idx;
            first_idx = i;
        }
        else if (*val_ptr < second)
        {
            third = second;
            second = *val_ptr;

            third_idx = second_idx;
            second_idx = i;
        }
        else if (*val_ptr < third)
        {
            third = *val_ptr;

            third_idx = i;
        }
    }

    *result = first_idx * second_idx * third_idx;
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

    List* int_list = list_create_type (arena, split_list->size, int);
    if (int_list == NULL)
    {
        return 1;
    }
    for (size_t i = 0; i < split_list->size; i++)
    {
        const String* string = (const String*)list_get (split_list, i);
        if (string == NULL)
        {
            return 1;
        }

        int val;
        if (not string_to_int (&val, string))
        {
            return 1;
        }

        void* result_ptr = list_append (int_list, &val);
        if (result_ptr == NULL)
        {
            return 1;
        }
    }

    if (part == 1)
    {
        int result;
        if (not part_one (&result, int_list))
        {
            return 1;
        }
        printf ("%d\n", result);
    }
    else if (part == 2)
    {
        int result;
        if (not part_two (&result, int_list))
        {
            return 1;
        }
        printf ("%d\n", result);
    }

    arena_free (arena);
    return 0;
}

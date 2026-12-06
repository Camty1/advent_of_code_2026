#include "helpers.h"
#include "utils.h"

#include <stdio.h>

bool
test_barcode (bool* result, bool* failed_first_time, const String* barcode,
              const String* test_sequence)
{
    if (barcode == NULL)
    {
        return false;
    }

    if (test_sequence == NULL)
    {
        return false;
    }

    if (test_sequence->size == 0)
    {
        *result = false;
        return true;
    }

    *result = true;
    *failed_first_time = true;
    for (size_t barcode_idx = 0; barcode_idx < barcode->size; barcode_idx++)
    {
        char barcode_char;
        if (not string_get (&barcode_char, barcode, barcode_idx))
        {
            return false;
        }

        size_t test_idx = barcode_idx % test_sequence->size;
        if (test_idx == 0 and barcode_idx == 0)
        {
            *failed_first_time = false;
        }
        char test_char;
        if (not string_get (&test_char, test_sequence, test_idx))
        {
            return false;
        }

        if (barcode_char != '?' and barcode_char != test_char)
        {
            *result = false;
            break;
        }
    }

    return true;
}

bool
test_barcode_w_max_size (bool* result, const String* barcode, const String* test_string,
                         const size_t max_string_size)
{
    if (barcode == NULL)
    {
        return false;
    }

    if (test_string == NULL)
    {
        return false;
    }

    if (max_string_size < test_string->size)
    {
        return false;
    }

    if (test_string->size == 0)
    {
        *result = false;
        return true;
    }

    *result = true;
    for (size_t barcode_idx = 0; barcode_idx < barcode->size; barcode_idx++)
    {
        char barcode_char;
        if (not string_get (&barcode_char, barcode, barcode_idx))
        {
            return false;
        }

        size_t test_idx = barcode_idx % max_string_size;

        if (test_idx >= test_string->size)
        {
            continue;
        }

        char test_char;
        if (not string_get (&test_char, test_string, test_idx))
        {
            return false;
        }

        if (barcode_char != '?' and barcode_char != test_char)
        {
            *result = false;
            break;
        }
    }

    return true;
}

bool
find_smallest_sequence (int* result, Arena* arena, Queue* queue, const String* string)
{
    if (result == NULL)
    {
        return false;
    }

    if (arena == NULL)
    {
        return false;
    }

    if (string == NULL)
    {
        return false;
    }

    if (string->size == 0)
    {
        return false;
    }

    const String* r_str = string_create (arena, 'r');
    if (r_str == NULL)
    {
        return false;
    }

    const String* o_str = string_create (arena, 'o');
    if (o_str == NULL)
    {
        return false;
    }

    const String* y_str = string_create (arena, 'y');
    if (y_str == NULL)
    {
        return false;
    }

    const String* g_str = string_create (arena, 'g');
    if (g_str == NULL)
    {
        return false;
    }

    const String* b_str = string_create (arena, 'b');
    if (b_str == NULL)
    {
        return false;
    }

    const String* v_str = string_create (arena, 'v');
    if (v_str == NULL)
    {
        return false;
    }

    size_t max_string_size = 1;
    while (max_string_size < string->size)
    {
        printf ("%zu\n", max_string_size);
        Arena* small_arena = arena_create (1028 * 1028 * 1028);
        if (small_arena == NULL)
        {
            return false;
        }
        if (not queue_clear (queue))
        {
            return false;
        }

        if (queue_append (queue, (void*)r_str) == NULL)
        {
            return false;
        }

        if (queue_append (queue, (void*)o_str) == NULL)
        {
            return false;
        }

        if (queue_append (queue, (void*)y_str) == NULL)
        {
            return false;
        }

        if (queue_append (queue, (void*)g_str) == NULL)
        {
            return false;
        }

        if (queue_append (queue, (void*)b_str) == NULL)
        {
            return false;
        }

        if (queue_append (queue, (void*)v_str) == NULL)
        {
            return false;
        }

        const String* test_string = (const String*)queue_pop (queue);
        while (test_string != NULL)
        {
            bool valid_string;
            if (not test_barcode_w_max_size (&valid_string, string, test_string, max_string_size))
            {
                return false;
            }

            if (valid_string and test_string->size == max_string_size)
            {
                *result = max_string_size;
                return true;
            }

            if (valid_string)
            {
                const String* test_r_str = string_concatenate (small_arena, test_string, r_str);
                if (test_r_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_r_str) == NULL)
                {
                    return false;
                }

                const String* test_o_str = string_concatenate (small_arena, test_string, o_str);
                if (test_o_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_o_str) == NULL)
                {
                    return false;
                }

                const String* test_y_str = string_concatenate (small_arena, test_string, y_str);
                if (test_y_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_y_str) == NULL)
                {
                    return false;
                }

                const String* test_g_str = string_concatenate (small_arena, test_string, g_str);
                if (test_g_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_g_str) == NULL)
                {
                    return false;
                }

                const String* test_b_str = string_concatenate (small_arena, test_string, b_str);
                if (test_b_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_b_str) == NULL)
                {
                    return false;
                }

                const String* test_v_str = string_concatenate (small_arena, test_string, v_str);
                if (test_v_str == NULL)
                {
                    return false;
                }

                if (queue_append (queue, (void*)test_v_str) == NULL)
                {
                    return false;
                }
            }
            test_string = (const String*)queue_pop (queue);
        }
        arena_free (small_arena);
        max_string_size++;
    }

    *result = string->size;
    return true;
}

bool
part_one (int* result, Arena* arena, Queue* queue, List* barcodes)
{
    if (arena == NULL)
    {
        return false;
    }

    if (barcodes == NULL)
    {
        return false;
    }

    *result = 0;
    for (size_t i = 0; i < barcodes->size; i++)
    {
        const String* barcode = (const String*)list_get (barcodes, i);
        if (barcode == NULL)
        {
            return false;
        }

        int smallest_sequence_size;
        if (not find_smallest_sequence (&smallest_sequence_size, arena, queue, barcode))
        {
            return false;
        }
        *result += smallest_sequence_size;
    }

    return true;
}

bool
part_two (int* result, Arena* arena, Queue* queue, const String* string)
{
    if (arena == NULL)
    {
        return false;
    }

    if (string == NULL)
    {
        return false;
    }

    if (not find_smallest_sequence (result, arena, queue, string))
    {
        return false;
    }
    return true;
}

int
main (int argc, char** argv)
{
    Arena* arena = arena_create (1028 * 1028 * 1028);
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

    size_t queue_size = 1;
    for (size_t i = 0; i < 10; i++)
    {
        queue_size *= 6;
    }
    queue_size += 1;

    Queue* queue = queue_create_type (arena, queue_size, const String);
    if (queue == NULL)
    {
        return 1;
    }

    if (part == 1)
    {
        const String* stripped_string = string_strip (arena, file_string);
        if (stripped_string == NULL)
        {
            return 1;
        }

        List* split_list = string_split (arena, stripped_string, '\n');
        if (split_list == NULL)
        {
            return 1;
        }

        int result;
        if (not part_one (&result, arena, queue, split_list))
        {
            return 1;
        }
        printf ("%d\n", result);
    }
    else if (part == 2)
    {
        const String* cleaned_string = string_remove_char (arena, file_string, '\n');
        if (cleaned_string == NULL)
        {
            return 1;
        }

        int result;
        if (not part_two (&result, arena, queue, cleaned_string))
        {
            return 1;
        }
        printf ("%d\n", result);
    }

    arena_free (arena);
    return 0;
}

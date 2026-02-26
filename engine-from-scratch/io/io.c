#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>

#include "../../../Game#1/engine-from-scratch/scr/engine/types.h"
#include "../../../Game#1/engine-from-scratch/scr/engine/util.h"
#include "io.h"

#define IO_READ_CHUNK_SIZE 2097152
#define IO_READ_ERROR_GENERAL "Error reading fillie: %s. errno: %d\n"
#define IO_READ_ERROR_MEMORY "Not enought free memory to read file: %s\n"

File io_file_read(const char *path)
{
    File file = { .is_valid = false };

    FILE *fp = fopen(path, "rb");
    if (!fp || ferror(fp))
    {
        ERROR_RETURN(file, IO_READ_ERROR_GENERAL, path, errno);
    }

    char *data = NULL;
    char *tmp;
    size_t used = 0;
    size_t size = 0;
    size_t n;

    while (true)
    {
        if (used + IO_READ_CHUNK_SIZE + 1 > size)
        {
            size = used + IO_READ_CHUNK_SIZE + 1;

            if (size <= used)
            {
                free(data);
                ERROR_RETURN(file, "Input file too large: %s\n", path);
            }

            tmp = realloc(data, size);
            if (!tmp)
            {
                free(data);
                ERROR_RETURN(file, IO_READ_ERROR_MEMORY, path);
            }
            data = tmp;
        }

        n = fread(data + used, 1, IO_READ_CHUNK_SIZE, fp);
        if (n == 0)
            break;

        used += n;
    }

    if (ferror(fp))
    {
        free(data);
        ERROR_RETURN(file, IO_READ_ERROR_GENERAL, path, errno);
    }

    tmp = realloc(data, used + 1);
    if (!tmp)
    {
        free(data);
        ERROR_RETURN(file, IO_READ_ERROR_MEMORY, path);
    }

    data = tmp;
    data[used] = '\0';
    file.data = data;
    file.len = used;
    file.is_valid = true;

    fclose(fp);

    return file;
}

int io_file_write(void *buffer, size_t size, const char *path)
{
    FILE *fp = fopen(path, "wb");
    if (!fp)
    {
        printf("Failed to open file for writing: %s, errno: %d\n", path, errno);
        fflush(stdout);
        ERROR_RETURN(1, "Cannot write file: %s.\n", path);
    }

    printf("File opened, writing %zu bytes\n", size);
    fflush(stdout);
    size_t chunks_written = fwrite(buffer, 1, size, fp);
    printf("Chunks written: %zu\n", chunks_written);
    fflush(stdout);

    fclose(fp);

    if (chunks_written != size)
        ERROR_RETURN(1, "Write error, "
                         "Expected %zu chunks, got %zu.\n", size, chunks_written);
    
    return 0;
}
#ifndef EDIT_H
#define EDIT_H

#include <stdio.h>
#include "types.h"

typedef struct
{
    FILE *fptr_mp3;
    FILE *fptr_temp;

    char *file_name;
    char *edit_tag;
    char *new_data;

    int size;

} edit;

status edit_file(edit *edit_info);

#endif
#ifndef VIEW_H
#define VIEW_H

#include <stdio.h>
#include "types.h"

typedef struct{
    FILE *fptr_mp3;
    char *file_name;
    int size;

    char title[100];
    char artist[1000];
    char album[100];
    char year[10];
    char track[100];
    char comment[100];
}view;

status read_and_validate(char *argv[],view *vista);
status open_file_sample(view *vista);
status read_tag(view *vista);
status read_size(view *vista);

#endif
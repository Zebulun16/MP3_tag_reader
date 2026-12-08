#include <stdio.h>
#include "types.h"
#include "view.h"
#include <string.h>

status read_size(view *vista)
{
    unsigned char buffer[4];
    int size;

    fread(buffer, 1, 4, vista->fptr_mp3);
    vista->size = (buffer[0] << 24) | (buffer[1] << 16) | (buffer[2] << 8)  | buffer[3];
    return e_success;
}

status read_tag(view *vista)
{
    char buffer[5];
    fread(buffer,1,4,vista->fptr_mp3);
    buffer[4] = '\0';
    
    return e_success;
}

status open_file_sample(view *vista)
{
    vista->fptr_mp3 = fopen(vista->file_name,"r");
    if(vista->fptr_mp3 == NULL)
    {
        return e_failure;
    }
    fseek(vista->fptr_mp3,10,SEEK_SET);
    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3,3,SEEK_CUR);
    fread(vista->title,1,vista->size-1,vista->fptr_mp3);
    vista->title[vista->size-1] = '\0';
    
    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3, 3, SEEK_CUR);   
    fread(vista->artist, 1, vista->size - 1, vista->fptr_mp3);
    vista->artist[vista->size - 1] = '\0';

    char *dash = strstr(vista->artist,"-");
    if(dash != NULL)
    {
        *dash = '\0';
    }   
    
    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3, 3, SEEK_CUR);   
    fread(vista->album, 1, vista->size - 1, vista->fptr_mp3);
    vista->album[vista->size - 1] = '\0';
    
    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3, 3, SEEK_CUR);   
    fread(vista->year, 1, vista->size - 1, vista->fptr_mp3);
    vista->year[vista->size - 1] = '\0';

    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3, 3, SEEK_CUR);   
    fread(vista->track, 1, vista->size - 1, vista->fptr_mp3);
    vista->track[vista->size - 1] = '\0';

    read_tag(vista);
    read_size(vista);
    fseek(vista->fptr_mp3, 3, SEEK_CUR);   
    fread(vista->comment, 1, vista->size - 1, vista->fptr_mp3);
    vista->comment[vista->size - 1] = '\0';

    printf("-------------------------------------------------------------------------\n");
    printf("   MP3 Tag Reader and Editor for ID3V2\n");
    printf("--------------------------------------------------------------------------\n");
    printf("TiTle        : %s\n",vista->title);
    printf("Artist       : %s\n",vista->artist);
    printf("Album        : %s\n",vista->album);
    printf("Year         : %s\n",vista->year);
    printf("content type : %s\n",vista->track);
    printf("Comment      : %s\n",vista->comment);
    
    
    return e_success;
}


status read_and_validate(char *argv[], view *vista)
{
    if(strstr(argv[2],".mp3") != NULL)
    {
        vista -> file_name = argv[2];
        return e_success;
    }
    else
    {
        return e_failure;
    } 
}
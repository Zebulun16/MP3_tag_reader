#include <stdio.h>
#include <string.h>
#include "types.h"
#include "edit.h"

status edit_file(edit *edit_info)
{
    /* Convert command-line option to ID3 tag */

    if(strcmp(edit_info->edit_tag, "-t") == 0)
    {
        edit_info->edit_tag = "TIT2";
    }
    else if(strcmp(edit_info->edit_tag, "-a") == 0)
    {
        edit_info->edit_tag = "TPE1";
    }
    else if(strcmp(edit_info->edit_tag, "-A") == 0)
    {
        edit_info->edit_tag = "TALB";
    }
    else if(strcmp(edit_info->edit_tag, "-y") == 0)
    {
        edit_info->edit_tag = "TYER";
    }
    else if(strcmp(edit_info->edit_tag, "-c") == 0)
    {
        edit_info->edit_tag = "COMM";
    }
    else
    {
        return e_failure;
    }

    /* Open original MP3 */

    edit_info->fptr_mp3 = fopen(edit_info->file_name, "rb");

    if(edit_info->fptr_mp3 == NULL)
    {
        return e_failure;
    }

    /* Remove old temporary file */

    remove("edited.mp3");

    /* Create temporary file */

    edit_info->fptr_temp = fopen("edited.mp3", "wb");

    if(edit_info->fptr_temp == NULL)
    {
        fclose(edit_info->fptr_mp3);
        return e_failure;
    }

    /* Read ID3 header */

    unsigned char header[10];

    if(fread(header, 1, 10, edit_info->fptr_mp3) != 10)
    {
        fclose(edit_info->fptr_mp3);
        fclose(edit_info->fptr_temp);
        remove("edited.mp3");

        return e_failure;
    }

    /* Calculate total ID3 tag size */

    int tag_size;

    tag_size = ((header[6] & 0x7F) << 21) |
               ((header[7] & 0x7F) << 14) |
               ((header[8] & 0x7F) << 7) |
               (header[9] & 0x7F);

    /* Write original header */

    fwrite(header, 1, 10, edit_info->fptr_temp);

    int processed = 0;
    int found = 0;

    /* Read frames */

    while(processed < tag_size)
    {
        char tag[5];

        /* Read frame ID */

        if(fread(tag, 1, 4, edit_info->fptr_mp3) != 4)
        {
            break;
        }

        tag[4] = '\0';

        /* Read frame size */

        unsigned char size_buffer[4];

        if(fread(size_buffer, 1, 4, edit_info->fptr_mp3) != 4)
        {
            break;
        }

        /* Read frame flags */

        unsigned char flags[2];

        if(fread(flags, 1, 2, edit_info->fptr_mp3) != 2)
        {
            break;
        }

        /* Convert frame size */

        int size;

        size = ((int)size_buffer[0] << 24) |
               ((int)size_buffer[1] << 16) |
               ((int)size_buffer[2] << 8) |
               (int)size_buffer[3];

        /* Check target frame */

        if(strcmp(tag, edit_info->edit_tag) == 0)
        {
            found = 1;

            printf("Old size : %d\n", size);

            /* New frame size */

            int new_size;

            new_size = strlen(edit_info->new_data) + 1;

            /* New total ID3 tag size */

            int new_tag_size;

            new_tag_size = tag_size - size + new_size;

            /* Convert new tag size to synchsafe */

            header[6] = (new_tag_size >> 21) & 0x7F;
            header[7] = (new_tag_size >> 14) & 0x7F;
            header[8] = (new_tag_size >> 7) & 0x7F;
            header[9] = new_tag_size & 0x7F;

            /* Write frame ID */

            fwrite(tag, 1, 4, edit_info->fptr_temp);

            /* Convert new frame size */

            unsigned char new_size_buffer[4];

            new_size_buffer[0] = (new_size >> 24) & 0xFF;
            new_size_buffer[1] = (new_size >> 16) & 0xFF;
            new_size_buffer[2] = (new_size >> 8) & 0xFF;
            new_size_buffer[3] = new_size & 0xFF;

            /* Write new frame size */

            fwrite(new_size_buffer,
                   1,
                   4,
                   edit_info->fptr_temp);

            /* Write original flags */

            fwrite(flags,
                   1,
                   2,
                   edit_info->fptr_temp);

            /* Encoding byte */

            unsigned char encoding = 0;

            fwrite(&encoding,
                   1,
                   1,
                   edit_info->fptr_temp);

            /* Write new data */

            fwrite(edit_info->new_data,
                   1,
                   strlen(edit_info->new_data),
                   edit_info->fptr_temp);

            /* Skip old frame data */

            fseek(edit_info->fptr_mp3,
                  size,
                  SEEK_CUR);

            processed = processed + 10 + size;

            /* Copy everything after this frame */

            char buffer[1024];

            int bytes;

            while((bytes = fread(buffer,
                                 1,
                                 sizeof(buffer),
                                 edit_info->fptr_mp3)) > 0)
            {
                fwrite(buffer,
                       1,
                       bytes,
                       edit_info->fptr_temp);
            }

            break;
        }

        /* Target frame not found */

        else
        {
            /* Write original frame ID */

            fwrite(tag,
                   1,
                   4,
                   edit_info->fptr_temp);

            /* Write original size */

            fwrite(size_buffer,
                   1,
                   4,
                   edit_info->fptr_temp);

            /* Write original flags */

            fwrite(flags,
                   1,
                   2,
                   edit_info->fptr_temp);

            /* Copy frame data */

            char buffer[1024];

            int remaining = size;

            while(remaining > 0)
            {
                int chunk;

                if(remaining > 1024)
                {
                    chunk = 1024;
                }
                else
                {
                    chunk = remaining;
                }

                int bytes;

                bytes = fread(buffer,
                              1,
                              chunk,
                              edit_info->fptr_mp3);

                if(bytes <= 0)
                {
                    break;
                }

                fwrite(buffer,
                       1,
                       bytes,
                       edit_info->fptr_temp);

                remaining = remaining - bytes;
            }

            processed = processed + 10 + size;
        }
    }

    /* Target frame not found */

    if(found == 0)
    {
        fclose(edit_info->fptr_mp3);
        fclose(edit_info->fptr_temp);

        remove("edited.mp3");

        return e_failure;
    }

    /*
     * Go to beginning of temporary file
     * and update ID3 header.
     */

    fseek(edit_info->fptr_temp,
          0,
          SEEK_SET);

    fwrite(header,
           1,
           10,
           edit_info->fptr_temp);

    /* Close files */

    fclose(edit_info->fptr_mp3);
    fclose(edit_info->fptr_temp);

    /* Remove original file */

    if(remove(edit_info->file_name) != 0)
    {
        remove("edited.mp3");
        return e_failure;
    }

    /* Rename edited file */

    if(rename("edited.mp3",
              edit_info->file_name) != 0)
    {
        return e_failure;
    }

    return e_success;
}
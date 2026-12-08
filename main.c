/* Name : Zebulun D Palamoor
   Date : 20-09-2026
   Descritpion : MP3 Tag Reader and Editor – Developed a C-based command-line application to read and edit ID3v2 metadata in MP3 files. 
                Implemented binary file handling, ID3v2 frame parsing, metadata modification, temporary-file management, 
                and tag-size updates while preserving the original audio data. 
*/

#include <stdio.h>
#include <string.h>
#include "types.h"
#include "view.h"
#include "edit.h"

operation_type check_operation(char *);

int main(int argc,char *argv[])
{
    if(check_operation(argv[1]) == e_view)
    {
        view vista;
        if(read_and_validate(argv,&vista) == e_success)
        {
            // printf("Valid Arguments\n");
            if(open_file_sample(&vista) == e_success)
            {
                // printf("file opened successfully\n");
            }
            else
            {
                printf("Unable to open file\n");
                return e_failure;
            }
        }
        else
        {
            printf("Invalid Arguments\n");
            return e_failure;
        }
    }

    if(check_operation(argv[1]) == e_edit)
    {
        edit vista;

        vista.edit_tag = argv[2];
        vista.new_data = argv[3];
        vista.file_name = argv[4];

        if(edit_file(&vista) == e_success)
        {
            printf("Edit successful\n");
        }
        else
        {
            printf("Edit failed\n");
            return e_failure;
        }
    }
}
    
operation_type check_operation(char *symbol)
{
    if(strcmp(symbol,"-v") == 0)           //step 1 -> check symbol is -v or not
        return e_view;        // yes -> return e_view
    
    if(strcmp(symbol,"-e") == 0)          // step 2 -> check symbol is -e or not
        return e_edit;       // yes -> return e_edit
    else
        return e_unsupported;
}

#include <stdio.h>
#include <string.h>
#include "main.h"
#include "read.h"
#include "edit.h"

OperationType check_operation_type(char *argv[]);

int main(int argc, char *argv[])
{
    /* Check minimum number of arguments */
    if(argc < 3)
    {
        printf("ERROR: Insufficient arguments\n");
        printf("Usage:\n");
        printf("For read : ./a.out -r <mp3file>\n");
        printf("For edit : ./a.out -e <mp3file>\n");

        return e_failure;
    }

    /* Check operation type */
    if(check_operation_type(argv) == e_read)
    {
        printf("Selected reading\n");

        /* Declare structure variable */
        ReadInfo readInfo = {0};

        /* Read and validate read arguments */
        if(read_and_validate_read_args(argv, &readInfo) == e_success)
        {
            printf("Read and validate arguments is a success\n");
            printf("############# Started Reading #############\n");

            if(open_mp3_file(&readInfo) == e_failure)
            {
                return e_failure;
            }

            /* Function call for reading */
            if(read_mp3_tags(&readInfo) == e_success)
            {
                printf("\n==== READING DONE SUCCESSFULLY ====\n");
            }
            else
            {
                printf("Error: Failed to read MP3 file\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate arguments is a failure\n");
            return e_failure;
        }
    }

    /* Check operation type */
    else if(check_operation_type(argv) == e_edit)
    {
        printf("Selected editing\n");

        /* Declare structure variable */
      EditInfo editInfo = {0};

        /* Read and validate edit arguments */
        if(read_and_validate_edit_args(argv, &editInfo) == e_success)
        {
            printf("Edit and validate arguments is a success\n");
            printf("############# Started Editing #############\n");

            /* Open files for editing */
            if(open_files_for_edit(&editInfo) == e_failure)
            {
               return e_failure;
            }

            /* Function call for editing */
            if(edit_mp3_tags(&editInfo) == e_success)
            {
                printf("\n==== EDITING DONE SUCCESSFULLY ====\n");
            }
            else
            {
                printf("Error: Failed to edit MP3 file\n");
                return e_failure;
            }
        }
        else
        {
            printf("Edit and validate arguments is a failure\n");
            return e_failure;
        }
    }

    else
    {
        printf("ERROR: Unsupported operation\n");
        return e_unsupported;
    }

    return e_success;
}


/* Function definition for check operation type */

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-r") == 0)
    {
        return e_read;
    }
    else if(strcmp(argv[1], "-e") == 0)
    {
        return e_edit;
    }
    else
    {
        printf("ERROR: Operation type failure\n");
        return e_unsupported;
    }
}
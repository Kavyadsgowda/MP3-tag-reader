#include <stdio.h>
#include <string.h>
#include "edit.h"


/* Validate edit arguments */

Status read_and_validate_edit_args(char *argv[], EditInfo *editInfo)
{
    if(strstr(argv[2], ".mp3") == NULL)
    {
        printf("ERROR: File is not an MP3 file\n");
        return e_failure;
    }

    editInfo->filename = argv[2];

    return e_success;
}


/* Open files */

Status open_files_for_edit(EditInfo *editInfo)
{
    editInfo->fptr_mp3 = fopen(editInfo->filename, "rb");

    if(editInfo->fptr_mp3 == NULL)
    {
        printf("ERROR: Unable to open MP3 file\n");
        return e_failure;
    }

    editInfo->fptr_temp = fopen("temp.mp3", "wb");

    if(editInfo->fptr_temp == NULL)
    {
        printf("ERROR: Unable to create temp file\n");
        fclose(editInfo->fptr_mp3);
        return e_failure;
    }

    return e_success;
}


/* Edit MP3 tags */

Status edit_mp3_tags(EditInfo *editInfo)
{
    int choice;

    char header[10];

    char frame_id[5];

    unsigned char size[4];

    int frame_size;

    char flags[2];

    char data[100];


    /* Select tag */

    printf("\nSelect tag to edit:\n");

    printf("1. Title\n");
    printf("2. Artist\n");
    printf("3. Album\n");
    printf("4. Year\n");
    printf("5. Genre\n");
    printf("6. Comment\n");

    printf("\nEnter choice: ");
    scanf("%d", &choice);


    /* Get new value */

    printf("Enter new value: ");
    scanf(" %[^\n]", editInfo->new_value);


    /* Convert choice to tag */

    switch(choice)
    {
        case 1:
            strcpy(editInfo->tag, "TIT2");
            break;

        case 2:
            strcpy(editInfo->tag, "TPE1");
            break;

        case 3:
            strcpy(editInfo->tag, "TALB");
            break;

        case 4:
            strcpy(editInfo->tag, "TYER");
            break;

        case 5:
            strcpy(editInfo->tag, "TCON");
            break;

        case 6:
            strcpy(editInfo->tag, "COMM");
            break;

        default:
            printf("Invalid choice\n");
            return e_failure;
    }


    /* Read ID3 header */

    fread(header, 1, 10, editInfo->fptr_mp3);

    /* Copy header */

    fwrite(header, 1, 10, editInfo->fptr_temp);


    /* Read frames */

    while(1)
    {
        /* Read frame ID */

        if(fread(frame_id, 1, 4, editInfo->fptr_mp3) != 4)
            break;

        frame_id[4] = '\0';


        /* Read frame size */

        if(fread(size, 1, 4, editInfo->fptr_mp3) != 4)
            break;


        /* Convert size */

        frame_size = (size[0] << 24) |
                     (size[1] << 16) |
                     (size[2] << 8) |
                     size[3];


        /* Skip flags */

        fread(flags, 1, 2, editInfo->fptr_mp3);


        /* Read data */

        if(frame_size <= 0 || frame_size >= 100)
            break;

        fread(data, 1, frame_size, editInfo->fptr_mp3);


        /* Check selected frame */

        if(strcmp(frame_id, editInfo->tag) == 0)
        {
            printf("\nTag found: %s\n", frame_id);

            /* Keep encoding byte */

            data[0] = data[0];

            /* Put new value */

            strcpy(data + 1, editInfo->new_value);

            /* New frame size */

            frame_size = strlen(data);


            /* Write frame ID */

            fwrite(frame_id, 1, 4, editInfo->fptr_temp);

            /* Write size */

            unsigned char new_size[4];

            new_size[0] = (frame_size >> 24) & 0xFF;
            new_size[1] = (frame_size >> 16) & 0xFF;
            new_size[2] = (frame_size >> 8) & 0xFF;
            new_size[3] = frame_size & 0xFF;

            fwrite(new_size, 1, 4, editInfo->fptr_temp);

            /* Write flags */

            fwrite(flags, 1, 2, editInfo->fptr_temp);

            /* Write new data */

            fwrite(data, 1, frame_size, editInfo->fptr_temp);
        }
        else
        {
            /* Copy old frame */

            fwrite(frame_id, 1, 4, editInfo->fptr_temp);

            fwrite(size, 1, 4, editInfo->fptr_temp);

            fwrite(flags, 1, 2, editInfo->fptr_temp);

            fwrite(data, 1, frame_size, editInfo->fptr_temp);
        }
    }

    return e_success;
}


/* Close files */

Status close_edit_files(EditInfo *editInfo)
{
    fclose(editInfo->fptr_mp3);
    fclose(editInfo->fptr_temp);

    return e_success;
}

#include <stdio.h>
#include <string.h>
#include "read.h"

Status read_and_validate_read_args(char *argv[], ReadInfo *readInfo)
{
    /* Check .mp3 extension */
    if(strstr(argv[2], ".mp3") == NULL)
    {
        printf("ERROR: File is not an MP3 file\n");
        return e_failure;
    }

    /* Store filename */
    readInfo->filename = argv[2];

    return e_success;
}


Status open_mp3_file(ReadInfo *readInfo)
{
    readInfo->fptr_mp3 = fopen(readInfo->filename, "rb");

    if(readInfo->fptr_mp3 == NULL)
    {
        printf("ERROR: Unable to open MP3 file\n");
        return e_failure;
    }

    printf("MP3 file opened successfully\n");

    return e_success;
}

/* Read MP3 file */

Status read_mp3_tags(ReadInfo *readInfo)
{
    char header[10];

    /* Step 1: Read ID3 header */

    fread(header, 1, 10, readInfo->fptr_mp3);


    /* Step 2: Check ID3 */

    if(strncmp(header, "ID3", 3) != 0)
    {
        printf("ID3 tag not found\n");
        return e_failure;
    }

    printf("ID3 tag found\n");


    /* Step 3: Read all frames */

    while(1)
    {
        char frame_id[5];
        unsigned char size[4];
        int frame_size;
        char data[100];


        /* Step 4: Read frame ID */

        if(fread(frame_id, 1, 4, readInfo->fptr_mp3) != 4)
        {
            break;
        }

        frame_id[4] = '\0';


        /* Step 5: Read frame size */

        if(fread(size, 1, 4, readInfo->fptr_mp3) != 4)
        {
            break;
        }


        /* Step 6: Convert size */

        frame_size = (size[0] << 24) |
                     (size[1] << 16) |
                     (size[2] << 8) |
                     size[3];


        /* Step 7: Skip flags */

        fseek(readInfo->fptr_mp3, 2, SEEK_CUR);


        /* Step 8: Check frame size */

        if(frame_size <= 0 || frame_size >= 100)
        {
            break;
        }


        /* Step 9: Read frame data */

        fread(data, 1, frame_size, readInfo->fptr_mp3);

        data[frame_size] = '\0';


        /* Step 10: Check frame ID */

        if(strcmp(frame_id, "TIT2") == 0)
        {
            strcpy(readInfo->title, data + 1);
        }

        else if(strcmp(frame_id, "TPE1") == 0)
        {
            strcpy(readInfo->artist, data + 1);
        }

        else if(strcmp(frame_id, "TALB") == 0)
        {
            strcpy(readInfo->album, data + 1);
        }

        else if(strcmp(frame_id, "TYER") == 0)
        {
            strcpy(readInfo->year, data + 1);
        }

        else if(strcmp(frame_id, "TCON") == 0)
        {
            strcpy(readInfo->genre, data + 1);
        }

        else if(strcmp(frame_id, "COMM") == 0)
        {
            strcpy(readInfo->comment, data + 1);
        }
    }

    return e_success;
}

/* Display MP3 information */

Status display_mp3_tags(ReadInfo *readInfo)
{
    printf("\n====================================\n");
    printf("          MP3 TAG INFORMATION\n");
    printf("====================================\n");

    printf("Title   : %s\n", readInfo->title);
    printf("Artist  : %s\n", readInfo->artist);
    printf("Album   : %s\n", readInfo->album);
    printf("Year    : %s\n", readInfo->year);
    printf("Genre   : %s\n", readInfo->genre);
    printf("Comment : %s\n", readInfo->comment);

    printf("====================================\n");

    fclose(readInfo->fptr_mp3);

    return e_success;
}

#ifndef READ_H
#define READ_H

#include "main.h"

typedef struct
{
    FILE *fptr_mp3;

    char *filename;

    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char genre[100];
    char comment[100];

} ReadInfo;


/* Function declarations */

Status read_and_validate_read_args(char *argv[], ReadInfo *readInfo);

Status open_mp3_file(ReadInfo *readInfo);

Status read_mp3_tags(ReadInfo *readInfo);

Status display_mp3_tags(ReadInfo *readInfo);

#endif
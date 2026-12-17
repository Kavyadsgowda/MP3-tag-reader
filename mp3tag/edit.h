#ifndef EDIT_H
#define EDIT_H

#include <stdio.h>
#include "main.h"

typedef struct
{
    FILE *fptr_mp3;
    FILE *fptr_temp;

    char *filename;

    char tag[10];
    char new_value[100];

} EditInfo;


/* Function declarations */

Status read_and_validate_edit_args(char *argv[], EditInfo *editInfo);

Status open_files_for_edit(EditInfo *editInfo);

Status edit_mp3_tags(EditInfo *editInfo);

Status close_edit_files(EditInfo *editInfo);

#endif

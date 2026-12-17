#ifndef MAIN_H
#define MAIN_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    e_failure,
    e_success
} Status;

typedef enum
{
    e_read,
    e_edit,
    e_unsupported
} OperationType;


OperationType check_operation_type(char *argv[]);

//Status read_and_validate_read_args(char *argv[], ReadInfo *readInfo);
//Status read_and_validate_edit_args(char *argv[], Mp3Info *mp3Info);

//Status read_mp3(Mp3Info *mp3Info);
//Status edit_mp3(Mp3Info *mp3Info);
#endif
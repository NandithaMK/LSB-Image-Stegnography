#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

#define MAX_FILE_SUFFIX 4
#define FILE_NAME 100

//strings to store the decoded magic string and extension of secret file
static char magic_string[2];
static char extn[MAX_FILE_SUFFIX]; 

typedef struct _DecodeInfo
{
    //encoded file
    char *stego_image_fname;
    FILE *fptr_stego_image;

    //output file
    char *out_fname;
    FILE *fptr_out;
    char file_name[FILE_NAME];

    //extension details of output file
    char extn_secret_file[MAX_FILE_SUFFIX];
    long size_secret_file;

} DecodeInfo;

//read and validate the arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

//open the encoded file
Status open_decode_files(DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

//decode magic string
Status decode_magic_string(FILE *fptr_stego_image);

//decode strings from encoded image
void decode_string_from_image(FILE *fptr_stego_image, int size, char *data);

//decode character from encoded image
char decode_byte_from_image(unsigned char *arr);

//decode size of extension
Status decode_size_of_extn(FILE *fptr_stego_image, int *size_extn);

//decode integer from encoded image
int decode_int_from_image(FILE *fptr_stego_image);

//decode extension
Status decode_extn(DecodeInfo *decInfo, int size_extn);

//decode the size of secret data
Status decode_size_of_data(FILE *fptr_stego_image, long *size_secret_file);

//decode secret data
Status decode_data_from_image(DecodeInfo *decInfo);

#endif
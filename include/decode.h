#ifndef DECODE_H
#define DECODE_H
#include<string.h>
#include<ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "types.h" // Contains user defined types

typedef struct{
    char* d_src_image_fname;    //To store the name of the source image file for decoding.
    FILE* d_fptr_src_image;     //To store the address of the source image file for decoding.

    char* d_msg_fname;      //To store the name of the message file for decoding.
    FILE* d_fptr_msg_file;  //To store the address of the message file for storing the decoded message.
    uint msg_ext_size;      //To store the size of the message file extension for decoding.
    char* msg_ext;          //To store the extension of the message file for decoding.
    uint msg_size;          //To store the size of the message file for decoding.

    uint magic_string_size; //To store the size of the magic string for comparing with magic string of decoder side.

} DecodeInfo;   //Nickname for the structure variable of type DecodeInfo which is used to store the information related to decoding.

Status read_and_validate_decode_args(char* argv[], DecodeInfo* decinfo);

Status do_decoding(DecodeInfo* decinfo);

Status d_open_files(FILE** fptr, char* file_name, char* mode);

Status decode_magic_string(DecodeInfo* decInfo);

Status decode_byte_from_lsb(char* magic_string, DecodeInfo* decInfo);

Status decode_size_from_lsb(uint* size,DecodeInfo* decinfo);

Status decode_secret_file_extn(DecodeInfo* decinfo);

Status decode_secret_data(DecodeInfo* decinfo);

#endif
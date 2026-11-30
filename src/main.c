/*
Name: Prajwal M S
Date of modification: july 22nd of 2026
Description: This project is based on steganography using LSB. Here programmer has focussed on concealing the secret data file of type text, shell or Program(c program) into a
Bitmap Image in LSB of each byte. There are multiple functionalities for this process including Main function, encoding and decoding magic string which is common for both encoder and decoder,
secret file extension, data inside that secret file and all other sub-functionalities. Encoding and decoding is done on least significant bit of each byte in image file from least significant bit
to the most significant bit of secret data byte.
Sample input: cmd-> ./a.out -e sample_img.bmp secret_file.txt
sample output: Encoding of secret_file.txt into sample_img.bmp is successful
*/


#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *); 
 
int main(int argc, char *argv[])
{
    if(argc<3){ //To check whether the number of arguments are sufficient or not for encoding or decoding
        goto error;
    }
    if(check_operation_type(argv[1])==e_encode){  //To check whether the operation is encoding or decoding
        printf("Encoding operation selected\n");
        if(argc<4){ //To check whether the number of arguments are sufficient or not for encoding
            error:
            printf("Insufficient commands!!!!\n");
            error1:
            printf("\nPreferred format for encoding --> <./a.out> -e <source_file.bmp> <secret_file.txt><.c><.sh> [Destination.bmp](optional)\nPreferred format for decoding --> <./a.out> -d <destination_file.bmp> [Message_file_name](optional name and extension)\n");
            return e_failure;
        }
        EncodeInfo encinfo;
        if(read_and_validate_encode_args(argv, &encinfo)==e_failure){   //To check whether the arguments are valid or not for encoding
            goto error1;
        }
        printf("Read and validate encoding arguments successful!!\n");
        printf("<------------------Starting Encoding Process------------------>\n");
        if(do_encoding(&encinfo)==e_failure) return e_failure;  //To check if the end-to-end encoding is successful or not.
    }
    else if(check_operation_type(argv[1])==e_decode){   //To check if the operation is for decoding.
        printf("Decoding operation selected\n");
        DecodeInfo decinfo; //Declaring a structure variable of type DecodeInfo to store the information related to decoding.
        if(argc<3){
        printf("Insufficient commands!!!!\n");  //To check whether the number of arguments are sufficient or not for decoding
        goto error;
        }
        if(read_and_validate_decode_args(argv, &decinfo)==e_failure){   //To check whether the arguments are valid or not for decoding
            goto error1;
        }
        printf("Read and validate decoding arguments successful!!\n");
        printf("<------------------Starting Decoding Process------------------>\n");
        if(do_decoding(&decinfo)==e_failure) return e_failure;  //To check if the end-to-end decoding is successful or not.
    }
    else {
        printf("The operation is unsupported!!\n");
        goto error1;
    }
    return e_success;

}
OperationType check_operation_type(char *symbol)    //To check whether the operation is encoding or decoding.
{
   if(!strcmp(symbol, "-e")) return e_encode;   //This is an argument from the command line which is used to check whether the operation is encoding or decoding. 
   else if(!strcmp(symbol, "-d")) return e_decode;
   else return e_unsupported;
}

#include "decode.h"
#include<stdio.h>
#include "common.h"

Status read_and_validate_decode_args(char* argv[], DecodeInfo* decinfo){
    char* ptr = strstr(argv[2], ".bmp");    //To check whether the source image file is of type .bmp or not.
    char* msg_fname;
    if(ptr!=NULL){
        if(strcmp(ptr, ".bmp")){
            printf("The source file format is unsupported!!\n");
            return e_failure;
        }
    }
    else{
        printf("The source file format is unsupported!!\n");
        return e_failure;
    }
    decinfo->d_src_image_fname = argv[2];   
    if(argv[3]==NULL){      //To check whether the message file name is provided or not. If not, then the default name "message" will be used.
        msg_fname = "message";
    }
    else{
        msg_fname = strtok(argv[3], ".");   //To get the name of the message file without the extension. The extension will be decoded from the source image file.
    }
    decinfo->d_msg_fname = calloc(50, sizeof(char));
    strcpy(decinfo->d_msg_fname, msg_fname);    //To store the name of the message file in the structure variable of type DecodeInfo.
    return e_success;
}

Status d_open_files(FILE** fptr, char* file_name, char* mode){
    *fptr = fopen(file_name, mode);     //To open the file in the specified mode and store the address of the file in the structure variable of type DecodeInfo.
    if (*fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", file_name);

        return e_failure;
    }
    printf("File %s opened successfully!!\n", file_name);
    return e_success;
}


Status decode_byte_from_lsb(char* chr, DecodeInfo* decinfo){
    char buffer[8];
    *chr=0;
    if(fread(buffer, 1, 8, decinfo->d_fptr_src_image)!=8){      
        printf("Byte Decoding Failed!!\n");
        return e_failure;
    }
    for(int i=0;i<8;i++){
        *chr |= ((buffer[i]&1)<<i);     //To decode each bit of the secret data byte from the least significant bit of each byte of the image data.
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo* decinfo){
    char* mgic_str = calloc(3, sizeof(char));
    for(int i=0;i<2;i++){
        if(decode_byte_from_lsb(&mgic_str[i], decinfo)==e_failure) return e_failure;    //To decode each byte of the magic string from the least significant bit of each byte of the image data.
    }
    mgic_str[2] = '\0';
    if(!strcmp(mgic_str, MAGIC_STRING)) return e_success;   //To compare the decoded magic string with the magic string of the decoder side.
    printf("Magic String mismatch\n");
    return e_failure;

}

Status decode_size_from_lsb(uint* size,DecodeInfo* decinfo){
    char buffer[32];
    *size = 0;
    if(fread(buffer, 1, 32, decinfo->d_fptr_src_image)!=32){
        printf("Size decoding Failed!!\n");
        return e_failure;
    }
    for(int i=0;i<32;i++){
        *size |= ((buffer[i]&1)<<i);    //To decode each bit of the size of the secret data from the least significant bit of each byte of the image data.
    }
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo* decinfo){
    uint i;
    for(i=0;i<decinfo->msg_ext_size;i++){
        decode_byte_from_lsb(&decinfo->msg_ext[i], decinfo);    //To decode each byte of the message file extension from the least significant bit of each byte of the image data.
    }
    decinfo->msg_ext[decinfo->msg_ext_size] = '\0';
    strcat(decinfo->d_msg_fname, decinfo->msg_ext);    //To concatenate the decoded message file extension with the message file name.
    return e_success;
}

Status decode_secret_data(DecodeInfo* decinfo){
    char ch;
    for(uint i=0;i<decinfo->msg_size;i++){
        decode_byte_from_lsb(&ch, decinfo);    //To decode each byte of the secret data from the least significant bit of each byte of the image data.
        if(fwrite(&ch, 1, 1, decinfo->d_fptr_msg_file)!=1){     //To write the decoded secret data into the message file.
            printf("Copying Decoded message Failed!!\n");
            return e_failure;
        }
    }
    return e_success;
}


Status do_decoding(DecodeInfo* decinfo){    
    if(d_open_files(&decinfo->d_fptr_src_image, decinfo->d_src_image_fname, "rb")==e_failure) return e_failure; //To open the source image file for decoding.
    printf("Source file opened Successfully!!\n");
    fseek(decinfo->d_fptr_src_image, 54, SEEK_SET);     //To skip the header of the source image file for decoding.
    printf("Header data have been skipped!!\n");
    if(decode_magic_string(decinfo)==e_failure) return e_failure;       //To decode the magic string from the source image file and compare it with the magic string of the decoder side.
                                                                        // If both magic string match, then it is the right file for decoding.
    printf("Magic string matches with our own, this is the right File!!\n");
    if(decode_size_from_lsb(&decinfo->msg_ext_size, decinfo)==e_failure) return e_failure;  //Function to decode the size of the message file extension from the source image file.
    printf("Message file extension length Decoded successfully!!\n");
    decinfo->msg_ext = calloc((decinfo->msg_ext_size)+1, sizeof(char)); //To allocate memory for the message file extension based on the size of the message file extension decoded from the source image file.
    if(decode_secret_file_extn(decinfo)==e_failure) return e_failure;   //Function to decode the message file extension from the source image file.
    printf("Message file extension Decoded Successfully!!\n");
    if(d_open_files(&decinfo->d_fptr_msg_file, decinfo->d_msg_fname, "wb")==e_failure) return e_failure;    //To open the message file for storing the decoded message.
    printf("Destination file opened Successfully!!\n");
    if(decode_size_from_lsb(&decinfo->msg_size, decinfo)==e_failure) return e_failure;  //Function to decode the size of the message file from the source image file.
    printf("Secret message length Decoded successfully!!\n");
    if(decode_secret_data(decinfo)==e_failure) return e_failure;    //Function to decode the message file data from the source image file and store it in the message file.
    printf("Data have been copied to %s file. U got the Message!!\n", decinfo->d_msg_fname);
    return e_success;
}


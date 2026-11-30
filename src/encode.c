#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)   //To get the size of the image file in bytes.
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;  // 3 bytes per pixel, so multiply width * height * 3 to get the total number of bytes in the image.
}

uint get_file_size(FILE *fptr)  //Function to get the size of the secret data file in bytes.
{
    // Find the size of secret file data
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)     
{
    char* ptr = strstr(argv[2], ".bmp");    //To check whether the source image file is of type .bmp or not.
    if(ptr){
        if(strcmp(ptr, ".bmp")){    
            printf("The source file format is unsupported!!\n");
            return e_failure;
        }
    }
    else{
        printf("The source file format is unsupported!!\n");
        return e_failure;        
    }
    encInfo->src_image_fname = argv[2]; //To store the name of the source image file in the structure variable of type EncodeInfo.

    ptr = strchr(argv[3], '.');
    if(ptr){
        if(strcmp(ptr, ".txt") && (strcmp(ptr, ".c")) && (strcmp(ptr, ".sh"))){     //To check whether the secret data file is of type .txt, .c or .sh or not.
            printf("The Message file format is unsupported!!\n");
            return e_failure;
        }
    }
    else{
        printf("The Message file format is unsupported!!\n");
        return e_failure;        
    }
    encInfo->secret_fname = argv[3];

    if(argv[4]!=NULL){  //To check whether the destination image file name is provided or not. If not, then the default name "default.bmp" will be used.
        ptr = strstr(argv[4], ".bmp");
        if(ptr){
            if(strcmp(ptr, ".bmp")){    //To check whether the destination image file is of type .bmp or not.
                printf("The Destination file format is unsupported!!\n");
                return e_failure;
            }
        }
        else{
            printf("The Destination file format is unsupported!!\n");
            return e_failure;        
    }
        encInfo->dest_image_fname = argv[4];
    }
    else encInfo->dest_image_fname = "default.bmp";
    return e_success;


}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");     //To open the source image file in read mode and store the address of the file in the structure variable of type EncodeInfo.
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }   

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");   //To open the secret data file in read mode.
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_dest_image = fopen(encInfo->dest_image_fname, "w");   //To open the destination image file in write mode. If the file does not exist, it will be created. If it exists, it will be overwritten.
    // Do Error handling
    if (encInfo->fptr_dest_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->dest_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);  //To get the size of the source image file in bytes and store it in the structure variable of type EncodeInfo.
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);    //To get the size of the secret data file in bytes and store it in the structure variable of type EncodeInfo.
    /*
    The below formula is used to check whether the size of the secret data file is less than the capacity of the source image file or not. The capacity of the source image file is calculated as follows:
    1. The size of the magic string is 16 bytes.
    2. The size of the variable which stores the size of secret file extension is 32 bytes(int).
    3. The size of the secret file extension is 32 bytes.
    4. The size of the variable which stores the size of secret file data is 32 bytes(int).
    5. The size of the secret file data is (size of secret file data * 8) bytes.
    */
    if(encInfo->image_capacity > (16+32+32+32+(encInfo->size_secret_file*8))) return e_success;
    else return e_failure ;
    
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);     //To move the file pointer to the beginning of the source image file.
    char header[54];        //To store the header of the source image file. The header of a BMP file is 54 bytes long.
    fread(header, sizeof(header), 1, fptr_src_image);   //To read the header of the source image file and store it in the header array.
    fwrite(header, sizeof(header), 1, fptr_dest_image);     //To write the header of the source image file to the destination image file.
    if(ftell(fptr_src_image)==ftell(fptr_dest_image)) return e_success;     //To check whether the file pointer of the source image file and the destination image file are at the same position after copying the header. 
    //If they are at the same position, it means that the header has been copied successfully.
    return e_failure;

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8]; 
    for(uint i=0;i<strlen(magic_string);i++){    //To encode the magic string into the destination image file. The magic string is used to identify the stego image file.
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i], buffer);    //To encode each byte of the magic string into the least significant bit of each byte of the image data.
        fwrite(buffer, 8, 1, encInfo->fptr_dest_image);
    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image)) return e_success;   //To compare file pointer offset of source and destination image files.
    return e_failure;


}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);   //To encode the size of the secret file extension into the least significant bit of each byte of the image data.
    fwrite(buffer, 32, 1, encInfo->fptr_dest_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image)) return e_success;   //To compare file pointer offset of source and destination image files.
    return e_failure;


}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    int i=0;
    while(file_extn[i]){
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);   //To encode each byte of the secret file extension into the least significant bit of each byte of the image data.
        fwrite(buffer, 8, 1, encInfo->fptr_dest_image);
        i++;
    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image)) return e_success;
    return e_failure;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);      //To encode the size of the secret file data into the least significant bit of each byte of the image data.
    fwrite(buffer, 32, 1, encInfo->fptr_dest_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image)) return e_success;
    return e_failure;
    
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char buffer[8], ch;
    for(int i=0;i<encInfo->size_secret_file;i++){
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        ch = fgetc(encInfo->fptr_secret);   //To read each byte of the secret file data.
        encode_byte_to_lsb(ch, buffer);     //To encode each byte of the secret file data into the least significant bit of each byte of the image data.
        fwrite(buffer, 8, 1, encInfo->fptr_dest_image);     //To write the encoded data into the destination image file.
    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image)) return e_success;
    return e_failure;

}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++){
        image_buffer[i] = (image_buffer[i]& ~1) | ((unsigned)(data&(1<<i))>>i);     //To encode each bit of the secret data byte into the least significant bit of each byte of the image data.
    }
    return e_success;
    

}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for(int i=0;i<32;i++){
        imageBuffer[i] = (imageBuffer[i]&~1)|((unsigned)(size&(1<<i))>>i);      //To encode each bit of the size of the secret data into the least significant bit of each byte of the image data.
    }
    return e_success;   
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest){
    //copy the remaining data from source to dest
    char ch;
    while(1){
        if(!fread(&ch, 1, 1, fptr_src)) break;      //To read each byte of the source image file until the end of the file is reached.
        fwrite(&ch, 1, 1, fptr_dest);
    }
    if(ftell(fptr_src)==ftell(fptr_dest)) return e_success;
    return e_failure;
}

Status do_encoding(EncodeInfo *encInfo) //Whole encoding process is done in this function. It calls all the other sub-functionalities to complete the encoding process.
{
    if(open_files(encInfo)==e_failure) return e_failure;    //To check whether the source image file, secret data file and destination image file are opened successfully or not.
    if(check_capacity(encInfo)==e_failure){     //To check whether the size of the secret data file is less than the capacity of the source image file or not.
        printf("Data is more than the container capacity!!!!\n");
        return e_failure;
    }
    printf("Capacity check Successful!!\n");
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_dest_image)==e_failure){      //Function to copy the header of the source image file to the destination image file.
        printf("File header copying failed!!\n");
        return e_failure;
    }
    else printf("copying header successful\n");
    if(encode_magic_string(MAGIC_STRING, encInfo)==e_failure){  //Function to encode the magic string into the destination image file.
        return e_failure;
    }
    else printf("Magic string encoding successful\n");
    // int i=0;
    encInfo->extn_secret_file = strchr(encInfo->secret_fname, '.');     //To get the extension of the secret data file.
    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo)==e_failure){    //Function to encode the size of the extension of the secret data file into the destination image file.
        printf("Secret file extension size encoding failed!!\n");
        return e_failure;
    }
    else printf("Secret file extension size encoding Successful!!\n");  
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo)==e_failure){     //Function to encode the extension of the secret data file into the destination image file.
        printf("Secret file extension encoding failed!!\n");
        return e_failure;
    }
    else printf("Secret file extension encoding Successful!!\n");

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo)==e_failure){     //Function to encode the length of the secret data file into the destination image file.
        printf("Secret file size encoding failed!!\n");
        return e_failure;
    }
    else printf("Secret file size encoding Successful!!\n");

    if(encode_secret_file_data(encInfo)==e_failure){       //Function to encode the data of the secret data file into the destination image file.
        printf("Secret file size encoding failed!!\n");
        return e_failure;
    }
    else printf("Secret file size encoding Successful!!\n");

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_dest_image)==e_failure){      //Function to copy the remaining data of the source image file to the destination image file after encoding the secret data file.
        printf("Rmaining data copying failed!!\n");
        return e_failure;
    }
    else printf("Rmaining data copying Successful!!\n");
    return e_success;
}

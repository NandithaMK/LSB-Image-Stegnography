#include <stdio.h>
#include <string.h>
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
uint get_image_size_for_bmp(FILE *fptr_image)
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
    return width * height * 3;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //check for .bmp file extension 
    char *j = strrchr(argv[2], '.');

    //accept source image only if extension is .bmp
    if(j != NULL && (strcmp(j, ".bmp")==0))
    {
        encInfo -> src_image_fname = argv[2];
    }
    else
    {
        printf("Error : Invalid extension\n");
        return e_failure;
    }

    /*check if the secret file name is valid*/
    j = strrchr(argv[3], '.');

    //check if . is present and contains extension after .
    if(j != NULL && *(j+1) != '\0')
    {
        //store the file name and the extension of secret file 
        encInfo -> secret_fname = argv[3];
        strcpy(encInfo -> extn_secret_file, j);
    }
    else
    {
        printf("Error : Invalid secret file name\n");
        return e_failure;
    } 

    //check if output file name is present and its extension is .bmp also the name has file name before .bmp
    if(argv[4] != 0)
    {
        j = strrchr(argv[4], '.');
        if(j != NULL && ((strcmp(j, ".bmp")) == 0) && (strlen(argv[4]) > strlen(".bmp")))
        {
            encInfo->stego_image_fname = argv[4];            
        }
        else
        {
            printf("Error : Invalid file extension\n");
            return e_failure;
        }
    }
    //if output file name is not present then output file name is stego.bmp 
    else
    {
        encInfo -> stego_image_fname = "stego.bmp";
    }
    return e_success;
}  

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    //open  Src Image file in binary read mode
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    //open Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // create output Stego Image in binary write
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    return e_success;
}

//check capacity of image file
Status check_capacity(EncodeInfo *encInfo)
{
    //move to end of secret file to find length of the secret data
    fseek(encInfo->fptr_secret, 0, SEEK_END);

    //store secret file size in bytes
    encInfo->size_secret_file = ftell(encInfo->fptr_secret);

    //return to beginning of secret file
    rewind(encInfo->fptr_secret);

    //size of information to be encoded = size of magic string + size of extension + the extension + size of data + the secret data
    int size_of_info = strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file;

    //image capacity
    int image_size = get_image_size_for_bmp(encInfo->fptr_src_image);
    
    //to encode a byte of information needs 8 bytes of pixel data
    //check if the size of image is greater then the size of info 
    if(image_size > (size_of_info * 8))
    {
        return e_success;
    }

    return e_failure;
}

//copy bmp header 
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];

    //move source image file pointer to beginning
    rewind(fptr_src_image);

    //read 54 bytes bmp header
    if(fread(arr, 1, 54, fptr_src_image) != 54)
    {
        return e_failure;
    }

    //write the header to destination image    
    if(fwrite(arr, 1, 54, fptr_dest_image) != 54)
    {
        return e_failure;
    }

    return e_success;
}

void encode_int_to_lsb(int size, FILE *fptr_src, FILE *fptr_stego)
{
    char arr[32];

    //read 32 bytes from the source image
    fread(arr, 1, 32, fptr_src);
    
    for(int i = 0; i < 32; i++)
    {
        //extraxt one bit of integer, starting from msb
        char get = ((size >> (31 - i)) & 1);
        //clear the lsb bit of pixel data
        arr[i] = arr[i] & (~1);
        //store the extracted bit in the lsb of image byte
        arr[i] = arr[i] | get;
    }
    
    //write the encoded bytes to output image
    fwrite(arr, 1, 32, fptr_stego);

}

//encode length of secret file extension
Status encode_size_extn(EncodeInfo *encInfo)
{
    //store extension length in lsb of 32 image bytes
    encode_int_to_lsb(strlen(encInfo -> extn_secret_file), encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

    return e_success;
}

//encode secret file extension
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    //encode each extension character into 8 image bytes 
    encode_string_to_image(file_extn, strlen(file_extn), encInfo);
    
    return e_success;
}

//encoding size of secret file 
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    //store secret file size in lsb of 32 image bytes
    encode_int_to_lsb(file_size, encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

    return e_success;
}

//encoding secret data to image
Status encode_data_to_image(EncodeInfo *encInfo)
{
    unsigned char arr[8];

    //process each byte of secret file
    for(int i = 0; i < encInfo -> size_secret_file; i++)
    {
        //read one byte from secret file
        fread(encInfo -> secret_data, 1, 1, encInfo -> fptr_secret);
       
        //read 8 image bytes to store secret byte
        fread(arr, 1, 8, encInfo -> fptr_src_image);

        //encode secret byte into lsb of 8 image bytes
        encode_byte_to_lsb(encInfo -> secret_data[0], (char *)arr);

        //write encoded image bytes to output image
        fwrite(arr, 1, 8, encInfo -> fptr_stego_image);
    }

    return e_success;
}

//encode secret file data into output image
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //encoding of secret file contents
    if(encode_data_to_image(encInfo) == e_success)
    {
        return e_success;
    }
    else
        return e_failure;
}

//encode string into lsb of image bytes
void encode_string_to_image(const char *str, int size, EncodeInfo *encInfo)
{
    //process eacch character of string
    for(int i = 0; i < size; i++)
    {
        char arr[8];
       
        //read 8 bytes of pixel data from the source image
        fread(arr, 1, 8, encInfo -> fptr_src_image);
       
        //encode current character into image bytes
        encode_byte_to_lsb(str[i], arr);
        
        //write 8 bytes of encoded pixel data to output image
        fwrite(arr, 1, 8, encInfo -> fptr_stego_image);
    }
}

//encode one byte of data into lsb of 8 image bytes
void encode_byte_to_lsb(char data, char *arr)
{
    for(int i = 0; i < 8; i++)
    {
        //extract one bits of data, starting from msb
        char get = (data >> (7-i)) & 1;
        
        //clear the lsb of the pixel data
        arr[i] = arr[i] & (~1);
        
        //store the extracted data bit in lsb of image byte
        arr[i] = arr[i] | get;

    }
}

//encode magic string
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    //encode each character of magic string into image
    encode_string_to_image(magic_string, strlen(magic_string), encInfo);
   
    return e_success;
}

//copy remaining bytes of data in image
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    //read and copy remaining image data one byte at a time
    while(fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //open files
    if (open_files(encInfo) == e_failure)
    {
        printf("fopen files unsuccessfull\n");
        return e_failure;
    }
    else
    {
        printf("fopen successfull\n");
    }
  
    //check if the image can hold the secret data
    if(check_capacity(encInfo) == e_failure)
    {
        printf("Error : Image size is less than secret file size\n");
        return e_failure;
    }

    //copy the 54 bytes of header
    if(copy_bmp_header(encInfo -> fptr_src_image, encInfo  -> fptr_stego_image) != e_success)
    {
        printf("Error : Failed to copy BMP header\n");
        return e_failure;
    }
    else
    {
        printf("BMP header copied successfully\n");
    }

    //encode the magic string, which will help to identify the encoded image
    if(encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("Error : Encoding magic string failed\n");
        return e_failure;
    }
    else
    {
        printf("Encoded magic string\n");
    }

    //encode size of extension
    if(encode_size_extn(encInfo) != e_success)
    {
        printf("Error : Encoding code extension failed\n");
        return e_failure;
    }
    else
    {
        printf("Encoded size of extension\n");
    }

    //encode the secret file extension
    if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) != e_success)
    {
        printf("Error : Encoding secret file extension failed\n");
        return e_failure;
    }
    else
    {
        printf("Encoded secret file extension\n");
    }

    //encoding size of secret file
    if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) != e_success)
    {
        printf("Error : Encoding secret file size failed\n");
        return e_failure;
    }
    else
    {
        printf("Encoded secret file size\n");
    }

    //encoding secret data to image
    if(encode_secret_file_data(encInfo) != e_success)
    {
        printf("Error : Encoding secret data failed\n");
        return e_failure;
    }
    else
    {
        printf("Encoded secret data\n");
    }
    
    //copy rest of the image data to the encoded image
    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) != e_success)
    {
        printf("Error : copying image data failed\n");
        return e_failure;
    }
    else
    {
        printf("Copied remaining data\n");
    }
    
    //close all files
    fclose(encInfo -> fptr_src_image);
    fclose(encInfo -> fptr_secret);
    fclose(encInfo -> fptr_stego_image);

    return e_success;
}
// Name: Mahaveer Rathod    
// Date: 11/10/2024
// Description: Decoding code for steganography

// Header File Inclusions
#include "decode.h"
#include "common.h"
#include "types.h"
#include <unistd.h>

/* 
 * Inputs: argument vector (array of pointers), DecodeInfo structure
 * Outputs: Validate stego image file and set file name
 * Return Value: e_success if valid; e_failure otherwise
 * Description: Validates if provided stego image has .bmp extension
 */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check if the input file has a .bmp extension
    if (!strcmp(strstr(argv[2], "."), ".bmp"))
    {
        printf("INFO: %s File .bmp validation is Done\n", argv[2]);
        decInfo -> stego_image_fname = argv[2];
        decInfo -> output_fname = argv[3];
        return e_success;
    }
    else
    {
        printf("INFO: .bmp extension is not present\n");
        return e_failure;
    }
}

/*
 * Inputs: DecodeInfo structure
 * Outputs: Printing INFO messages
 * Return Value: e_success or e_failure
 * Description: Calls decoding functions and prints INFO messages
 */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("\nINFO: ## Decoding Procedure Started ##\n");

    // Open stego image file for decoding
    if (open_decode_files(decInfo) == e_success)
    {
        printf("INFO: Opened %s\n", decInfo -> stego_image_fname);
    }
    else
    {
        printf("INFO: Opening file failed\n");
    }

    // Skip header of BMP file
    if (skip_header(decInfo) == e_success)
    {
        printf("INFO: Skipped 54 Bytes\n");
    }

    // Decode the magic string (signature)
    if (decode_magic_string(decInfo) == e_success)
    {
        printf("INFO: Decoded successfully\n");
    }
    else
    {
        printf("INFO: Decoding Failed\n");
    }

    // Decode secret file extension size
    if (decode_secret_file_extn_size(decInfo) == e_success)
    {
        printf("INFO: Decoded successfully\n");
    }
    else
    {
        printf("INFO: Decoding Failed\n");
    }

    // Decode secret file extension
    if (decode_secret_file_extn(decInfo) == e_success)
    {
        printf("INFO: Decoded successfully\n");
    }
    else
    {
        printf("INFO: Decoding Failed\n");
    }

    // Decode size of the secret file data
    if (decode_secret_file_data_size(decInfo) == e_success)
    {
        printf("INFO: Decoded successfully\n");
    }
    else
    {
        printf("INFO: Decoding Failed\n");
    }

    // Decode the actual data of the secret file
    if (deocde_secret_file_data(decInfo) == e_success)
    {
        printf("INFO: Decoded successfully\n");
    }
    else
    {
        printf("INFO: Decoding Failed\n");
    }

    return e_success;
}

/* 
 * Inputs: DecodeInfo structure
 * Outputs: File pointers for stego image file
 * Return Value: e_success or e_failure based on file open status
 * Description: Opens the required stego image file for decoding
 */
Status open_decode_files(DecodeInfo *decInfo)
{
    printf("INFO: Opening required files\n");
    decInfo -> fptr_stego_image = fopen(decInfo -> stego_image_fname, "r");

    // Check if the stego image file was opened successfully
    if (decInfo -> fptr_stego_image == NULL)
    {
        printf("Error: Invalid File\n");
        return e_failure;
    }

    return e_success;
}

/* 
 * Inputs: DecodeInfo structure
 * Outputs: Skips 54-byte header in BMP image
 * Return Value: e_success
 * Description: Skips the header of the BMP file by seeking to byte 54
 */
Status skip_header(DecodeInfo *decInfo)
{
    printf("INFO: Skipping Header...\n");
    fseek(decInfo -> fptr_stego_image, 54, SEEK_SET);

    return e_success;
}

/* 
 * Inputs: DecodeInfo structure
 * Outputs: Decodes magic string
 * Return Value: e_success if magic string matches expected value; e_failure otherwise
 * Description: Reads and decodes the magic string from LSB of 8 bytes
 */
Status decode_magic_string(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Magic String Signature\n");
    char image_buffer[8];
    char magic_string_buffer[4];

    int i;
    for (i = 0; i < 2; i++)
    {
        fread(image_buffer, 1, 8, decInfo ->fptr_stego_image);
        char ch = decode_byte_to_lsb(image_buffer);
        magic_string_buffer[i] = ch;
    }

    magic_string_buffer[i] = '\0';

    // Check if the decoded magic string matches the expected signature
    if (!strcmp(magic_string_buffer, "#*"))
    {
        return e_success;
    }

    return e_failure;
}

/* 
 * Inputs: 8-byte image buffer
 * Output: Decoded single character from LSB
 * Return Value: Decoded character
 * Description: Decodes a byte from LSB of 8 bytes in image buffer
 */
char decode_byte_to_lsb(char *image_buffer)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | ((image_buffer[i] & 0x01) << i);
    }

    return ch;
}

/* 
 * Inputs: DecodeInfo structure
 * Outputs: Decodes size of file extension
 * Return Value: e_success
 * Description: Reads and decodes secret file extension size from LSB
 */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Secret File extension Size\n");
    char image_buffer[32];
    fread(image_buffer, 1, 32, decInfo ->fptr_stego_image);
    decInfo -> extn_size = decode_size_to_lsb(image_buffer); 

    return e_success;
}

/* 
 * Inputs: 32-byte image buffer
 * Outputs: Decoded integer from LSB
 * Return Value: Decoded size integer
 * Description: Decodes a 32-bit integer from LSB of 32 bytes in image buffer
 */
int decode_size_to_lsb(char *image_buffer)
{
    int size = 0;
    int i;
    for (i = 0; i < 32; i++)
    {
        size = size | ((image_buffer[i] & 0x01) << i);
    }

    return size;
}


// Decode the file extension of the secret file
/* 
 * Inputs: Structure DecodeInfo, containing file pointers and other necessary info for decoding
 * Outputs: Constructs the output filename with the decoded extension
 * Return Value: e_success if decoding is successful, e_failure otherwise
 * Description: Reads each byte of the encoded file extension in the LSB of the image data, 
 *              constructs the filename, and opens a file to store decoded data.
 */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Secret File extension\n");
    char image_buffer[8]; // Buffer to read encoded bits
    char temporary_buffer[decInfo -> extn_size]; // Store decoded extension

    int i;
    for (i = 0; i < decInfo -> extn_size; i++)
    {   
        fread(image_buffer, 1, 8, decInfo -> fptr_stego_image); // Read 8 bytes from stego image
        char ch = decode_byte_to_lsb(image_buffer); // Decode one byte
        temporary_buffer[i] = ch;
    }

    temporary_buffer[i] = '\0'; // Null-terminate the extension

    // Construct output file name with decoded extension
    char output_name_with_extn[50];
    strcpy(output_name_with_extn, decInfo -> output_fname);
    strcat(output_name_with_extn, temporary_buffer);
    strcpy(decInfo->output_fname, output_name_with_extn);

    // Open output file for writing decoded data
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (decInfo->fptr_output == NULL)
    {
        printf("Error: Opening File\n");
        return e_failure;
    }

    return e_success;
}

// Decode the size of the secret file data
/* 
 * Inputs: Structure DecodeInfo to access image and store the decoded file size
 * Outputs: Retrieves and stores the size of the secret file in decInfo->size_output_file
 * Return Value: e_success if size decoded successfully, e_failure otherwise
 * Description: Reads 32 bytes from the stego image to extract the secret file size, 
 *              which is encoded in the LSBs of these bytes.
 */
Status decode_secret_file_data_size(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Secret File Data Size\n");
    char image_buffer[32]; // Buffer to read 32 bytes

    fread(image_buffer, 1, 32, decInfo -> fptr_stego_image); // Read 32 bytes for file size
    decInfo -> size_output_file = decode_size_to_lsb(image_buffer); // Decode and store size

    return e_success;
}

// Decode the data of the secret file
Status deocde_secret_file_data(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Secret File Data\n");
    char image_buffer[8];
    char temporary_buffer[decInfo -> size_output_file];
    int i;

    // Loop through each byte and decode it
    for (i = 0; i < decInfo -> size_output_file; i++)
    {   
        fread(image_buffer, 1, 8, decInfo -> fptr_stego_image);
        char ch = decode_byte_to_lsb(image_buffer);
        temporary_buffer[i] = ch;

        // Write the decoded character to the output file
        fwrite(&ch, 1, 1, decInfo -> fptr_output);
    }

    return e_success;
}

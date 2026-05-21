#ifndef DECODE_H        // Include guard start to prevent multiple inclusions
#define DECODE_H

#include <stdio.h>      // Standard I/O operations
#include <string.h>     // String handling functions
#include "types.h"      // Custom types definitions

#define MAX_SECRET_BUF_SIZE 1           // Maximum buffer size for secret data
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8) // Buffer size for image data
#define MAX_FILE_SUFFIX 4               // Maximum suffix size for file extension

// Structure to hold decoding information
typedef struct _DecodeInfo
{
    char *output_fname;             // Output file name
    FILE *fptr_output;              // Output file pointer
    char extn_output_file[MAX_FILE_SUFFIX]; // File extension for output file
    char output_data[MAX_SECRET_BUF_SIZE];  // Data buffer for output
    long size_output_file;          // Size of the output file
    long extn_size;                 // Size of the output file extension

    char *stego_image_fname;        // Stego image file name
    FILE *fptr_stego_image;         // Stego image file pointer

} DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo); // Validates decoding arguments

Status do_decoding(DecodeInfo *decInfo);       // Main decoding function

Status open_decode_files(DecodeInfo *decInfo); // Opens necessary files for decoding

Status skip_header(DecodeInfo *decInfo);       // Skips header in stego image

Status decode_magic_string(DecodeInfo *decInfo); // Decodes magic string from stego image

char decode_byte_to_lsb(char *image_buffer);   // Decodes a byte using LSB from image buffer

Status decode_secret_file_extn_size(DecodeInfo *decInfo); // Decodes secret file extension size

int decode_size_to_lsb(char *image_buffer);    // Decodes size using LSB from image buffer

Status decode_secret_file_extn(DecodeInfo *decInfo); // Decodes the secret file extension

Status decode_secret_file_data_size(DecodeInfo *decInfo); // Decodes size of secret file data

Status deocde_secret_file_data(DecodeInfo *decInfo); // Decodes the actual secret file data

#endif // End of include guard

/*Name: Mahaveer Rathod
  Date: 11/10/2024
  Description: Main function  for stegnography*/
#include <stdio.h>          // Standard Input Output library
#include "encode.h"          // Header file for encoding functions
#include "decode.h"          // Header file for decoding functions
#include "types.h"           // Header file for custom types used in encoding/decoding
#include <unistd.h>          // Unix standard library

// Main function accepting command-line arguments
int main(int argc, char *argv[])
{
    // Check if the number of arguments is less than 4
    if (argc < 4)
    {
        printf("Error : Insufficient Arguments\n");    // Print error for insufficient arguments
        printf("Usage:-\nFor Encoding-> ./a.out -e <.bmp file> <secret file>\nFor Decoding-> ./a.out -d <.bmp file> <output file>\n"); // Display usage instructions

        return 1; // Exit with error code
    }
    else
    {
        // Check if the operation type is encoding
        if (check_operation_type(argv) == e_encode)
        {
            printf("INFO: ## ENCODING OPERATION IS SELECTED ##\n"); // Inform encoding is selected
            EncodeInfo encInfo;  // Structure to hold encoding information

            // Validate and read encoding arguments
            if (read_and_validate_encode_args(argv, &encInfo) == e_success)
            {
                printf("INFO: Read and Validation for encoding is success\n");

                // Perform encoding if validation is successful
                if (do_encoding(&encInfo) == e_success)
                {
                    printf("Encoding is Completed\n");  // Confirm encoding completion
                }
            }
        }

        // Check if the operation type is decoding
        if (check_operation_type(argv) == e_decode)
        {
            printf("INFO: ## DECODING OPERATION IS SELECTED ##\n"); // Inform decoding is selected
            DecodeInfo decInfo;  // Structure to hold decoding information

            // Validate and read decoding arguments
            if (read_and_validate_decode_args(argv, &decInfo) == e_success)
            {
                printf("Read and validation for decoding is success\n");

                // Perform decoding if validation is successful
                if (do_decoding(&decInfo) == e_success)
                {
                    printf("Decoding is Completed\n");  // Confirm decoding completion
                }
            }
        }
    }
    return 0; // Successful program execution
}

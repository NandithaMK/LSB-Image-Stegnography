#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

// Check the selected operation.
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])
{
    // Check whether the operation argument is present.
    if (argc < 2)
    {
        printf("Invalid arguments\n");
        return 1;
    }

    // Identify the operation.
    OperationType res = check_operation_type(argv);

    // Encoding operation.
    if (res == e_encode)
    {
        if (argc < 4 || argc > 5)
        {
            printf("Invalid arguments\n");
            return 1;
        }

        EncodeInfo encinfo;

        if (read_and_validate_encode_args(argv, &encinfo) == e_success)
        {
            if (do_encoding(&encinfo) == e_success)
            {
                printf("Encoding successful\n");
            }
            else
            {
                printf("Encoding failed\n");
                return 1;
            }
        }
        else
        {
            printf("Invalid arguments\n");
            return 1;
        }
    }
    // Decoding operation.
    else if (res == e_decode)
    {
        if (argc < 3 || argc > 4)
        {
            printf("Invalid arguments\n");
            return 1;
        }

        DecodeInfo decinfo;

        if (read_and_validate_decode_args(argv, &decinfo) == e_success)
        {
            if (do_decoding(&decinfo) == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("Decoding failed\n");
                return 1;
            }
        }
        else
        {
            printf("Invalid arguments\n");
            return 1;
        }
    }
    else
    {
        printf("Invalid operation\n");
        return 1;
    }

    return 0;
}

/* 
    File Name       : main.c
    Author          : Adi Kesava Reddy
    Date            : 23/11/2025

    Description     : 
    This project implements MP3 metadata viewing and editing using ID3v2 tags.
    It supports:
        • Viewing metadata using     : -v <mp3_file>
        • Editing metadata using     : -e <mp3_file> <tag> <new_value>
        • Help option using          : --help

    The program uses helper functions to validate input, extract the operation
    type, and perform view/edit operations on the MP3 ID3v2 header.
*/


#include <stdio.h>
#include "types.h"
#include "mp3_operations.h"
#include <string.h>
#include "mp3_view.h"
#include "mp3_edit.h"


/* 
 * Function: main
 * ----------------------------
 *  Entry point of the program. Based on the first argument, 
 *  it determines whether to:
 *      - Show help
 *      - View MP3 metadata
 *      - Edit MP3 metadata
 *
 *  Parameters:
 *      count : number of command-line arguments
 *      args  : array of command-line arguments
 *
 *  Returns:
 *      int : status code (0 for success)
 */
int main(int count , char *args[])
{
    MP3Frame frame;
    MP3File mp3;

    if(count < 2 ){
        fprintf(stderr, "Error: Invalid number of arguments.\n");
        printf("View : ./a.out -v SAMPLE.mp3\n");
        printf("Edit : ./a.out -e -t [NewTitle] SAMPLE.mp3\n");
        return 0;
    }
    
    /* Determine which operation user wants (help/view/edit) */
    Mp3State state = check_operation_type(args);
    
    if (state == MP3_HELP) {
        /* Validate arguments before printing help */
        if (read_and_validate_encode_args(count, args,&mp3) == e_success) {
            print_help();
        }
    }
    else if(state == MP3_VIEW)
    {
        /* Validate input and display MP3 metadata */
        if(read_and_validate_encode_args(count,args,&mp3) == e_success)
            mp3_view(&mp3,state);
    }
    else if(state == MP3_EDIT)
    {
        /* Validate input and edit MP3 metadata */
        if(read_and_validate_encode_args(count,args,&mp3) == e_success)
            mp3_edit(&mp3,state); 
    }
    else
    {
        printf("Unsupported\n");
    }
    return 0;
}


/* 
 * Function: check_operation_type
 * -------------------------------
 *  Reads args[1] and decides which mode the program should run in.
 *
 *  Accepted operations:
 *      --help  → Show help message
 *      -v      → View MP3 metadata
 *      -e      → Edit MP3 metadata
 *
 *  Parameters:
 *      args[] : command-line arguments
 *
 *  Returns:
 *      Mp3State :
 *          MP3_HELP / MP3_VIEW / MP3_EDIT / MP3_INVALID
 */
Mp3State check_operation_type(char *args[])
{
    if(strcmp(args[1],"--help")==0)
        return MP3_HELP;
    else if(strcmp(args[1],"-v") == 0)
        return MP3_VIEW;
    else if(strcmp(args[1],"-e") == 0)
        return MP3_EDIT;
    else
        return MP3_INVALID;
}


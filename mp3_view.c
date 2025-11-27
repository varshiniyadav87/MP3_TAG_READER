/*
    File        : mp3_view.c
    Description : Implements:
                    - Help screen
                    - ID3 header reading
                    - ID3 frame reading
                    - Metadata viewing
                    - CLI argument validation
*/

#include <stdio.h>
#include "types.h"
#include <string.h>
#include <stdlib.h>
#include "mp3_operations.h"
#include "mp3_view.h"
#include "mp3_edit.h"

/* 
 * Function: print_help
 * ---------------------
 * Prints all available commands for the program.
*/
void print_help(void)
{
    printf("--------------------------------------------------------\n");
    printf("\t\t   AVAILABLE OPERATIONS\n");
    printf("--------------------------------------------------------\n");
    printf("View Options:\n");
    printf("  -v                     View all ID3 tags\n\n");
    printf("Edit Options:\n");
    printf("  -e                     Edit ID3 tags\n\n");
    printf("  Sub-tag options (use with -e):\n");
    printf("      -t <title>         Edit Title\n");
    printf("      -a <artist>        Edit Artist\n");
    printf("      -A <album>         Edit Album\n");
    printf("      -y <year>          Edit Year\n");
    printf("      -g <genre>         Edit Genre\n");
    printf("      -c <comment>       Edit Comment\n\n");
    printf("Usage:\n");
    printf("  ./a.out -v <mp3_file.mp3>\n");
    printf("  ./a.out -e <sub-tag options> new_data <mp3_file.mp3>\n");
    printf("--------------------------------------------------------\n");
}

/* 
 * Function: read_id3_header
 * --------------------------
 * Reads and verifies the first 10 bytes of ID3v2 header.
 *
 * Returns e_success if:
 *      - File starts with "ID3"
 *      - Jumps over version, flags, and tag size
 */
Status read_id3_header(FILE *fptr) 
{
    char id3[4];

    /* Read "ID3" signature (3 bytes) */
    if(fread(id3, 1, 3, fptr) != 3)
        return e_failure;

    /* Null terminate */ 
    id3[3] = '\0';

    /* Verify if header is "ID3" */ 
    if(strcmp(id3, "ID3") != 0)
        return e_failure;

    /* Skip version(2), flags(1), size(4) → total 7 bytes */ 
    fseek(fptr, 7, SEEK_CUR);

    return e_success;
}

/* 
 * Function: read_frame
 * ---------------------
 * Reads 6 ID3 frames one by one (TIT2, TPE1, TALB, TYER, etc.)
 *
 * For each frame:
 *      - Read frame ID (4 bytes)
 *      - Read size (4 bytes synchsafe)
 *      - Read flags (2 bytes)
 *      - Allocate buffer
 *      - Read frame data
 *      - Print or Edit → then write to file
 *
 * In VIEW mode: only print
 * In EDIT mode: replace matching frame, write modified frame to temp file
 */
Status read_frame(MP3File *mp3,Mp3State state,FILE *temp_fptr)
{
    /* Read 6 frames only */
    for(int i = 0 ; i < 6 ; i++)
    {
         /* Read Frame ID */
        if(fread(mp3->frame.frame_id, 1, 4, mp3->fp) != 4) return e_failure;
        mp3->frame.frame_id[4] = '\0';

        /* Read size */
        if(fread(mp3->frame.frame_size, 1, 4, mp3->fp) != 4) return e_failure;

        /* Convert size to integer */ 
        mp3->frame.size = (mp3->frame.frame_size[0] & 0x7F) << 21 | (mp3->frame.frame_size[1] & 0x7F) << 14 |
                (mp3->frame.frame_size[2] & 0x7F) << 7  | (mp3->frame.frame_size[3] & 0x7F);

        /* Read frame flags */
        if(fread(mp3->frame.frame_flags, 1, 2, mp3->fp) != 2) return e_failure;

        /* Allocate and read frame data */
        mp3->frame.frame_data=malloc(mp3->frame.size + 1);
        if (!mp3->frame.frame_data) return e_failure;

        /* Read frame content */
        if(fread(mp3->frame.frame_data,1,mp3->frame.size,mp3->fp) != mp3->frame.size)
        {
            free(mp3->frame.frame_data);
            return e_failure;
        }

        /* Null-terminate */
        mp3->frame.frame_data[mp3->frame.size] = '\0';  

        if(state == MP3_VIEW)       /* VIEW MODE */
        {
            print_and_free_frame(&mp3->frame) ;
            
        }
        else if(state == MP3_EDIT)  /* EDIT MODE */
        {
            /* Check if this frame matches the tag user wants to edit */
            edit_frame_if_matches(&mp3->frame, mp3->sub_tag, mp3->new_data);

            /* Write the (maybe edited) frame to temp file */
            write_frame_to_file(&mp3->frame, temp_fptr);

            /* Print updated frame */
            print_and_free_frame(&mp3->frame) ;
        }

    }
    
    return e_success;
}

/* 
 * Function: print_and_free_frame
 * -------------------------------
 * Prints frame data (skipping encoding byte at index 0).
 * Then frees allocated memory.
 */
Status print_and_free_frame(MP3Frame *frame)
{
    /* Skip first byte (encoding), print text */
    printf("%-5s : %s\n", frame->frame_id, frame->frame_data + 1);

    /* Free memory */
    free(frame->frame_data);
    frame->frame_data = NULL;

    return e_success;
}


/*
 * Function: mp3_view
 * -------------------
 * Main function for viewing metadata.
 *
 * Steps:
 *      1. Open file
 *      2. Validate ID3 header
 *      3. Read & print frames
*/
Status mp3_view(MP3File *mp3,Mp3State state)
{
    /* Open MP3 file in read mode */
    mp3->fp = fopen(mp3->file_name,"rb");
    if(mp3->fp == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    /* Validate and skip ID3 header */
    if(read_id3_header(mp3->fp) != e_success)
    {
        fprintf(stderr, "Error: failed to read ID3 header (not an ID3v2 tag?)\n");
        return e_failure;
    }

    /* Read frames */
    if(read_frame(mp3,state,NULL) != e_success)
    {
        fprintf(stderr, "Error: failed to read ID3 frames\n");
        return e_failure;
    }

    return e_success;
}

/* 
 * Function: read_and_validate_encode_args
 * ----------------------------------------
 * Validates command-line arguments and fills MP3File structure.
 *
 * Supports:
 *      ./a.out --help
 *      ./a.out -v file.mp3
 *      ./a.out -e -t "new title" file.mp3
 *
 * Valid tag options:
 *      -t → Title    (TIT2)
 *      -a → Artist   (TPE1)
 *      -A → Album    (TALB)
 *      -y → Year     (TYER)
 *      -g → Genre    (TCON)
 *      -c → Comment  (COMM)
 */
Status read_and_validate_encode_args(int count , char *args[],MP3File *mp3)
{
    /* ----- HELP MODE : ./a.out --help ----- */
    if(count == 2 && !strcmp(args[1], "--help"))
        return e_success;

    /* ----- VIEW MODE : ./a.out -v file.mp3 ----- */
    if(count == 3  && !strcmp(args[1], "-v"))
    {
        int len = strlen(args[2]);

        /* Check .mp3 extension */
        if(len >= 4 && !strcmp(args[2]+len-4,".mp3"))
        {
            mp3->file_name=args[2];
            return e_success;
        }
        else 
        {
            fprintf(stderr, "ERROR: file must have .mp3 extension\n");
            return e_failure;
        }
    }

    
    /* ----- EDIT MODE : ./a.out -e -t NEW_TITLE file.mp3 ----- */
    if(count == 5  && !strcmp(args[1], "-e"))
    {
        /* Validate sub-tag option */
        if (strcmp(args[2], "-t") == 0) mp3->sub_tag = "TIT2";
        else if (strcmp(args[2], "-a") == 0) mp3->sub_tag = "TPE1";
        else if (strcmp(args[2], "-A") == 0) mp3->sub_tag = "TALB";
        else if (strcmp(args[2], "-y") == 0) mp3->sub_tag = "TYER";
        else if (strcmp(args[2], "-g") == 0) mp3->sub_tag = "TCON";
        else if (strcmp(args[2], "-c") == 0) mp3->sub_tag = "COMM";
        else 
        {
            fprintf(stderr, "Error: Invalid option '%s'\n", args[2]);
            printf("Usage of options are: [-t] [-A] [-a] [-y] [-C] [-c]\n");
            return e_failure;
        }
        
        /* New data to write */
        mp3->new_data=args[3];

        int len = strlen(args[4]);

        /* Check .mp3 file */
        if (!strcmp(args[4] + len - 4, ".mp3"))
        {
            mp3->file_name=args[4];
            return e_success;
        }
        else
        {
            fprintf(stderr, "ERROR: file must have .mp3 extension\n");
            return e_failure;
        }

    }
    
    /* ----- INVALID count ----- */
    fprintf(stderr, "Error: Invalid number of arguments.\n");
    printf("View : ./a.out -v SAMPLE.mp3\n");
    printf("Edit : ./a.out -e -t [NewTitle] SAMPLE.mp3\n");
    return e_failure;
}
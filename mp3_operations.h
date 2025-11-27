#ifndef MP3_OPERATIONS_H
#define MP3_OPERATIONS_H

#include "types.h"

/*
 * Structure: MP3Frame
 * --------------------
 * Represents a single ID3v2 frame inside the MP3 file.
 *
 * Example frames:
 *      TIT2 → Title
 *      TPE1 → Artist
 *      TALB → Album
 *      TYER → Year
 *
 * Members:
 *      frame_id      : 4-byte tag name (e.g., "TIT2")
 *      frame_size    : Raw 4-byte size field from file (unused directly)
 *      size          : Actual size of frame content after decoding synchsafe
 *      frame_flags   : 2-byte flags
 *      frame_data    : Dynamically allocated frame payload (text / binary)
 */

typedef struct {
    char frame_id[5];
    unsigned char frame_size[4];
    unsigned int size;
    unsigned char frame_flags[2];
    unsigned char *frame_data;
} MP3Frame;

/*
 * Structure: MP3File
 * -------------------
 * Stores the MP3 file information required for operations (view/edit).
 *
 * Members:
 *      fp          : File pointer to the MP3 file
 *      file_name   : Input MP3 filename
 *      frame       : Temporary MP3Frame instance used while reading frames
 *      sub_tag     : Tag user wants to edit (ex: "TIT2")
 *      new_data    : Replacement text for that tag
 */

typedef struct {
    FILE *fp;
    char *file_name;
    MP3Frame frame;
    char *sub_tag;
    char *new_data;
} MP3File;

/* Validate arguments and populate MP3File */ 
Status read_and_validate_encode_args(int count , char *args[],MP3File *mp3);

/* Identify operation type (help/view/edit) */
Mp3State check_operation_type(char *args[]);

/* Print help menu */
void print_help(void);

#endif
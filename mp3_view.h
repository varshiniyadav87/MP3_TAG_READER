#ifndef MP3_VIEW_H
#define MP3_VIEW_H

#include "types.h"
#include "mp3_operations.h"


/* Handles the complete VIEW operation */
Status mp3_view(MP3File *mp3,Mp3State state);

/* Reads and validates the ID3v2 header of the MP3 file */
Status read_id3_header(FILE *fptr);

/* Reads one ID3 frame (TIT2, TPE1, TALB, etc.) */
Status read_frame(MP3File *mp3,Mp3State state,FILE *temp_fptr);

/* Prints a frame and frees allocated memory */
Status print_and_free_frame(MP3Frame *frame);

#endif

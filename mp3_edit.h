/*
    File        : mp3_edit.h
    Description : Contains function declarations for editing MP3 ID3v2 frames.
*/
#ifndef MP3_EDIT_H
#define MP3_EDIT_H

#include "types.h"
#include "mp3_operations.h"

/* Main edit function */
Status mp3_edit(MP3File *mp3,Mp3State state);

/* Writes the 10-byte ID3 header to temp file */
Status write_id3_header(MP3File *mp3, FILE *temp_fptr);

/* Writes one ID3 frame into temp file */
Status write_frame_to_file(MP3Frame *frame, FILE *fptr);

/* Updates a frame only if the tag matches (TIT2, TALB, etc.) */
Status edit_frame_if_matches(MP3Frame *frame, const char *sub_tag, const char *new_data);

/* Copies MP3 audio data (after frames) to output file */
Status copy_reamining_audio_data(FILE *fp1, FILE *fp2);

#endif


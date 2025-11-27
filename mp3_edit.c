/*
    File        : mp3_edit.c
    Description : Contains the implementation of MP3 editing operations.
                  Editing means modifying ID3v2 frames (TIT2, TPE1, TALB, etc.)
                  and rewriting the MP3 file with updated metadata.
*/
#include <stdio.h>
#include "types.h"
#include <string.h>
#include <stdlib.h>
#include "mp3_edit.h"
#include "mp3_view.h"

/*
 * Function: mp3_edit
 * ------------------
 *  Handles MP3 editing workflow:
 *      1. Opens original MP3
 *      2. Opens temp file (temp.mp3)
 *      3. Reads ID3 header
 *      4. Writes header into temp file
 *      5. Reads each frame → edits if required → writes into temp
 *      6. Copies remaining audio data
 *      7. Replaces original file with temp file
 *
 *  Parameters:
 *      mp3   : struct containing filename and file pointer
 *      state : MP3_EDIT
 *
 *  Returns:
 *      Status : e_success / e_failure
 */
Status mp3_edit(MP3File *mp3,Mp3State state)
{
   /* Open source MP3 file */
    mp3->fp = fopen(mp3->file_name, "rb");
    if (mp3->fp == NULL) {
        perror("fopen");
        return e_failure;
    }

    /* Open temp file for writing */
    FILE *temp_fptr = fopen("temp.mp3","wb");
    if (temp_fptr == NULL) 
    {
        fclose(mp3->fp);perror("fopen");
        return e_failure;
    }

    /* Read and validate ID3 header */
    if (read_id3_header(mp3->fp) != e_success) 
    {
        fprintf(stderr, "Error: failed to read header\n");
        fclose(mp3->fp);fclose(temp_fptr);
        return e_failure;
    }

    /* Write ID3 header to temp file */
    write_id3_header(mp3,temp_fptr) ;
    
    /* Read frames → edit if needed → write frames */
    if (read_frame(mp3, state, temp_fptr) != e_success) 
    {
        fclose(mp3->fp);fclose(temp_fptr);
        return e_failure;
    }

    /* Copy remaining audio (MP3 data after ID3 frames) */
    if (copy_reamining_audio_data(mp3->fp, temp_fptr) != e_success) 
    {
        fclose(mp3->fp);fclose(temp_fptr);
        return e_failure;
    }

    /* Replace original MP3 with edited version */
    remove(mp3->file_name);
    if (rename("temp.mp3", mp3->file_name) != 0) 
    {
        perror("rename");fclose(mp3->fp);fclose(temp_fptr);
        return e_failure;
    }

    fclose(mp3->fp);fclose(temp_fptr);
    return e_success;
}


/*
 * Function: write_id3_header
 * ---------------------------
 *  Reads the first 10 bytes (ID3 header) from original file
 *  and writes them to temp.mp3
 *
 *  Parameters:
 *      mp3        : Contains original file pointer
 *      temp_fptr  : Output file pointer
 */
Status write_id3_header(MP3File *mp3, FILE *temp_fptr)
{
    unsigned char id3_header[10];

    /*Rewind to start of file*/
    rewind(mp3->fp);

    /* Read header */
    if (fread(id3_header, 1, 10, mp3->fp) != 10) {
        fprintf(stderr, "Error: failed to read ID3 header\n");
        return e_failure;
    }

    /*Write header to temp file*/ 
    if (fwrite(id3_header, 1, 10, temp_fptr) != 10) {
        fprintf(stderr, "Error: failed to write ID3 header to temp file\n");
        return e_failure;
    }

    return e_success;
}

/*
 * Function: write_frame_to_file
 * -----------------------------
 *  Writes one ID3 frame (TIT2/TPE1/etc.) into the output file
 *
 *  Frame structure:
 *      4 bytes : Frame ID (e.g. "TIT2")
 *      4 bytes : Size (synchsafe)
 *      2 bytes : Flags
 *      N bytes : Data
 */
Status write_frame_to_file(MP3Frame *frame, FILE *fptr)
{
    /* Write frame ID */
    fwrite(frame->frame_id, 1, 4, fptr);

    /* Convert frame size into synchsafe format */
    unsigned char size_bytes[4] = {
        (frame->size >> 21) & 0x7F,
        (frame->size >> 14) & 0x7F,
        (frame->size >> 7)  & 0x7F,
        frame->size & 0x7F
    };

    /* Write size,flags and frame data */
    fwrite(size_bytes, 1, 4, fptr);
    fwrite(frame->frame_flags, 1, 2, fptr);
    fwrite(frame->frame_data, 1, frame->size, fptr);

    return e_success;
}

/*
 * Function: edit_frame_if_matches
 * -------------------------------
 *  Updates frame->frame_data if frame ID matches the tag user wants to edit.
 *
 *  Example:
 *      Frame ID = "TIT2"
 *      new data = "New Song Title"
 *
 *  Parameters:
 *      frame     : Frame to check
 *      sub_tag   : e.g. "TIT2"
 *      new_data  : replacement content
 */
Status edit_frame_if_matches(MP3Frame *frame, const char *sub_tag, const char *new_data)
{
    /* If tag does not match, ignore */
    if(strcmp(frame->frame_id, sub_tag) != 0)
        return e_failure;

    /* Allocate new frame buffer */
    unsigned char *new_buf = malloc(strlen(new_data) + 1);

    /* Keep encoding byte*/
    new_buf[0] = frame->frame_data[0];

    /* Copy new text after encoding byte */
    memcpy(new_buf + 1, new_data, strlen(new_data));

    /* Free old frame data */
    free(frame->frame_data);

    frame->frame_data = new_buf;
    frame->size = strlen(new_data) + 1;
    
    return e_success;
}

/*
 * Function: copy_reamining_audio_data
 * ------------------------------------
 *  Copies MP3 audio bytes (after ID3 metadata) to the output file.
 *
 *  This ensures the actual music content stays unchanged.
 */
Status copy_reamining_audio_data(FILE *fp1, FILE *fp2)
{
    unsigned char audio_buffer[1024];
    size_t n;
    while ((n = fread(audio_buffer, 1, sizeof(audio_buffer), fp1)) > 0) {
        if (fwrite(audio_buffer, 1, n, fp2) != n) {
            fclose(fp1);
            fclose(fp2);
            return e_failure;
        }
    }

    return e_success;
}

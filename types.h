#ifndef TYPES_H
#define TYPES_H
#include <stdio.h>

/*
 * Enum: Status
 * ------------
 * Used as return value for functions to indicate success/failure.
 *
 * Values:
 *      e_success  → operation completed successfully
 *      e_failure  → operation failed
 */

typedef enum
{
    e_success,
    e_failure
} Status;

/*
 * Enum: Mp3State
 * ---------------
 * Represents what operation the user requested.
 *
 * Values:
 *      MP3_HELP   : Display help
 *      MP3_VIEW   : View MP3 metadata
 *      MP3_EDIT   : Edit MP3 metadata
 *      MP3_INVALID: Invalid option
 */

typedef enum Mp3State {
    MP3_HELP,
    MP3_VIEW,
    MP3_EDIT,
    MP3_INVALID
} Mp3State;


#endif
/*
 * sdcard.c
 *
 *  Created on: 07-Jul-2026
 *      Author: Akshay Kumar
 */

#include "sdcard.h"
#include <string.h>

FATFS fs;
FIL file;
FRESULT fres;
UINT bw, br;

uint8_t SD_Init(void)
{
    fres = f_mount(&fs, "", 1);

    if(fres != FR_OK)
        return 0;

    return 1;
}

uint8_t SD_Write(char *filename, char *data)
{
    fres = f_open(&file, filename, FA_CREATE_ALWAYS | FA_WRITE);

    if(fres != FR_OK)
        return 0;

    f_write(&file,
            data,
            strlen(data),
            &bw);

    f_close(&file);

    return 1;
}

uint8_t SD_Read(char *filename, char *buffer)
{
    fres = f_open(&file, filename, FA_READ);

    if(fres != FR_OK)
        return 0;

    f_read(&file,
           buffer,
           100,
           &br);

    buffer[br] = '\0';

    f_close(&file);

    return 1;
}

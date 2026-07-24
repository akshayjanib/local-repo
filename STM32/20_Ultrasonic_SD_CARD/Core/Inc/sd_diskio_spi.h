/*
 * sd_diskio_spi.h
 *
 *  Created on: 09-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_SD_DISKIO_SPI_H_
#define INC_SD_DISKIO_SPI_H_

#include "diskio.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const Diskio_drvTypeDef SD_Driver;
DSTATUS SD_disk_status(BYTE drv);
DSTATUS SD_disk_initialize(BYTE drv);
DRESULT SD_disk_read(BYTE pdrv, BYTE *buff, DWORD sector, UINT count);
DRESULT SD_disk_write(BYTE pdrv,  BYTE *buff, DWORD sector, UINT count);
DRESULT SD_disk_ioctl(BYTE pdrv, BYTE cmd, void *buff);

#ifdef __cplusplus
}
#endif

#endif /* INC_SD_DISKIO_SPI_H_ */

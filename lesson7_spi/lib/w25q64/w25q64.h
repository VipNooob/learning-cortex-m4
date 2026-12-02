#pragma once
#include "stdint.h"


// RESET
#define ENABLE_RESET_CMD             0x66
#define RESET_DEVICE                 0x99

// WRITE CONTROL 
#define WRITE_ENABLE                 0x06
#define WRITE_DISABLE                0x04
#define VOLATILE_SR_WRITE_ENABLE     0x50

// STATUS REGISTERS
#define READ_STATUS_REGISTER_1       0x05
#define READ_STATUS_REGISTER_2       0x35
#define READ_STATUS_REGISTER_3       0x15

#define WRITE_STATUS_REGISTER_1      0x01
#define WRITE_STATUS_REGISTER_2      0x31
#define WRITE_STATUS_REGISTER_3      0x11

// READ DATA
#define READ_DATA                    0x03
#define FAST_READ                    0x0B
#define FAST_READ_DUAL_OUTPUT        0x3B
#define FAST_READ_QUAD_OUTPUT        0x6B
#define FAST_READ_DUAL_IO            0xBB
#define FAST_READ_QUAD_IO            0xEB
#define WORD_READ_QUAD_IO            0xE7
#define OCTAL_WORD_READ_QUAD_IO      0xE3

// PROGRAM DATA 
#define PAGE_PROGRAM                 0x02
#define QUAD_PAGE_PROGRAM            0x32

// ERASE MEMORY
#define SECTOR_ERASE_4KB             0x20
#define BLOCK_ERASE_32KB             0x52
#define BLOCK_ERASE_64KB             0xD8
#define CHIP_ERASE                   0xC7
#define CHIP_ERASE_ALT               0x60

// ERASE / PROGRAM CONTROL
#define ERASE_PROGRAM_SUSPEND        0x75
#define ERASE_PROGRAM_RESUME         0x7A

// DEVICE IDENTIFICATION
#define READ_MANUFACTURER_DEVICE_ID  0x90
#define READ_DEVICE_ID_DUAL_IO       0x92
#define READ_DEVICE_ID_QUAD_IO       0x94
#define READ_JEDEC_ID                0x9F
#define READ_UNIQUE_ID               0x4B
#define READ_SFDP_REGISTER           0x5A

// SECURITY REGISTERS
#define ERASE_SECURITY_REGISTER      0x44
#define PROGRAM_SECURITY_REGISTER    0x42
#define READ_SECURITY_REGISTER       0x48

// MEMORY PROTECTION
#define INDIVIDUAL_BLOCK_LOCK        0x36
#define INDIVIDUAL_BLOCK_UNLOCK      0x39
#define READ_BLOCK_LOCK              0x3D
#define GLOBAL_BLOCK_LOCK            0x7E
#define GLOBAL_BLOCK_UNLOCK          0x98

// POWER MANAGEMENT
#define POWER_DOWN                   0xB9
#define RELEASE_POWER_DOWN           0xAB

// QUAD SPI / QPI
#define ENTER_QPI_MODE               0x38
#define EXIT_QPI_MODE                0xFF
#define SET_READ_PARAMETERS          0xC0
#define SET_BURST_WITH_WRAP          0x77
#define BURST_READ_WITH_WRAP         0x0C

// Application constants
#define FLASH_ADDRESS 0x303030

void w25q64_SendCommand(uint8_t command);
void w25q64_Reset(void);
void w25q64_SectorErase(uint32_t sector_address);
void w25q64_WriteData(uint32_t flash_address, void* rx_buffer, uint16_t length);
void w25q64_ReadData(uint32_t flash_address, void* rx_buffer, uint16_t length);

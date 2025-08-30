/******************************************************************************
 *
 * Module: SPI Handler
 *
 * File Name: SPI_Cfg.h
 *
 * Description: Pre-Compile Configuration Header file for TM4C123GH6PM Microcontroller - SPI Handler Driver
 *
 * Author: Heba Maher
 ******************************************************************************/

#ifndef SPI_HANDLER_CFG_H_
#define SPI_CFG_H_

/*
 * Module Version 1.0.0
 */
#define SPI_HANDLER_CFG_SW_MAJOR_VERSION              (1U)
#define SPI_HANDLER_CFG_SW_MINOR_VERSION              (0U)
#define SPI_HANDLER_CFG_SW_PATCH_VERSION              (0U)

/*
 * AUTOSAR Version 4.3.1
 */
#define SPI_HANDLER_CFG_AR_RELEASE_MAJOR_VERSION     (4U)
#define SPI_HANDLER_CFG_AR_RELEASE_MINOR_VERSION     (0U)
#define SPI_HANDLER_CFG_AR_RELEASE_PATCH_VERSION     (3U)

/* Pre-compile option for Development Error Detect */
#define SPI_DEV_ERROR_DETECT                          (STD_ON)

/* Pre-compile option for Hardware Failure Detect */
#define SPI_E_HARDWARE_ERROR                          (STD_ON)

/* Pre-compile option for Switches the SPI_Cancel function ON or OFF */
#define SPI_CANCEL_API                                (STD_ON)

/* Pre-compile option for Selects the SPI Handler/Driver Channel Buffers usage allowed and delivered. */
#define SPI_CHANNEL_BUFFERS_ALLOWED                   (STD_ON)

/* Pre-compile option for Switches the SPI_GetHWUnitStatus function ON or OFF. */
#define SPI_HW_STATUS_API                             (STD_ON)

/* Pre-compile option for Switches the Interruptible Sequences handling functionality ON or OFF.. */
#define SPI_INTERRUPTIBLE_SEQ_ALLOWED                 (STD_ON)

/* Pre-compile option for Selects the SPI Handler/Driver level of scalable functionality */
#define SPI_LEVEL_DELIVERED                           (uint8)0x00

/* Pre-compile option for define the cycle time of the function SPI_MainFunction_Handling in seconds */
#define SPI_MAIN_FUNCTION_PERIOD                      (float32)0.01

/* Pre-compile option for Specifies whether concurrent SPI_SyncTransmit() shall be configurable. */
#define SPISupportConcurrentSyncTransmit              (STD_ON)

/* Pre-compile option for Holding the name of the header file that the callback will call (only the name). */
#define SPIUserCallbackHeaderFile                     "MyCallback.h"
/* Pre-compile option for Switches the SPI_GetVersionInfo function ON or OFF. */
#define SPIVersionInfoApi                              (STD_ON)

#define SPIInterruptibleSequence                       (STD_ON)

/* Number of the configured SPI Channels */
#define SPI_MAX_CHANNEL             (2U)    //Total number of channels configured   (0 -> 255)
#define SPI_MAX_JOB                 (2U)    //Total number of jobs configured.      (0 -> 65535)
#define SPI_MAX_SEQUENCE            (1U)    //Total number of Sequences configured. (0 -> 255)

#define SPI_CHANNEL_0_INDEX                 (uint8)0x00
#define SPI_CHANNEL_1_INDEX                 (uint8)0x01

#define SPI_CHANNEL_0                  (uint8)0x00
#define SPI_CHANNEL_1                  (uint8)0x01

/* Data width */
#define SPI_CHANNEL_0_DATA_LENGTH       (0x7)
#define SPI_CHANNEL_1_DATA_LENGTH       (0x7)

/* SPIBufferType */
#define SPI_CHANNEL_0_BufferType            (InternalBuffer)
#define SPI_CHANNEL_1_BufferType            (InternalBuffer)

/* SPI channel start bit  */
#define SPI_CHANNEL_0_START_BIT         (MSB)
#define SPI_CHANNEL_1_START_BIT         (MSB)

/* SPI Channel Mode */
#define SPI_CHANNEL_0_MODE                  (Master_Mode)
#define SPI_CHANNEL_1_MODE                  (Slave_Mode)

/* SPI Channel source clock  */
#define SPI_CHANNEL_0_CLOCK_SOURCE          (System_Clock)
#define SPI_CHANNEL_1_CLOCK_SOURCE          (System_Clock)

/* SPI Channel Frame format  */
#define SPI_CHANNEL_0_FRAME_FORMAT      (Freescale_SPI)
#define SPI_CHANNEL_1_FRAME_FORMAT      (Freescale_SPI)

/* SPI CHANNEL Clock Phase*/
#define SPI_CHANNEL_0_CLOCK_PHASE       (Second_Clock_Edge)
#define SPI_CHANNEL_1_CLOCK_PHASE       (Second_Clock_Edge)

/* SPI CHANNEL CLOCK POLARITY */
#define SPI_CHNNEL_0_CLOCK_POLARITY     (Steady_State_LOW)
#define SPI_CHNNEL_1_CLOCK_POLARITY     (Steady_State_LOW)

/*SPI Baud Rate*/
#define SPI_CHANNEL_0_Baud_Rate             (9600.0)
#define SPI_CHANNEL_1_Baud_Rate             (9600.0)

/*SPI System Clock Source*/
#define SPI_System_Clock_Source             (16000000.0)


#define SPI_JOB_0                                       (uint8)0x00

#define SPI_Sequence_0                                  (uint8)0x00

#define SPI_JOB_PRIORITY                                (0U)     //Priority set accordingly to SPI093: 0, lowest, 3, highest priority

#define SPI_JOB_END_NOTIFICATION                        (void *)NULL
#define SPI_SEQ_END_NOTIFICATION                        (void *)NULL

/* Reference to the external device used by this job */
//#define SPI_DeviceAssignment                            SPI_External_Device

//#define SPI_JobAssignment                               SPIJob

//#define SPI_ChannelAssignment                           SPIChannel

/* This parameter enables or not the Chip Select handling functions
 * If this parameter is enabled then parameter SPICsSelection further details the type of chip selection */
#define SPI_ENABLE_CS                                   (STD_ON)

/* This parameter is the symbolic name to identify the Chip Select (CS) allo-cated to this Job */
//#define SPICsIdentifier

#endif /* SPI_CFG_H_ */

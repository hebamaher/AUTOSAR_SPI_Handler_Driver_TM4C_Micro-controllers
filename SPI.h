/******************************************************************************
 *
 * Module: SPI Handler
 *
 * File Name: SPI.h
 *
 * Description: Header file for TM4C123GH6PM Microcontroller - SPI Handler Driver.
 *
 * Author: Heba Maher
 ******************************************************************************/

#ifndef SPI_H_
#define SPI_H_

/* Id for the company in the AUTOSAR
 * for example Embedded Meetup = 1000 */
#define SPI_HANDLER_VENDOR_ID    (1000U)

/* SPI Module Id */
#define SPI_HANDLER_MODULE_ID    (83U)

/* SPI Instance Id */
#define SPI_HANDLER_INSTANCE_ID  (0U)

/*
 * Module Version 1.0.0
 */
#define SPI_HANDLER_SW_MAJOR_VERSION           (1U)
#define SPI_HANDLER_SW_MINOR_VERSION           (0U)
#define SPI_HANDLER_SW_PATCH_VERSION           (0U)

/*
 * AUTOSAR Version 4.3.1
 */
#define SPI_HANDLER_AR_RELEASE_MAJOR_VERSION   (4U)
#define SPI_HANDLER_AR_RELEASE_MINOR_VERSION   (0U)
#define SPI_HANDLER_AR_RELEASE_PATCH_VERSION   (3U)

/* Standard AUTOSAR types */
#include "Std_Types.h"

/* AUTOSAR checking between Std Types and SPI Module */
#if ((STD_TYPES_AR_RELEASE_MAJOR_VERSION != SPI_HANDLER_AR_RELEASE_MAJOR_VERSION)\
        ||  (STD_TYPES_AR_RELEASE_MINOR_VERSION != SPI_HANDLER_AR_RELEASE_MINOR_VERSION)\
        ||  (STD_TYPES_AR_RELEASE_PATCH_VERSION != SPI_HANDLER_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Std_Types.h does not match the expected version"
#endif

/* SPI Pre-Compile Configuration Header file */
#include "SPI_Cfg.h"

/* AUTOSAR Version checking between SPI_Cfg.h and SPI.h files */
#if ((SPI_HANDLER_CFG_AR_RELEASE_MAJOR_VERSION != SPI_HANDLER_AR_RELEASE_MAJOR_VERSION)\
        ||  (SPI_HANDLER_CFG_AR_RELEASE_MINOR_VERSION != SPI_HANDLER_AR_RELEASE_MINOR_VERSION)\
        ||  (SPI_HANDLER_CFG_AR_RELEASE_PATCH_VERSION != SPI_HANDLER_AR_RELEASE_PATCH_VERSION))
#error "The AR version of SPI_Cfg.h does not match the expected version"
#endif

/* Software Version checking between SPI_Cfg.h and SPI.h files */
#if ((SPI_HANDLER_CFG_SW_MAJOR_VERSION != SPI_HANDLER_SW_MAJOR_VERSION)\
        ||  (SPI_HANDLER_CFG_SW_MINOR_VERSION != SPI_HANDLER_SW_MINOR_VERSION)\
        ||  (SPI_HANDLER_CFG_SW_PATCH_VERSION != SPI_HANDLER_SW_PATCH_VERSION))
#error "The SW version of SPI_Cfg.h does not match the expected version"
#endif

#include "SPI_PBcfg.h"

/* AUTOSAR Version checking between SPI_PBcfg.h and SPI.h files */
#if ((SPI_HANDLER_PBCFG_AR_RELEASE_MAJOR_VERSION != SPI_HANDLER_AR_RELEASE_MAJOR_VERSION)\
        ||  (SPI_HANDLER_PBCFG_AR_RELEASE_MINOR_VERSION != SPI_HANDLER_AR_RELEASE_MINOR_VERSION)\
        ||  (SPI_HANDLER_PBCFG_AR_RELEASE_PATCH_VERSION != SPI_HANDLER_AR_RELEASE_PATCH_VERSION))
#error "The AR version of SPI_PBcfg.h does not match the expected version"
#endif

/* Software Version checking between SPI_PBcfg.h and SPI.h files */
#if ((SPI_HANDLER_PBCFG_SW_MAJOR_VERSION != SPI_HANDLER_SW_MAJOR_VERSION)\
        ||  (SPI_HANDLER_PBCFG_SW_MINOR_VERSION != SPI_HANDLER_SW_MINOR_VERSION)\
        ||  (SPI_HANDLER_PBCFG_SW_PATCH_VERSION != SPI_HANDLER_SW_PATCH_VERSION))
#error "The SW version of Port_PBcfg.h does not match the expected version"
#endif

/* Non AUTOSAR files */
#include "Common_Macros.h"


/*******************************************************************************
 *                      DET Error Codes                                        *
 *******************************************************************************/
/* DET code to report Invalid Channel */
#define SPI_E_PARAM_CHANNEL_ID         (uint8)0x0A

/* API service called with wrong parameter */
#define SPI_E_PARAM_JOB                 (uint8)0x0B

#define SPI_E_PARAM_SEQ                 (uint8)0x0C

 /* DET code to report Invalid data length */
#define SPI_E_PARAM_LENGTH_ID          (uint8)0x0D

/* API service called with NULL pointer parameter */
#define SPI_E_PARAM_POINTER_ID          (uint8)0x10

/*API service used without module initialization*/
#define SPI_E_UNINIT_ID                 (uint8)0x1A

/*API SPI_Init service called while the SPI driver has already been initialized*/
#define SPI_E_ALREADY_INITIALIZED_ID    (uint8)0x4A


/******************************************************************************
 *                      API Service Id Macros                                 *
 ******************************************************************************/
/* Service ID for SPI Init */
#define SPI_INIT_SID                        (uint8)0x00

/* Service ID for SPI De Init */
#define SPI_DEINIT_SID                      (uint8)0x01

/* Service ID for SPI Write IB*/
#define SPI_WRITE_IB_SID                    (uint8)0x02

/* Service ID for SPI Async Transmit */
#define SPI_ASYNC_TRANSMIT_SID              (uint8)0x03

/* Service ID for SPI Read IB*/
#define SPI_READ_IB_SID                     (uint8)0x04

/* Service ID for SPI Setup EB */
#define SPI_SETUP_EB_SID                    (uint8)0x05

/* Service ID for SPI Get Status */
#define SPI_GET_STATUS_SID                  (uint8)0x06

/* Service ID for SPI Get Job Result */
#define SPI_GET_JOB_RESULT_SID              (uint8)0x07

/* Service ID for SPI_Get Sequence Result */
#define SPI_GET_SEQUENCE_RESULT_SID         (uint8)0x08

/* Service ID for SPI Get Version Info */
#define SPI_GET_VERSION_INFO_SID            (uint8)0x09

/* Service ID for SPI Sync Transmit */
#define SPI_SYNC_TRANSMIT_SID               (uint8)0x0A

/* Service ID for SPI Get HWUnit Status */
#define SPI_GET_HWUNIT_STATUS_SID           (uint8)0x0B

/* Service ID for SPI Cancel */
#define SPI_CANCEL_SID                      (uint8)0x0C

/* Service ID for SPI Set Async Mode */
#define SPI_SET_ASYNC_MODE_SID              (uint8)0x0D

/* Service ID for SPI Main Function Handling */
#define SPI_MAIN_FUNCTION_HANDLING          (uint8)0x10

/*******************************************************************************
 *             Module configuration values                         *
 *******************************************************************************/
      /*SPI Data Width in tiva c datasheet */
#define DATA_LENGTH_4_BITS    (0x3)
#define DATA_LENGTH_5_BITS    (0x4)
#define DATA_LENGTH_6_BITS    (0x5)
#define DATA_LENGTH_7_BITS    (0x6)
#define DATA_LENGTH_8_BITS    (0x7)
#define DATA_LENGTH_9_BITS    (0x8)
#define DATA_LENGTH_10_BITS   (0x9)
#define DATA_LENGTH_11_BITS   (0xA)
#define DATA_LENGTH_12_BITS   (0xB)
#define DATA_LENGTH_13_BITS   (0xC)
#define DATA_LENGTH_14_BITS   (0xD)
#define DATA_LENGTH_15_BITS   (0xE)
#define DATA_LENGTH_16_BITS   (0xF)

  /* SPI Channel ID in tiva c datasheet  */
#define SPI_0_CHANNEL_ID      (0x00)
#define SPI_1_CHANNEL_ID      (0x01)
#define SPI_2_CHANNEL_ID      (0x02)
#define SPI_3_CHANNEL_ID      (0x02)

extern const SPI_ConfigType SPI_Configuration;


void SPI_Init(const SPI_ConfigType* ConfigPtr);
SPI_StatusType* SPI_GetStatus(void);
Std_ReturnType SPI_WriteIB( SPI_ChannelType Channel,const SPI_DataBufferType* DataBufferPtr );
Std_ReturnType SPI_ReadIB(SPI_ChannelType Channel,SPI_DataBufferType* DataBufferPointer);
#endif /* SPI_H_ */

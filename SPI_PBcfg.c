 /******************************************************************************
 *
 * Module: SPI Handler
 *
 * File Name: SSI_PBcfg.c
 *
 * Description: Post Build Configuration Source file for TM4C123GH6PM Microcontroller - SSI Driver
 *
 * Author: Heba Maher
 ******************************************************************************/

#include "SPI.h"

/*
 * Module Version 1.0.0
 */
#define SPI_HANDLER_PBCFG_SW_MAJOR_VERSION              (1U)
#define SPI_HANDLER_PBCFG_SW_MINOR_VERSION              (0U)
#define SPI_HANDLER_PBCFG_SW_PATCH_VERSION              (0U)

/*
 * AUTOSAR Version 4.3.1
 */
#define SPI_HANDLER_PBCFG_AR_RELEASE_MAJOR_VERSION     (4U)
#define SPI_HANDLER_PBCFG_AR_RELEASE_MINOR_VERSION     (0U)
#define SPI_HANDLER_PBCFG_AR_RELEASE_PATCH_VERSION     (3U)


/* AUTOSAR Version checking between SSI_PBcfg.c and SSI.h files */
#if ((SPI_HANDLER_PBCFG_AR_RELEASE_MAJOR_VERSION != SPI_HANDLER_AR_RELEASE_MAJOR_VERSION)\
 ||  (SPI_HANDLER_PBCFG_AR_RELEASE_MINOR_VERSION != SPI_HANDLER_AR_RELEASE_MINOR_VERSION)\
 ||  (SPI_HANDLER_PBCFG_AR_RELEASE_PATCH_VERSION != SPI_HANDLER_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of PBcfg.c does not match the expected version"
#endif

/* Software Version checking between SSI_PBcfg.c and SSI.h files */
#if ((SPI_HANDLER_PBCFG_SW_MAJOR_VERSION != SPI_HANDLER_SW_MAJOR_VERSION)\
 ||  (SPI_HANDLER_PBCFG_SW_MINOR_VERSION != SPI_HANDLER_SW_MINOR_VERSION)\
 ||  (SPI_HANDLER_PBCFG_SW_PATCH_VERSION != SPI_HANDLER_SW_PATCH_VERSION))
  #error "The SW version of PBcfg.c does not match the expected version"
#endif


/* PB structure used with SSI_Init API */
const SPI_ConfigType SPI_Configuration = {
                        SPI_CHANNEL_0,InternalBuffer, 7, MSB, 9600, Master_Mode, System_Clock, SPI_CHANNEL_0_FRAME_FORMAT, SPI_CHANNEL_0_CLOCK_PHASE, SPI_CHNNEL_0_CLOCK_POLARITY,
                        SPI_CHANNEL_1,InternalBuffer, 7, MSB, 9600, Slave_Mode, System_Clock, SPI_CHANNEL_1_FRAME_FORMAT, SPI_CHANNEL_1_CLOCK_PHASE, SPI_CHNNEL_1_CLOCK_POLARITY
                         };

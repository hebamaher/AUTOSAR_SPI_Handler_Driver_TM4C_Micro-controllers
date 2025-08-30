/*
 * SPI_PBcfg.h
 *
 *  Created on: Aug 28, 2024
 *      Author: Heba Maher
 */
#ifndef SPI_PBCFG_H_
#define SPI_PBCFG_H_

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

/* SPI Channel Container */
typedef uint8 SPI_ChannelType;          //Specifies the identification (ID) for a Channel.
typedef uint8 SPI_DataWidthType;        //This parameter is the width of a transmitted data unit.
typedef uint32 SPI_DefaultData;         //The default data to be transmitted when the pointer passed to SPI_WriteIB or to SPI_SetupEB is NULL.

typedef uint16 SPIEbMaxLength;          //This parameter contains the maximum size of data buffers in case of EB Channels and only.
typedef uint8 SPI_IbNBuffers;           //This parameter contains the maximum number of data buffers in case of IB Channels and only.

/* SPI Channel List Container*/
typedef uint8 SPI_ChannelIndex;         //This parameter specifies the order of Channels within the Job.

typedef uint8 SPI_DataBufferType;       //Type of application data buffer elements
typedef uint16 SPI_NumberOfDataType;    //Type for defining the number of data elements of the type SPI_DataBufferType to send and / or receive by Channel

/* SPI Job Container */
typedef uint16 SPI_JobType;             //Specifies the identification (ID) for a Job.
typedef uint8 SPI_SequenceType;         //Specifies the identification (ID) for a sequence of jobs.
typedef uint8 SPI_HWUnitType;           //Specifies the identification (ID) for a SPI Hardware microcontroller peripheral (unit).

/* SPI External Devide Container */
typedef uint32 SPI_Baudrate;
typedef uint8 SPI_JobPriority;

typedef uint32* SPI_JobEndNotification;
typedef uint32* SPI_SeqEndNotification;

typedef enum{
      InternalBuffer,ExternalBuffer
    }SPI_BufferType;

/* This type defines a range of specific status for SPI Handler/Driver. */
typedef enum{
    SPI_NOT_INITIALIZED, SPI_INITIALIZED, SPI_IDLE, SPI_BUSY
}SPI_StatusType;

/* This type defines a range of specific Jobs status for SPI Handler/Driver. */
typedef enum{
    SPI_JOB_OK, SPI_JOB_PENDING, SPI_JOB_FAILED, SPI_JOB_QUEUED
}SPI_JobResultType;

typedef enum{
    SPI_SEQ_OK, SPI_SEQ_PENDING, SPI_SEQ_FAILED, SPI_SEQ_CANCELED
}SPI_SeqResultType;

typedef enum{
    SPI_BOLLING_MODE, SPI_INTERRUPT_MODE
}SPI_AsynchModeType;

/* This parameter defines the first starting bit for transmission */
typedef enum{
    LSB, MSB
}SPI_TransferStartType;

typedef enum{
    ASYNCH, SYNCH
}SPI_HWUnitSynchronous;

/* This parameter defines the active polarity of Chip Select */
typedef enum{
    POLARITY_LOW, POLARITY_HIGH
}SPI_CsPolarity;

/* This parameter defines the SPI data shift edge */
typedef enum{
    LEADING, TRAILING
}SPI_DataShiftEdgeType;

/* When the Chip select handling is enabled (see SPIEnableCs),
 * then this parameter specifies if the chip select is handled
 * automatically by Peripheral HW engine or via general purpose IO by SPI driver */
typedef enum{
    CS_VIA_GPIO, CS_VIA_PERIPHERAL_ENGINE
}SPI_CsSelection;

/* This parameter is the symbolic name to identify the HW SPI Hardware microcontroller peripheral allocated to this Job */
typedef enum{
    CSIB0, CSIB1, CSIB2, CSIB3
}SPI_ExternalDeviceType;

/* This parameter defines the SPI shift clock idle level */
typedef enum{
    CLK_LOW, CLK_HIGH
}SPI_ShiftClockIdleLevel;

//SPITimeClk2Cs

typedef enum{
    Master_Mode ,Slave_Mode
}SPI_ModeType;

typedef enum{
    System_Clock ,PIOSC=5
}SPI_SourceClockType;

typedef enum{
    Freescale_SPI ,TI_Sync_Serial,MicroWire
}SPI_FrameFormatType;

/*Determine data is captured on which edge transition*/
typedef enum{
    First_Clock_Edge ,Second_Clock_Edge
}SPI_ClockPhaseType;

/*Determine steady state value of SSInClk*/
typedef enum{
    Steady_State_LOW ,Steady_State_HIGH
}SPI_ClockPolarityType;

typedef enum{
    SPI_Interruptible, SPI_Not_Interruptible
}SPI_InterruptibleType;

typedef struct{
    SPI_ChannelType        SPI_ChannelID;
    SPI_BufferType         SPI_Buffer;      //EB or IB
    SPI_DataWidthType      SPI_DataWidth;
    SPI_TransferStartType  SPI_TransferStart;
    SPI_Baudrate           BaudRate;
    SPI_ModeType           SPI_Mode;
    SPI_SourceClockType    SPI_SourceClock;
    SPI_FrameFormatType    SPI_FrameFormat;
    SPI_ClockPhaseType     SPI_ClockPhase;
    SPI_ClockPolarityType  SPI_ClockPolarity;
}SPI_ChannelConfigType;

typedef struct{
    SPI_JobType             SPI_JobID;
    SPI_ShiftClockIdleLevel SPI_ShiftClock;
    SPI_DataShiftEdgeType   SPI_DataShiftEdge;
    SPI_JobPriority         SPI_Job_Priority;
    SPI_JobEndNotification *SPI_JobEndNotify; //SPI_ReadIB, SPI_WriteIB, SPI_SetupEB, SPI_GetJobResult, SPI_GetSequenceResult, SPI_GetHWUnitStatus, SPI_Cancel
}SPI_JobConfigType;

typedef struct{
    SPI_SequenceType            SPI_SeqID;
    SPI_InterruptibleType       SPI_Interruptible;
    SPI_SeqEndNotification      SPI_SeqEndNotify;
}SPI_SeqConfigType;

typedef struct{
    SPI_ChannelConfigType   SPI_Channels[SPI_MAX_CHANNEL];
    //SPI_JobConfigType       SPI_Jobs[SPI_MAX_JOB];
    //SPI_SeqConfigType       SPI_Seqs[SPI_MAX_SEQUENCE];
}SPI_ConfigType;

#endif /* SPI_PBCFG_H_ */

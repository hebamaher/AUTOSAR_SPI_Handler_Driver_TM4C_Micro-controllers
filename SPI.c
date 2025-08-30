/*
 * SPI.c
 *
 *  Created on: Aug 28, 2024
 *      Author: Heba Maher
 */

#include "SPI.h"
#include "SPI_Regs.h"
#include "tm4c123gh6pm_registers.h"


STATIC uint8 SPI_Init_Status =   SPI_NOT_INITIALIZED;
STATIC SPI_StatusType SPI_Status [SPI_MAX_CHANNEL];
STATIC const SPI_ChannelConfigType * SPI_ChannelPtr = NULL_PTR;

STATIC const SPI_ConfigType * SPI_ConfigPtr = NULL_PTR;

#if (SPI_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"

/* AUTOSAR Version checking between Det and Port Modules */
#if ((DET_AR_MAJOR_VERSION != SPI_HANDLER_AR_RELEASE_MAJOR_VERSION)\
        || (DET_AR_MINOR_VERSION != SPI_HANDLER_AR_RELEASE_MINOR_VERSION)\
        || (DET_AR_PATCH_VERSION != SPI_HANDLER_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Det.h does not match the expected version"
#endif

#endif

/************************************************************************************
 * Service Name: SPI_Init
 * Service ID[hex]: 0x00
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): ConfigPtr - Pointer to post-build configuration data
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to Initialize the SSI module.
 ************************************************************************************/
void SPI_Init(const SPI_ConfigType* ConfigPtr)
{
    volatile uint32 * SPIn_BaseAddress_Ptr = NULL_PTR;
    volatile uint8 Index = 0;

#if (SPI_DEV_ERROR_DETECT == STD_ON)
    /* check if the input configuration pointer is not a NULL_PTR */
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_INIT_SID, SPI_E_PARAM_POINTER_ID);
    }
    if(SPI_Init_Status == SPI_INITIALIZED )
    { //[SWS_SPI_00233]
        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_INIT_SID, SPI_E_ALREADY_INITIALIZED_ID);
    }
    else{

    }
#endif
    {

        SPI_Init_Status     = SPI_INITIALIZED;

        SPI_ConfigPtr       = ConfigPtr;

        SPI_ChannelPtr      = ConfigPtr->SPI_Channels; /* address of the first SPI_Channels structure --> SPI_Channels[0] */


                for( Index = 0 ; Index < SPI_MAX_CHANNEL ; Index++)
                {
                    SPI_Status[Index] = SPI_IDLE;
                    switch( SPI_ConfigPtr->SPI_Channels[Index].SPI_ChannelID )
                    {
                    case 0x00 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI0_BASE_ADDRESS; /* SPI0 Base Address */
                    break;
                    case 0x01 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI1_BASE_ADDRESS; /* SPI1 Base Address */
                    break;
                    case 0x02 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI2_BASE_ADDRESS; /* SPI2 Base Address */
                    break;
                    case 0x03 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI3_BASE_ADDRESS; /* SPI3 Base Address */
                    break;
                    default:
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_INIT_SID, SPI_E_PARAM_CHANNEL_ID);
#endif
                    }


                    /*Enable SSIn module clock*/
                    SET_BIT(*(volatile uint32 *)((volatile uint8 *)RCGCSSI_BASE_ADDRESS + RCGCSSI_OFFSET) , ((SPI_ConfigPtr->SPI_Channels[Index].SPI_ChannelID) & 0x0F));


                    /*Disable SSI operation*/
                    CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR1_OFFSET) , 1 );

                    /*Select Mode*/
                    if(SPI_ConfigPtr->SPI_Channels[Index].SPI_Mode == Master_Mode)
                    {
                        CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR1_OFFSET) , 2 );
                    }
                    else if(SPI_ConfigPtr->SPI_Channels[Index].SPI_Mode == Master_Mode)
                    {
                        SET_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR1_OFFSET) , 2 );
                    }
                    else
                    {

                    }

                    /*SSI Clock Source*/
                    *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICC_OFFSET) = SPI_ConfigPtr->SPI_Channels[Index].SPI_SourceClock;


                    /*Clock Prescaler*/
                    /*Initial value of SCR , Frame Style , SPO , SPH , Data_Size =0*/
                    *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) = 0;

                    if( (uint32)((SPI_System_Clock_Source)/(SPI_ConfigPtr->SPI_Channels[Index].BaudRate)) > 254 )
                    {
                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICPSR_OFFSET) = 254;

                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) |= ( (uint32)((((SPI_System_Clock_Source)/(SPI_ConfigPtr->SPI_Channels[Index].BaudRate)) / 254) -1 ) << 8 );
                    }
                    else
                    {
                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICPSR_OFFSET) = (uint32)((SPI_System_Clock_Source)/(SPI_ConfigPtr->SPI_Channels[Index].BaudRate));
                    }

                    /*Frame Format (FRF)*/
                    switch(SPI_ConfigPtr->SPI_Channels[Index].SPI_FrameFormat)
                    {
                    case Freescale_SPI:
                        CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) , 4 );
                        CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) , 5 );
                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) |= (SPI_ConfigPtr->SPI_Channels[Index].SPI_ClockPolarity)<<6;
                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) |= (SPI_ConfigPtr->SPI_Channels[Index].SPI_ClockPhase)<<7; // if set to one -> GPIO port pin corresponding to the SSInClk signal as a pull-up in the GPIO Pull-Up Select register.

                        break;
                    case TI_Sync_Serial:
                        CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) , 5 );
                        SET_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) ,  4);
                        break;
                    case MicroWire:
                        CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) , 4 );
                        SET_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) , 5 );

                        break;
                    }


                    /*Data Size (DSS)*/
#if (SPI_DEV_ERROR_DETECT == STD_ON)

                    if( (SPI_ConfigPtr->SPI_Channels[Index].SPI_DataWidth)<(0x3) || (SPI_ConfigPtr->SPI_Channels[Index].SPI_DataWidth)>(0xF))
                    {
                        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_INIT_SID, SPI_E_PARAM_LENGTH_ID);
                    }
                    else
#endif
                    {
                        *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) |= (SPI_ConfigPtr->SPI_Channels[Index].SPI_DataWidth);
                    }
                    /*Enable SSI Operation*/
                    SET_BIT(*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR1_OFFSET) , 1 );

                    //++SPI_ChannelPtr;

                }
    }

    //SPI_ChannelPtr       = ConfigPtr->SPIPins; /* address of the first SPIPins structure --> SPIPins[0] */

}


/************************************************************************************
 * Service Name: SPI_DeInit
 * Service ID[hex]: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Std_ReturnType
 * Description: Function to deinitialize the SSI module.
 ************************************************************************************/
Std_ReturnType SPI_DeInit(void)
{
#if (SPI_DEV_ERROR_DETECT == STD_ON)

   if(SPI_Init_Status == SPI_NOT_INITIALIZED )
   {
       //[SWS_SPI_00046]
       Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_DeInit_SID,
                       SPI_E_UNINIT_ID);
   }
   else
#endif
   {
       volatile uint32 * SPIn_BaseAddress_Ptr = NULL_PTR;
       volatile uint8 Index =0;

       /* Asumming DeInit returns E_OK in case all SPI channels are not busy and deinitilized */
       /* Asumming DeInit returns E_NOT_OK in case at least one SPI channel is busy and its deinitialization is rejected */
       for( Index = 0 ; Index < SPI_MAX_CHANNEL ; Index++)
       {

           if(  SPI_Status[Index] != SPI_BUSY)
           {
               switch( SPI_ChannelPtr[Index].SPIChannelID )
               {
               case 0x00 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI0_BASE_ADDRESS; /* SPI0 Base Address */
               break;
               case 0x01 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI1_BASE_ADDRESS; /* SPI1 Base Address */
               break;
               case 0x02 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI2_BASE_ADDRESS; /* SPI2 Base Address */
               break;
               case 0x03 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI3_BASE_ADDRESS; /* SPI3 Base Address */
               break;
               }

               *(volatile uint32 *)((volatile uint8 *)RCGCSSI_BASE_ADDRESS + RCGCSSI_OFFSET)=0;
               *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR1_OFFSET)= 0;
               *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICC_OFFSET)= 0;
               *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICR0_OFFSET) =0;
               *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSICPSR_OFFSET)=  0;
               SPI_Status[Index] = SPI_NOT_INITIALIZED;
           }

           else
           {
               return  E_NOT_OK;
           }
       }
   }
   SPI_Init_Status = SPI_NOT_INITIALIZED;
   return E_OK;
}

/************************************************************************************
 * Service Name: SPI_GetStatus
 * Service ID[hex]: 0x06
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: SPI_StatusType
 * Description: Service returns the SPI Handler/Driver software module status.
 ************************************************************************************/
#if(SPI_HW_STATUS_API == STD_ON)
SPI_StatusType* SPI_GetStatus(void)
{
#if (SPI_DEV_ERROR_DETECT == STD_ON)

    if(SPI_Init_Status == SPI_NOT_INITIALIZED )
    {

        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_GET_STATUS_SID, SPI_E_UNINIT_ID);
    }
    else
#endif
        return SPI_Status;
}
#endif

/************************************************************************************
 * Service Name: SPI_WriteIB
 * Service ID[hex]: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): DataBufferPtr
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: Std_ReturnType
 * Description: Service for writing one or more data to an IB SPI Handler/Driver Channel specified
by parameter.
 ************************************************************************************/
Std_ReturnType SPI_WriteIB( SPI_ChannelType Channel,const SPI_DataBufferType* DataBufferPtr )
{
#if (SPI_DEV_ERROR_DETECT == STD_ON)

    if(NULL_PTR == DataBufferPtr)
    {
        /* Report to DET  */
        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_WRITE_IB_SID,
                        SPI_E_PARAM_POINTER_ID);
    }
    if(SPI_Init_Status == SPI_NOT_INITIALIZED )
    {

        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_WRITE_IB_SID,
                        SPI_E_UNINIT_ID);
    }
    //[SWS_SPI_00031]
    volatile uint8 Index =0;
    volatile uint8 error = 1 ;
    for( Index = 0 ; Index < SPI_MAX_CHANNEL ; Index++)
    {
        if( SPI_ChannelPtr[Index].SPI_ChannelID == Channel)
        {
            error = 0 ;
        }

    }

    if(error == 1)
    {
        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_WRITE_IB_SID,
                        SPI_E_PARAM_CHANNEL_ID);
    }
    else
#endif /* (SPI_DEV_ERROR_DETECT == STD_ON) */
    {

        if( SPI_Status[Channel] == SPI_IDLE)
        {
            volatile uint32 * SPIn_BaseAddress_Ptr = NULL_PTR;
            switch( Channel )
            {
            case 0x00 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI0_BASE_ADDRESS; /* SPI0 Base Address */
            break;
            case 0x01 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI1_BASE_ADDRESS; /* SPI1 Base Address */
            break;
            case 0x02 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI2_BASE_ADDRESS; /* SPI2 Base Address */
            break;
            case 0x03 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI3_BASE_ADDRESS; /* SPI3 Base Address */
            break;
            }

            /*Write Data*/
            *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSIDATA_OFFSET) = *DataBufferPtr;
            /*Busy wait as soon as Transmit FIFO is full */
            SPI_Status[Channel] = SPI_BUSY;
            while( ((*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSISR_OFFSET)) & (1<<1)) == 0  );
            /* FIFO is empty (No data to be transmitted ) */
            SPI_Status[Channel] = SPI_IDLE;


        }
    }
    return E_OK;
}

/************************************************************************************
 * Service Name: SPI_ReadIB
 * Service ID[hex]: 0x04
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): Channel
 * Parameters (inout): None
 * Parameters (out): DataBufferPointer
 * Return value: Std_ReturnType
 * Description: Service for reading synchronously one or more data from an IB SPI Handler/Driver
Channel specified by parameter.
 ************************************************************************************/
#if(SPI_CHANNEL_BUFFERS_ALLOWED == STD_ON)
Std_ReturnType SPI_ReadIB(SPI_ChannelType Channel,SPI_DataBufferType* DataBufferPtr)
{

#if (SPI_DEV_ERROR_DETECT == STD_ON)

    if(SPI_Init_Status == SPI_NOT_INITIALIZED )
    {

        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_READ_IB_SID,
                        SPI_E_UNINIT_ID);
    }

    //[SWS_SPI_00031]
    volatile uint8 Index =0;
    volatile uint8 error = 1 ;
    for( Index = 0 ; Index < SPI_MAX_CHANNEL ; Index++)
    {
        if( SPI_ChannelPtr[Index].SPI_ChannelID == Channel)
        {
            error = 0 ;
        }

    }

    if(error == 1)
    {
        Det_ReportError(SPI_HANDLER_MODULE_ID, SPI_HANDLER_INSTANCE_ID, SPI_READ_IB_SID,
                        SPI_E_PARAM_CHANNEL_ID);
    }
    else
#endif /* (SPI_DEV_ERROR_DETECT == STD_ON) */
    {
        volatile uint32 * SPIn_BaseAddress_Ptr = NULL_PTR;
        if(SPI_Status[Channel] == SPI_IDLE)
        {
            switch( Channel )
            {
            case 0x00 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI0_BASE_ADDRESS; /* SPI0 Base Address */
            break;
            case 0x01 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI1_BASE_ADDRESS; /* SPI1 Base Address */
            break;
            case 0x02 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI2_BASE_ADDRESS; /* SPI2 Base Address */
            break;
            case 0x03 :SPIn_BaseAddress_Ptr = (volatile uint32 *)SPI3_BASE_ADDRESS; /* SPI3 Base Address */
            break;
            }

            /*Busy wait as soon as Receive FIFO is empty*/
            SPI_Status[Channel] = SPI_BUSY;
            while( ((*(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSISR_OFFSET)) & (1<<2)) == 0 );

            /*Read Data*/
            *DataBufferPtr = *(volatile uint32 *)((volatile uint8 *)SPIn_BaseAddress_Ptr + SSIDATA_OFFSET);
            SPI_Status[Channel] = SPI_IDLE;
            return E_OK;
        }
    }

}
#endif



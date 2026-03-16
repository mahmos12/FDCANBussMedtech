#include "ecg.h"

// FDCAN handle is defined in main.c
extern FDCAN_HandleTypeDef hfdcan1;


/*
-------------------------------------------------------
Private variables
-------------------------------------------------------
*/
//------------------------------------
volatile uint32_t can_tx_counter;


// Pointer to CAN peripheral
static FDCAN_HandleTypeDef *g_hfdcan;

// Buffer that stores ECG data before sending
// Total size = 320 bytes
static uint8_t txBuffer[ECG_TOTAL_BYTES];

// Number of collected samples
static uint16_t sampleCount = 0;



/*
-------------------------------------------------------
ECG initialization
-------------------------------------------------------
*/

void ECG_Init(void)
{
    // Connect to CAN peripheral
    g_hfdcan = &hfdcan1;

    // Reset sample counter
    sampleCount = 0;

    // Clear transmit buffer
    for(int i = 0; i < ECG_TOTAL_BYTES; i++)
    {
        txBuffer[i] = 0;
    }
}

/*
-------------------------------------------------------
Process ADC samples
-------------------------------------------------------
This function is called every time ADC finishes a sample.
samples[] contains 5 channels of ECG data.
*/

void ECG_ProcessSample(uint16_t *samples)
{
    if(sampleCount == 0)
    {
        BSP_LED_Toggle(LED_GREEN);
    }

    // Calculate where to store this sample
    uint16_t byteOffset = sampleCount * ECG_CHANNELS * 2;

    for(int ch = 0; ch < ECG_CHANNELS; ch++)
    {
        txBuffer[byteOffset + ch*2]     = samples[ch] & 0xFF;
        txBuffer[byteOffset + ch*2 + 1] = (samples[ch] >> 8) & 0xFF;
    }

    sampleCount++;

    if(sampleCount >= ECG_SAMPLES_PER_MSG)
    {
        ECG_SendPendingMessages();
        sampleCount = 0;
    }
}



/*
-------------------------------------------------------
Send ECG data over CAN FD
-------------------------------------------------------
ECG_TOTAL_BYTES = 320
Each CAN frame = 64 bytes
So we send 5 frames
*/

void ECG_SendPendingMessages(void)
{
	 BSP_LED_Toggle(LED_RED);
    FDCAN_TxHeaderTypeDef txHeader;

    // Common CAN header configuration
    txHeader.Identifier = ECG_CAN_ID;
    txHeader.IdType = FDCAN_STANDARD_ID;
    txHeader.TxFrameType = FDCAN_DATA_FRAME;
    txHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    txHeader.BitRateSwitch = FDCAN_BRS_OFF;
    txHeader.FDFormat = FDCAN_FD_CAN;
    txHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    txHeader.MessageMarker = 0;

    // CAN FD payload size = 64 bytes
    txHeader.DataLength = FDCAN_DLC_BYTES_64;

    // Send multiple frames
    for(int frame = 0; frame < ECG_FRAMES_PER_MSG; frame++)
    {
        uint8_t *frameData = &txBuffer[frame * ECG_CAN_MAX_PAYLOAD];

        // Add message to CAN TX FIFO
        if(HAL_FDCAN_AddMessageToTxFifoQ(g_hfdcan, &txHeader, frameData) == HAL_OK)
                {
                    can_tx_counter++;
                }
                else
                {
                    Error_Handler();
                }
            }
        }

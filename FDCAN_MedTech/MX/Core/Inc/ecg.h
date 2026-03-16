#ifndef INC_ECG_H_
#define INC_ECG_H_

#include "main.h"

/*
-------------------------------------------------------
ECG system configuration
-------------------------------------------------------
*/

// Number of ADC channels used for ECG
#define ECG_CHANNELS 5

// ECG sampling rate in Hz (samples per second)
#define ECG_SAMPLING_RATE 1024

// Number of samples we collect before sending data
#define ECG_SAMPLES_PER_MSG 32


/*
-------------------------------------------------------
CAN FD limitations
-------------------------------------------------------
*/

// Maximum CAN FD payload size (bytes)
#define ECG_CAN_MAX_PAYLOAD 64


/*
-------------------------------------------------------
ECG data size calculations
-------------------------------------------------------
*/

// Total bytes of ECG data in one block
// 5 channels × 32 samples × 2 bytes per sample
#define ECG_TOTAL_BYTES (ECG_CHANNELS * ECG_SAMPLES_PER_MSG * 2)

// Number of CAN frames needed to send all ECG data
#define ECG_FRAMES_PER_MSG (ECG_TOTAL_BYTES / ECG_CAN_MAX_PAYLOAD)


/*
-------------------------------------------------------
CAN identifiers
-------------------------------------------------------
*/

// CAN ID used for ECG data
#define ECG_CAN_ID 0x100


/*
-------------------------------------------------------
Public functions
-------------------------------------------------------
*/

// Initialize ECG module
void ECG_Init(void);

// Process new ADC samples
// samples[] contains 5 values from the ADC
void ECG_ProcessSample(uint16_t *samples);

// Send ECG data when buffer is full
void ECG_SendPendingMessages(void);

// Called when a CAN message is received
void ECG_OnMessageReceived(uint8_t *data, uint32_t length);

#endif

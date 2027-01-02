#ifndef __AUDIO_EX_H
#define __AUDIO_EX_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include <stdint.h>

// spk接口
//uint8_t BSP_AUDIO_OUT_Init_Ext(uint16_t OutputDevice, uint8_t Volume, uint32_t AudioFreq, uint8_t AudioResolution);
//void    BSP_AUDIO_OUT_DeInit(void);
//uint8_t BSP_AUDIO_OUT_Play(uint16_t* pBuffer, uint32_t Size);
//void    BSP_AUDIO_OUT_ChangeBuffer(uint16_t *pData, uint16_t Size);
//uint8_t BSP_AUDIO_OUT_Pause(void);
//uint8_t BSP_AUDIO_OUT_Resume(void);
//uint8_t BSP_AUDIO_OUT_Stop(uint32_t Option);
//uint8_t BSP_AUDIO_OUT_SetVolume(uint8_t Volume);
//void    BSP_AUDIO_OUT_SetFrequency(uint32_t AudioFreq);
//void    BSP_AUDIO_OUT_SetAudioFrameSlot(uint32_t AudioFrameSlot);
//uint8_t BSP_AUDIO_OUT_SetMute(uint32_t Cmd);
//uint8_t BSP_AUDIO_OUT_SetOutputMode(uint8_t Output);

/* User Callbacks: user has to implement these functions in his code if they are needed. */
/* This function is called when the requested data has been completely transferred.*/
//void    BSP_AUDIO_OUT_TransferComplete_CallBack(void);

/* This function is called when half of the requested buffer has been transferred. */
//void    BSP_AUDIO_OUT_HalfTransfer_CallBack(void);

/* This function is called when an Interrupt due to transfer error on or peripheral
   error occurs. */
//void    BSP_AUDIO_OUT_Error_CallBack(void);

/* These function can be modified in case the current settings (e.g. DMA stream)
   need to be changed for specific application needs */
//void  BSP_AUDIO_OUT_ClockConfig(SAI_HandleTypeDef *hsai, uint32_t AudioFreq, void *Params);
//void  BSP_AUDIO_OUT_MspInit(SAI_HandleTypeDef *hsai, void *Params);
//void  BSP_AUDIO_OUT_MspDeInit(SAI_HandleTypeDef *hsai, void *Params);

// mic接口
uint8_t BSP_AUDIO_IN_Init(uint32_t AudioFreq, uint32_t BitRes, uint32_t ChnlNbr);
uint8_t BSP_AUDIO_IN_AllocScratch (int32_t *pScratch, uint32_t size);
uint8_t BSP_AUDIO_IN_GetChannelNumber(void);
void    BSP_AUDIO_IN_DeInit(void);
uint8_t BSP_AUDIO_IN_Record(uint16_t *pData, uint32_t Size);
uint8_t BSP_AUDIO_IN_Stop(void);
uint8_t BSP_AUDIO_IN_Pause(void);
uint8_t BSP_AUDIO_IN_Resume(void);
uint8_t BSP_AUDIO_IN_Get_PcmBuffer(uint8_t* pbuf, uint16_t sample_count,
                                   uint16_t ScratchOffset, uint8_t res);

/* User Callbacks: user has to implement these functions in his code if they are needed. */
/* This function should be implemented by the user application.
   It is called into this driver when the current buffer is filled to prepare the next
   buffer pointer and its size. */
void    BSP_AUDIO_IN_TransferComplete_CallBack(void);
void    BSP_AUDIO_IN_HalfTransfer_CallBack(void);

/* This function is called when an Interrupt due to transfer error on or peripheral
   error occurs. */
void    BSP_AUDIO_IN_Error_CallBack(void);

#ifdef __cplusplus
}
#endif

#endif 
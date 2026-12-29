/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ux_device_audio_record.c
  * @author  MCD Application Team
  * @brief   USBX Device Video applicative source file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "ux_device_audio_record.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
#include "mic.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  USBD_AUDIO_RecordingStreamChange
  *         This function is invoked to inform application that the
  *         alternate setting are changed.
  * @param  audio_record_stream: Pointer to audio recording class stream instance.
  * @param  alternate_setting: interface alternate setting.
  * @retval none
  */
VOID USBD_AUDIO_RecordingStreamChange(UX_DEVICE_CLASS_AUDIO_STREAM *audio_record_stream,
                                      ULONG alternate_setting)
{
  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamChange */
  UX_PARAMETER_NOT_USED(audio_record_stream);
  UX_PARAMETER_NOT_USED(alternate_setting);
						UCHAR *buf; ULONG len;
	printf("set itf alt::%ld\r\n",alternate_setting);
    if (alternate_setting == 0) {
        return;
    } else {

						UCHAR silence[64] = {0};
							memset(buf,55,sizeof(silence));
						/* 用 frame_write 一步提交，别用 get/commit */
						for (int i = 0; i < USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber(); i++)
						{
								UINT w = ux_device_class_audio_frame_write(audio_record_stream, silence, 64);
								printf("frame_write=%d\r\n", w);
						}
			 UINT st = ux_device_class_audio_transmission_start(audio_record_stream);
				printf("START=0x%02X\r\n", st);
    }
  /* USER CODE END USBD_AUDIO_RecordingStreamChange */

  return;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamFrameDone
  *         This function is invoked whenever a USB packet (audio frame) is received
  *         from the host.
  * @param  audio_record_stream: Pointer to audio recording class stream instance.
  * @param  length: transfer length.
  * @retval none
  */
VOID USBD_AUDIO_RecordingStreamFrameDone(UX_DEVICE_CLASS_AUDIO_STREAM *audio_record_stream,
                                        ULONG length)
{
  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamFrameDone */
  UX_PARAMETER_NOT_USED(audio_record_stream);
	  //printf("RecordingStreamFrameDone len:%ld\r\n",length);
  uint8_t buf[64];
	memset(buf,55,sizeof(buf));
	ux_device_class_audio_frame_write(audio_record_stream,buf,64);
	#if 0
	UCHAR *buf; ULONG flen;
    if (ux_device_class_audio_write_frame_get(audio_record_stream, &buf, &flen) == UX_SUCCESS) {
        static int uac_mic_empty_flag = 0;
			  uint32_t need;
			  if(uac_mic_empty_flag != 0) {
					need = 128;
				} else {
					need = 64;
				}
				if(mic_uacfifo_len()>=need) {
					uac_mic_empty_flag = 0;
					mic_fifo_out(buf, 64);
				} else {
					memset(buf, 0 , 64);
					uac_mic_empty_flag = 1;
				}
        UINT res = ux_device_class_audio_write_frame_commit(audio_record_stream, 64);
				if(res != UX_SUCCESS) {
					printf("commit err %d\r\n",res);
				}
    } else {
			printf("get frame err\r\n");
		}
  UX_PARAMETER_NOT_USED(length);
		#endif
  /* USER CODE END USBD_AUDIO_RecordingStreamFrameDone */

  return;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber
  *         This function is invoked to Set audio recording stream max Frame buffer number.
  * @param  none
  * @retval max frame buffer number
  */
ULONG USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber(VOID)
{
  ULONG max_frame_buffer_number = 0U;

  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber */
	max_frame_buffer_number = 4;
  /* USER CODE END USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber */

  return max_frame_buffer_number;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize
  *         This function is invoked to Set audio recording stream max Frame buffer size.
  * @param  none
  * @retval max frame buffer size
  */
ULONG USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize(VOID)
{
  ULONG max_frame_buffer_size = 0U;

  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize */
	max_frame_buffer_size = 64; /* mus >= mps */
  /* USER CODE END USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize */

  return max_frame_buffer_size;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

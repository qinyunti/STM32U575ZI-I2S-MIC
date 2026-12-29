/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ux_device_audio.c
  * @author  MCD Application Team
  * @brief   USBX Device Audio applicative source file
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
#include "ux_device_audio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
#include "ux_device_descriptors.h"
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
static UX_DEVICE_CLASS_AUDIO10_CONTROL g_audio_ctrl[1];
static UX_DEVICE_CLASS_AUDIO10_CONTROL_GROUP g_audio_group;

static const UCHAR g_audio10_format_type_i[] =
{
    /* bLength..bBitResolution */
    0x0B, 0x24, 0x02,       /* len, CS_INTERFACE, FORMAT_TYPE */
    0x01,                   /* bFormatType = FORMAT_TYPE_I */
    0x02,                   /* bNrChannels = 2 */
    0x02,                   /* bSubframeSize = 2 */
    0x10,                   /* bBitResolution = 16 */
    0x01,                   /* bSamFreqType = 1 (离散 1 个) */
    0x80, 0x3E, 0x00        /* tSamFreq[0] = 16000 Hz (0x003E80) */
};

/* ★ sam_freq_types 指向 bSamFreqType 那一项（数组第 7 个偏移） */
#define AUDIO10_SAM_FREQ_TYPES_PTR  (g_audio10_format_type_i + 7)

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */
/**
  * @brief  USBD_AUDIO_Activate
  *         This function is called when insertion of a Audio device.
  * @param  audio_instance: Pointer to the audio class instance.
  * @retval none
  */
VOID USBD_AUDIO_Activate(VOID *audio_instance)
{
  /* USER CODE BEGIN USBD_AUDIO_Activate */
  UX_PARAMETER_NOT_USED(audio_instance);
	printf("audio activate\r\n"); // 这里不要做阻塞操作,比如打印否则影响枚举,因为这里是中断中回调的。
  /* USER CODE END USBD_AUDIO_Activate */

  return;
}

/**
  * @brief  USBD_AUDIO_Deactivate
  *         This function is called when extraction of a Audio device.
  * @param  audio_instance: Pointer to the audio class instance.
  * @retval none
  */
VOID USBD_AUDIO_Deactivate(VOID *audio_instance)
{
  /* USER CODE BEGIN USBD_AUDIO_Deactivate */
  UX_PARAMETER_NOT_USED(audio_instance);
	printf("audio deactivate\r\n");
  /* USER CODE END USBD_AUDIO_Deactivate */

  return;
}

/**
  * @brief  USBD_AUDIO_ControlProcess
  *         This function is invoked to manage the UAC class requests.
  * @param  audio_instance: Pointer to Audio class stream instance.
  * @param  transfer: Pointer to the transfer request.
  * @retval status
  */
UINT USBD_AUDIO_ControlProcess(UX_DEVICE_CLASS_AUDIO *audio_instance,
                               UX_SLAVE_TRANSFER *transfer)
{
  UINT status  = UX_SUCCESS;

  /* USER CODE BEGIN USBD_AUDIO_ControlProcess */
    UX_PARAMETER_NOT_USED(audio_instance);
    UX_PARAMETER_NOT_USED(transfer);
    //printf("ControlProcess\r\n");
		if(ux_device_class_audio10_control_process(audio_instance, transfer, &g_audio_group) != UX_SUCCESS)
    {
				printf("USBD_AUDIO_ControlProcess err\r\n");
        return UX_ERROR;
    } else {
			UCHAR *s  = transfer->ux_slave_transfer_request_setup;
			UCHAR  bReq = s[1];
			UCHAR  cs   = s[3];        /* wValue 高: 1=Mute 2=Volume */
			UCHAR  ent  = s[5];        /* wIndex 高: 实体ID */
			USHORT wLen  = (s[7]<<8)|s[6];
			//printf("bReq=%02x,cs=%d,ent=%d,wLen=%d\r\n",bReq,cs,ent,wLen);
		}
     
    switch (g_audio_ctrl[0].ux_device_class_audio10_control_changed)
    {
        case UX_DEVICE_CLASS_AUDIO10_CONTROL_MUTE_CHANGED:
        {
						//printf("MUTE_CHANGED %d\r\n",g_audio_ctrl[0].ux_device_class_audio10_control_mute[0]);
            break;
        }
        case UX_DEVICE_CLASS_AUDIO10_CONTROL_VOLUME_CHANGED:
        {
						//printf("VOLUME_CHANGED %d\r\n",g_audio_ctrl[0].ux_device_class_audio10_control_volume[0]);
            break;
        }
        case UX_DEVICE_CLASS_AUDIO10_CONTROL_FREQUENCY_CHANGED:
						//printf("FREQUENCY_CHANGED %ld\r\n",g_audio_ctrl[0].ux_device_class_audio10_control_sam_freq);
        default:
        {
            break;
        }
    }
  /* USER CODE END USBD_AUDIO_ControlProcess */

  return status;
}

/**
  * @brief  USBD_AUDIO_SetControlValues
  *         This function is invoked to Set audio control values.
  * @param  none
  * @retval none
  */
VOID USBD_AUDIO_SetControlValues(VOID)
{
  /* USER CODE BEGIN USBD_AUDIO_SetControlValues */
	  printf("SetControlValues\r\n");
    g_audio_ctrl[0].ux_device_class_audio10_control_ep_addr=0x81;        /* Endpoint address for sampling frequencies control.  */
		g_audio_ctrl[0].ux_device_class_audio10_control_sam_freq_types =
        (UCHAR *)AUDIO10_SAM_FREQ_TYPES_PTR,     /* Format Type I Descriptor - bSamFreqType and followings.  */
    g_audio_ctrl[0].ux_device_class_audio10_control_sam_freq=16000;       /* Current sampling frequency.  */

    g_audio_ctrl[0].ux_device_class_audio10_control_fu_id=0x15;
    g_audio_ctrl[0].ux_device_class_audio10_control_mute[0]=0;
    g_audio_ctrl[0].ux_device_class_audio10_control_volume_min[0]=0xE000;
    g_audio_ctrl[0].ux_device_class_audio10_control_volume_max[0]=0x0000;
    g_audio_ctrl[0].ux_device_class_audio10_control_volume_res[0]=0x0001;
    g_audio_ctrl[0].ux_device_class_audio10_control_volume[0]=0x0000;

    g_audio_group.ux_device_class_audio10_control_group_controls_nb = 1;
    g_audio_group.ux_device_class_audio10_control_group_controls = g_audio_ctrl;
	
  /* USER CODE END USBD_AUDIO_SetControlValues */

  return;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

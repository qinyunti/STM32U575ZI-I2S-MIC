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
static UX_DEVICE_CLASS_AUDIO20_CONTROL g_audio_ctrl[1];
static UX_DEVICE_CLASS_AUDIO20_CONTROL_GROUP g_audio_group;

static UCHAR g_freq_range[] = {
    0x01,0x00,                    /* n=1 */
    0x80,0x3E,0x00,0x00,          /* MIN 48000 */
    0x80,0x3E,0x00,0x00,          /* MAX 48000 */
    0x01,0x00,0x00,0x00,          /* RES 1 */
};

static uint8_t  g_mute = 0;
static int16_t  g_vol  = 0x0000;          /* 当前 0dB */
static uint32_t g_freq = 16000;
/* UAC2 Volume Range: MIN, MAX, RES (dB*256) */
static const uint8_t g_vol_range[] = {
0x01,0x00,                 // wNumSubRanges = 1
0x00,0xE0,                 // wMIN = 0xE000 = -8192/256 = -32.000 dB
0x00,0x00,                 // wMAX = 0x0000 = 0 dB
0x01,0x00,                 // wRES = 0x0001 = 1/256 dB
};

static const uint8_t g_frq_range[] = {
0x01,0x00,                     // n = 1
0x80,0x3E,0x00,0x00,0x80,0x3E,0x00,0x00, 0x00,0x00,0x00,0x00, // 16000 Hz

};

/* 若还要子range，再追加 6 字节 MIN_SUB/MAX_SUB/RES_SUB，并把 length 改 12 */
#define UAC2_GET_RANGE    0x02  
#define UAC2_GET_CUR      0x01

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
	///printf("audio activate\r\n"); // 这里不要做阻塞操作,比如打印否则影响枚举,因为这里是中断中回调的。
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
	//printf("audio deactivate\r\n");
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
#if 0
    UCHAR *s  = transfer->ux_slave_transfer_request_setup;
    UCHAR  bReq = s[1];
    UCHAR  cs   = s[3];        /* wValue 高: 1=Mute 2=Volume */
    UCHAR  ent  = s[5];        /* wIndex 高: 实体ID */
		USHORT wLen  = (s[7]<<8)|s[6];
    if (ent == 0x15) {                         /* Feature Unit */
        if (cs == 0x02) {                      /* VOLUME */
            switch (bReq) {
            case UAC2_GET_CUR:                 /* 0x81 */
                //transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_vol);
                //transfer->ux_slave_transfer_request_actual_length = 2;
                //transfer->ux_slave_transfer_request_phase = UX_TRANSFER_PHASE_DATA_IN;
                //status = ux_device_stack_transfer_request(transfer, sizeof(g_vol), wLen);
						
								transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_vol);
								transfer->ux_slave_transfer_request_requested_length =
									(wLen < sizeof(g_vol)) ? wLen : sizeof(g_vol);
								transfer->ux_slave_transfer_request_actual_length =
									transfer->ux_slave_transfer_request_requested_length;
            break;
            case UAC2_GET_RANGE:               /* 0x02 ★ */
                //transfer->ux_slave_transfer_request_data_pointer = (void*)g_vol_range;
                //transfer->ux_slave_transfer_request_transfer_length  = sizeof(g_vol_range);
                //transfer->ux_slave_transfer_request_phase = UX_TRANSFER_PHASE_DATA_IN;
                //status = ux_device_stack_transfer_request(transfer, sizeof(g_vol_range), wLen);
						
								transfer->ux_slave_transfer_request_data_pointer = (void*)(g_vol_range);
								transfer->ux_slave_transfer_request_requested_length =
									(wLen < sizeof(g_vol_range)) ? wLen : sizeof(g_vol_range);
								transfer->ux_slave_transfer_request_actual_length =
									transfer->ux_slave_transfer_request_requested_length;
            break;
                //case UAC2_SET_CUR:                 /* 0x01 */
                /* 取 data pointer 2 字节存 g_vol，可选同步 codec */
                //break;
            default:
                status = UX_ERROR;             /* 其它(GET_MIN/MAX 等) -> STALL */
            break;
            }
        } else if (cs == 0x01) {               /* MUTE */
            switch (bReq) {
            case UAC2_GET_CUR:                 /* 0x81 */
                //transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_mute);
                //transfer->ux_slave_transfer_request_actual_length = 1;
                //transfer->ux_slave_transfer_request_phase = UX_TRANSFER_PHASE_DATA_IN;
                //status = ux_device_stack_transfer_request(transfer, sizeof(g_mute), wLen);
								transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_mute);
								transfer->ux_slave_transfer_request_requested_length =
									(wLen < sizeof(g_mute)) ? wLen : sizeof(g_mute);
								transfer->ux_slave_transfer_request_actual_length =
									transfer->ux_slave_transfer_request_requested_length;
            break;
            //case UAC2_SET_CUR:                 /* 0x01 */
            //g_mute = transfer->ux_slave_transfer_request_current_data_pointer[0];
            //break;
            default:
                status = UX_ERROR;             /* Mute 无 Range */
             break;
            }
        } else {
            status = UX_ERROR;
        }
    } else if (ent == 0x19) {                  /* Clock Source: 频率只读 */
        if (cs == 0x02) {                    
            switch (bReq) {
            default:
                status = UX_ERROR;          
            break;
            }
        } else if (cs == 0x01) {               
            switch (bReq) {
            case UAC2_GET_CUR:     
                //transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_freq);
                //transfer->ux_slave_transfer_request_actual_length = 4;			
                //transfer->ux_slave_transfer_request_phase = UX_TRANSFER_PHASE_DATA_IN;
                //status = ux_device_stack_transfer_request(transfer, sizeof(g_freq), wLen);	

								transfer->ux_slave_transfer_request_data_pointer = (void*)(&g_freq);
								transfer->ux_slave_transfer_request_requested_length =
									(wLen < sizeof(g_freq)) ? wLen : sizeof(g_freq);
								transfer->ux_slave_transfer_request_actual_length =
									transfer->ux_slave_transfer_request_requested_length;						
            break;
            case UAC2_GET_RANGE: 
                //transfer->ux_slave_transfer_request_data_pointer = (void*)g_frq_range;
                //transfer->ux_slave_transfer_request_transfer_length  = sizeof(g_frq_range);
                //transfer->ux_slave_transfer_request_phase = UX_TRANSFER_PHASE_DATA_IN;
                //status = ux_device_stack_transfer_request(transfer, sizeof(g_frq_range), wLen);
						
								transfer->ux_slave_transfer_request_data_pointer = (void*)(g_frq_range);
								transfer->ux_slave_transfer_request_requested_length =
									(wLen < sizeof(g_frq_range)) ? wLen : sizeof(g_frq_range);
								transfer->ux_slave_transfer_request_actual_length =
									transfer->ux_slave_transfer_request_requested_length;
            break;
            default:
                status = UX_ERROR;             /* Mute 无 Range */
            break;
            }
        } else {
            status = UX_ERROR;
        }
    } else {
        status = UX_ERROR;
    }
		if(status == UX_ERROR) {
			printf("unknow req\r\n");
		} else {
			///printf("bReq=%d,cs=%d,ent=%d,wLen=%d\r\n",bReq,cs,ent,wLen);
		}
#else
		if(ux_device_class_audio20_control_process(audio_instance, transfer, &g_audio_group) != UX_SUCCESS)
    {
        return UX_ERROR;
    }
     
    switch (g_audio_ctrl[0].ux_device_class_audio20_control_changed)
    {
        case UX_DEVICE_CLASS_AUDIO20_CONTROL_MUTE_CHANGED:
        {

            break;
        }
        case UX_DEVICE_CLASS_AUDIO20_CONTROL_VOLUME_CHANGED:
        {

            break;
        }
        case UX_DEVICE_CLASS_AUDIO20_CONTROL_FREQUENCY_CHANGED:
        default:
        {
            break;
        }
    }
#endif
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
	//printf("SetControlValues\r\n");
	
    g_audio_ctrl[0].ux_device_class_audio20_control_cs_id = 0x19;   /* Clock Source ID */
    g_audio_ctrl[0].ux_device_class_audio20_control_sampling_frequency = 16000; /* 0=用下面自定义range */
    g_audio_ctrl[0].ux_device_class_audio20_control_sampling_frequency_cur = 16000;
    g_audio_ctrl[0].ux_device_class_audio20_control_sampling_frequency_range = g_freq_range;
    g_audio_ctrl[0].ux_device_class_audio20_control_fu_id = 0x15;   /* Feature Unit ID = 描述符 bUnitID */
    g_audio_ctrl[0].ux_device_class_audio20_control_mute[0] = 0;
    g_audio_ctrl[0].ux_device_class_audio20_control_volume_min[0] = 0xE000;  /* -32dB */
    g_audio_ctrl[0].ux_device_class_audio20_control_volume_max[0] = 0x0000;  /* 0dB */
    g_audio_ctrl[0].ux_device_class_audio20_control_volume_res[0] = 0x0001;  /* 1/256dB */
    g_audio_ctrl[0].ux_device_class_audio20_control_volume[0]    = 0x0000;  /* 初值 0dB */

    g_audio_group.ux_device_class_audio20_control_group_controls_nb = 1;
    g_audio_group.ux_device_class_audio20_control_group_controls = g_audio_ctrl;
	
  /* USER CODE END USBD_AUDIO_SetControlValues */

  return;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

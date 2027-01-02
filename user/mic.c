#include "stm32u5xx_hal.h"
#include "fifo.h"
#include <stdio.h>
#include <string.h>

#include "main.h"

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"

#include "mic.h"
#include "gpdma.h"
#include "sai.h"

#define MIC_DMAFIFO_SAMPS (16*10)
#define MIC_UACFIFO_SAMPS (MIC_DMAFIFO_SAMPS*5)

#define Alloc_Critical()    
#define Enter_Critical()    __disable_irq()
#define Exit_Critical()     __enable_irq()

 /* 用于dma ping-pong传输的缓存 */
__attribute__((aligned(4)))  static uint32_t dma_buffer[2][MIC_DMAFIFO_SAMPS*2];
__attribute__((aligned(4)))  static int16_t s_mic_uac_fifo_buffer[MIC_UACFIFO_SAMPS];                                                

osSemaphoreId_t dma_sem;

volatile int dma_idx = 0;
/** UAC IN缓存FIFO */
static fifo_st s_mic_uacfifo_dev = 
{
    .in = 0,
    .out = 0,
    .len = 0,
    .buffer_len = sizeof(s_mic_uac_fifo_buffer),
    .buffer = (uint8_t*)s_mic_uac_fifo_buffer,
};

/**
 * \fn mic_uacfifo_clean
 * 清除OUTFIFO
 */
static void mic_uacfifo_clean(void)
{
    Alloc_Critical();
    Enter_Critical();
    fifo_clean(&s_mic_uacfifo_dev);
    Exit_Critical();
}

/**
 * \fn mic_uacfifo_in
 * 往UACFIFO中写数据
 * \param[out] buffer 待写入的数据
 * \param[in]  len 待写入长度
 * \return uint32_t 写入的数据量(字节)
 */
static uint32_t mic_uacfifo_in(uint8_t* buffer, uint32_t len)
{
    uint32_t inlen;
    Alloc_Critical();
    Enter_Critical();
    inlen = fifo_in(&s_mic_uacfifo_dev, buffer, len);
    Exit_Critical();
    return inlen;
}


uint32_t mic_fifo_out(uint8_t* buffer, uint32_t len)
{
    uint32_t outlen;
    Alloc_Critical();
    Enter_Critical();
    outlen = fifo_out(&s_mic_uacfifo_dev, buffer, len);
    Exit_Critical();
    return outlen;
}

uint32_t mic_uacfifo_len(void)
{
    uint32_t len;
    Alloc_Critical();
    Enter_Critical();
    len = fifo_getlen(&s_mic_uacfifo_dev);
    Exit_Critical();
    return len;
}

#define MIC_THREAD_STACK_SIZE  2048

void HAL_SAI_RxHalfCpltCallback(SAI_HandleTypeDef *hsai) 
{
	///printf("rx halt %d\r\n",osKernelGetTickCount());
	///for(int i=0; i<MIC_DMAFIFO_SAMPS; i+=2) {
	///	int32_t s24 = ((int32_t)(dma_buffer[0][i]) << 8) >> 8; 
  ///  int16_t s16 = (int16_t)(s24 >> 8);    
	///	printf("%d\n",s16);
		//printf("%x\r\n",dma_buffer[0][i]);
	///}
	dma_idx = 0;
	osSemaphoreRelease(dma_sem);  
}

void HAL_SAI_RxCpltCallback(SAI_HandleTypeDef *hsai)
{
	///printf("rx cplt %d\r\n", osKernelGetTickCount());
	///for(int i=0; i<MIC_DMAFIFO_SAMPS; i+=2) {
	///	int32_t s24 = ((int32_t)(dma_buffer[1][i]) << 8) >> 8; 
  ///  int16_t s16 = (int16_t)(s24 >> 8);    
	///	printf("%d\n",s16);
		//printf("%x\r\n",dma_buffer[1][i]);
	///}
	dma_idx = 1;
	osSemaphoreRelease(dma_sem);  
}

static void micTask(void* argument)
{
/* ===== 手动补：GPDMA1 链表节点 + SAI 绑定（CubeMX 未生成） ===== */
    {
      static DMA_NodeConfTypeDef  NodeConfig;   /* 必须静态或清零，ST 坑 */
      static DMA_NodeTypeDef      Node;
      static DMA_QListTypeDef     SAIQueue;

      memset(&NodeConfig, 0, sizeof(NodeConfig));

      NodeConfig.NodeType                       = DMA_GPDMA_LINEAR_NODE;
      NodeConfig.Init.Request                   = GPDMA1_REQUEST_SAI1_A;
      NodeConfig.Init.BlkHWRequest              = DMA_BREQ_SINGLE_BURST;
      NodeConfig.Init.Direction                 = DMA_PERIPH_TO_MEMORY;
      NodeConfig.Init.SrcInc                    = DMA_SINC_FIXED;      /* SAI_ADR 固定 */
      NodeConfig.Init.DestInc                   = DMA_DINC_INCREMENTED;
      NodeConfig.Init.SrcDataWidth              = DMA_SRC_DATAWIDTH_WORD;
      NodeConfig.Init.DestDataWidth             = DMA_DEST_DATAWIDTH_WORD;
      NodeConfig.Init.SrcBurstLength            = 1;
      NodeConfig.Init.DestBurstLength           = 1;
      NodeConfig.Init.TransferAllocatedPort     = DMA_SRC_ALLOCATED_PORT0 | DMA_DEST_ALLOCATED_PORT0;
      NodeConfig.Init.TransferEventMode         = DMA_TCEM_BLOCK_TRANSFER;
      NodeConfig.Init.Mode                      = DMA_NORMAL;          /* 少了这行会跑飞 */
      NodeConfig.TriggerConfig.TriggerPolarity  = DMA_TRIG_POLARITY_MASKED;
      NodeConfig.DataHandlingConfig.DataExchange    = DMA_EXCHANGE_NONE;
      NodeConfig.DataHandlingConfig.DataAlignment   = DMA_DATA_RIGHTALIGN_ZEROPADDED;
      NodeConfig.SrcAddress                     = (uint32_t)&SAI1_Block_A->DR;  /* SAI_ADR */
      NodeConfig.DstAddress                     = (uint32_t)(dma_buffer[0]);
      NodeConfig.DataSize                       = MIC_DMAFIFO_SAMPS*2*2;                 /* unit:uint32; 2 channel and ping-pong so *4 */

      HAL_DMAEx_List_BuildNode(&NodeConfig, &Node);
      HAL_DMAEx_List_InsertNode_Tail(&SAIQueue, &Node);
      HAL_DMAEx_List_SetCircularMode(&SAIQueue);

      /* 把链表队列挂到 CubeMX 已 Init 的 Channel15 */
      HAL_DMAEx_List_LinkQ(&handle_GPDMA1_Channel15, &SAIQueue);

      /* 关键：把 DMA 句柄绑到 SAI 的 hdmarx，否则 Receive_DMA 崩 */
      __HAL_LINKDMA(&hsai_BlockA1, hdmarx, handle_GPDMA1_Channel15);
    }
    /* ===== 手动补结束 ===== */

	dma_sem = osSemaphoreNew(0xFFFFFFFF, 0, 0);  
	HAL_StatusTypeDef status = HAL_SAI_Receive_DMA(&hsai_BlockA1, (uint8_t*)(dma_buffer[0]), MIC_DMAFIFO_SAMPS*2*2);
	if(status != HAL_OK) {
		printf("sai start rx err\r\n");
		return;
	}
  for(;;)
  {
		if (osSemaphoreAcquire(dma_sem, 0xFFFFFFFF) == osOK){
			uint32_t* p;
			int16_t* pdst;
			int16_t* uac_pdst;
			p = dma_buffer[dma_idx];
			static int16_t buffer[MIC_DMAFIFO_SAMPS];          /* 一个有效通道数据 */
			static int16_t uac_buffer[MIC_DMAFIFO_SAMPS*2];   /* 往uac fifo写的两个通道数据 */
			
			pdst = buffer;
			uac_pdst = uac_buffer;
			for(int i=0; i<MIC_DMAFIFO_SAMPS*2; i+=2) {
				int32_t s24 = ((int32_t)(p[i]) << 8) >> 8; 
				int16_t s16 = (int16_t)(s24 >> 8); 
				*pdst++ = s16;
				*uac_pdst++ = s16;
				*uac_pdst++ = 0;
				///printf("%d\n",s16);
			}
			uint32_t len = mic_uacfifo_in((uint8_t*)uac_buffer, sizeof(uac_buffer));
			static int full_print_flag = 0;
			if(len < sizeof(uac_buffer)) {
				if(full_print_flag == 0) {
					full_print_flag = 1;
					printf("sai buffer fulll\r\n");
				}
			} else {
				full_print_flag = 0;
			}
			///HAL_UART_Transmit(&hcom_uart[COM1], (uint8_t*)buffer, sizeof(buffer), 1000000);
		} else {
			printf("sai dma timeout\r\n");
		}
    //osDelay(1);
  }
}

void mic_init(void)
{
	osThreadId_t defaultTaskHandle;
	const osThreadAttr_t mictask_attributes = {
		.name = "micTask",
		.priority = (osPriority_t) osPriorityNormal,
		.stack_size = 128 * 4
	};
	defaultTaskHandle = osThreadNew(micTask, NULL, &mictask_attributes);
}
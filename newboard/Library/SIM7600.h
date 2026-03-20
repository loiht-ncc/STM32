#ifndef _SIM7600_MQTT_H_
#define _SIM7600_MQTT_H_

#include "stm32f2xx_hal.h"
#include <stdint.h>



#define SIM_MQTT_RX_DMA_SIZE    512
#define SIM_MQTT_RAW_SIZE       1024
#define SIM_MQTT_TOPIC_SIZE     32
#define SIM_MQTT_PAYLOAD_SIZE   32


typedef void (*SIM7600_MQTT_Callback_t)(char *topic, char *payload);
typedef enum {
    PUB_IDLE,
    PUB_WAIT_TOPIC_PROMPT,
		PUB_WAIT_TOPIC_OK,
    PUB_WAIT_PAYLOAD_PROMPT,
		PUB_WAIT_PAYLOAD_OK,
		PUB_WAIT_PUB_RESULT
} PUB_State_t;
typedef enum
{
		MQTT_INIT,
		MQTT_CHECK_OK,
		MQTT_IDLE,
		MQTT_RETRY,
		MQTT_CHECKNET_CGREG,
		MQTT_CHECKNET_CGATT,
		MQTT_CHECKNET_CGACT,
		MQTT_DELAY_BEFORE_START,
    MQTT_WAIT_DELAY,
    MQTT_START,
    MQTT_ACCQ,
    MQTT_CONNECT,
    MQTT_WAIT_CONNECT,
    MQTT_CONNECTED,
		MQTT_CONNECTED1,
		MQTT_SUB_TOPIC,
		MQTT_WAIT_SUB_TOPIC,
		MQTT_RESET_MODULE
} MQTT_State_t;
/* init library */
void SIM7600_MQTT_Init(UART_HandleTypeDef *huart);

/* register callback */
void SIM7600_MQTT_SetCallback(SIM7600_MQTT_Callback_t cb);

/* call inside UART DMA RX callback */
void SIM7600_MQTT_RxISR(uint16_t len);

/* call in while(1) */
void SIM7600_MQTT_Task(void);
void SIM7600_MQTT_RxTask(void);
/* publish API */
void SIM7600_MQTT_Publish(char *topic, char *payload);
void SIM_Send(char *cmd);
extern MQTT_State_t mqttState;
extern PUB_State_t  pubState;

#endif 
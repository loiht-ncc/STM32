#include "SIM7600.h"
#include <string.h>
#include <stdio.h>
#include "main.h"
#define PUB_RETRY_MAX   3
#define MQTT_RETRY_MAX  3
#define MQTT_CONNECT_TIMEOUT    1000  // ms
uint8_t pub_retry = 0;
uint8_t mqtt_retry = 0;
uint32_t mqtt_tick = 0;

/* ================= HAL ================= */

static UART_HandleTypeDef *sim_uart;

/* ================= RX BUFFER ================= */

static uint8_t  rx_dma_buf[SIM_MQTT_RX_DMA_SIZE];
extern char     rx_line_buf[SIM_MQTT_RX_DMA_SIZE];

static char mqtt_raw_buf[SIM_MQTT_RAW_SIZE];
extern char mqtt_topic[SIM_MQTT_TOPIC_SIZE];
extern char mqtt_payload[SIM_MQTT_PAYLOAD_SIZE];

/* ================= FLAGS (ISR) ================= */

static volatile uint8_t flag_prompt = 0;
static volatile uint8_t flag_ok = 0;
static volatile uint8_t flag_err = 0;

static volatile uint8_t flag_mqtt_connected = 0;
static volatile uint8_t flag_mqtt_rx_done = 0;
static volatile uint8_t mqtt_rx_active = 0;
static volatile uint8_t flag_pub_ok = 0;
static volatile uint8_t uart_rx_len   = 0;
static volatile uint8_t uart_rx_flag    = 0;
static volatile uint8_t mqtt_start_retry = 0;

volatile int pub_err = -1;
volatile int conn_err = -1;
uint32_t conn_tick = 0;
/* ================= CALLBACK ================= */

static SIM7600_MQTT_Callback_t mqtt_cb = NULL;

/* ================= STATE ================= */



MQTT_State_t mqttState = MQTT_INIT;



PUB_State_t pubState = PUB_IDLE;

void SIM_Send(char *cmd)
{
    HAL_UART_Transmit(sim_uart, (uint8_t*)cmd, strlen(cmd), 1000);
}
/* ================= INIT ================= */
void SIM7600_MQTT_Init(UART_HandleTypeDef *huart)
{
	sim_uart = huart;
	HAL_UARTEx_ReceiveToIdle_DMA(sim_uart, rx_dma_buf, SIM_MQTT_RX_DMA_SIZE);
	__HAL_DMA_DISABLE_IT(sim_uart->hdmarx, DMA_IT_HT);
}

/* ================= REGISTER CALLBACK ================= */
void SIM7600_MQTT_SetCallback(SIM7600_MQTT_Callback_t cb)
{
	mqtt_cb = cb;
}

/* ================= ISR RX ================= */

void SIM7600_MQTT_RxISR(uint16_t len)
{
		memset(rx_line_buf, 0, sizeof(rx_line_buf));
    memcpy(rx_line_buf, rx_dma_buf, len);
    rx_line_buf[len] = 0;
		uart_rx_len  = len;
    uart_rx_flag = 1;
//    if (strchr(rx_line_buf, '>'))
//        flag_prompt = 1;

//    if (strstr(rx_line_buf, "OK"))
//        flag_ok = 1;

//		char *p = strstr(rx_line_buf, "CMQTTCONNECT:");
//		if (p)
//		{
//				int client;
//				int err;

//				if (sscanf(p, "CMQTTCONNECT: %d,%d", &client, &err) == 2)
//				{
//						conn_err = err;   
//				}
//		}
		
//    if (strstr(rx_line_buf, "CMQTTRXSTART"))
//    {
//        mqtt_rx_active = 1;
//        memset(mqtt_raw_buf, 0, sizeof(mqtt_raw_buf));
//    }

//    if (mqtt_rx_active)
//        strcat(mqtt_raw_buf, rx_line_buf);

//    if (strstr(rx_line_buf, "CMQTTRXEND"))
//    {
//        mqtt_rx_active = 0;
//        flag_mqtt_rx_done = 1;
//    }

		
    HAL_UARTEx_ReceiveToIdle_DMA(sim_uart,
                                rx_dma_buf,
                                SIM_MQTT_RX_DMA_SIZE);
}

/* ================= MQTT FSM ================= */

void SIM7600_MQTT_Task(void)
{
    switch (mqttState)
    {	
			
			case MQTT_INIT:
				SIM_Send("AT\r\n");
				mqttState = MQTT_CHECK_OK;
				mqtt_tick = HAL_GetTick();
				break;
			
			case MQTT_CHECK_OK:
				if(flag_ok)
            {
								flag_ok = 0;
                mqtt_retry = 0;
                mqttState = MQTT_IDLE;
            }
            else if(flag_err || HAL_GetTick() - mqtt_tick >= 2000)
							
            {
								flag_err = 0;
                mqtt_tick = HAL_GetTick();
                mqttState = MQTT_RETRY;
            }
				break;
			case MQTT_RETRY:
				if(HAL_GetTick() - mqtt_tick >= 10000)
				{
					mqtt_retry++;
					 if(mqtt_retry < 4)
                {
                    mqttState = MQTT_INIT;   
                }
                else
                {
                    mqtt_retry = 0;
                    mqttState = MQTT_RESET_MODULE;
                }
				}
				break;
				
			case MQTT_IDLE:
//				HAL_GPIO_WritePin(IO_GPIO_Port,IO_Pin,1);
				SIM_Send("AT+CMQTTSTART\r\n");					
				mqttState = MQTT_START;	
				break;
			case MQTT_START:
				if (flag_ok)
        {
           flag_ok = 0;								
           SIM_Send("AT+CMQTTACCQ=0,\"123ggue\",1\r\n");
           mqttState = MQTT_ACCQ;
        }
				break;
			case MQTT_ACCQ:
        if (flag_ok)
        {
           flag_ok = 0;
           SIM_Send("AT+CMQTTCONNECT=0,\"tcp://broker.hivemq.com:8883\",60,1\r\n");
           mqttState = MQTT_WAIT_CONNECT;
							
        }
        break;	
			case MQTT_WAIT_CONNECT:
				if (conn_err == 0)
				{
					conn_err = -1;
					SIM_Send("AT+CMQTTSUB=0,9,1\r\n");
					mqttState = MQTT_CONNECTED;
				}
			break;
				case MQTT_CONNECTED:
						if (flag_prompt)
            {
                flag_prompt = 0;
                SIM_Send("simcommsg\r\n");
                mqttState = MQTT_CONNECTED1;
            }
						break;
				case MQTT_CONNECTED1:
						if (flag_ok)
            {
                flag_ok = 0;  
								HAL_GPIO_WritePin(IO_GPIO_Port,IO_Pin,1);
            }
            break;
			
//			case MQTT_INIT:
//				SIM_Send("AT\r\n");
//				mqttState = MQTT_CHECKNET_CGREG;
//				break;
//			case MQTT_CHECKNET_CGREG: // +CGREG: 0,1 
//				if(flag_ok)
//				{
//					HAL_GPIO_WritePin(IO_GPIO_Port,IO_Pin,1);
//					flag_ok = 0;
//					SIM_Send("AT+CGREG?\r\n");
//					HAL_Delay(500);
//					mqttState = MQTT_CHECKNET_CGATT;	
//				}
//				break;
//				
//			case MQTT_CHECKNET_CGATT: // +CGATT: 1
//				if(flag_ok)
//				{
//					flag_ok = 0;
//					if(conn_err == 1)
//					{
//						conn_err = 0;
//						SIM_Send("AT+CGATT?\r\n");
//						HAL_Delay(500);
//						mqttState = MQTT_CHECKNET_CGACT;
//					}
//				}
//				break;
//				
//				case MQTT_CHECKNET_CGACT: // +CGATT: 1
//					if(flag_ok)
//					{
//						flag_ok = 0;
//						if(conn_err == 1)
//						{
//							conn_err = 0;
//							SIM_Send("AT+CGACT?\r\n");
//							HAL_Delay(500);
//							mqttState = MQTT_DELAY_BEFORE_START;
//						}
//					}
//					break;
//				
//			case MQTT_DELAY_BEFORE_START: // +CGACT: 1,1
//				if(flag_ok)
//				{
//					flag_ok = 0;
//					if(conn_err == 1)
//					{
//						conn_err = 0;
//						mqtt_tick = HAL_GetTick();
//						mqttState = MQTT_WAIT_DELAY;
//						
//					}
//				}
//				break;
    }
			


}
//


/* ================= PUBLISH ================= */

void SIM7600_MQTT_Publish(char *topic, char *payload)
{
    static char cmd[64];

    if (mqttState != MQTT_CONNECTED1)
        return;

    switch (pubState)
    {
        case PUB_IDLE:
            sprintf(cmd, "AT+CMQTTTOPIC=0,%d\r\n", strlen(topic));
            SIM_Send(cmd);
            pubState = PUB_WAIT_TOPIC_PROMPT;
            break;

        case PUB_WAIT_TOPIC_PROMPT:
            if (flag_prompt)
            {
                flag_prompt = 0;
                SIM_Send(topic);
                pubState = PUB_WAIT_TOPIC_OK;
            }
            break;

        case PUB_WAIT_TOPIC_OK:
            if (flag_ok)
            {
                flag_ok = 0;
                sprintf(cmd, "AT+CMQTTPAYLOAD=0,%d\r\n", strlen(payload));
                SIM_Send(cmd);
                pubState = PUB_WAIT_PAYLOAD_PROMPT;
            }
            break;

        case PUB_WAIT_PAYLOAD_PROMPT:
            if (flag_prompt)
            {
                flag_prompt = 0;
                SIM_Send(payload);
                pubState = PUB_WAIT_PAYLOAD_OK;
            }
            break;

        case PUB_WAIT_PAYLOAD_OK:
            if (flag_ok)
            {
                flag_ok = 0;
                SIM_Send("AT+CMQTTPUB=0,1,60\r\n");
                pubState = PUB_WAIT_PUB_RESULT;
            }
            break;

				case PUB_WAIT_PUB_RESULT:
						if (flag_pub_ok)
						{
								flag_pub_ok = 0;

								if (pub_err == 0)
								{
										// ? Thành công
										pub_retry = 0;
										pubState = PUB_IDLE;
								}
								else
								{
										// ? Th?t b?i
										pub_retry++;

										if (pub_retry < PUB_RETRY_MAX)
										{
												// retry publish
												pubState = PUB_IDLE;
										}
										else
										{
												// retry nhi?u l?n v?n fail
												pub_retry = 0;
												mqttState = MQTT_RETRY;
												pubState = PUB_IDLE;
										}
								}
						}
						break;
    }
}



/* ================= RX COMPLETE ================= */

void SIM7600_MQTT_RxTask(void)
{
	
   if (uart_rx_flag) 
	 {
			uart_rx_flag = 0;
		  if (strchr(rx_line_buf, '>'))
        flag_prompt = 1;
			if (strstr(rx_line_buf, "OK"))
					flag_ok = 1;
			if (strstr(rx_line_buf, "ERROR"))
					flag_err = 1;
			char *p = strstr(rx_line_buf, "CMQTTCONNECT:");
			
			if (p)
			{
					int client, err;
					if (sscanf(p, "CMQTTCONNECT: %d,%d", &client, &err) == 2) // number of variable
							conn_err = err;
			}
			
			p = strstr(rx_line_buf, "CGREG:");
			
			if (p)
			{
					int  err;
					if (sscanf(p, "CGREG: %*d,%d", &err) == 1)
							conn_err = err;
			}
			p = strstr(rx_line_buf, "CGATT:");
			
			if (p)
			{
					int err;
					if (sscanf(p, "CGATT: %d", &err) == 1) 
							conn_err = err;
			}
			
			p = strstr(rx_line_buf, "CGACT:");
			
			if (p)
			{
					int err;
					if (sscanf(p, "CGACT: %*d,%d", &err) == 1) 
							conn_err = err;
			}
			
			// 1. L?y length
			p = strstr(rx_line_buf, "+CMQTTRXSTART:");
			if (p == NULL)
					return;   
			
			int topic_len = 0;
			int payload_len = 0;
			
			if (sscanf(p, "+CMQTTRXSTART: %*d,%d,%d", &topic_len, &payload_len) != 2)
					return;
			
					// 2. Topic
			p = strstr(rx_line_buf, "+CMQTTRXTOPIC:");
			if (p == NULL) return;
			p = strstr(p, "\r\n") + 2;   // tìm t?i \r\n
			memcpy(mqtt_topic, p, topic_len);
			mqtt_topic[topic_len] = '\0';

			// 3. Payload
			p = strstr(rx_line_buf, "+CMQTTRXPAYLOAD:");
			if (p == NULL) return;
			p = strstr(p, "\r\n") + 2;   // tìm t?i \r\n
			memcpy(mqtt_payload, p, payload_len);
			mqtt_payload[payload_len] = '\0';

			if(mqtt_cb)
					mqtt_cb(mqtt_topic, mqtt_payload);
	 }    
}
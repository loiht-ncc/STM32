/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include <string.h>
#include "wizchip_conf.h"
#include "socket.h"
#include "httpServer.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAX_HTTPSOCK 6// s? lu?ng socket dùng cho HTTP server
#define W5500_CS_Pin GPIO_PIN_4
#define W5500_CS_GPIO_Port GPIOA
#define W5500_RESET_Pin GPIO_PIN_3
#define W5500_RESET_GPIO_Port GPIOA
//#define SERVER_PORT 8080

wiz_NetInfo netInfo = { .mac = { 0x00, 0x08, 0xdc, 0xab, 0xcd, 0xef }, .ip = {
	  		192, 168, 1, 14 }, .sn = { 255, 255, 255, 0 }, .gw = { 192, 168, 1, 1 },
	  		.dns = { 8, 8, 8, 8 }, .dhcp = NETINFO_STATIC };
char recvBuffer[128];
uint8_t http_response[] =
"<html><body><h1>Hello from 123!</h1></body></html>";
uint8_t sock = 0;
uint8_t RX_BUF[1024];
uint8_t TX_BUF[1024];
uint8_t socknumlist[] = {2, 3, 4, 5, 6, 7};
#define index_page "<!DOCTYPE html>"\
  "<html>"\
    "<head>"\
      "<title>W5500-STM32 Web Server</title>"\
      "<meta http-equiv='Content-Type' content='text/html; charset=utf-8'>"\
      "<style>"\
        "html {display: inline-block; margin: 0px auto; text-align: center;}"\
        "body{margin-top: 50px; font-family: sans-serif;}"\
        ".button {display: block;"\
          "width: 100px;"\
          "background-color: #008000;"\
          "border: none;"\
          "color: white;"\
          "padding: 14px 28px;"\
          "text-decoration: none;"\
          "font-size: 20px;"\
          "margin: 10px auto;"\
          "border-radius: 5px;}"\
        ".button-on {background-color: #008000;}"\
        ".button-on:active{background-color: #006400;}"\
        ".button-off {background-color: #808080;}"\
        ".button-off:active {background-color: #666666;}"\
        "p {font-size: 20px;color: #333;margin: 20px;}"\
        "#sensor {font-size: 24px; color: #0000ff;}"\
      "</style>"\
      "<script>"\
        "function fetchSensor() {"\
          "fetch('/sensor')"\
            ".then(response => response.json())"\
            ".then(data => {"\
              "document.getElementById('sensor').innerText = data.temperature;"\
            "});"\
        "}"\
        "setInterval(fetchSensor, 1000);"\
      "</script>"\
    "</head>"\
    "<body>"\
      "<h1>STM32 - W5500</h1>"\
      "<p>Control the light via Ethernet</p>"\
      "<a class=\"button button-on\" href=\"/ledon.html\">ON</a>"\
      "<a class=\"button button-off\" href=\"/ledoff.html\">OFF</a>"\
      "<p>Sensor value: <span id='sensor'>--</span></p>"\
    "</body>"\
  "</html>"

//#define ledon_page " <!DOCTYPE html>"\
//  "<html>"\
//    "<head>"\
//      "<title>W5500-STM32 Web Server</title>"\
//      "<meta http-equiv='Content-Type' content='text/html; charset=utf-8'>"\
//      "<link href=\"data:image/x-icon;base64,A\" rel=\"icon\" type=\"image/x-icon\">"\
//      "<style>"\
//        "html {display: inline-block; margin: 0px auto; text-align: center;}"\
//        "body{margin-top: 50px;}"\
//        ".button {display: block;"\
//          "width: 70px;"\
//          "background-color: #008000;"\
//          "border: none;"\
//          "color: white;"\
//          "padding: 14px 28px;"\
//          "text-decoration: none;"\
//          "font-size: 24px;"\
//          "margin: 0px auto 36px;"\
//          "border-radius: 5px;}"\
//        ".button-on {background-color: #008000;}"\
//        ".button-on:active{background-color: #008000;}"\
//        ".button-off {background-color: #808080;}"\
//        ".button-off:active {background-color: #808080;}"\
//        "p {font-size: 20px;color: #808080;margin-bottom: 20px;}"\
//      "</style>"\
//    "</head>"\
//    "<body>"\
//      "<h1>STM32 - W5500</h1>"\
//      "<p>Light is currently on</p>"\
//      "<a class=\"button button-off\" href=\"/ledoff.html\">OFF</a>"\
//    "</body>"\
//  "</html>"

//#define ledoff_page "<!DOCTYPE html>"\
//  "<html>"\
//    "<head>"\
//      "<title>W5500-STM32 Web Server</title>"\
//      "<meta http-equiv='Content-Type' content='text/html; charset=utf-8'>"\
//      "<link href=\"data:image/x-icon;base64,A\" rel=\"icon\" type=\"image/x-icon\">"\
//      "<style>"\
//        "html {display: inline-block; margin: 0px auto; text-align: center;}"\
//        "body{margin-top: 50px;}"\
//        ".button {display: block;"\
//          "width: 70px;"\
//          "background-color: #008000;"\
//          "border: none;"\
//          "color: white;"\
//          "padding: 14px 28px;"\
//          "text-decoration: none;"\
//          "font-size: 24px;"\
//          "margin: 0px auto 36px;"\
//          "border-radius: 5px;}"\
//        ".button-on {background-color: #008000;}"\
//        ".button-on:active{background-color: #008000;}"\
//        ".button-off {background-color: #808080;}"\
//        ".button-off:active {background-color: #808080;}"\
//        "p {font-size: 20px;color: #808080;margin-bottom: 20px;}"\
//      "</style>"\
//    "</head>"\
//    "<body>"\
//      "<h1>STM32 - W5500</h1>"\
//      "<p>Light is currently off</p>"\
//      "<a class=\"button button-on\" href=\"/ledon.html\">ON</a>"\
//    "</body>"\
//  "</html>"
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
#if defined(__GNUC__)
int _write(int fd, char * ptr, int len) {
  HAL_UART_Transmit( & huart1, (uint8_t * ) ptr, len, HAL_MAX_DELAY);
  return len;
}
#elif defined(__ICCARM__)
#include "LowLevelIOInterface.h"
size_t __write(int handle,
  const unsigned char * buffer, size_t size) {
  HAL_UART_Transmit( & huart1, (uint8_t * ) buffer, size, HAL_MAX_DELAY);
  return size;
}
#elif defined(__CC_ARM)
int fputc(int ch, FILE * f) {
  HAL_UART_Transmit( & huart1, (uint8_t * ) & ch, 1, HAL_MAX_DELAY);
  return ch;
}
#endif
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void mcu_cris_enter(void) {
	__set_PRIMASK(1);
}
void mcu_cris_exit(void) {
	__set_PRIMASK(0);
}
void wizchip_select(void) {
	  HAL_GPIO_WritePin(W5500_CS_GPIO_Port, W5500_CS_Pin, GPIO_PIN_RESET);
}

void wizchip_deselect(void) {
	  HAL_GPIO_WritePin(W5500_CS_GPIO_Port, W5500_CS_Pin, GPIO_PIN_SET);
}
uint8_t wizchip_read() {
	uint8_t rbuf;
	HAL_SPI_Receive(&hspi1, &rbuf, 1, 100);
	return rbuf;
}
void wizchip_write(uint8_t wb) {
	HAL_SPI_Transmit(&hspi1, &wb, 1, 100);
}
void wizchip_readburst(uint8_t* pBuf, uint16_t len) {
	for (uint16_t i=0; i<len; i++) {
		*pBuf = wizchip_read();
		pBuf++;
	}
}
void wizchip_writeburst(uint8_t* pBuf, uint16_t len) {
	for (uint16_t i=0; i<len; i++){
		wizchip_write(*pBuf);
		pBuf++;
	}
}
void W5500Init() {
	uint8_t tmp;
	// initialize the buffers, 2kb for each socket
	uint8_t memsize[2][8] = {{4,2,2,2, 2,2,1,1}, {4,2,2,2, 2,2,1,1}};
	// CS high by default, not selected by default
	HAL_GPIO_WritePin(W5500_CS_GPIO_Port, W5500_CS_Pin, GPIO_PIN_SET);
	// give the reset pin a brief pulse, to reset everything
	HAL_GPIO_WritePin(W5500_RESET_GPIO_Port, W5500_RESET_Pin, GPIO_PIN_RESET);
	tmp = 0xFF;
	while(tmp--);
	HAL_GPIO_WritePin(W5500_RESET_GPIO_Port, W5500_RESET_Pin, GPIO_PIN_SET);
	// point to the mcu specific functions
	reg_wizchip_cris_cbfunc(mcu_cris_enter, mcu_cris_exit);
	reg_wizchip_cs_cbfunc(wizchip_select, wizchip_deselect);
	reg_wizchip_spi_cbfunc(wizchip_read, wizchip_write);
	reg_wizchip_spiburst_cbfunc(wizchip_readburst, wizchip_writeburst);
	// wizchip initialize
	if (ctlwizchip(CW_INIT_WIZCHIP, (void*)memsize) == -1) {
		while(1);
		// @todo: handle this failed init case.
	}
	wizchip_setnetinfo(&netInfo);
	wizchip_getnetinfo(&netInfo);
}
void W5500_HTTP_Test() {

		httpServer_init(TX_BUF, RX_BUF, MAX_HTTPSOCK, socknumlist);
		reg_httpServer_cbfunc(NVIC_SystemReset, NULL);
    // Ðang ký n?i dung cho du?ng d?n "/"
    reg_httpServer_webContent((uint8_t *)"index.html", (uint8_t *)index_page);
//		reg_httpServer_webContent((uint8_t *)"ledon.html", (uint8_t *)ledon_page);
//		reg_httpServer_webContent((uint8_t *)"ledoff.html", (uint8_t *)ledoff_page);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

    while (1) {
        for(int i = 0; i < MAX_HTTPSOCK; i++) httpServer_run(i);  // Ch?y HTTP server cho socket 0
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	W5500Init();
  /* USER CODE END 2 */
	W5500_HTTP_Test();
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
		 
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3|GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA3 PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

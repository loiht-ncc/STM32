/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "display_ssd1963.h"
//#include "math.h"
//#include "Hippo.h"

#include "LCD_Controller.h"
#include "lvgl.h"
//#include "lv_demo_benchmark.h"
//#include <stdio.h>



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
TIM_HandleTypeDef htim2;
DMA_HandleTypeDef hdma_memtomem_dma2_stream0;
SRAM_HandleTypeDef hsram1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_FSMC_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#define TABLE_COUNT 6 // So ban
#define MENU_COUNT 6 // So mon trong menu
#define HDR(txt, w, align)                       \
    lbl = lv_label_create(header);               \
    lv_label_set_text(lbl, txt);                 \
    lv_obj_set_width(lbl, w);                    \
    lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP); \
    lv_obj_set_style_text_align(lbl, align, 0)
typedef enum {
    TABLE_FREE = 0,
    TABLE_BOOKED
} TableState;

typedef struct {
    const char *name;
    uint32_t price;    // đơn giá
} MenuItem;


typedef struct {
    uint16_t qty[MENU_COUNT]; // số lượng từng món
    uint32_t total;           // tổng tiền bill
    uint8_t active;           // bàn đang có khách hay không
} Bill;



const MenuItem menu_template[MENU_COUNT] = {
    {"Beer", 20000},
    {"Coffee", 15000},
    {"SoftDrink", 18000},
    {"Juice", 1200},
    {"BubbleTea", 25000},
    {"Smoothie", 22000},
};

typedef enum {
    UI_TABLE,   // chọn bàn
    UI_MENU,     // duyệt menu
	UI_CONFIRM
} UIState;
typedef enum {
    KEY_UP,
    KEY_DOWN,
    KEY_PLUS,
    KEY_MINUS,
    KEY_OK,
    KEY_BACK
} Key;

UIState ui_state = UI_TABLE;

uint8_t current_menu_index = 0;
uint8_t current_table = 0;             // bàn đang chọn
Bill *cur_bill;

lv_obj_t *table_obj[TABLE_COUNT];      // đối tượng LVGL cho từng bàn
lv_obj_t *menu_row[MENU_COUNT];
lv_obj_t *lbl_qty[MENU_COUNT];
lv_obj_t *lbl_line_total[MENU_COUNT];
lv_obj_t *lbl_footer_total;

Bill bills[TABLE_COUNT];
uint32_t total_money = 0;

void bill_init(void)
{
    for(int t = 0; t < TABLE_COUNT; t++) {
        bills[t].active = 0;
        bills[t].total = 0;
        for(int i = 0; i < MENU_COUNT; i++) {
            bills[t].qty[i] = 0;
        }
    }
}
void bill_clear(uint8_t table)
{
	if(table >= TABLE_COUNT) return;
	Bill *b = &bills[table];
	b->active = 0;
	b->total  = 0;
	memset(b->qty, 0, sizeof(b->qty));
}
void draw_menu(void)
{

    char buf[32];
    Bill *b = &bills[current_table];
    lv_obj_clean(lv_scr_act());
    lv_obj_t *lbl;
    /* ================= HEADER ================= */
    lv_obj_t *header = lv_obj_create(lv_scr_act());
    lv_obj_set_size(header, 480, 28);
    lv_obj_set_pos(header, 0, 0);
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
    lv_obj_clear_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(header, 4, 0);

    HDR("STT", 35, LV_TEXT_ALIGN_CENTER);
    HDR("Mon", 135, LV_TEXT_ALIGN_LEFT);
    HDR("SL", 55, LV_TEXT_ALIGN_CENTER);
    HDR("Don gia", 95, LV_TEXT_ALIGN_RIGHT);
    HDR("Thanh tien", 100, LV_TEXT_ALIGN_RIGHT);

    /* ================= MENU LIST ================= */
    for(int i = 0; i < MENU_COUNT; i++)
    {
        menu_row[i] = lv_obj_create(lv_scr_act());
        lv_obj_set_size(menu_row[i], 480, 30);
        lv_obj_set_pos(menu_row[i], 0, 30 + i * 32);
        lv_obj_set_flex_flow(menu_row[i], LV_FLEX_FLOW_ROW);
        lv_obj_clear_flag(menu_row[i], LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_set_style_pad_left(menu_row[i], 4, 0);
        lv_obj_set_style_pad_right(menu_row[i], 4, 0);
        lv_obj_set_style_pad_top(menu_row[i], 3, 0);
        lv_obj_set_style_pad_bottom(menu_row[i], 3, 0);
        lv_obj_set_style_clip_corner(menu_row[i], true, 0);


        uint32_t line_total = b->qty[i] * menu_template[i].price;

        /* STT */
        snprintf(buf, sizeof(buf), "%d", i + 1);
        lbl = lv_label_create(menu_row[i]);
        lv_label_set_text(lbl, buf);
        lv_obj_set_width(lbl, 35);
        lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, 0);

        /* Món */
        lbl = lv_label_create(menu_row[i]);
        lv_label_set_text(lbl, menu_template[i].name);
        lv_obj_set_width(lbl, 135);
        lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_LEFT, 0);

        /* SL */
        snprintf(buf, sizeof(buf), "%d", b->qty[i]);
        lbl_qty[i] = lv_label_create(menu_row[i]);
        lv_label_set_text(lbl_qty[i], buf);
        lv_obj_set_width(lbl_qty[i], 55);
        lv_label_set_long_mode(lbl_qty[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(lbl_qty[i], LV_TEXT_ALIGN_CENTER, 0);

        /* Đơn giá */
        snprintf(buf, sizeof(buf), "%d", menu_template[i].price);
        lbl = lv_label_create(menu_row[i]);
        lv_label_set_text(lbl, buf);
        lv_obj_set_width(lbl, 95);
        lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_RIGHT, 0);

        /* Thành tiền */
        snprintf(buf, sizeof(buf), "%d", line_total);
        lbl_line_total[i] = lv_label_create(menu_row[i]);
        lv_label_set_text(lbl_line_total[i], buf);
        lv_obj_set_width(lbl_line_total[i], 100);
        lv_label_set_long_mode(lbl_line_total[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(lbl_line_total[i], LV_TEXT_ALIGN_RIGHT, 0);
    }

    /* ================= FOOTER ================= */

    lv_obj_t *footer = lv_obj_create(lv_scr_act());
    lv_obj_set_size(footer, 480, 32);
    lv_obj_set_pos(footer, 0, 272 - 32);
    lv_obj_set_flex_flow(footer, LV_FLEX_FLOW_ROW);
    lv_obj_clear_flag(footer, LV_OBJ_FLAG_SCROLLABLE);

    /* padding nhỏ, KHÔNG pad_all */
    lv_obj_set_style_pad_left(footer, 4, 0);
    lv_obj_set_style_pad_right(footer, 4, 0);
    lv_obj_set_style_pad_top(footer, 6, 0);
    lv_obj_set_style_pad_bottom(footer, 6, 0);

    /* label trái */
    lbl = lv_label_create(footer);
    lv_label_set_text(lbl, "TONG:");
    lv_obj_set_width(lbl, 200);
    lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
    lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_LEFT, 0);

    /* label phải (tiền) */
    lbl_footer_total  = lv_label_create(footer);
    lv_label_set_text_fmt(lbl_footer_total, "%lu", b->total);
    lv_obj_set_width(lbl_footer_total, 260);
    lv_label_set_long_mode(lbl_footer_total, LV_LABEL_LONG_CLIP);
    lv_obj_set_style_text_align(lbl_footer_total, LV_TEXT_ALIGN_RIGHT, 0);
}
void menu_ui_highlight(void)
{
    static int last_index = -1;

    /* bỏ highlight dòng cũ */
    if(last_index >= 0 && last_index < MENU_COUNT)
    {
        lv_obj_set_style_border_width(menu_row[last_index], 0, LV_PART_MAIN);
    }

    /* highlight dòng mới */
    lv_obj_set_style_border_width(menu_row[current_menu_index], 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(menu_row[current_menu_index],
                                  lv_palette_main(LV_PALETTE_RED),
                                  LV_PART_MAIN);

    last_index = current_menu_index;
}
void menu_ui_update_line(uint8_t i)
{
    Bill *b = &bills[current_table];
    lv_label_set_text_fmt(lbl_qty[i], "%d", b->qty[i]);
    lv_label_set_text_fmt(lbl_line_total[i],"%lu", b->qty[i] * menu_template[i].price);
}

void menu_ui_update_total(void)
{
    Bill *b = &bills[current_table];
    lv_label_set_text_fmt(lbl_footer_total, "%lu", b->total);
}
void menu_add_item(uint8_t i)
{
    Bill *b = &bills[current_table];

    b->qty[i]++;
    b->total += menu_template[i].price;   // 👈 TÍNH Ở ĐÂY

    menu_ui_update_line(i);
    menu_ui_update_total();
}
void menu_remove_item(uint8_t i)
{
    Bill *b = &bills[current_table];

    if(b->qty[i] == 0) return;

    b->qty[i]--;
    b->total -= menu_template[i].price;   // 👈 TRỪ Ở ĐÂY

    menu_ui_update_line(i);
    menu_ui_update_total();
}
void draw_tables(void)
{
    lv_obj_clean(lv_scr_act()); // xóa màn hình cũ

    for(int i = 0; i < TABLE_COUNT; i++)
    {
        table_obj[i] = lv_btn_create(lv_scr_act());
        lv_obj_set_size(table_obj[i], 140, 80);

        int row = i / 3;
        int col = i % 3;
        lv_obj_set_pos(table_obj[i], 20 + col*150, 20 + row*100);

        // ===== MÀU NỀN =====
        lv_color_t bg_color =
                    bills[i].active ?
                    lv_palette_main(LV_PALETTE_ORANGE) :  // đang ăn
                    lv_palette_main(LV_PALETTE_GREEN);    // trống

        lv_obj_set_style_bg_color(table_obj[i], bg_color, 0);

        // ===== HIGHLIGHT BÀN ĐANG CHỌN =====
        if(i == current_table)
        {
            lv_obj_set_style_border_width(table_obj[i], 4, 0);
            lv_obj_set_style_border_color(table_obj[i], lv_color_black(), 0);
        }
        else
        {
            lv_obj_set_style_border_width(table_obj[i], 0, 0);
        }

        // ===== TÊN BÀN =====
        lv_label_set_text_fmt(lv_label_create(table_obj[i]), "BAN %d", i+1);
    }
}


void menu_key_process(Key key)
{
    Bill *b = &bills[current_table];

    if(key == KEY_UP && current_menu_index > 0)
    {
        current_menu_index--;
        menu_ui_highlight();   // chỉ đổi highlight
    }
    else if(key == KEY_DOWN && current_menu_index < MENU_COUNT - 1)
    {
        current_menu_index++;
        menu_ui_highlight();
    }
    else if(key == KEY_PLUS)
    {
        b->qty[current_menu_index]++;
        b->total += menu_template[current_menu_index].price;

        menu_ui_update_line(current_menu_index);
        menu_ui_update_total();
    }
    else if(key == KEY_MINUS)
    {
        if(b->qty[current_menu_index] > 0)
        {
            b->qty[current_menu_index]--;
            b->total -= menu_template[current_menu_index].price;

            menu_ui_update_line(current_menu_index);
            menu_ui_update_total();
        }
    }
    else if(key == KEY_OK)
    {
        // để sau: popup / thanh toán
    }
    else if(key == KEY_BACK)
    {
        ui_state = UI_TABLE;
        draw_tables();
        return;
    }
}
void table_key_process(Key key)
{
    if(ui_state == UI_TABLE)
    {
        if(key == KEY_UP)
        {
            if(current_table == 0)
                current_table = TABLE_COUNT - 1;
            else
                current_table--;
        }
        else if(key == KEY_DOWN)
        {
            if(current_table == TABLE_COUNT - 1)
                current_table = 0;
            else
                current_table++;
        }
        else if(key == KEY_OK)
        {
            bills[current_table].active = 1;
            ui_state = UI_MENU;
            current_menu_index = 0;
            draw_menu();
            menu_ui_highlight();
            return;
        }

        draw_tables();   // redraw khi di chuyển
    }
    else if(ui_state == UI_MENU)
    {
        menu_key_process(key);
    }
}
void key_scan(void)
{
    static uint32_t last_tick = 0;
    if(HAL_GetTick() - last_tick < 150) return; // debounce 150ms
    last_tick = HAL_GetTick();
    if(!HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2))
        table_key_process(KEY_UP);
    else if(!HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3))
        table_key_process(KEY_DOWN);
    else if(!HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4))
        table_key_process(KEY_PLUS);
    else if(!HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_5))
        table_key_process(KEY_MINUS);
    else if(!HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_6))
        table_key_process(KEY_OK);
    else if(!HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13))
        table_key_process(KEY_BACK);
}
void app_init(void)
{
    // 1. Init bill cho từng bàn
    for(int t = 0; t < TABLE_COUNT; t++)
    {
        bills[t].active = 0;
        bills[t].total  = 0;

        for(int i = 0; i < MENU_COUNT; i++)
        {
            bills[t].qty[i] = 0;
        }
    }

    // 2. Init biến điều khiển
    current_table       = 0;
    current_menu_index  = 0;

    // 3. UI mặc định
    ui_state = UI_TABLE;
    draw_tables();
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
  MX_DMA_Init();
  MX_FSMC_Init();

  //MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

 Init_SSD1963();
 lv_init();
 lv_port_disp_init();
 app_init();
 draw_tables();
 bill_init();
// 	/* Change the active screen's background color */
// 	lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0x003a57), LV_PART_MAIN);
// 	lv_obj_set_style_text_color(lv_scr_act(), lv_color_hex(0xffffff), LV_PART_MAIN);
//
// //	/* Create a spinner */
//	lv_obj_t * spinner = lv_spinner_create(lv_scr_act(), 1000, 60);
// 	lv_obj_set_size(spinner, 64, 64);
// 	lv_obj_align(spinner, LV_ALIGN_BOTTOM_MID, 0, 0);

// 	lv_demo_benchmark();



  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

	while (1) {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		key_scan();
		lv_timer_handler();
		HAL_Delay(5);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 8399;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 99;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * Enable DMA controller clock
  * Configure DMA for memory to memory transfers
  *   hdma_memtomem_dma2_stream0
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* Configure DMA request hdma_memtomem_dma2_stream0 on DMA2_Stream0 */
  hdma_memtomem_dma2_stream0.Instance = DMA2_Stream0;
  hdma_memtomem_dma2_stream0.Init.Channel = DMA_CHANNEL_0;
  hdma_memtomem_dma2_stream0.Init.Direction = DMA_MEMORY_TO_MEMORY;
  hdma_memtomem_dma2_stream0.Init.PeriphInc = DMA_PINC_ENABLE;
  hdma_memtomem_dma2_stream0.Init.MemInc = DMA_MINC_ENABLE;
  hdma_memtomem_dma2_stream0.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
  hdma_memtomem_dma2_stream0.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
  hdma_memtomem_dma2_stream0.Init.Mode = DMA_NORMAL;
  hdma_memtomem_dma2_stream0.Init.Priority = DMA_PRIORITY_LOW;
  hdma_memtomem_dma2_stream0.Init.FIFOMode = DMA_FIFOMODE_ENABLE;
  hdma_memtomem_dma2_stream0.Init.FIFOThreshold = DMA_FIFO_THRESHOLD_FULL;
  hdma_memtomem_dma2_stream0.Init.MemBurst = DMA_MBURST_SINGLE;
  hdma_memtomem_dma2_stream0.Init.PeriphBurst = DMA_PBURST_SINGLE;
  if (HAL_DMA_Init(&hdma_memtomem_dma2_stream0) != HAL_OK)
  {
    Error_Handler( );
  }

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(TFT_RESET_GPIO_Port, TFT_RESET_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : SW1_Pin SW2_Pin SW3_Pin SW4_Pin
                           SW5_Pin */
  GPIO_InitStruct.Pin = SW1_Pin|SW2_Pin|SW3_Pin|SW4_Pin
                          |SW5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : SW6_Pin */
  GPIO_InitStruct.Pin = SW6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(SW6_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PA5 */
  GPIO_InitStruct.Pin = GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_RESET_Pin */
  GPIO_InitStruct.Pin = TFT_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_RESET_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* FSMC initialization function */
static void MX_FSMC_Init(void)
{

  /* USER CODE BEGIN FSMC_Init 0 */

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef Timing = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM1 memory initialization sequence
  */
  hsram1.Instance = FSMC_NORSRAM_DEVICE;
  hsram1.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram1.Init */
  hsram1.Init.NSBank = FSMC_NORSRAM_BANK1;
  hsram1.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram1.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram1.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram1.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram1.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram1.Init.WrapMode = FSMC_WRAP_MODE_DISABLE;
  hsram1.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram1.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram1.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram1.Init.ExtendedMode = FSMC_EXTENDED_MODE_DISABLE;
  hsram1.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram1.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  hsram1.Init.PageSize = FSMC_PAGE_SIZE_NONE;
  /* Timing */
  Timing.AddressSetupTime = 1;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 1;
  Timing.BusTurnAroundDuration = 1;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FSMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram1, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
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
	__disable_irq();
	while (1) {
	}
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
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

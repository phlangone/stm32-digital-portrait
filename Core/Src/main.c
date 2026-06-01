/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "fatfs.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "st7789.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define BMP_MAX_WIDTH      240U
#define BMP_MAX_HEIGHT     320U
#define BMP_HEADER_SIZE    54U

#define IMAGES_COUNT	   23U
#define IMAGES_DELAY_MS	   3000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
FATFS fs0;
FIL imageFile;
FRESULT fr;
UINT bytesRead;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
static void SD_DrawBmpFile(const char *fileName);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  char fileName[100] = {0};
  size_t fileNameSize = 0;

  char message[150] = {0};
  size_t messageSize = 0;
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
  MX_USART2_UART_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
  ST7789_Init();
  ST7789_FillScreen(ST7789_COLOR_BLACK);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	for (int i = 0; i < IMAGES_COUNT; i++)
	{
	    fileNameSize = sprintf(fileName, "images/img%d.bmp", i);
	    messageSize = sprintf(message, "Abrindo imagem: '%s'.\r\n", fileName);
	    HAL_UART_Transmit(&huart2, (uint8_t *)message, messageSize, 100U);
	    SD_DrawBmpFile(fileName);
	    HAL_Delay(IMAGES_DELAY_MS);
	}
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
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
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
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
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SD_CS_GPIO_Port, SD_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : SD_CS_Pin */
  GPIO_InitStruct.Pin = SD_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(SD_CS_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static void SD_DrawBmpFile(const char *fileName)
{
    int32_t size;
    char message[120];

    uint8_t bmpHeader[BMP_HEADER_SIZE];

    static uint8_t rawRow[((BMP_MAX_WIDTH * 3U + 3U) & ~3U)];
    static uint16_t rgb565Row[BMP_MAX_WIDTH];

    uint32_t dataOffset;
    uint32_t imageWidth;
    uint32_t imageHeight;
    uint32_t rowSize;
    uint32_t compression;
    uint16_t bitsPerPixel;

    uint32_t fileRow;
    uint32_t x;

    uint16_t drawX = 0;
    uint16_t drawY = 0;
    uint16_t targetY;

    HAL_StatusTypeDef displayStatus;

    /*
     * Monta o sistema de arquivos.
     */
    fr = f_mount(&fs0, "", 1);

    if (fr != FR_OK)
    {
        size = sprintf(message, "Erro ao montar SD: %d\r\n", (int)fr);
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
        return;
    }

    /*
     * Abre o arquivo BMP para leitura.
     */
    fr = f_open(&imageFile, fileName, FA_READ);

    if (fr != FR_OK)
    {
        size = sprintf(message, "Erro ao abrir BMP: %d\r\n", (int)fr);
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_mount(NULL, "", 1);
        return;
    }

    /*
     * Lê o cabeçalho BMP básico de 54 bytes.
     */
    fr = f_read(&imageFile, bmpHeader, BMP_HEADER_SIZE, &bytesRead);

    if ((fr != FR_OK) || (bytesRead != BMP_HEADER_SIZE))
    {
        size = sprintf(message, "Erro ao ler cabecalho BMP: %d\r\n", (int)fr);
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    /*
     * Verifica assinatura do arquivo BMP.
     * Todo BMP comum começa com 'B' 'M'.
     */
    if ((bmpHeader[0] != 'B') || (bmpHeader[1] != 'M'))
    {
        size = sprintf(message, "Erro: arquivo nao e BMP valido\r\n");
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    /*
     * Campos principais do BMP em little-endian.
     */
    dataOffset =  ((uint32_t)bmpHeader[10])
               | ((uint32_t)bmpHeader[11] << 8)
               | ((uint32_t)bmpHeader[12] << 16)
               | ((uint32_t)bmpHeader[13] << 24);

    imageWidth =  ((uint32_t)bmpHeader[18])
               | ((uint32_t)bmpHeader[19] << 8)
               | ((uint32_t)bmpHeader[20] << 16)
               | ((uint32_t)bmpHeader[21] << 24);

    imageHeight =  ((uint32_t)bmpHeader[22])
                | ((uint32_t)bmpHeader[23] << 8)
                | ((uint32_t)bmpHeader[24] << 16)
                | ((uint32_t)bmpHeader[25] << 24);

    bitsPerPixel =  ((uint16_t)bmpHeader[28])
                 | ((uint16_t)bmpHeader[29] << 8);

    compression =  ((uint32_t)bmpHeader[30])
                | ((uint32_t)bmpHeader[31] << 8)
                | ((uint32_t)bmpHeader[32] << 16)
                | ((uint32_t)bmpHeader[33] << 24);

    /*
     * Cada linha BMP 24 bits é alinhada em múltiplos de 4 bytes.
     */
    rowSize = (imageWidth * 3U + 3U) & ~3U;

    /*
     * Valida o formato esperado.
     */
    if (bitsPerPixel != 24U)
    {
        size = sprintf(message, "Erro: BMP precisa ser 24 bits. BPP=%u\r\n", bitsPerPixel);
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    if (compression != 0U)
    {
        size = sprintf(message, "Erro: BMP comprimido nao suportado\r\n");
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    if ((imageWidth > BMP_MAX_WIDTH) || (imageHeight > BMP_MAX_HEIGHT))
    {
        size = sprintf(message,
                       "Erro: BMP muito grande. Largura=%lu Altura=%lu\r\n",
                       imageWidth,
                       imageHeight);

        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    if ((imageWidth > ST7789_GetWidth()) || (imageHeight > ST7789_GetHeight()))
    {
        size = sprintf(message,
                       "Erro: imagem maior que display. IMG=%lux%lu LCD=%ux%u\r\n",
                       imageWidth,
                       imageHeight,
                       ST7789_GetWidth(),
                       ST7789_GetHeight());

        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    if (rowSize > sizeof(rawRow))
    {
        size = sprintf(message, "Erro: buffer de linha insuficiente\r\n");
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_close(&imageFile);
        f_mount(NULL, "", 1);
        return;
    }

    size = sprintf(message,
                   "Desenhando BMP: %lux%lu, %u bpp\r\n",
                   imageWidth,
                   imageHeight,
                   bitsPerPixel);

    HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

    /*
     * BMP comum armazena as linhas de baixo para cima.
     * Por isso, a primeira linha lida do arquivo deve ser desenhada
     * na última linha da imagem no display.
     */
    for (fileRow = 0; fileRow < imageHeight; fileRow++)
    {
        uint32_t rowAddress = dataOffset + (fileRow * rowSize);

        fr = f_lseek(&imageFile, rowAddress);

        if (fr != FR_OK)
        {
            size = sprintf(message, "Erro em f_lseek: %d\r\n", (int)fr);
            HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
            break;
        }

        fr = f_read(&imageFile, rawRow, rowSize, &bytesRead);

        if ((fr != FR_OK) || (bytesRead != rowSize))
        {
            size = sprintf(message, "Erro ao ler linha BMP: %d\r\n", (int)fr);
            HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
            break;
        }

        /*
         * Converte uma linha de BGR888, formato do BMP 24 bits,
         * para RGB565, formato usado pelo display.
         */
        for (x = 0; x < imageWidth; x++)
        {
            uint8_t blue  = rawRow[(x * 3U) + 0U];
            uint8_t green = rawRow[(x * 3U) + 1U];
            uint8_t red   = rawRow[(x * 3U) + 2U];

            rgb565Row[x] = ST7789_COLOR565(red, green, blue);
        }

        /*
         * Como o BMP é lido de baixo para cima, invertemos Y
         * para a imagem aparecer corretamente em retrato.
         */
        targetY = drawY + (uint16_t)(imageHeight - 1U - fileRow);

        displayStatus = ST7789_WriteImageRGB565(drawX,
                                                targetY,
                                                (uint16_t)imageWidth,
                                                1,
                                                rgb565Row);

        if (displayStatus != HAL_OK)
        {
            size = sprintf(message, "Erro ao escrever linha no LCD\r\n");
            HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
            break;
        }
    }

    fr = f_close(&imageFile);

    if (fr != FR_OK)
    {
        size = sprintf(message, "Erro ao fechar BMP: %d\r\n", (int)fr);
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);

        f_mount(NULL, "", 1);
        return;
    }

    f_mount(NULL, "", 1);

    if (fileRow == imageHeight)
    {
        size = sprintf(message, "BMP desenhado com sucesso\r\n");
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
    }
    else
    {
        size = sprintf(message, "Falha ao desenhar BMP\r\n");
        HAL_UART_Transmit(&huart2, (uint8_t *)message, size, 100);
    }
}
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
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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

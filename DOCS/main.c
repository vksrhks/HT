/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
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
#include "cmsis_os.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
COMP_HandleTypeDef hcomp1;

DAC_HandleTypeDef hdac1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;
TIM_HandleTypeDef htim8;

osThreadId defaultTaskHandle;
osThreadId myTimerTaskHandle;
/* USER CODE BEGIN PV */
volatile uint8_t currentMuxChannel = 0;
uint16_t detectValueCh0 = 0;
uint16_t detectValueCh1 = 0;
/* USER CODE END PV */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC1_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM8_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);
void CdcVerificationTask(void const * argument);
void DFG_RegistersPrint(void);
extern uint8_t CDC_Transmit_FS(uint8_t* Buf, uint16_t Len);
void LED_ONOFF(uint8_t led, uint8_t onoff);
//DFG_DATA_INIT(void);
/* USER CODE BEGIN PFP */
uint32_t cutoff(uint16_t arr[], uint8_t num);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
char aTxBuffer[TXBUFFERSIZE] = "\r\n=========================================\r\n"
        " Drop-free Glass Driver    by HANSL v3.1\r\n"
		"                           11  MAR  2026 \r\n"
		   "=========================================\r\n";;
char aRxBuffer[RXBUFFERSIZE];
__IO      uint32_t* pPwmCcr[4];

uint16_t valueMAX[4] = {100,300,6000,360};

uint8_t  runWaveBuffer[4][5] = {0};
uint64_t runWaveBuffer64[4] = {0,};

uint16_t DFGRegister[REGISTER_NUM];
uint64_t DFGRegister64[REGISTER64_NUM];

uint16_t waveTime[4][5] = { 0 };
uint32_t timer[4] = {0};
uint8_t  totalRun = 0;

/* Flag */
uint8_t runFlag = 1 ;
uint8_t toggleFlag = 0;
uint8_t interruptFlag = 0;
uint8_t zeroFlag[4] = {0};
uint8_t waveIndex[4] = {0};
uint8_t endFlag[4] = {0};
uint8_t BTNinterruptFlag = 0;
DFG_STATUS DFGSTATUS = STATUS_Passvie;

/* extern */
extern uint16_t cdcCnt;
extern uint8_t waveform[WAVEFORMBUFFERSIZE];
extern uint16_t mutiDownSize;
extern uint8_t mutiDownFlag;




/* flash */
uint32_t Address = 0, PAGEError = 0;
static FLASH_EraseInitTypeDef EraseInitStruct;


/*SENSOR*
 */
uint8_t detectCnt = 0;
uint16_t detectValue = 0;
uint16_t dectectInitValue = 0;
uint16_t dectectDeltaValue = 0;
uint8_t DetectInitFlag = INIT_PASS;

uint8_t DelayFlag =0;
uint16_t delayCnt = 0;



uint32_t testrr[100];
uint16_t sleep2Flag = 0;

uint8_t RLYoffFlag = 0;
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
  MX_USB_Device_Init();
  MX_DAC1_Init();
  MX_COMP1_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_TIM8_Init();
  MX_TIM4_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(1000);

//  HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin|RLY_Pin, GPIO_PIN_SET);
//  HAL_GPIO_WritePin(GPIOA, ISO_EN_Pin, GPIO_PIN_SET);

//  LED_ONOFF(LED_R, LED_ON);
//  LED_ONOFF(LED_G, LED_ON);
//  LED_ONOFF(LED_O, LED_ON);
  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 1024);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of myTimerTask */
  osThreadDef(myTimerTask, TimerTask, osPriorityIdle, 0, 1024);
  myTimerTaskHandle = osThreadCreate(osThread(myTimerTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
//  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 42;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV8;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_8) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the peripherals clocks
  */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USB;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_HSI48;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief COMP1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_COMP1_Init(void)
{

  /* USER CODE BEGIN COMP1_Init 0 */

  /* USER CODE END COMP1_Init 0 */

  /* USER CODE BEGIN COMP1_Init 1 */

  /* USER CODE END COMP1_Init 1 */
  hcomp1.Instance = COMP1;
  hcomp1.Init.InputPlus = COMP_INPUT_PLUS_IO1;
  hcomp1.Init.InputMinus = COMP_INPUT_MINUS_DAC1_CH1;
  hcomp1.Init.OutputPol = COMP_OUTPUTPOL_NONINVERTED;
  hcomp1.Init.Hysteresis = COMP_HYSTERESIS_50MV;
  hcomp1.Init.BlankingSrce = COMP_BLANKINGSRC_NONE;
  hcomp1.Init.TriggerMode = COMP_TRIGGERMODE_IT_RISING;
  if (HAL_COMP_Init(&hcomp1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN COMP1_Init 2 */

  /* USER CODE END COMP1_Init 2 */

}

/**
  * @brief DAC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC1_Init(void)
{

  /* USER CODE BEGIN DAC1_Init 0 */

  /* USER CODE END DAC1_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC1_Init 1 */

  /* USER CODE END DAC1_Init 1 */
  /** DAC Initialization
  */
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK)
  {
    Error_Handler();
  }
  /** DAC channel OUT1 config
  */
  sConfig.DAC_HighFrequency = DAC_HIGH_FREQUENCY_INTERFACE_MODE_AUTOMATIC;
  sConfig.DAC_DMADoubleDataMode = DISABLE;
  sConfig.DAC_SignedFormat = DISABLE;
  sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_Trigger2 = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_ENABLE;
  sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC1_Init 2 */

  /* USER CODE END DAC1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 21-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 255;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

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

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 6562-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 255;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_SlaveConfigTypeDef sSlaveConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 17-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sSlaveConfig.SlaveMode = TIM_SLAVEMODE_RESET;
  sSlaveConfig.InputTrigger = TIM_TS_ITR3;
  if (HAL_TIM_SlaveConfigSynchro(&htim3, &sSlaveConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 16800-1;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 99;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_OC_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TOGGLE;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */
  HAL_TIM_MspPostInit(&htim4);

}

/**
  * @brief TIM8 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM8_Init(void)
{

  /* USER CODE BEGIN TIM8_Init 0 */

  /* USER CODE END TIM8_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM8_Init 1 */

  /* USER CODE END TIM8_Init 1 */
  htim8.Instance = TIM8;
  htim8.Init.Prescaler = 21-1;
  htim8.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim8.Init.Period = 255;
  htim8.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim8.Init.RepetitionCounter = 0;
  htim8.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim8) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim8, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim8, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim8, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim8, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM8_Init 2 */

  /* USER CODE END TIM8_Init 2 */
  HAL_TIM_MspPostInit(&htim8);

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
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, MUX_ADDR0_Pin|TRI_Pin|ISO_EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin|RLY_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : MUX_ADDR0_Pin TRI_Pin ISO_EN_Pin */
  GPIO_InitStruct.Pin = MUX_ADDR0_Pin|TRI_Pin|ISO_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BTN_Pin */
  GPIO_InitStruct.Pin = BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : MAX258_EN_Pin RLY_Pin */
  GPIO_InitStruct.Pin = MAX258_EN_Pin|RLY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

}

/* USER CODE BEGIN 4 */
void DFG_INIT(void)
{
	  DFG_FlashLoad();
	  if(DFGRegister[INIT_ADDR] != INIT_VALUE)
	  {
		  DFG_DATA_INIT();
		  DFG_FlashSave();
	  }

	  DFGRegister[RUN_ADDR] = 0;
	  pPwmCcr[3] = &htim8.Instance->CCR1;
	  pPwmCcr[2] = &htim8.Instance->CCR3;
	  pPwmCcr[1] = &htim1.Instance->CCR2;
	  pPwmCcr[0] = &htim1.Instance->CCR1;

	  PWM_INIT();

	  Show_Instruction();
	  DFG_RegistersPrint();

	  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_8B_R, 0xA0); // ta
	  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);

	  HAL_COMP_Start(&hcomp1);

	  //HAL_TIM_Base_Start_IT(&htim8);
	  HAL_TIM_Base_Start(&htim3);

	  HAL_TIM_OC_Start(&htim4, TIM_CHANNEL_2);
	  HAL_TIM_Base_Start_IT(&htim4);


	  htim2.Instance->CCR1 = 150;
	  htim2.Instance->CCR3 = 0;
	  htim2.Instance->CCR4 = 150;

	  LED_ONOFF(LED_R, LED_OFF);
	  LED_ONOFF(LED_G, LED_ON);
	  LED_ONOFF(LED_O, LED_OFF);

}


void DFG_ZERO_OPER(void)
{
	for(uint8_t i = 0; i <4 ; i ++)
	{
			*pPwmCcr[i] = zeroDutyRatio - 3;
	}
}
void DFG_Operation(void)
{
	if(interruptFlag == 0)
	{
		if(toggleFlag == 0)
		{
			totalRun = DFGRegister[RUN_NUM] - 1;

			for(uint8_t i = 0 ; i < 4 ; i ++)
			{
				for(uint8_t j = 0 ; j < DFGRegister[CH_NUM_BASE_ADDR + i] ; j++)
				{
					if(runWaveBuffer[i][j] >= 1)
					{
						waveTime[i][j] = DFGRegister[START_ADDR + (4 * (runWaveBuffer[i][j] - 1)) + TIME];
					}
				}
			}

			HAL_GPIO_WritePin(GPIOB,RLY_Pin, GPIO_PIN_SET);


			toggleFlag = 1;
			interruptFlag = 1;

			PWM_START();

			HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOA, ISO_EN_Pin, GPIO_PIN_SET);

		}

		else
		{

			for(uint8_t i = 0 ; i < 4 ; i ++)
			{
				endFlag[i] = 0;
				waveIndex[i] = 0;
			}
			timer[0] = 0;
			PWM_STOP();
			RLYoffFlag = 1;
			//HAL_GPIO_WritePin(GPIOB,RLY_Pin, GPIO_PIN_RESET);
			DFGRegister[RUN_ADDR] = 0;
			toggleFlag = 0;
		}
	}
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_PIN)
{
	if(GPIO_PIN == BTN_Pin && RLYoffFlag == 0)
	{
		BTNinterruptFlag = 1;
	}
}
void Show_Instruction(void)
{
	CDC_Transmit_FS((uint8_t *)aTxBuffer,TXBUFFERSIZE);
}

void PWM_START(void)
{

	LED_ONOFF(LED_G, LED_OFF);
	LED_ONOFF(LED_O, LED_OFF);
	LED_ONOFF(LED_R, LED_ON);
	if(DFGRegister[CH_NUM_BASE_ADDR] != 0)
	{
		HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	}

	if(DFGRegister[CH_NUM_BASE_ADDR + 1] != 0)
	{
		HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
	}

	if(DFGRegister[CH_NUM_BASE_ADDR + 2] != 0)
	{
		HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);
	}

	if(DFGRegister[CH_NUM_BASE_ADDR + 3] != 0)
	{
		HAL_TIMEx_PWMN_Start(&htim8, TIM_CHANNEL_3);
	}


	/* Start Timer3 */
	HAL_TIM_Base_Start_IT(&htim1);


}

void PWM_STOP(void)
{
	LED_ONOFF(LED_G, LED_ON);
	LED_ONOFF(LED_O, LED_OFF);
	LED_ONOFF(LED_R, LED_OFF);

	HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, ISO_EN_Pin, GPIO_PIN_RESET);
	DFG_ZERO_OPER();

	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Stop(&htim8, TIM_CHANNEL_3);

	RLYoffFlag = 1;
//	HAL_GPIO_WritePin(GPIOB,RLY_Pin, GPIO_PIN_RESET);
}
void UART_SET(void)
{

	uint16_t stringLength;

	sprintf(aTxBuffer, "%s\r\n", aTxBuffer);

	stringLength = strlen(aTxBuffer);

	CDC_Transmit_FS((uint8_t *)aTxBuffer,stringLength);

}
void PWM_INIT(void)
{
	//HAL_GPIO_WritePin(GPIOA, MAX258_EN_Pin, GPIO_PIN_RESET);
  	runFlag = 0;

	LED_ONOFF(LED_G, LED_ON);
	LED_ONOFF(LED_O, LED_OFF);
	LED_ONOFF(LED_R, LED_OFF);

	DFG_ZERO_OPER();

	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Stop(&htim8, TIM_CHANNEL_3);


	//HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin, GPIO_PIN_SET);
	//HAL_GPIO_WritePin(GPIOA, ISO_EN_Pin, GPIO_PIN_SET);
}

int ConvertBytesToInt(uint8_t *strBuffer, int size)
{
        uint8_t i;

        uint16_t temp = 0, thePowered = 1;

        for (i = 0; i < size; i++)
        {
               if (i > 0)
               {
                   thePowered *= 10;
               }

               if(i == 5 - 1 && strBuffer[0] > 5)
               {
            	   temp = 60000;
               }
               else
               {
            	   temp += (uint16_t)(strBuffer[(size - 1) - i]) * thePowered;
               }
        }
        return temp;
}

void LED_ONOFF(uint8_t led, uint8_t onoff)
{
	switch(led)
	{
	case LED_R:
		if(onoff == LED_ON)
		{
			HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
		}
		else
		{
			HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
		}
	break;
	case LED_G:
		if(onoff == LED_ON)
		{
			HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
		}
		else
		{
			HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_3);
		}
	break;
	case LED_O:
		if(onoff == LED_ON)
		{
			HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
		}
		else
		{
			HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_4);
		}
	break;

	}


}
void DFG_FlashSave(void)
{
	HAL_FLASH_Unlock();
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_OPTVERR);

	EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
	EraseInitStruct.Page        = 60;
	EraseInitStruct.NbPages     = 2;
	if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK)
	{
	  Error_Handler();
	}
	for(uint8_t i = 0; i < REGISTER64_NUM ; i ++)
	{
		for(uint8_t j = 1 ; j < 5 ;j++)
		{
			DFGRegister64[i] = (DFGRegister64[i] << 16) | DFGRegister[(1 + i) * 4 - j];
		}
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, ADDR_FLASH_PAGE_60 + (i * 8), DFGRegister64[i]);
	}

	for(uint8_t i = 0; i < 4 ; i ++)
	{
		for(uint8_t j = 1 ; j < 6 ;j++)
		{
			runWaveBuffer64[i] = (runWaveBuffer64[i] << 8) | runWaveBuffer[i][5 - j];
		}
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD,ADDR_FLASH_PAGE_61+(i*8),runWaveBuffer64[i]);
	}

	HAL_FLASH_Lock();
}

uint32_t cutoff(uint16_t arr[], uint8_t num)
{
	uint16_t i, j, min, index, temp,cut;
	uint32_t sum = 0;
	float cal;

	for (i = 0; i < num; i++) {
		min = 65535;
		for (j = i; j < num; j++) {
			if (min > arr[j]) {
				min = arr[j];
				index = j;
			}
		}
		temp = arr[i];
		arr[i] = arr[index];
		arr[index] = temp;
	}


	cut = (uint16_t)(num/11) + 1;
	for(i = 0 ; i <num-(cut*2) ; i++)
	{
		sum += arr[cut+i];
	}
	cal = (uint16_t)sum/(num-(cut*2));
	return cal;
}


void DFG_FlashLoad(void)
{
	for(uint8_t i = 0 ; i < REGISTER_NUM; i ++)
	{
		DFGRegister[i]= *(uint16_t *)(ADDR_FLASH_PAGE_60 + (i*2));
	}

	for(uint8_t i = 0 ; i < 4; i ++)
	{
		  for(uint8_t j = 0 ; j <5 ; j ++)
		  {
			  runWaveBuffer[i][j]= *(uint8_t *)(ADDR_FLASH_PAGE_61 + (i*8)+j);
		  }
	}
}

void CDC_ReceiveCallBack(uint8_t buf[], uint32_t len)
{
	uint8_t DFG_ADDR  = 0;
	uint8_t temp_8[5] = {0};
	static uint8_t num = 0;

	if(toggleFlag == 0)
	{
		for(uint16_t i = 0 ; i < TXBUFFERSIZE; i ++)
		{
			aTxBuffer[i] = 0;
		}

		if(mutiDownFlag == 1)
		{
			for(uint16_t i = 10 ; i < mutiDownSize ; i = i + MULTI_DOWN_SIZE)
			{

				if(aRxBuffer[i+0] == 'R' && aRxBuffer[i+1] == 'E' && aRxBuffer[i+2] == 'G' && aRxBuffer[i+3] == 'W')// aRxBuffer[2] == 'T')
				{
					temp_8[0] = aRxBuffer[i + 4] - 0x30;
					temp_8[1] = aRxBuffer[i + 5] - 0x30;
					DFG_ADDR = ConvertBytesToInt(temp_8, 2);
					if(DFG_ADDR > CHANNEL_SIZE)
					{
						sprintf(aTxBuffer, "%sCH %d does not exist\n",aTxBuffer, DFG_ADDR);
					}
					else
					{


						for(uint8_t j = 0 ; j < 4 ; j ++)
						{
							temp_8[j] = aRxBuffer[i + 6+j] - 0x30;
						}

						if(DFG_ADDR >= START_ADDR && DFG_ADDR <= END_ADDR)
						{
							if(ConvertBytesToInt(temp_8 , 4) > valueMAX[(DFG_ADDR - START_ADDR)% 4])
							{
								DFGRegister[DFG_ADDR] = valueMAX[(DFG_ADDR - START_ADDR)% 4];
							}
							else
							{
								DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);
							}
						}
						else
						{
							DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);
						}

					}
				}
			}

			for(uint16_t j = 10 ; j < mutiDownSize ; j = j + MULTI_DOWN_SIZE)
			{
				if(aRxBuffer[j + 0] == 'S' && aRxBuffer[j + 1] == 'E' && aRxBuffer[j + 2] == 'T')
				{
					num = 0;
					DFG_ADDR = aRxBuffer[j + 4] - 0x30;
					if(DFG_ADDR <= WAVE_SIZE)
					{
						for(uint8_t i = 0 ; i < 5 ; i ++)
						{
							if(aRxBuffer[j + 5 + i] - 0x30 > 15)
							{

								if((aRxBuffer[j + 5 + i] - 0x37) < 17)
								{
									runWaveBuffer[DFG_ADDR - 1][num] = aRxBuffer[j + 5 + i] - 0x37;
									if(DFGRegister[START_ADDR + 4*(( aRxBuffer[ j  + 5 + i] - 0x37) - 1) + TIME] != 0)
									{
										num ++;
									}

									else
									{
										sprintf(aTxBuffer, "%sWAVE %d Time is 0\n" ,aTxBuffer, (aRxBuffer[j + 5 + i] - 0x37));

									}



								}
								else
								{
									sprintf(aTxBuffer, "%sWrong Range\n", aTxBuffer);
									break;
								}


							}
							else
							{

								if(aRxBuffer[j + 5 + i] - 0x30 != 0)
								{
									if(DFGRegister[START_ADDR + 4 * (( aRxBuffer[j + 5 + i] - 0x30) - 1) + TIME] != 0)
									{
										runWaveBuffer[DFG_ADDR - 1][num] = aRxBuffer[j + 5 + i] - 0x30;
										num ++;
									}

									else
									{
										sprintf(aTxBuffer, "%sWAVE %d Time is 0\n" ,aTxBuffer, (aRxBuffer[j + 5 + i] - 0x30));
									}
								}

							}


						}

						DFGRegister[CH_NUM_BASE_ADDR + DFG_ADDR- 1] = num;

					}
					else
					{
						sprintf(aTxBuffer, "%sWrong WAVE ADDR\n",aTxBuffer);
					}
				}
			}

			DFG_FlashSave();
			DFG_RegistersPrint();
			mutiDownFlag = 0;
		}
		else if(aRxBuffer[0] == 'I' && aRxBuffer[1] == 'N' && aRxBuffer[2] == 'I' && aRxBuffer[3] == 'T')
		{
		    if (DelayFlag == 1)
		    {
		    	uint16_t remainTime=  ((DFGRegister[DELAY_TIME] * 10) - delayCnt);
		        sprintf(aTxBuffer, "System is already processing re-initialization. Please wait. Remaining: %ds\n", remainTime);

		        UART_SET();
		    }
		    else
		    {
		        DetectInitFlag = INIT_MEASURE;
		        sprintf(aTxBuffer, "Command received. Starting sensor re-initialization (INIT_MEASURE). \n");
		        UART_SET();
		    }
		}


		else if(aRxBuffer[0] == 'R' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'G' && aRxBuffer[3] == 'W')// aRxBuffer[2] == 'T')
		{
			temp_8[0] = aRxBuffer[4] - 0x30;
			temp_8[1] = aRxBuffer[5] - 0x30;

			DFG_ADDR = ConvertBytesToInt(temp_8, 2);
			if(DFG_ADDR > CHANNEL_SIZE || DFG_ADDR <= SET_ADDR)
			{
				if(DFG_ADDR == RUN_ADDR)
				{
					DFGRegister[RUN_ADDR] = 1;
				}
				else
				{
					sprintf(aTxBuffer, "CH %d does not exist",DFG_ADDR);
					UART_SET();
				}
			}
			else
			{
				for(uint8_t i = 0 ; i < 4 ; i ++)
				{
					temp_8[i] = aRxBuffer[6+i] - 0x30;
				}
				if(DFG_ADDR >= START_ADDR && DFG_ADDR <= END_ADDR)
				{
					if(ConvertBytesToInt(temp_8 , 4) > valueMAX[(DFG_ADDR - START_ADDR)% 4])
					{
						DFGRegister[DFG_ADDR] = valueMAX[(DFG_ADDR - START_ADDR)% 4];
					}
					else
					{
						DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);
					}
				}
				else
				{
					DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);
				}
				if(DFG_ADDR != RUN_ADDR)
				{
					//while (HAL_I2C_Mem_Write(&hi2c1, 0xA0, BASE_ADDR+DFG_ADDR * 2, I2C_MEMADD_SIZE_8BIT, (uint8_t *)&DFGRegister[DFG_ADDR], 2, 10)!=HAL_OK);
					if(DFG_ADDR == SENSITIVE)
					{
						sprintf(aTxBuffer, "Sensitive Value %d", DFGRegister[DFG_ADDR]);
					}
					if(DFG_ADDR == DEBUG_MODE)
					{
						sprintf(aTxBuffer, "Debug Mode Value %d", DFGRegister[DFG_ADDR]);
					}
					if(DFG_ADDR == Check_Time)
					{
						sprintf(aTxBuffer, "Check Time Value %d", DFGRegister[DFG_ADDR]);
					}
					else
					{
						sprintf(aTxBuffer, "Save Value %d in Register %d", DFGRegister[DFG_ADDR],DFG_ADDR);
					}
					UART_SET();
				}
			}

		}
		else if(aRxBuffer[0] == 'S' && aRxBuffer[1] == 'A' && aRxBuffer[2] == 'V' && aRxBuffer[3] == 'E')
		{
			DFG_FlashSave();
			sprintf(aTxBuffer, "Save DATA\n");
			UART_SET();

		}
		else if(aRxBuffer[0] == 'S' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'T')
		{
			num = 0;
			DFG_ADDR = aRxBuffer[4] - 0x30;
			//DFG_ADDR = ConvertBytesToInt(temp_8, 1);
			if(DFG_ADDR <= WAVE_SIZE)
			{
				for(uint8_t i = 0 ; i < 5 ; i ++)
				{
					if(aRxBuffer[5 + i] - 0x30 > 15)
					{

						if( (aRxBuffer[5 + i] - 0x37) < 17)
						{

							if(DFGRegister[START_ADDR + 4*(( aRxBuffer[5 + i] - 0x37) - 1) + TIME] != 0)
							{
								runWaveBuffer[DFG_ADDR - 1][num] = aRxBuffer[5 + i] - 0x37;
								//while (HAL_I2C_Mem_Write(&hi2c1, 0xA0, WAVE_ADDR+5*(DFG_ADDR - 1) + num, I2C_MEMADD_SIZE_8BIT, (uint8_t *)&runWaveBuffer[DFG_ADDR - 1][num], 1, 10)!=HAL_OK);
								num ++;
							}

							else
							{
								sprintf(aTxBuffer, "WAVE %d Time is 0" , (aRxBuffer[5 + i] - 0x37));
								UART_SET();
							}



						}
						else
						{
							sprintf(aTxBuffer, "Wrong Range");
							UART_SET();
							break;
						}


					}
					else
					{
						if(aRxBuffer[5 + i] - 0x30 != 0)
						{
							if(DFGRegister[START_ADDR + 4 * (( aRxBuffer[5 + i] - 0x30) - 1) + TIME] != 0)
							{
								runWaveBuffer[DFG_ADDR - 1][num] = aRxBuffer[5 + i] - 0x30;
								//while (HAL_I2C_Mem_Write(&hi2c1, 0xA0, WAVE_ADDR+533333333333333333*(DFG_ADDR - 1) + num, I2C_MEMADD_SIZE_8BIT, (uint8_t *)&runWaveBuffer[DFG_ADDR - 1][num], 1, 10)!=HAL_OK);
								num ++;
							}

							else
							{
								sprintf(aTxBuffer, "WAVE %d Time is 0" , (aRxBuffer[5 + i] - 0x30));
								UART_SET();
							}
						}

					}


				}

				DFGRegister[CH_NUM_BASE_ADDR + DFG_ADDR- 1] = num;
				//while (HAL_I2C_Mem_Write(&hi2c1, 0xA0, BASE_ADDR + 2 * (CH_NUM_BASE_ADDR +  (DFG_ADDR - 1)), I2C_MEMADD_SIZE_8BIT, (uint8_t *)&DFGRegister[CH_NUM_BASE_ADDR + DFG_ADDR- 1], 2, 10)!=HAL_OK);

				sprintf(aTxBuffer, "CH%d = ", DFG_ADDR);
				for(uint8_t i = 0 ; i < num ; i++)
				{
					sprintf(aTxBuffer, "%sWave%d ",aTxBuffer,runWaveBuffer[DFG_ADDR - 1][i]);
				}
				UART_SET();


			}
			else
			{
				sprintf(aTxBuffer, "Wrong WAVE ADDR");
				UART_SET();
			}


		}

		else if(aRxBuffer[0] == 'R' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'G' && aRxBuffer[3] == 'R')
		{
			DFG_RegistersPrint();
		}

		else
		{
			sprintf(aTxBuffer, "Wrong Command");
			UART_SET();
		}
	}

	else
	{
		sprintf(aTxBuffer, "already Wave Start");
		UART_SET();
	}
}
void DFG_RegistersPrint(void)
{
	uint8_t waveNo = 1;
	sprintf(aTxBuffer, "\n         [  amp ]  [ freq ]  [ time ]  [phase ]");
	for(uint8_t i = 0 ; i <100 ; i ++)
	{
		if(i>9 && i<74)
		{
			if((i % 4 == 2 && waveNo < 17))
			{
				sprintf(aTxBuffer, "%s\n[wave%2d] " ,aTxBuffer,waveNo);
				waveNo++;
			}
			sprintf(aTxBuffer, "%s[%02d] %3d  ",aTxBuffer, i, DFGRegister[i]);
		}
	}
	for(uint8_t i = 0 ; i < 4 ; i ++)
	{
		for(uint8_t j = 0 ; j < DFGRegister[CH_NUM_BASE_ADDR + i] ; j++)
		{
			waveTime[i][j] = DFGRegister[START_ADDR + (4 * (runWaveBuffer[i][j] - 1)) + TIME];
		}
	}
	sprintf(aTxBuffer, "%s\n",aTxBuffer);
	for(uint8_t j = 0 ; j <4 ; j ++)
	{
		sprintf(aTxBuffer, "%s\nCH%d = ",aTxBuffer , j + 1);
		for(uint8_t i = 0 ; i < DFGRegister[CH_NUM_BASE_ADDR + j] ; i++)
		{
			sprintf(aTxBuffer, "%sWave%d[%4d0ms] ",aTxBuffer,runWaveBuffer[j][i],waveTime[j][i]);
		}
	}
	sprintf(aTxBuffer, "%s\n\nRepetition No. = %2d\n", aTxBuffer, DFGRegister[90]);


	sprintf(aTxBuffer, "%sDelta Value    = %2d\n", aTxBuffer, DFGRegister[91]);
	sprintf(aTxBuffer, "%sCheck Time. = %2d\n", aTxBuffer, DFGRegister[Check_Time]);
	sprintf(aTxBuffer, "%sINIT_TIME     = %2d\n", aTxBuffer, DFGRegister[INIT_TIME]);
	sprintf(aTxBuffer, "%sSLEEP_TIME1 = %2d\n", aTxBuffer, DFGRegister[SLEEP_TIME1]);
	sprintf(aTxBuffer, "%sSLEEP_TIME2 = %2d\n", aTxBuffer, DFGRegister[SLEEP_TIME2]);

	sprintf(aTxBuffer, "%sInterval_TIME = %2d\n", aTxBuffer, DFGRegister[ERROR_TIME]);
	sprintf(aTxBuffer, "%sINIT CAP = %2d\n", aTxBuffer, DFGRegister[AVG_CAP]);
	sprintf(aTxBuffer, "%sINIT DELAY_TIME = %2d\n", aTxBuffer, DFGRegister[DELAY_TIME]);
	sprintf(aTxBuffer, "%sCAP Threshold = %2d\n", aTxBuffer, DFGRegister[CAP_THR]);

	UART_SET();

}

void DFG_Update(void)
{
	  if(toggleFlag == 1)
	  {
			  for(uint8_t i = 0; i < 4 ; i ++)
			  {
				  if(waveTime[i][waveIndex[i]] <= timer[i])
				  {
					  if((waveIndex[i] < DFGRegister[CH_NUM_BASE_ADDR] - 1) && waveTime[i][waveIndex[i]] != 0)
					  {
						  timer[i] = 0;
						  waveIndex[i] = waveIndex[i] + 1;
					  }

					  else
					  {
						waveIndex[i] = 0;
						timer[i] = 0;
						zeroFlag[i] = 1;
						endFlag[i] = 1;
					  }

				  }
			  }

			  for(uint8_t i = 0 ; i < 4 ; i ++)
			  {
				  if(endFlag[i] != 1)
				  {
					  timer[i]++;
				  }

			  }


			  if(endFlag[0] == 1 && endFlag[1] == 1 && endFlag[2] == 1 && endFlag[3] == 1)
			  {
				  if(totalRun == 0)
				  {
					PWM_STOP();
					toggleFlag = 0;
					detectCnt = 0;

					//HAL_GPIO_WritePin(GPIOB,RLY_Pin, GPIO_PIN_RESET);

					for(uint8_t i = 0 ; i < 4 ; i ++)
				    {
						endFlag[i] = 0;
						waveIndex[i] = 0;
						zeroFlag[i] = 0;
					}
					DFGRegister[RUN_ADDR] = 0;
					sprintf(aTxBuffer, "PWM_END");
					UART_SET();
					runFlag = 1;
				  }
				  else
				  {
					  totalRun --;
						for(uint8_t i = 0 ; i < 4 ; i ++)
					    {
							endFlag[i] = 0;
							waveIndex[i] = 0;
							zeroFlag[i] = 0;
						}
				  }
			  }


		}
}
void HAL_COMP_TriggerCallback(COMP_HandleTypeDef *hcomp)
{
	static uint16_t capSum[50] = {0};
	static uint8_t  capCnt = 0;
	static uint32_t capAvg = 0;



	if(capCnt < 20)
	{
		uint16_t temp = (uint16_t)htim3.Instance->CNT;
//		if(temp > 600)
//		{
//
//		}
//		else if(temp < 10)
//		?��
//
//		}
//		else
		{
			capSum[capCnt] = temp;
			capCnt++;
		}
	}
	else
	{
		capAvg = (uint32_t)cutoff(capSum , 20);

		if(currentMuxChannel == 0)
		{
			detectValueCh0 = capAvg;
		}
		else
		{
			detectValueCh1 = capAvg;
		}

		detectValue = capAvg;

		memset(&capSum,0,sizeof(capSum));
		capCnt = 0;
	}
	//HAL_COMP_Stop(&hcomp1);
}


/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used 
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
	DFG_INIT();



    static uint8_t btnCount =0;
    static uint8_t ledToggleFlag = 0;
    static uint8_t ledToggleCCR_G = 0;
    static uint8_t ledToggleCCR_OR = 150;
    static uint8_t CAPToggleCNT = 0;


    static uint16_t DetectInitsum1[100] = {0};
    static uint16_t DetectInitsum2[100] = {0};
    static uint16_t DetectInitcnt1 = 0;
    static uint16_t DetectInitcnt2 = 0;
    //static uint16_t DetectInitcnt = 0;


	char compBuffer[50];
	uint16_t compStringLength;

	sleep2Flag = 1;

	HAL_GPIO_WritePin(GPIOA, MUX_ADDR0_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BTN_GPIO_Port, BTN_Pin, GPIO_PIN_RESET);
	osDelay(10);
	HAL_GPIO_WritePin(BTN_GPIO_Port, BTN_Pin, GPIO_PIN_SET);
	DFG_Operation();

  /* Infinite loop */
  for(;;)
  {
    /* 1. MUX 채널 전환 (100ms마다 실행) */
    if (currentMuxChannel == 0) 
    {
        currentMuxChannel = 1;
        HAL_GPIO_WritePin(MUX_ADDR0_GPIO_Port, MUX_ADDR0_Pin, GPIO_PIN_SET);
    } 
    else 
    {
        currentMuxChannel = 0;
        HAL_GPIO_WritePin(MUX_ADDR0_GPIO_Port, MUX_ADDR0_Pin, GPIO_PIN_RESET);
    }

    if(DetectInitFlag == INIT_PASS)
    {
        uint16_t currentAvg = (detectValueCh0 + detectValueCh1) / 2;
        
        if(currentAvg > DFGRegister[AVG_CAP])
        {
            dectectDeltaValue = currentAvg - DFGRegister[AVG_CAP];
        }
        else
        {
            dectectDeltaValue = DFGRegister[AVG_CAP] - currentAvg;
        }

        if((dectectDeltaValue > DFGRegister[SENSITIVE]) && DFGSTATUS == STATUS_Passvie && sleep2Flag == 0)
        {
            if(toggleFlag == 0 && DelayFlag == 0)
            {
                detectCnt ++;
                if(detectCnt >= DFGRegister[Check_Time])
                {
                    sleep2Flag = 1;
                    HAL_GPIO_WritePin(TRI_GPIO_Port, TRI_Pin, GPIO_PIN_RESET);
                    osDelay(10);
                    HAL_GPIO_WritePin(TRI_GPIO_Port, TRI_Pin, GPIO_PIN_SET);
                    DFG_Operation();
                    detectCnt = 0;
                }
            }
        }
        else
        {
            detectCnt = 0;
        }
    }
    else if(DetectInitFlag == INIT_MEASURE)
    {
        LED_ONOFF(LED_R, LED_ON);
        LED_ONOFF(LED_G, LED_OFF);
        LED_ONOFF(LED_O, LED_ON);
        if(DetectInitcnt1 + DetectInitcnt2 >= DFGRegister[INIT_TIME])
        {
            uint16_t avg1 = (uint16_t)cutoff(DetectInitsum1, DetectInitcnt1);
            uint16_t avg2 = (uint16_t)cutoff(DetectInitsum2, DetectInitcnt2);

            dectectInitValue = (avg1 + avg2) / 2;
            DFGRegister[AVG_CAP] = dectectInitValue;
            DFG_FlashSave();

            if(DFGRegister[CAP_THR] < DFGRegister[AVG_CAP])
            {
                DetectInitFlag = INIT_PASS;
                LED_ONOFF(LED_R, LED_OFF);
                LED_ONOFF(LED_G, LED_ON);
                LED_ONOFF(LED_O, LED_OFF);
            }
            else
            {
                DetectInitFlag = INIT_FAIL;
                LED_ONOFF(LED_R, LED_ON);
                LED_ONOFF(LED_G, LED_ON);
                LED_ONOFF(LED_O, LED_ON);
            }

            DetectInitcnt1 = 0;
            DetectInitcnt2 = 0;

        }
        else
        {
            if(currentMuxChannel == 0 && detectValueCh0 > 0 && toggleFlag == 0)
            {
                DetectInitsum1[DetectInitcnt1] = detectValueCh0;
                DetectInitcnt1++;
            }
            else if(currentMuxChannel == 1 && detectValueCh1 > 0 && toggleFlag == 0)
            {
                DetectInitsum2[DetectInitcnt2] = detectValueCh1;
                DetectInitcnt2++;
            }
        }
    }
    else if(DetectInitFlag == INIT_CHECK)
    {
        LED_ONOFF(LED_R, LED_ON);
        LED_ONOFF(LED_G, LED_OFF);
        LED_ONOFF(LED_O, LED_ON);
        if(DetectInitcnt1 + DetectInitcnt2 >= DFGRegister[INIT_TIME])
        {
            uint16_t avg1 = (uint16_t)cutoff(DetectInitsum1, DetectInitcnt1);
            uint16_t avg2 = (uint16_t)cutoff(DetectInitsum2, DetectInitcnt2);
            dectectInitValue = (avg1 + avg2) / 2;

            if(DFGRegister[CAP_THR] < dectectInitValue)
            {
                DetectInitFlag = INIT_PASS;
                LED_ONOFF(LED_R, LED_OFF);
                LED_ONOFF(LED_G, LED_ON);
                LED_ONOFF(LED_O, LED_OFF);
            }
            else
            {
                DetectInitFlag = INIT_FAIL;
                LED_ONOFF(LED_R, LED_ON);
                LED_ONOFF(LED_G, LED_ON);
                LED_ONOFF(LED_O, LED_ON);
            }

            DetectInitcnt1 = 0;
            DetectInitcnt2 = 0;

        }
        else
        {
            if(currentMuxChannel == 0 && detectValueCh0 > 0 && toggleFlag == 0)
            {
                DetectInitsum1[DetectInitcnt1] = detectValueCh0;
                DetectInitcnt1++;
            }
            else if(currentMuxChannel == 1 && detectValueCh1 > 0 && toggleFlag == 0)
            {
                DetectInitsum2[DetectInitcnt2] = detectValueCh1;
                DetectInitcnt2++;
            }
        }
    }






	  if(interruptFlag > 0)
	  {
		  if(interruptFlag > 2)
		  {
			  interruptFlag = 0;
		  }
		  else
		  {
			  interruptFlag ++;
		  }
	  }


	  if(BTNinterruptFlag == 1)
	  {
		  if(HAL_GPIO_ReadPin(BTN_GPIO_Port, BTN_Pin) == GPIO_PIN_RESET)
		  {
			  if(btnCount >= 30)
			  {

				  if(DFGSTATUS == STATUS_Active)
				  {
					  DFGSTATUS = STATUS_Passvie;
				  }
				  else
				  {
					  DFGSTATUS = STATUS_Active;
				  }
				  btnCount = 0;
				  BTNinterruptFlag = 0;
			  }
			  else
			  {
				  btnCount ++;
			  }
		  }
		  else
		  {
			  BTNinterruptFlag = 0;
			  DFG_Operation();
		  }

	  }

	  if(htim2.Instance->CCR3 <= 50)
	  {
		  ledToggleFlag = 1;
	  }
	  else if(htim2.Instance->CCR3 >= 250)
	  {
		  ledToggleFlag = 0;
	  }

	  if(ledToggleFlag == 1)
	  {
		  ledToggleCCR_G += 25;
		  ledToggleCCR_OR+= 10;
		  htim2.Instance->CCR1 = (uint8_t)(ledToggleCCR_OR);
		  if(DFGSTATUS == STATUS_Active)
		  {
			  htim2.Instance->CCR3 = 25;
		  }
		  else
		  {
			  htim2.Instance->CCR3 = (uint8_t)(ledToggleCCR_G);
		  }
		  htim2.Instance->CCR4 = (uint8_t)(ledToggleCCR_OR);
	  }
	  else
	  {
		  ledToggleCCR_G -= 25;
		  ledToggleCCR_OR-= 10;
		  htim2.Instance->CCR1 =  (uint8_t)(ledToggleCCR_OR);
		  if(DFGSTATUS == STATUS_Active)
		  {
			  htim2.Instance->CCR3 = 25;
		  }
		  else
		  {
			  htim2.Instance->CCR3 = (uint8_t)(ledToggleCCR_G);
		  }
		  htim2.Instance->CCR4 = (uint8_t)(ledToggleCCR_OR);
	  }



	  if(CAPToggleCNT > 4)
	  {
		if(toggleFlag == 0)
		{
			if(dectectDeltaValue > DFGRegister[SENSITIVE] && DetectInitFlag == INIT_PASS)
			{
				LED_ONOFF(LED_O, LED_ON);
				LED_ONOFF(LED_G, LED_OFF);
				LED_ONOFF(LED_R, LED_OFF);
			}
			else
			{
				LED_ONOFF(LED_O, LED_OFF);
				LED_ONOFF(LED_G, LED_ON);
				LED_ONOFF(LED_R, LED_OFF);
			}
		}
		  if(DFGRegister[DEBUG_MODE] >= 1 &&  DetectInitFlag >= INIT_PASS)
		  {
			  sprintf(compBuffer, "CH0:%4d CH1:%4d | Base:%4d | Delta:%4d\n", 
                    detectValueCh0, detectValueCh1, DFGRegister[AVG_CAP], dectectDeltaValue);

			  compStringLength = strlen(compBuffer);

			  CDC_Transmit_FS((uint8_t *)compBuffer,compStringLength);
		  }
		  CAPToggleCNT = 0;

	  }
	  else
	  {
		  CAPToggleCNT ++;
	  }
    osDelay(100);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_TimerTask */
/**
* @brief Function implementing the myTimerTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TimerTask */
void TimerTask(void const * argument)
{
  /* USER CODE BEGIN TimerTask */
	static uint8_t cdctimerCnt = 0;


    static uint32_t sleep1Cnt = 0;
    static uint32_t sleep2Cnt = 0;
    static uint32_t errorCnt = 0;
    static uint8_t rlyCNT = 0;
    //static uint8_t initDataFlag = 0;

  /* Infinite loop */
  for(;;)
  {
	if(mutiDownFlag == 1)
	{
		if(cdctimerCnt >= 20)
		{
			  cdcCnt = 0;
			  mutiDownFlag = 0;
			  cdctimerCnt= 0;
			  sprintf(aTxBuffer, "Data size is different\n");
			  UART_SET();
		}
		else
		{
			cdctimerCnt++;
		}

	}

	if(DFGRegister[SLEEP_TIME1] != 0 && toggleFlag == 0 && DetectInitFlag == INIT_PASS && DelayFlag == 0)
	{
		if(sleep1Cnt > DFGRegister[SLEEP_TIME1] * 36000)
		{
			 sleep1Cnt = 0;
			 //DFG_Operation();
			  HAL_GPIO_WritePin(TRI_GPIO_Port, TRI_Pin, GPIO_PIN_RESET);
			  osDelay(10);
			  HAL_GPIO_WritePin(TRI_GPIO_Port, TRI_Pin, GPIO_PIN_SET);

			  DelayFlag = 1;

		}
		else
		{
			sleep1Cnt ++;
		}
	}

	if(sleep2Flag > 0 && DFGRegister[SLEEP_TIME2] > 0)
	{
		if(sleep2Cnt > DFGRegister[SLEEP_TIME2] * 10)
		{
			 sleep2Cnt = 0;
			 sleep2Flag = 0;
		}
		else
		{
			sleep2Cnt ++;
		}
	}

	if(DetectInitFlag == INIT_FAIL && DelayFlag ==0)
	{
		if(errorCnt >= DFGRegister[ERROR_TIME] * 36000)
		{
			errorCnt = 0;
			HAL_GPIO_WritePin(BTN_GPIO_Port, BTN_Pin, GPIO_PIN_RESET);
			osDelay(10);
			HAL_GPIO_WritePin(BTN_GPIO_Port, BTN_Pin, GPIO_PIN_SET);

			DelayFlag = 1;
		}
		else
		{
			errorCnt ++;
		}
	}

	if(DelayFlag == 1)
	{

		 LED_ONOFF(LED_R, LED_OFF);
		 LED_ONOFF(LED_G, LED_ON);
		 LED_ONOFF(LED_O, LED_ON);
		if(DFGRegister[DELAY_TIME] * 10 >= delayCnt)
		{
			delayCnt ++;
		}
		else
		{
			DelayFlag = 0;
			DetectInitFlag = INIT_CHECK;
			delayCnt = 0;
		}
	}

	if(RLYoffFlag == 1)
	{
		if(40 >= rlyCNT)
		{
			rlyCNT ++;
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB,RLY_Pin, GPIO_PIN_RESET);
			rlyCNT ++;
			if(45 <= rlyCNT)
			{
				rlyCNT = 0;
				RLYoffFlag = 0;
			}
		}
	}
    osDelay(100);
  }
  /* USER CODE END TimerTask */
}

 /**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
	static uint8_t curruntIndex[4] ={0,};
	static uint16_t curruntDutyRatio[4] = {zeroDutyRatio,};
	static uint16_t tickIndex = 0;

	if(htim->Instance == TIM1)
	{
		for(uint8_t i = 0; i <4 ; i ++)
		{
			if(zeroFlag[i] == 1)
			{
				*pPwmCcr[i] = zeroDutyRatio - 3;
			}
			else
			{
				if(runWaveBuffer[i][waveIndex[i]] >= 1)
				*pPwmCcr[i] = curruntDutyRatio[i];
			}
		}


		if(tickIndex < maxIndex - 1)
		{
			tickIndex++;
		}
		else
		{
			tickIndex = 0;
		}

		for(uint8_t i = 0; i <4 ; i ++)
		{
			uint8_t amplitudePercentage = DFGRegister[START_ADDR + (CH_SECT * (runWaveBuffer[i][waveIndex[i]]-1)) + ATT];
			uint16_t frequency = DFGRegister[START_ADDR + (CH_SECT * (runWaveBuffer[i][waveIndex[i]]-1)) + FEQ];
			uint8_t phaseShift = DFGRegister[START_ADDR + (CH_SECT * (runWaveBuffer[i][waveIndex[i]]-1)) + PHASE];

			uint16_t ampShift = (uint16_t)zeroDutyRatio - ((uint16_t)amplitudePercentage * AMPLITUDE_INIT / 100 * 100) / 100; //(100 - 60) * zeroDutyRatio / 100;
			curruntIndex[i] = (uint8_t)(((uint32_t)tickIndex * waveIndexNo * frequency / maxIndex) + (255 * phaseShift / 360)) % waveIndexNo;
			curruntDutyRatio[i] = (uint8_t)((float)waveform[curruntIndex[i]] * amplitudePercentage / 100 * AMPLITUDE_INIT / 100 + ampShift);

		}


		if(tickIndex % 312 == 0)
		{
			DFG_Update();
		}

	 }

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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

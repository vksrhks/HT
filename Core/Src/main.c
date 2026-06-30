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
TIM_HandleTypeDef htim16;

osThreadId defaultTaskHandle;
osThreadId myTimerTaskHandle;
/* USER CODE BEGIN PV */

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
static void MX_TIM16_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */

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
static void MX_TIM16_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */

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
static void MX_TIM16_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
void Detect_CAP(uint8_t Mode);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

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

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
char aTxBuffer[TXBUFFERSIZE] = "\r\n=========================================\r\n"
        " Heating Driver           by HANSL v3.3 \r\n"
		"                            29  SEP  2025 \r\n"
		   "=========================================\r\n";;
char aRxBuffer[RXBUFFERSIZE];
__IO      uint32_t* pPwmCcr[4];



uint16_t DFGRegister[REGISTER_NUM];
uint64_t DFGRegister64[REGISTER64_NUM];

/* Flag */
uint8_t runFlag = 1 ;
uint8_t toggleFlag = 0;
uint8_t interruptFlag = 0;
uint8_t zeroFlag[4] = {0};
uint8_t BTNinterruptFlag = 0;
DFG_STATUS DFGSTATUS = MODE_PASSIVE;
HT_STATE htState = STATE_BOOT_MEASURE;

/* extern */
extern uint16_t cdcCnt;
extern uint16_t mutiDownSize;
extern uint8_t mutiDownFlag;

/* flash */
uint32_t Address = 0, PAGEError = 0;
static FLASH_EraseInitTypeDef EraseInitStruct;


/* SENSOR */
uint32_t detectValue = 0;
uint32_t dectectDeltaValue = 0;
uint8_t InitStateFlag = 1; // 부팅 시 최초 1회 계측 시작
uint16_t InitTimeCnt = 0;

/* Heater */
uint8_t toggleSw = 0;
uint16_t heater_cnt1 = 0;
uint16_t heater_cnt2 = 0;

uint8_t preDelayFlag = 0;
uint16_t delayFlag = 0;
float deltaAvg = 0;

/* TimerTask & State Machine Timers */
uint16_t DelayCnt = 0;
uint16_t preDelayCnt = 0;
uint32_t intervalCnt = 0;
uint32_t errWaitCnt = 0;
uint32_t capSum = 0;
uint16_t capCount = 0;
uint16_t deltaHighCnt = 0;
uint8_t heatTrigger = 0;


uint8_t comp_triggered = 0;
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
  MX_TIM16_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(1000);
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
  /* add threads, ... */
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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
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

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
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
  hcomp1.Init.InputMinus = COMP_INPUT_MINUS_3_4VREFINT;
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
  htim2.Init.Period = 254;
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
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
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
  * @brief TIM16 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM16_Init(void)
{

  /* USER CODE BEGIN TIM16_Init 0 */

  /* USER CODE END TIM16_Init 0 */

  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM16_Init 1 */

  /* USER CODE END TIM16_Init 1 */
  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 339-1;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 1000-1;
  htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim16.Init.RepetitionCounter = 0;
  htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 100;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim16, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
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
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim16, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM16_Init 2 */

  /* USER CODE END TIM16_Init 2 */
  HAL_TIM_MspPostInit(&htim16);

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
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin|MUX_ADDR0_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, MAX258_EN_Pin|RLY_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : MUX_ADDR1_Pin MUX_ADDR0_Pin */
  GPIO_InitStruct.Pin = MUX_ADDR1_Pin|MUX_ADDR0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BTN_Pin */
  GPIO_InitStruct.Pin = BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : MAX258_EN_Pin RLY_Pin */
  GPIO_InitStruct.Pin = MAX258_EN_Pin|RLY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 7, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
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
	  Show_Instruction();
	  //DFG_RegistersPrint();
	  //HAL_TIM_Base_Start_IT(&htim8);

	  HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin|MUX_ADDR0_Pin, GPIO_PIN_SET);
	  //HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin|MUX_ADDR0_Pin, GPIO_PIN_RESET);

	  //	  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_8B_R, 0xA0); // ta
	  //
	  //	  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);

	  HAL_COMP_Start(&hcomp1);

	  //HAL_TIM_Base_Start_IT(&htim8);
	  HAL_TIM_Base_Start(&htim3);

	  HAL_TIM_OC_Start(&htim4, TIM_CHANNEL_2);
	  HAL_TIM_Base_Start_IT(&htim4);
	  htim16.Instance->CCR1 = DFGRegister[HEAT_PWR1];
	  htim2.Instance->CCR1 = 150;
	  htim2.Instance->CCR3 = 0;
	  htim2.Instance->CCR4 = 150;

//	  LED_ONOFF(LED_R, LED_OFF);
//	  LED_ONOFF(LED_G, LED_ON);
//	  LED_ONOFF(LED_O, LED_OFF);


}
/* ====================================================
 * 히터 구동 전용 함수 (START / STOP)
 * ==================================================== */
void Heater_START(uint8_t power)
{
	if(power > 30) power = 30; // 최대 파워 안전 제한
	
	htim16.Instance->CCR1 = power * 33;
	HAL_GPIO_WritePin(GPIOB, RLY_Pin, GPIO_PIN_SET);
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
	HAL_TIM_Base_Start_IT(&htim16);
}

void Heater_STOP(void)
{
	HAL_TIM_Base_Stop_IT(&htim16);
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
	HAL_GPIO_WritePin(GPIOB, RLY_Pin, GPIO_PIN_RESET);
}

void Heater_RUN()
{
	DFGRegister[DEBUG_MODE] = 0;
	sprintf(aTxBuffer,"Current1:%dmA Time1:%dsec\nCurrent2:%dmA Time2:%dsec", DFGRegister[HEAT_PWR1],DFGRegister[HEAT_TIME1],
			DFGRegister[HEAT_PWR2],DFGRegister[HEAT_TIME2]);

	UART_SET();
	preDelayFlag = 1; // TimerTask의 Active 모드 분기에서 딜레이 카운트 시작

}

void Reset_All_Timers(void)
{
	toggleSw = 0;
	preDelayFlag = 0;
	heater_cnt1 = 0;
	heater_cnt2 = 0;
	intervalCnt = 0;
	errWaitCnt = 0;
	DelayCnt = 0;
	htState = STATE_NORMAL_IDLE;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_PIN)
{
	if(GPIO_PIN == BTN_Pin)
	{
		if(BTNinterruptFlag == 0)
		{
			BTNinterruptFlag = 1; // 버튼 처리 플래그 셋팅 후 바로 탈출
		}
	}
}
void Show_Instruction(void)
{
	CDC_Transmit_FS((uint8_t *)aTxBuffer,TXBUFFERSIZE);

	sprintf(aTxBuffer, "%s\nCheck Time. = %2d\n",aTxBuffer, DFGRegister[CHECK_TIME]);

	sprintf(aTxBuffer,"%s\n\nInitTime %d.%dsec", aTxBuffer, DFGRegister[INIT_TIME]/10, DFGRegister[INIT_TIME]%10);

	sprintf(aTxBuffer,"%s\n\nDelayTime %dsec", aTxBuffer, DFGRegister[DELAY_TIME]);



//	sprintf(aTxBuffer,"%s\nCurrent1:%dmA Time1:%d.%dsec\nCurrent2:%dmA Time2:%d.%dsec", aTxBuffer, DFGRegister[HEAT_PWR1],DFGRegister[HEAT_TIME1]/10, DFGRegister[HEAT_TIME1]%10,
//				DFGRegister[HEAT_PWR2],DFGRegister[HEAT_TIME2]/10, DFGRegister[HEAT_TIME2]%10);

	UART_SET();
}


void UART_SET(void)
{

	uint16_t stringLength;

	sprintf(aTxBuffer, "%s\r\n", aTxBuffer);

	stringLength = strlen(aTxBuffer);

	CDC_Transmit_FS((uint8_t *)aTxBuffer,stringLength);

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
	for(uint8_t i = 0; i < 25 ; i ++)
	{
		for(uint8_t j = 1 ; j < 5 ;j++)
		{
			DFGRegister64[i] = (DFGRegister64[i] << 16) | DFGRegister[(1 + i) * 4 - j];
		}
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, ADDR_FLASH_PAGE_60 + (i * 8), DFGRegister64[i]);
	}



	HAL_FLASH_Lock();
}

void DFG_FlashLoad(void)
{
	for(uint8_t i = 0 ; i < 100; i ++)
	{
		DFGRegister[i]= *(uint16_t *)(ADDR_FLASH_PAGE_60 + (i*2));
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

						DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);

					}
				}
			}



			DFG_FlashSave();
			DFG_RegistersPrint();
			mutiDownFlag = 0;
		}



		else if(aRxBuffer[0] == 'R' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'G' && aRxBuffer[3] == 'W')// aRxBuffer[2] == 'T')
		{
			temp_8[0] = aRxBuffer[4] - 0x30;
			temp_8[1] = aRxBuffer[5] - 0x30;

			DFG_ADDR = ConvertBytesToInt(temp_8, 2);
			//if(DFG_ADDR > CHANNEL_SIZE || DFG_ADDR <= BASE_ADDR || DFG_ADDR == INIT_ADDR)
			if(DFG_ADDR > CHANNEL_SIZE || DFG_ADDR == INIT_ADDR)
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
				DFGRegister[DFG_ADDR] = ConvertBytesToInt(temp_8 , 4);
				if(DFG_ADDR != RUN_ADDR)
				{
					//while (HAL_I2C_Mem_Write(&hi2c1, 0xA0, BASE_ADDR+DFG_ADDR * 2, I2C_MEMADD_SIZE_8BIT, (uint8_t *)&DFGRegister[DFG_ADDR], 2, 10)!=HAL_OK);
					if(DFG_ADDR == DELTA_VALUE)
					{
						sprintf(aTxBuffer, "Sensitive Value %d", DFGRegister[DFG_ADDR]);
					}
					else if(DFG_ADDR == DEBUG_MODE)
					{
						sprintf(aTxBuffer, "Debug Mode Value %d", DFGRegister[DFG_ADDR]);
					}
					else if(DFG_ADDR == CHECK_TIME)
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


		else if(aRxBuffer[0] == 'R' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'G' && aRxBuffer[3] == 'R')
		{
			DFG_RegistersPrint();
		}

		else
		{
			sprintf(aTxBuffer, "Wrong Command");

			UART_SET();
		}

		//Detect_CAP();

		if(DFGRegister[INIT_CMD_ADDR] == 1)
		{
			DFGRegister[INIT_CMD_ADDR] = 0;
			InitStateFlag = 1;
			InitTimeCnt = 0;
			sprintf(aTxBuffer, "START INIT MEASUREMENT\n");
			UART_SET();
		}

		if(DFGRegister[HEATER_CMD_ADDR] == 1)
		{
			DFGRegister[HEATER_CMD_ADDR] = 0;
			Heater_RUN();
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
	sprintf(aTxBuffer, "\nCheck Time. = %2d\n", DFGRegister[CHECK_TIME]);

	sprintf(aTxBuffer,"%s\n\nInitTime %d.%dsec", aTxBuffer, DFGRegister[INIT_TIME]/10, DFGRegister[INIT_TIME]%10);

	sprintf(aTxBuffer,"%s\n\nDelayTime %dsec", aTxBuffer, DFGRegister[DELAY_TIME]);




	sprintf(aTxBuffer,"%s\nCurrent1:%dmA Time1:%dsec\nCurrent2:%dmA Time2:%dsec", aTxBuffer, DFGRegister[HEAT_PWR1],DFGRegister[HEAT_TIME1],
				DFGRegister[HEAT_PWR2],DFGRegister[HEAT_TIME2]);

	UART_SET();

}

/* COMP Trigger Callback for Capacitance Measurement */
uint32_t cutoff(uint16_t arr[], uint8_t num);
void HAL_COMP_TriggerCallback(COMP_HandleTypeDef *hcomp)
{
	static uint16_t capSum[50] = {0};
	static uint8_t  capCnt = 0;
	static uint32_t capAvg = 0;

	if(comp_triggered == 0)
	{
		comp_triggered = 1; // 자물쇠 잠금


		if(capCnt < 20)
		{
			uint16_t temp = (uint16_t)htim3.Instance->CNT;
			capSum[capCnt] = temp;
			capCnt++;
		}
		else
		{
			capAvg = (uint32_t)cutoff(capSum , 20);
			detectValue = capAvg;

			if(detectValue < DFGRegister[AVG_CAP])
			{
				dectectDeltaValue = 0;
			}
			else
			{
				dectectDeltaValue = detectValue - DFGRegister[AVG_CAP] ;
			}

			memset(&capSum,0,sizeof(capSum));
			capCnt = 0;
		}
	}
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
	//Heater_RUN();
	
	// LED PWM 채널 초기 활성화 (타이머 베이스 구동용)
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);

	static uint16_t cdctimerCnt = 0;
	static uint16_t btnPressCnt = 0;
	static uint8_t isLongPressed = 0;



  /* Infinite loop */
  for(;;)
  {
	// 1. 통신 타임아웃 처리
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

	// 2. 구형 인터럽트 틱 처리 (유지)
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

	// 2-1. BTN 버튼 Long Press / Short Press 처리
	if(BTNinterruptFlag == 1)
	{
		// 버튼이 계속 눌려있는지 확인 (Active Low 가정)
		if(HAL_GPIO_ReadPin(BTN_GPIO_Port, BTN_Pin) == GPIO_PIN_RESET)
		{
			btnPressCnt++;

			// 5초 (50 * 100ms) 도달 확인
			if(btnPressCnt >= 50 && isLongPressed == 0)
			{
				isLongPressed = 1;

				// 모드 토글 (패시브 <-> 액티브)
				if(DFGRegister[OP_MODE] == MODE_ACTIVE) {
					DFGRegister[OP_MODE] = MODE_PASSIVE;
				} else {
					DFGRegister[OP_MODE] = MODE_ACTIVE;
				}

				// 가동 중인 하드웨어 정지 및 모든 상태 변수 깔끔하게 리셋!
				Heater_STOP();
				Reset_All_Timers();
			}
		}
		else
		{
			// 손을 뗐을 때 (Short Press 확인)
			if(btnPressCnt > 0 && btnPressCnt < 50 && isLongPressed == 0)
			{
				if(DFGRegister[OP_MODE] == MODE_ACTIVE)
				{
					if(toggleSw == 0) {
						Heater_RUN(); // 가동 시작 (프리딜레이 진입)
					} else {
						Heater_STOP(); // 가동 취소
						toggleSw = 0;
					}
				}
			}

			// 상태 초기화 및 인터럽트 대기
			btnPressCnt = 0;
			isLongPressed = 0;
			BTNinterruptFlag = 0;
		}
	}
	// 3. LED 브리딩(숨쉬기) 점멸용 변수 갱신 (50 ~ 250 범위로 자연스럽게)
	static uint8_t fadeDir = 1;
	static uint16_t fadeVal = 50;

	if(fadeDir == 1) {
		fadeVal += 25;
		if(fadeVal >= 250) fadeDir = 0;
	} else {
		fadeVal -= 25;
		if(fadeVal <= 50) fadeDir = 1;
	}

	uint8_t r_val = 0, g_val = 0, o_val = 0;

	// Orange LED (모드 표시)
	if(DFGRegister[OP_MODE] == MODE_ACTIVE) {
		o_val = fadeVal; // 수동 모드면 주황색 숨쉬기
	} else {
		o_val = 0;       // 자동 모드면 꺼짐
	}

	// Red & Green LED 제어
	if(DFGRegister[OP_MODE] == MODE_ACTIVE) {
		if(toggleSw > 0) {
			r_val = fadeVal; // 가열 중 빨간색 숨쉬기
			g_val = 255;
		} else {
			r_val = 255;
			g_val = fadeVal; // 대기 중 초록색 숨쉬기
		}
	}
	else
	{
		// 톱니파(Sawtooth) 형태의 점멸: 점점 밝아졌다가 탁! 꺼지는 효과
		static uint16_t sawtoothVal = 250;
		sawtoothVal += 25;
		if (sawtoothVal > 250) sawtoothVal = 0; // 최대치 도달 시 0으로 뚝 떨어짐

		switch(htState)
		{
			case STATE_CALIBRATION:
			case STATE_BOOT_MEASURE:
				g_val = sawtoothVal; // 측정 중 점점 밝아지다 꺼지는 초록색 점멸
				r_val = sawtoothVal;
				o_val = sawtoothVal;
				break;
			case STATE_MALFUNCTION:
				            // 고장 시 점점 밝아지다 꺼지는 빨간색 점멸
				g_val = 255; // 측정 중 점점 밝아지다 꺼지는 초록색 점멸
				r_val = fadeVal;
				o_val = 255;
				break;
			case STATE_NORMAL_IDLE:
				g_val = sawtoothVal; // 정상 대기 중 초록색 숨쉬기
				r_val = 255;
				o_val = 255;
				break;
			case STATE_DETECT:
				g_val = 255; // 정상 대기 중 초록색 숨쉬기
				r_val = 255;
				o_val = sawtoothVal;
				break;
			case STATE_HEAT_1ST:
			case STATE_HEAT_2ND:
				g_val = sawtoothVal; // 측정 중 점점 밝아지다 꺼지는 초록색 점멸
				r_val = sawtoothVal;
				o_val = 255;
				break;
			case STATE_DELAY_WAIT:
				// 쿨다운 시 교차 점멸
				if(HAL_GetTick() % 1000 < 500) { r_val = 255; g_val = 0; }
				else                           { r_val = 0;   g_val = 255; }
				break;
		}
	}

	// PWM 듀티비 직접 적용
	// (PWM_Stop을 호출하면 핀이 공중에 뜨면서(Floating) 미세하게 불빛이 새어나올 수 있으므로,
	//  타이머를 계속 살려둔 채로 듀티비를 0으로 줘서 0V로 강하게 끌어내리는 것이 완벽한 OFF 방식입니다.)
	htim2.Instance->CCR1 = r_val;
	htim2.Instance->CCR3 = g_val;
	htim2.Instance->CCR4 = o_val;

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
  /* (전역으로 승격된 타이머/상태 변수들 사용) */

  /* Infinite loop */
  for(;;)
  {
	// ====================================================
	// 패시브 모드 (히터 상태 머신 및 완전 순환 시퀀스)
	// ====================================================
	if(DFGRegister[OP_MODE] == MODE_PASSIVE)
	{
		// 캘리브레이션 강제 진입 처리 (PC명령 발생 시)
		if(DFGRegister[INIT_CMD_ADDR] >= 1 && htState != STATE_CALIBRATION)
		{
			// 고장 모드, 에러 체크 모드, 히터 가동 중에는 캘리브레이션 거부!
			if(htState == STATE_MALFUNCTION ||
			   htState == STATE_BOOT_MEASURE ||
			   htState == STATE_HEAT_1ST ||
			   htState == STATE_HEAT_2ND)
			{
				DFGRegister[INIT_CMD_ADDR] = 0; // 명령 무효화
				sprintf(aTxBuffer, "CALIBRATION REJECTED: BUSY OR ERROR (STATE: %d)\r\n", htState);
				UART_SET();
			}
			else
			{
				// 허용되는 상태(STATE_NORMAL_IDLE, STATE_DELAY_WAIT)일 때만 진입
				htState = STATE_CALIBRATION;
				capSum = 0;
				capCount = 0;
				InitTimeCnt = 0;
			}
		}

		switch(htState)
		{
			case STATE_CALIBRATION: // 영점 캘리브레이션 모드 (기준값 갱신 전용)
				capSum += detectValue;
				capCount++;
				InitTimeCnt++;

				if(InitTimeCnt >= (DFGRegister[INIT_TIME] * 10))
				{
					uint16_t avgCap = (capCount > 0) ? (capSum / capCount) : 0;

					DFGRegister[AVG_CAP] = avgCap; // 영점 강제 갱신
					DFG_FlashSave();

					DFGRegister[INIT_CMD_ADDR] = 0; // 명령 클리어 (다시 안 들어오게)

					htState = STATE_NORMAL_IDLE;
					intervalCnt = 0;
					deltaHighCnt = 0;
					heatTrigger = 0;

					sprintf(aTxBuffer, "CALIBRATION SUCCESS: AVG_CAP = %d\r\n", DFGRegister[AVG_CAP]);
					UART_SET();

					capSum = 0;
					capCount = 0;
					InitTimeCnt = 0;
				}
				break;

			case STATE_BOOT_MEASURE:// 에러 체크 모드 (순수 안전 검사)
				capSum += detectValue;
				capCount++;
				InitTimeCnt++;

				// INIT_TIME 도달 시 양불 판정 (100ms 틱)
				if(InitTimeCnt >= (DFGRegister[INIT_TIME] * 10))
				{
					uint16_t avgCap = (capCount > 0) ? (capSum / capCount) : 0;

					// THR_CAP이 0보다 크면서, 측정 평균값이 그보다 작을 때만 불량!
					// (즉, THR_CAP이 0이면 무조건 양품으로 통과)
					if(DFGRegister[THR_CAP] > 0 && avgCap < DFGRegister[THR_CAP])
					{
						htState = STATE_MALFUNCTION; // 불량
						sprintf(aTxBuffer, "CAP ABNORMAL (AVG: %d)\r\n", avgCap);
						UART_SET();
					}
					else
					{
						// 양품일 경우 기준값 갱신 없이 메인 감지로 바로 통과
						htState = STATE_NORMAL_IDLE;
						intervalCnt = 0;    // 인터벌 타이머 초기화
						deltaHighCnt = 0;   // 델타 카운터 초기화
						heatTrigger = 0;

						sprintf(aTxBuffer, "ERROR CHECK PASS (AVG: %d)\r\n", avgCap);
						UART_SET();
					}

					// 다음 측정을 위해 누적 변수 초기화
					capSum = 0;
					capCount = 0;
					InitTimeCnt = 0;
				}
				break;

			case STATE_NORMAL_IDLE: // 메인 감지 기능
			case STATE_DETECT:
				// 1. 델타 감지 (CHECK_TIME 적용)
				uint16_t currentDelta = 0;
				// 현재 값이 기준값보다 클 때만 델타로 인정 (작으면 무조건 0으로 무시)
				if (detectValue > DFGRegister[AVG_CAP])
				{
					currentDelta = detectValue - DFGRegister[AVG_CAP];
				}
				else
				{
					currentDelta = 0;
				}

				if (currentDelta >= DFGRegister[DELTA_VALUE])
				{
					deltaHighCnt++;
					htState = STATE_DETECT;
					if(deltaHighCnt >= (DFGRegister[CHECK_TIME] * 10)) // 유지 시간 충족 시
					{
						heatTrigger = 2; // 가열 원인: TRIGGER_DELTA
						htState = STATE_HEAT_1ST;
						heater_cnt1 = 0;
						deltaHighCnt = 0;
						Heater_START(DFGRegister[HEAT_PWR1]);
						break; // 델타 감지로 진입했으므로 인터벌 체크 생략
					}
				}
				else
				{
					htState = STATE_NORMAL_IDLE;
					deltaHighCnt = 0; // 조건 미달 시 카운터 즉시 리셋
				}

				// 2. 인터벌 가동 감지
				intervalCnt++;
				if (intervalCnt >= (DFGRegister[INTERVAL_TIME] * 600)) // 분 단위 (1분 = 600틱)
				{
					heatTrigger = 1; // 가열 원인: TRIGGER_INTERVAL
					htState = STATE_HEAT_1ST;
					heater_cnt1 = 0;
					intervalCnt = 0;
					Heater_START(DFGRegister[HEAT_PWR1]);
				}
				break;

			case STATE_HEAT_1ST: // 1차 가동
				heater_cnt1++;
				if (heater_cnt1 >= (DFGRegister[HEAT_TIME1] * 10))
				{
					if (DFGRegister[HEAT_PWR2] > 0 && DFGRegister[HEAT_TIME2] > 0)
					{
						htState = STATE_HEAT_2ND;
						heater_cnt2 = 0;
						Heater_START(DFGRegister[HEAT_PWR2]);
					}
					else
					{
						htState = STATE_DELAY_WAIT;
						DelayCnt = 0;
						Heater_STOP();
					}
				}
				break;

			case STATE_HEAT_2ND: // 2차 가동
				heater_cnt2++;
				if (heater_cnt2 >= (DFGRegister[HEAT_TIME2] * 10))
				{
					htState = STATE_DELAY_WAIT;
					DelayCnt = 0;
					Heater_STOP();
				}
				break;

			case STATE_DELAY_WAIT: // 딜레이(쿨다운) 타임
				DelayCnt++;
				if (DelayCnt >= (DFGRegister[DELAY_TIME] * 10))
				{
					DelayCnt = 0;

					// ★ 가열 원인에 따른 복귀 지점 분기 처리
					if (heatTrigger == 1) // TRIGGER_INTERVAL 이었던 경우
					{
						htState = STATE_BOOT_MEASURE; // 에러 체크 모드로 복귀 (새 기준점 갱신)
						capSum = 0;
						capCount = 0;
						InitTimeCnt = 0;
					}
					else // TRIGGER_DELTA 이었던 경우
					{
						htState = STATE_NORMAL_IDLE; // 메인 감지로 즉시 복귀
						deltaHighCnt = 0;
						intervalCnt = 0; // 감지 가동을 했으므로 인터벌 타이머는 0부터 다시 시작
					}
				}
				break;

			case STATE_MALFUNCTION: // 에러/고장 상태
				errWaitCnt++;
				Heater_STOP();

				// 지정된 에러 휴식 시간 뒤 재측정을 위해 에러 체크 모드로 복귀
				if (errWaitCnt >= (DFGRegister[ERR_INTERVAL_TIME] * 36000)) // 시간 단위 (1시간 = 36000틱)
				{
					errWaitCnt = 0;
					htState = STATE_BOOT_MEASURE;
					capSum = 0;
					capCount = 0;
					InitTimeCnt = 0;
				}
				break;
		}
	}
	// ====================================================
	// 액티브 모드 (수동 제어 릴레이/PWM 조작)
	// ====================================================
	else if(DFGRegister[OP_MODE] == MODE_ACTIVE)
	{
		if(toggleSw == 1) // 1차 가열 중
		{
			heater_cnt1++;
			if(heater_cnt1 >= (DFGRegister[HEAT_TIME1] * 10))
			{
				heater_cnt1 = 0;

				// 2차 가열 조건이 설정되어 있으면 2차로 진입
				if (DFGRegister[HEAT_PWR2] > 0 && DFGRegister[HEAT_TIME2] > 0)
				{
					toggleSw = 2;
					heater_cnt2 = 0;
					Heater_START(DFGRegister[HEAT_PWR2]);
				}
				else
				{
					DFGRegister[HEATER_CMD_ADDR] = 0;
					Heater_STOP();
					toggleSw = 0;
				}
			}
		}
		else if(toggleSw == 2) // 2차 가열 중
		{
			heater_cnt2++;
			if(heater_cnt2 >= (DFGRegister[HEAT_TIME2] * 10))
			{
				heater_cnt2 = 0;
				DFGRegister[HEATER_CMD_ADDR] = 0;
				Heater_STOP();
				toggleSw = 0;
			}
		}

		if(preDelayFlag > 0 && toggleSw == 0)
		{
			preDelayCnt++;
			if(preDelayCnt >= (DFGRegister[PRE_DELAY_TIME] * 10))
			{
				Heater_START(DFGRegister[HEAT_PWR1]);
				toggleSw = 1;
				heater_cnt1 = 0; // 혹시 모를 쓰레기값 방지
				preDelayCnt = 0;
				preDelayFlag = 0;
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
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
  else if (htim->Instance == TIM4) {
      htim3.Instance->CNT = 0;
      comp_triggered = 0;
  }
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

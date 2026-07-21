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


/* USER CODE BEGIN PFP */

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
static void MX_TIM16_Init(void);
void StartDefaultTask(void const * argument);
void TimerTask(void const * argument);

/* USER CODE BEGIN PFP */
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
char aTxBuffer[TXBUFFERSIZE] = {0};
char aRxBuffer[RXBUFFERSIZE];
__IO      uint32_t* pPwmCcr[4];



uint16_t DFGRegister[REGISTER_NUM];
uint64_t DFGRegister64[REGISTER64_NUM];

/* Flag */
uint8_t toggleFlag = 0; // (Keep toggleFlag to avoid breaking CDC_ReceiveCallBack structure)
uint8_t BTNinterruptFlag = 0;
HT_STATE htState = STATE_BOOT_MEASURE;

/* extern */
extern uint16_t cdcCnt;
extern uint16_t mutiDownSize;
extern uint8_t mutiDownFlag;

/* flash */
uint32_t PAGEError = 0;
static FLASH_EraseInitTypeDef EraseInitStruct;


/* SENSOR */
uint32_t detectValue = 0;
uint16_t InitTimeCnt = 0;

/* Heater */
uint8_t toggleSw = 0;
uint16_t heater_cnt1 = 0;
uint16_t heater_cnt2 = 0;

uint32_t currentDelta = 0;

uint8_t preDelayFlag = 0;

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
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_DISABLE;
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

	  HAL_GPIO_WritePin(GPIOA, MUX_ADDR0_Pin, GPIO_PIN_RESET); // Start with CH0

	  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_8B_R, 0xA0); // ta

	  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);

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
void Set_TRI_Pin(uint8_t is_operating) {
	// Active Mode(1)일 경우 무조건 LOW (RESET) 유지
	if (DFGRegister[OP_MODE] == 1) {
		HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin, GPIO_PIN_RESET);
		return;
	}

	// MUX_ADDR1_Pin은 현재 하드웨어 사정상 TRI 핀으로 임시 사용 중입니다.
	if (DFGRegister[TRI_EDGE] == 0) {
		// 0: 동작 시 SET (Rising Edge), 대기 시 RESET
		if (is_operating)
			HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin, GPIO_PIN_SET);
		else
			HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin, GPIO_PIN_RESET);
	} else {
		// 1: 동작 시 RESET (Falling Edge), 대기 시 SET
		if (is_operating)
			HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin, GPIO_PIN_RESET);
		else
			HAL_GPIO_WritePin(GPIOA, MUX_ADDR1_Pin, GPIO_PIN_SET);
	}
}

void Heater_START(uint8_t power)
{
	if(power > 30) power = 30; // 최대 파워 안전 제한
	
	Set_TRI_Pin(1); // TRI 핀 동작 상태로 설정 (임시 MUX_ADDR1_Pin)
	htim16.Instance->CCR1 = power * 33;
	HAL_GPIO_WritePin(GPIOB, RLY_Pin, GPIO_PIN_SET);
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
	HAL_TIM_Base_Start_IT(&htim16);
}

void Heater_STOP(void)
{
	Set_TRI_Pin(0); // TRI 핀 대기 상태로 설정 (임시 MUX_ADDR1_Pin)
	HAL_TIM_Base_Stop_IT(&htim16);
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
	HAL_GPIO_WritePin(GPIOB, RLY_Pin, GPIO_PIN_RESET);
}

void Heater_RUN()
{
	// [추가] 이미 가열 중이거나 시작 대기 중이면 새 명령 무시 (명령어 연타로 인한 무한 가열 버그 방지)
	if(toggleSw != 0 || preDelayFlag != 0) {
		sprintf(aTxBuffer, "ALREADY HEATING\r\n");
		UART_SET();
		return;
	}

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
	preDelayCnt = 0;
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
	sprintf(aTxBuffer, 
		"\r\n=========================================\r\n"
		" Heating Driver           by HANSL v3.4 \r\n"
		"                            20  JUL  2026 \r\n"
		"=========================================\r\n"
		"--- [ Current Settings ] ---\r\n"
		"[10] INIT_TIME        : %d sec\r\n"
		"[11] AVG_CAP          : %d\r\n"
		"[12] THR_CAP          : %d\r\n"
		"[13] ERR_INTERVAL_TIME: %d Hour(s)\r\n"
		"[14] CHECK_TIME       : %d (0.1s)\r\n"
		"[15] DELTA_VALUE      : %d\r\n"
		"[16] INTERVAL_TIME    : %d Min(s)\r\n"
		"[17] DELAY_TIME       : %d sec\r\n"
		"[18] HEAT_PWR1        : %d mA\r\n"
		"[19] HEAT_TIME1       : %d sec\r\n"
		"[20] HEAT_PWR2        : %d mA\r\n"
		"[21] HEAT_TIME2       : %d sec\r\n"
		"[22] DEBUG_MODE       : %d (0:OFF, 1:ON)\r\n"
		"[23] INIT_CMD_ADDR    : %d (1: Start AVG_CAP Measurement)\r\n"
		"[24] OP_MODE          : %d (0:Passive, 1:Active)\r\n"
		"[25] HEATER_CMD_ADDR  : %d (1: Instant Heater RUN)\r\n"
		"[26] PRE_DELAY_TIME   : %d sec\r\n"
		"[27] TRI_EDGE         : %d (0:Rising Edge, 1:Falling Edge)\r\n"
		"----------------------------\r\n",
		DFGRegister[INIT_TIME],
		DFGRegister[AVG_CAP],
		DFGRegister[THR_CAP],
		DFGRegister[ERR_INTERVAL_TIME],
		DFGRegister[CHECK_TIME],
		DFGRegister[DELTA_VALUE],
		DFGRegister[INTERVAL_TIME],
		DFGRegister[DELAY_TIME],
		DFGRegister[HEAT_PWR1],
		DFGRegister[HEAT_TIME1],
		DFGRegister[HEAT_PWR2],
		DFGRegister[HEAT_TIME2],
		DFGRegister[DEBUG_MODE],
		DFGRegister[INIT_CMD_ADDR],
		DFGRegister[OP_MODE],
		DFGRegister[HEATER_CMD_ADDR],
		DFGRegister[PRE_DELAY_TIME],
		DFGRegister[TRI_EDGE]
	);
	UART_SET();
}


void UART_SET(void)
{
	uint16_t stringLength;
	// sprintf(aTxBuffer, "%s\r\n", aTxBuffer); // 메모리 오버랩(버퍼 깨짐)을 유발하는 치명적 버그이므로 삭제!
	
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


uint8_t Parse_REGW_Command(uint8_t* pBuf) {
	uint8_t temp_8[5] = {0};
	uint8_t addr;
	
	temp_8[0] = pBuf[4] - 0x30;
	temp_8[1] = pBuf[5] - 0x30;
	addr = ConvertBytesToInt(temp_8, 2);
	
	if(addr <= CHANNEL_SIZE && addr != INIT_ADDR && addr != RUN_ADDR) {
		for(uint8_t j = 0; j < 4; j++) {
			temp_8[j] = pBuf[6 + j] - 0x30;
		}
		DFGRegister[addr] = ConvertBytesToInt(temp_8, 4);
	}
	return addr;
}

void Print_Updated_Register(uint8_t addr) {
	switch(addr) {
		case INIT_TIME: sprintf(aTxBuffer, "[10] INIT_TIME        : %d sec\r\n", DFGRegister[INIT_TIME]); break;
		case AVG_CAP:   sprintf(aTxBuffer, "[11] AVG_CAP          : %d\r\n", (int)DFGRegister[AVG_CAP]); break;
		case THR_CAP:   sprintf(aTxBuffer, "[12] THR_CAP          : %d\r\n", (int)DFGRegister[THR_CAP]); break;
		case ERR_INTERVAL_TIME: sprintf(aTxBuffer, "[13] ERR_INTERVAL_TIME: %d Hour(s)\r\n", (int)DFGRegister[ERR_INTERVAL_TIME]); break;
		case CHECK_TIME: sprintf(aTxBuffer, "[14] CHECK_TIME       : %d (0.1s)\r\n", (int)DFGRegister[CHECK_TIME]); break;
		case DELTA_VALUE: sprintf(aTxBuffer, "[15] DELTA_VALUE      : %d\r\n", (int)DFGRegister[DELTA_VALUE]); break;
		case INTERVAL_TIME: sprintf(aTxBuffer, "[16] INTERVAL_TIME    : %d Min(s)\r\n", (int)DFGRegister[INTERVAL_TIME]); break;
		case DELAY_TIME: sprintf(aTxBuffer, "[17] DELAY_TIME       : %d sec\r\n", (int)DFGRegister[DELAY_TIME]); break;
		case HEAT_PWR1: sprintf(aTxBuffer, "[18] HEAT_PWR1        : %d mA\r\n", (int)DFGRegister[HEAT_PWR1]); break;
		case HEAT_TIME1: sprintf(aTxBuffer, "[19] HEAT_TIME1       : %d sec\r\n", (int)DFGRegister[HEAT_TIME1]); break;
		case HEAT_PWR2: sprintf(aTxBuffer, "[20] HEAT_PWR2        : %d mA\r\n", (int)DFGRegister[HEAT_PWR2]); break;
		case HEAT_TIME2: sprintf(aTxBuffer, "[21] HEAT_TIME2       : %d sec\r\n", (int)DFGRegister[HEAT_TIME2]); break;
		case DEBUG_MODE: sprintf(aTxBuffer, "[22] DEBUG_MODE       : %d (0:OFF, 1:ON)\r\n", (int)DFGRegister[DEBUG_MODE]); break;
		case INIT_CMD_ADDR: sprintf(aTxBuffer, "[23] INIT_CMD_ADDR    : %d (1: Start AVG_CAP Measurement)\r\n", (int)DFGRegister[INIT_CMD_ADDR]); break;
		case OP_MODE: sprintf(aTxBuffer, "[24] OP_MODE          : %d (0:Passive, 1:Active)\r\n", (int)DFGRegister[OP_MODE]); break;
		case HEATER_CMD_ADDR: sprintf(aTxBuffer, "[25] HEATER_CMD_ADDR  : %d (1: Instant Heater RUN)\r\n", (int)DFGRegister[HEATER_CMD_ADDR]); break;
		case PRE_DELAY_TIME: sprintf(aTxBuffer, "[26] PRE_DELAY_TIME   : %d sec\r\n", (int)DFGRegister[PRE_DELAY_TIME]); break;
		case TRI_EDGE: sprintf(aTxBuffer, "[27] TRI_EDGE         : %d (0:Rising Edge, 1:Falling Edge)\r\n", (int)DFGRegister[TRI_EDGE]); break;
		default: sprintf(aTxBuffer, "Saved Register [%d] : %d\r\n", addr, (int)DFGRegister[addr]); break;
	}
	UART_SET();
}

void Execute_Trigger_Commands(uint8_t DFG_ADDR) {
	if(DFG_ADDR == INIT_CMD_ADDR && DFGRegister[INIT_CMD_ADDR] == 1) {
		// DFGRegister[INIT_CMD_ADDR] = 0; // 통신에서 끄지 않고 TimerTask에서 처리하도록 삭제
		InitTimeCnt = 0;
		sprintf(aTxBuffer, "START INIT MEASUREMENT\n");
		UART_SET();
	}
	if(DFG_ADDR == HEATER_CMD_ADDR) {
		if(DFGRegister[HEATER_CMD_ADDR] == 1) {
			DFGRegister[HEATER_CMD_ADDR] = 0; // 가동 직후 명령 클리어
			Heater_RUN();
		} else if(DFGRegister[HEATER_CMD_ADDR] == 0) {
			Heater_STOP();
			toggleSw = 0;
			preDelayFlag = 0; // 딜레이 대기 중이었다면 함께 취소
		}
	}
	if(DFG_ADDR == OP_MODE) {
		if(DFGRegister[OP_MODE] == 1) {
			sprintf(aTxBuffer, "Changed to ACTIVE Mode\r\n");
		} else {
			sprintf(aTxBuffer, "Changed to PASSIVE Mode\r\n");
		}
		UART_SET();
	}

	// 파라미터(TRI_EDGE 혹은 OP_MODE) 변경 즉시 물리적 핀 상태 갱신
	if(DFG_ADDR == TRI_EDGE || DFG_ADDR == OP_MODE) {
		// RLY_Pin 상태를 확인하여 히터 동작 여부를 판단
		if(HAL_GPIO_ReadPin(GPIOB, RLY_Pin) == GPIO_PIN_SET) {
			Set_TRI_Pin(1); // 가동 상태로 핀 리프레시
		} else {
			Set_TRI_Pin(0); // 대기 상태로 핀 리프레시
		}
	}
}

void CDC_ReceiveCallBack(uint8_t buf[], uint32_t len)
{
	if(toggleFlag == 0)
	{
		memset(aTxBuffer, 0, TXBUFFERSIZE);

		if(mutiDownFlag == 1)
		{
			// [수정] 줄바꿈(CRLF, LF) 등 포맷 차이에 구애받지 않도록 유동적으로 REGW 패턴을 찾음
			for(uint16_t i = 0 ; i < len - 9 ; i++)
			{
				if(aRxBuffer[i+0] == 'R' && aRxBuffer[i+1] == 'E' && aRxBuffer[i+2] == 'G' && aRxBuffer[i+3] == 'W')
				{
					Parse_REGW_Command(&aRxBuffer[i]);
				}
			}
			DFG_FlashSave();
			DFG_RegistersPrint();
			mutiDownFlag = 0;
		}
		else if(aRxBuffer[0] == 'R' && aRxBuffer[1] == 'E' && aRxBuffer[2] == 'G' && aRxBuffer[3] == 'W')
		{
			// [수정] 명령어 길이 검증: "REGW180030" (REGW(4) + 주소(2) + 데이터(4) = 최소 10글자) 확인
			if(len < 10)
			{
				sprintf(aTxBuffer, "Wrong Command\n");
				UART_SET();
			}
			else
			{
				uint8_t temp_8[2];
			temp_8[0] = aRxBuffer[4] - 0x30;
			temp_8[1] = aRxBuffer[5] - 0x30;
			uint8_t check_addr = ConvertBytesToInt(temp_8, 2);

			if(check_addr > CHANNEL_SIZE || check_addr == INIT_ADDR)
			{
				if(check_addr == RUN_ADDR)
				{
					DFGRegister[RUN_ADDR] = 1;
				}
				else
				{
					sprintf(aTxBuffer, "CH %d does not exist", check_addr);
					UART_SET();
				}
			}
			else
			{
				uint8_t addr = Parse_REGW_Command(aRxBuffer);
				if(addr != RUN_ADDR)
				{
					Print_Updated_Register(addr);
					Execute_Trigger_Commands(addr);
				}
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
	}
	else
	{
		sprintf(aTxBuffer, "already Wave Start");
		UART_SET();
	}
}
void DFG_RegistersPrint(void)
{
	sprintf(aTxBuffer, 
		"\r\n--- [ Current Settings ] ---\r\n"
		"[10] INIT_TIME        : %d sec\r\n"
		"[11] AVG_CAP          : %d\r\n"
		"[12] THR_CAP          : %d\r\n"
		"[13] ERR_INTERVAL_TIME: %d Hour(s)\r\n"
		"[14] CHECK_TIME       : %d (0.1s)\r\n"
		"[15] DELTA_VALUE      : %d\r\n"
		"[16] INTERVAL_TIME    : %d Min(s)\r\n"
		"[17] DELAY_TIME       : %d sec\r\n"
		"[18] HEAT_PWR1        : %d mA\r\n"
		"[19] HEAT_TIME1       : %d sec\r\n"
		"[20] HEAT_PWR2        : %d mA\r\n"
		"[21] HEAT_TIME2       : %d sec\r\n"
		"[22] DEBUG_MODE       : %d (0:OFF, 1:ON)\r\n"
		"[23] INIT_CMD_ADDR    : %d (1: Start AVG_CAP Measurement)\r\n"
		"[24] OP_MODE          : %d (0:Passive, 1:Active)\r\n"
		"[25] HEATER_CMD_ADDR  : %d (1: Instant Heater RUN)\r\n"
		"[26] PRE_DELAY_TIME   : %d sec\r\n"
		"[27] TRI_EDGE         : %d (0:Rising Edge, 1:Falling Edge)\r\n"
		"----------------------------\r\n",
		DFGRegister[INIT_TIME],
		DFGRegister[AVG_CAP],
		DFGRegister[THR_CAP],
		DFGRegister[ERR_INTERVAL_TIME],
		DFGRegister[CHECK_TIME],
		DFGRegister[DELTA_VALUE],
		DFGRegister[INTERVAL_TIME],
		DFGRegister[DELAY_TIME],
		DFGRegister[HEAT_PWR1],
		DFGRegister[HEAT_TIME1],
		DFGRegister[HEAT_PWR2],
		DFGRegister[HEAT_TIME2],
		DFGRegister[DEBUG_MODE],
		DFGRegister[INIT_CMD_ADDR],
		DFGRegister[OP_MODE],
		DFGRegister[HEATER_CMD_ADDR],
		DFGRegister[PRE_DELAY_TIME],
		DFGRegister[TRI_EDGE]
	);
	UART_SET();
}

/* COMP Trigger Callback for Capacitance Measurement */
uint32_t cutoff(uint16_t arr[], uint8_t num);
void HAL_COMP_TriggerCallback(COMP_HandleTypeDef *hcomp)
{
	static uint16_t capSum[50] = {0};
	static uint8_t  capCnt = 0;
	static uint32_t capAvg = 0;
	
	// 2채널 처리를 위한 변수
	static uint8_t  current_mux_channel = 0; // 0: CH0, 1: CH1
	static uint32_t ch0_val = 0;
	static uint32_t ch1_val = 0;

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
			
			if (current_mux_channel == 0)
			{
				// 채널0 완료
				ch0_val = capAvg;
				current_mux_channel = 1;
				HAL_GPIO_WritePin(GPIOA, MUX_ADDR0_Pin, GPIO_PIN_SET); // CH1로 변경
			}
			else
			{
				// 채널1 완료
				ch1_val = capAvg;
				current_mux_channel = 0;
				HAL_GPIO_WritePin(GPIOA, MUX_ADDR0_Pin, GPIO_PIN_RESET); // CH0으로 복귀
				
				// 2채널 측정 완료 시 평균값 산출 및 델타 계산
				detectValue = (ch0_val + ch1_val) / 2;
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
	cal = sum / (num - (cut * 2));
	return cal;
}
/* USER CODE END 4 */

extern uint8_t terminal_connected_flag;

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
	Set_TRI_Pin(0); // TRI 핀 대기 상태 초기화 (임시 MUX_ADDR1_Pin)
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
	// [추가] 터미널 프로그램 연결 감지 시 환영 메시지 출력
	if(terminal_connected_flag == 1)
	{
		terminal_connected_flag = 0;
		Show_Instruction();
	}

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
					// 가열 중이거나 딜레이 대기 중이면 취소, 둘 다 아니면 시작
					if(toggleSw == 0 && preDelayFlag == 0) {
						Heater_RUN(); // 가동 시작 (프리딜레이 진입)
					} else {
						Heater_STOP(); // 가동 취소
						toggleSw = 0;
						preDelayFlag = 0; // 딜레이도 완벽 취소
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
				r_val = 0;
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
			case STATE_PRE_DELAY:
			case STATE_HEAT_1ST:
			case STATE_HEAT_2ND:
				g_val = sawtoothVal; // 측정 중 점점 밝아지다 꺼지는 초록색 점멸
				r_val = sawtoothVal;
				o_val = 255;
				break;
			case STATE_DELAY_WAIT:
				// 쿨다운 시 교차 점멸
				o_val = 255;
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

		// [추가] 디버그 모드가 켜져있다면 1초(10루프)마다 출력
		if(DFGRegister[DEBUG_MODE] == 1) {
			static uint8_t debugPrintCnt = 0;
			debugPrintCnt++;
			if(debugPrintCnt >= 10) { 
				debugPrintCnt = 0;
				sprintf(aTxBuffer, "[DEBUG] DetectValue: %d, AVG_CAP: %d, Delta: %d\r\n", 
						(int)detectValue, (int)DFGRegister[AVG_CAP], (int)currentDelta);
				UART_SET();
			}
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
				DFGRegister[INIT_CMD_ADDR] = 0; // 1회 진입 직후 바로 명령 무효화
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
				// 전역 변수 currentDelta 재사용 (지역변수 선언 삭제)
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
					if(deltaHighCnt >= (DFGRegister[CHECK_TIME])) // 유지 시간 충족 시
					{
						heatTrigger = 2; // 가열 원인: TRIGGER_DELTA
						deltaHighCnt = 0;
						if (DFGRegister[PRE_DELAY_TIME] > 0)
						{
							htState = STATE_PRE_DELAY;
							preDelayCnt = 0;
						}
						else
						{
							htState = STATE_HEAT_1ST;
							heater_cnt1 = 0;
							Heater_START(DFGRegister[HEAT_PWR1]);
						}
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
					intervalCnt = 0;
					if (DFGRegister[PRE_DELAY_TIME] > 0)
					{
						htState = STATE_PRE_DELAY;
						preDelayCnt = 0;
					}
					else
					{
						htState = STATE_HEAT_1ST;
						heater_cnt1 = 0;
						Heater_START(DFGRegister[HEAT_PWR1]);
					}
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

			case STATE_PRE_DELAY: // 가열 전 프리딜레이
				preDelayCnt++;
				if (preDelayCnt >= (DFGRegister[PRE_DELAY_TIME] * 10))
				{
					htState = STATE_HEAT_1ST;
					heater_cnt1 = 0;
					Heater_START(DFGRegister[HEAT_PWR1]);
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

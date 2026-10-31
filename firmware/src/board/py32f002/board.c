/**************************************************************************************************
 * @file    board.c
 * @author  Janis Zaharans
 * @brief   Board specific initializations.
 **************************************************************************************************/

/* > Includes *************************************************************************************/
#include "board.h"
#include "button.h"

/* > Definitions **********************************************************************************/
#define BUZZER_TIM_PRESCALER   (24)    // 24MHz / 24 = 1MHz
#define BUZZER_TIM_PERIOD      (1000)  // 1MHz / 1000 = 1kHz

#define LED_TIM_PRESCALER   (24)    // 24MHz / 24 = 1MHz
#define LED_TIM_PERIOD      (50)    // 1MHz / 50 = 20kHz

#define BTN_EXTI_ENABLED    (0)

/* > External Function Declarations ***************************************************************/
void Error_Handler(void);

/* > Local Function Declarations ******************************************************************/
static void _initSystemClock(void);
static void _initBuzzerTim(void);
static void _initBuzzerPwm(void);

static void _buzzerInit(void);
static void _btnInit(void);
static void _initLeds(void);

/* > Constants *************************************************************************************/
static const io_t kBtnIo[BTN_COUNT] = {
  [RED]    = { .port = RED_BTN_PORT,     .pin = RED_BTN_PIN },
  [GREEN]  = { .port = GREEN_BTN_PORT,   .pin = GREEN_BTN_PIN },
  [YELLOW] = { .port = YELLOW_BTN_PORT,  .pin = YELLOW_BTN_PIN },
  [BLUE]   = { .port = BLUE_BTN_PORT,    .pin = BLUE_BTN_PIN },
};

static const io_t kLedIo[LED_COUNT] = {
  [RED]    = { .port = RED_LED_PORT,     .pin = RED_LED_PIN },
  [GREEN]  = { .port = GREEN_LED_PORT,   .pin = GREEN_LED_PIN },
  [YELLOW] = { .port = YELLOW_LED_PORT,  .pin = YELLOW_LED_PIN },
  [BLUE]   = { .port = BLUE_LED_PORT,    .pin = BLUE_LED_PIN },
};

/* > Local Variables *******************************************************************************/
static TIM_HandleTypeDef s_hTim;

static button_t s_btns[BTN_COUNT];


static void _initOptionBytes(void) {
  if ((FLASH->OPTR & FLASH_OPTR_NRST_MODE) == 0) {
    FLASH_OBProgramInitTypeDef ob = {0};
    HAL_FLASH_Unlock();
    HAL_FLASH_OB_Unlock();
    ob.OptionType = OPTIONBYTE_USER;
    ob.USERType   = OB_USER_SWD_NRST_MODE;
    ob.USERConfig = OB_SWD_PB6_GPIO_PC0;
    HAL_FLASH_OBProgram(&ob);
    HAL_FLASH_OB_Launch();   // OBL reset, doesn't return
  }
}


/* > Function Definitions **************************************************************************/
void Board_init(void) {
  /* Reset of all peripherals, Initializes the Systick. */
  HAL_Init();

  // Need to disable NRST because I mixed up RESET pin - it is on PB7 not PA7.
  _initOptionBytes();

  /* System clock configuration */
  _initSystemClock();

  // Enable GPIO clocks
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  // Initialize Fan PWM
  _buzzerInit();

  // Initialize buttons & LEDs
  _btnInit();
  _initLeds();
}

void Board_deinit(void) {
}

void Board_sleep(void) {
  // HAL_SuspendTick();
  HAL_PWR_EnterSLEEPMode(PWR_SLEEPENTRY_WFI);
  // HAL_ResumeTick(); 
}

void Board_standby(void) {
  PWR_StopModeConfigTypeDef PwrStopModeConf = {0};

  HAL_SuspendTick();

  /* VCORE = 1.0V  when enter stop mode */
  PwrStopModeConf.FlashDelay            =  PWR_WAKEUP_FLASH_DELAY_5US;
  PwrStopModeConf.WakeUpHsiEnableTime   =  PWR_WAKEUP_HSIEN_AFTER_MR;
  PwrStopModeConf.SramRetentionVolt     =  PWR_SRAM_RETENTION_VOLT_CTRL_LDO;
  HAL_PWR_ConfigStopMode(&PwrStopModeConf);  
  
  /* Enter STOP mode */
  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
  
  /*Resume the SysTick interrupt*/
  HAL_ResumeTick();  
}




void Buzzer_beep(uint32_t freq) {
  uint32_t period = 1000000UL / freq;
  __HAL_TIM_SET_AUTORELOAD(&s_hTim, period);
  __HAL_TIM_SET_COMPARE(&s_hTim, BUZZER_TIM_CH, period / 2);
  if(HAL_TIM_PWM_Start(&s_hTim, BUZZER_TIM_CH) != HAL_OK) {
    Error_Handler();
  }
}

void Buzzer_stop(void) {
  if(HAL_TIM_PWM_Stop(&s_hTim, BUZZER_TIM_CH) != HAL_OK) {
    Error_Handler();
  }
}


void Led_setState(uint8_t led, bool state) {
  HAL_GPIO_WritePin(kLedIo[led].port, kLedIo[led].pin, state);
}

bool Key_isPress(uint8_t key) {
  return Button_isPress(&s_btns[key]);
}

bool Key_isRelease(uint8_t key) {
  return Button_isRelease(&s_btns[key]);
}

bool Key_getState(uint8_t key) {
  return ((kBtnIo[key].port->IDR & kBtnIo[key].pin) == 0);
}

void Key_flush(void) {
  for(uint32_t i=0; i<BTN_COUNT; i++) {
    s_btns[i].press = 0;
    s_btns[i].release = 0;
  }
}

void Key_process(void) {
  uint32_t t = HAL_GetTick();
  for(uint32_t i=0; i<BTN_COUNT; i++)
    Button_process(&s_btns[i], (kBtnIo[i].port->IDR & kBtnIo[i].pin) == 0, t);
}



/* > Local Function Definitions *******************************************************************/

/**
  * @brief  System clock configuration function
  * @param  None
  * @retval None
  */
 static void _initSystemClock(void)
 {
   RCC_OscInitTypeDef RCC_OscInitStruct = {0};
   RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
 
   /* Oscillator configuration */
   RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_LSE; /* Select oscillator HSE, HSI, LSI, LSE */
   RCC_OscInitStruct.HSIState = RCC_HSI_ON;                           /* Enable HSI */
   RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;                           /* HSI 1 frequency division */
   RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_24MHz;  /* Configure HSI clock 24MHz */
   RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS_DISABLE;               /* Close HSE bypass */
   RCC_OscInitStruct.LSIState = RCC_LSI_OFF;                          /* Close LSI */
   /*RCC_OscInitStruct.LSICalibrationValue = RCC_LSICALIBRATION_32768Hz;*/
   RCC_OscInitStruct.LSEState = RCC_LSE_OFF;                          /* Close LSE */
   /*RCC_OscInitStruct.LSEDriver = RCC_LSEDRIVE_MEDIUM;*/
   /* Configure oscillator */
   if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
   {
     Error_Handler();
   }
 
   /* Clock source configuration */
   RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1; /* Choose to configure clock HCLK, SYSCLK, PCLK1 */
   RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSISYS; /* Select HSISYS as the system clock */
   RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;        /* AHB clock 1 division */
   RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;         /* APB clock 1 division */
   /* Configure clock source */
   if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
   {
     Error_Handler();
   }
 }



/**
 * @brief  Fan Initialization
 * @param  None
 * @retval None
 */
static void _buzzerInit(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // Configure GPIO pin for TIM channel
  GPIO_InitStruct.Pin = BUZZER_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = BUZZER_GPIO_AF;
  HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);

  _initBuzzerTim();
  _initBuzzerPwm();
}



/**
  * @brief  TIM Initialization
  * @param  None
  * @retval None
  */
static void _initBuzzerTim(void) {
  // Enable TIM clock
  BUZZER_TIM_CLK_ENABLE();

  s_hTim.Instance = BUZZER_TIM;                                                  
  s_hTim.Init.Period = BUZZER_TIM_PERIOD - 1;
  s_hTim.Init.Prescaler = BUZZER_TIM_PRESCALER - 1;
  s_hTim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  s_hTim.Init.CounterMode = TIM_COUNTERMODE_UP;
  s_hTim.Init.RepetitionCounter = 1 - 1;
  s_hTim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if(HAL_TIM_Base_Init(&s_hTim) != HAL_OK) {
    Error_Handler();
  }
}

/**
  * @brief  PWM Initialization
  * @param  None
  * @retval None
  */
static void _initBuzzerPwm(void) {
  TIM_OC_InitTypeDef   sConfig;

  sConfig.OCMode = TIM_OCMODE_PWM1;
  sConfig.OCPolarity   = TIM_OCPOLARITY_HIGH;
  sConfig.OCFastMode   = TIM_OCFAST_DISABLE;
  sConfig.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
  sConfig.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  sConfig.OCIdleState  = TIM_OCIDLESTATE_RESET;
  sConfig.Pulse = 0;

/* Channel 1 configuration */
  if(HAL_TIM_PWM_ConfigChannel(&s_hTim, &sConfig, BUZZER_TIM_CH) != HAL_OK) {
    Error_Handler();
  }
}


static void _btnInit(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // Configure GPIO pin for Button
  for(uint8_t i = 0; i < BTN_COUNT; i++) {
    GPIO_InitStruct.Pin = kBtnIo[i].pin;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(kBtnIo[i].port, &GPIO_InitStruct);
  }

  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 0);
  
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);   
}


static void _initLeds(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // Configure GPIO pin for LED
  for(uint8_t i = 0; i < LED_COUNT; i++) {
    GPIO_InitStruct.Pin = kLedIo[i].pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(kLedIo[i].port, &GPIO_InitStruct);
  }
}



/* > Interrupt Callbacks **************************************************************************/

void EXTI0_1_IRQHandler(void) {
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
}

void EXTI4_15_IRQHandler(void) {
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}

// void HAL_SYSTICK_Callback(void) {
//   Key_process();
//   // uint32_t tNow = HAL_GetTick();
//   // Button_process(&s_btns[0], HAL_GPIO_ReadPin(BTN_PORT, BTN1_PIN) == GPIO_PIN_RESET, tNow);
//   // Button_process(&s_btns[1], HAL_GPIO_ReadPin(BTN_PORT, BTN2_PIN) == GPIO_PIN_RESET, tNow);
// }


/* > Interrupt Handlers ***************************************************************************/

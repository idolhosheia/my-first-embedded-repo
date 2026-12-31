/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Модуль 4.7. Blink + кнопка зі зміною періоду.
  *                   STM32F411CEU6 (Black Pill).
  *                   Бізнес-логіка (GPIO, кнопка, відлік часу) реалізована
  *                   прямим доступом до регістрів, без HAL.
  *                   HAL використовується лише в згенерованій ініціалізації
  *                   (HAL_Init, SystemClock_Config).
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
/* USER CODE END Includes */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* Світлодіод: PC14 -> резистор -> анод LED, катод -> GND (як на схемі).
   Якщо дріт підключений до PC13, змініть LED_PIN на 13U. */
#define LED_PORT        GPIOC
#define LED_PIN         14U

/* Кнопка KEY на платі: PA0, при натисканні замикає на GND */
#define BTN_PORT        GPIOA
#define BTN_PIN         0U

/* Таймер TIM2 рахує тіки по 10 мкс (100 тіків = 1 мс) */
#define TICKS_PER_MS    100U
#define SCAN_PERIOD_MS  20U       /* опитування кнопки, одночасно захист від брязкоту */

/* USER CODE END PD */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* Глобальні (не static), щоб їх можна було додати у Live Expressions під час налагодження */
static const uint32_t periods_ms[] = { 100U, 250U, 500U, 1000U, 2000U };
#define PERIODS_COUNT   (sizeof(periods_ms) / sizeof(periods_ms[0]))

uint32_t idx       = 0;       /* поточний індекс у periods_ms */
uint32_t period_ms = 100U;    /* поточний період перемикання світлодіода, мс */
uint32_t press_cnt = 0;       /* скільки разів натискали кнопку */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void gpio_init_regs(void);
static void timebase_init_regs(void);
static inline uint32_t ticks(void);
static inline void led_toggle(void);
static inline uint8_t button_pressed(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* ---- Робота з регістрами ------------------------------------------------- */

/* PC14 - вихід, PA0 - вхід з підтяжкою вгору.
   Змінюємо лише біти потрібних пінів (read-modify-write), щоб не зачепити
   PA13/PA14 (SWD), інакше відлагоджувач відключиться. */
static void gpio_init_regs(void)
{
    /* Тактування портів GPIOA і GPIOC */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
    (void)RCC->AHB1ENR;                 /* зчитування: гарантуємо, що тактування встигло ввімкнутись */

    /* Світлодіод вимкнено до налаштування виходу (BSRR: біти 16..31 скидають пін) */
    LED_PORT->BSRR = (1U << (LED_PIN + 16U));

    /* LED: MODER = 01 (вихід), OTYPER = 0 (push-pull), OSPEEDR = 00 (low), PUPDR = 00 */
    LED_PORT->MODER   = (LED_PORT->MODER  & ~(3U << (LED_PIN * 2U))) | (1U << (LED_PIN * 2U));
    LED_PORT->OTYPER &= ~(1U << LED_PIN);
    LED_PORT->OSPEEDR &= ~(3U << (LED_PIN * 2U));
    LED_PORT->PUPDR   &= ~(3U << (LED_PIN * 2U));

    /* Кнопка: MODER = 00 (вхід), PUPDR = 01 (pull-up) */
    BTN_PORT->MODER &= ~(3U << (BTN_PIN * 2U));
    BTN_PORT->PUPDR  = (BTN_PORT->PUPDR & ~(3U << (BTN_PIN * 2U))) | (1U << (BTN_PIN * 2U));
}

/* TIM2 (32-біт) працює як вільний лічильник з роздільністю 10 мкс.
   Такт TIM2 дорівнює HCLK, якщо дільник APB1 дорівнює 1 або 2
   (так налаштовано за замовчуванням). */
static void timebase_init_regs(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;

    TIM2->PSC = (SystemCoreClock / (1000U * TICKS_PER_MS)) - 1U;   /* 16 МГц -> 100 кГц */
    TIM2->ARR = 0xFFFFFFFFU;
    TIM2->EGR = TIM_EGR_UG;             /* примусово завантажити PSC */
    TIM2->CR1 |= TIM_CR1_CEN;           /* запуск */
}

static inline uint32_t ticks(void)
{
    return TIM2->CNT;
}

static inline void led_toggle(void)
{
    LED_PORT->ODR ^= (1U << LED_PIN);
}

/* Кнопка активна низьким рівнем: натиснута, якщо біт IDR = 0 */
static inline uint8_t button_pressed(void)
{
    return (BTN_PORT->IDR & (1U << BTN_PIN)) == 0U;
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
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* USER CODE BEGIN 2 */
  gpio_init_regs();
  timebase_init_regs();

  uint32_t last_toggle  = ticks();
  uint32_t last_scan    = ticks();
  uint8_t  prev_pressed = 0;

  period_ms = periods_ms[idx];
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint32_t now = ticks();

    /* Мигання: перемикаємо світлодіод, коли минув період.
       Віднімання uint32_t коректне і при переповненні лічильника. */
    if ((uint32_t)(now - last_toggle) >= (period_ms * TICKS_PER_MS))
    {
        last_toggle = now;
        led_toggle();
    }

    /* Кнопка: опитування кожні 20 мс. Реагуємо лише на перехід "відпущена -> натиснута" */
    if ((uint32_t)(now - last_scan) >= (SCAN_PERIOD_MS * TICKS_PER_MS))
    {
        last_scan = now;

        uint8_t pressed = button_pressed();
        if (pressed && !prev_pressed)
        {
            press_cnt++;
            idx = (idx + 1U) % PERIODS_COUNT;
            period_ms = periods_ms[idx];
            last_toggle = now;          /* новий період починається одразу */
        }
        prev_pressed = pressed;
    }
    /* USER CODE END 3 */
  }
}

/**
  * @brief System Clock Configuration (HSI 16 МГц, без PLL)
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

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */

  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

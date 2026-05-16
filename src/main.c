/* =============================================================================
 * main.c  -  NUCLEO-F103RB  FreeRTOS debug-friendly firmware
 *
 * Tasks
 *   LED   (PA5)  : toggles every 500 ms,  stack 128 words, priority 1
 *   UART  (PA2)  : prints every 1000 ms,  stack 256 words, priority 2
 *
 * Debug symbols available in GDB / GDB-MI:
 *   p ledTaskHandle          -> TCB pointer of LED task
 *   p uartTaskHandle         -> TCB pointer of UART task
 *   p ledTaskCounter         -> how many times LED has toggled
 *   p uartTaskCounter        -> how many periodic messages sent
 *   p systemBootCounter      -> 1 after prvSetupHardware(), before tasks
 *   info threads             -> OpenOCD FreeRTOS plugin lists all tasks
 * =========================================================================== */

/* --- Includes --------------------------------------------------------------- */
#include "stm32f1xx.h"
#include "ClockConfig.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <string.h>
#include <stdio.h>

/* --- Task configuration macros --------------------------------------------- */
/* Stack sizes in words (1 word = 4 bytes on Cortex-M3)                        */
#define LED_TASK_STACK_WORDS    128     /* 128 words = 512 bytes               */
#define UART_TASK_STACK_WORDS   256     /* 256 words = 1024 bytes              */

/* FreeRTOS task priorities (higher number = higher priority)                   */
#define LED_TASK_PRIORITY       1
#define UART_TASK_PRIORITY      2

/* Task periods in milliseconds                                                  */
#define LED_TASK_DELAY_MS       500
#define UART_TASK_DELAY_MS      1000

/* --- Global UART handle ---------------------------------------------------- */
/* Non-static: shared between prvSetupHardware() and vTaskUART()               */
UART_HandleTypeDef uart;

/* --- OpenOCD FreeRTOS RTOS plugin anchor symbol ---------------------------- */
/* Rules:
 *   volatile              -> prevents compiler folding to compile-time constant
 *   __attribute__((used)) -> prevents --gc-sections from stripping it
 *   global (non-static)   -> must appear as a global in the ELF .symtab
 * Without this symbol OpenOCD cannot locate pxReadyTasksLists[] and
 * 'info threads' returns nothing in GDB / GDB-MI mode.                        */
volatile const int __attribute__((used)) uxTopUsedPriority = configMAX_PRIORITIES - 1;

/* --- Global task handles --------------------------------------------------- */
/* Non-static so GDB can read the TCB pointer with:
 *   p ledTaskHandle
 *   p ((TCB_t *)ledTaskHandle)->uxPriority                                     */
TaskHandle_t ledTaskHandle  = NULL;
TaskHandle_t uartTaskHandle = NULL;

/* --- Debug counters -------------------------------------------------------- */
/* volatile so the compiler never optimises reads away in GDB watch expressions */
volatile uint32_t ledTaskCounter   = 0;   /* incremented every LED toggle      */
volatile uint32_t uartTaskCounter  = 0;   /* incremented every periodic message */
volatile uint32_t systemBootCounter = 0;  /* set to 1 in main(), before tasks  */

/* --- Forward declarations -------------------------------------------------- */
static void UART2_Print(const char *msg);
void prvSetupHardware(void);
void Error_Handler(void);

/* =============================================================================
 * UART2_Print
 * Blocking transmit helper.  Kept static (internal linkage) because only
 * this translation unit calls it; the global 'uart' handle is accessible
 * by GDB regardless.
 * =========================================================================== */
static void UART2_Print(const char *msg)
{
    HAL_UART_Transmit(&uart, (uint8_t *)msg, (uint16_t)strlen(msg), HAL_MAX_DELAY);
}

/* =============================================================================
 * vTaskLED
 * Toggles LD2 (PA5) every LED_TASK_DELAY_MS milliseconds.
 * Increments ledTaskCounter on every toggle so GDB can verify liveness:
 *   (gdb) p ledTaskCounter
 * =========================================================================== */
void vTaskLED(void *pvParameters)
{
    (void)pvParameters;

    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        ledTaskCounter++;
        vTaskDelay(pdMS_TO_TICKS(LED_TASK_DELAY_MS));
    }
}

/* =============================================================================
 * vTaskUART
 * 1. Sends a one-time boot banner immediately on first entry.
 * 2. Then sends a periodic status message every UART_TASK_DELAY_MS ms.
 * Increments uartTaskCounter on every periodic transmission.
 * =========================================================================== */
void vTaskUART(void *pvParameters)
{
    (void)pvParameters;

    char txbuf[64];

    /* One-time boot banner -------------------------------------------------- */
    UART2_Print("System Booted - NUCLEO-F103RB FreeRTOS\r\n");

    /* Periodic loop --------------------------------------------------------- */
    for (;;)
    {
        uartTaskCounter++;

        /* Build and send status line with running counter               */
        snprintf(txbuf, sizeof(txbuf), "UART task running [%lu]\r\n",
                 (unsigned long)uartTaskCounter);
        UART2_Print(txbuf);

        vTaskDelay(pdMS_TO_TICKS(UART_TASK_DELAY_MS));
    }
}

/* =============================================================================
 * prvSetupHardware
 * Initialises clocks, GPIO, and USART2.  Clock configuration unchanged.
 * =========================================================================== */
void prvSetupHardware(void)
{
    HAL_Init();

    /* Configure system clock to 64 MHz via HSI PLL */
    SystemClock_Config();

    /* Output SYSCLK on MCO pin (PA8) - optional scope/analyser debug aid */
    HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_SYSCLK, RCC_MCODIV_1);

    /* ---- Enable peripheral clocks ---- */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};

    /* PA5 - on-board green LED LD2 */
    gpio.Pin   = GPIO_PIN_5;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* PA2 - USART2 TX (alternate function push-pull) */
    gpio.Pin   = GPIO_PIN_2;
    gpio.Mode  = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* PA3 - USART2 RX (input floating) */
    gpio.Pin  = GPIO_PIN_3;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* ---- Configure USART2 at 115200-8N1 ---- */
    uart.Instance          = USART2;
    uart.Init.BaudRate     = 115200;
    uart.Init.WordLength   = UART_WORDLENGTH_8B;
    uart.Init.StopBits     = UART_STOPBITS_1;
    uart.Init.Parity       = UART_PARITY_NONE;
    uart.Init.Mode         = UART_MODE_TX_RX;
    uart.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    uart.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&uart);
}

/* =============================================================================
 * Error_Handler
 * Called when a critical initialisation step fails (e.g. xTaskCreate returns
 * errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY, or the scheduler returns unexpectedly).
 * Disables interrupts and spins so a debugger can inspect the call stack.
 * =========================================================================== */
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
        /* Execution must never reach here.
         * In GDB set a breakpoint here to catch failures:
         *   (gdb) break Error_Handler                                           */
    }
}

/* =============================================================================
 * main
 * =========================================================================== */
int main(void)
{
    /* Initialise clocks, GPIO and UART */
    prvSetupHardware();

    /* Mark that the system has booted successfully.
     * Readable in GDB before tasks start:
     *   (gdb) p systemBootCounter   -> should be 1                             */
    systemBootCounter++;

    /* ---- Create FreeRTOS tasks -------------------------------------------- */
    BaseType_t ledStatus = xTaskCreate(
        vTaskLED,               /* task function                                */
        "LED",                  /* task name (visible in 'info threads')        */
        LED_TASK_STACK_WORDS,   /* stack depth in words (128 w = 512 B)        */
        NULL,                   /* no task parameter                            */
        LED_TASK_PRIORITY,      /* priority 1                                   */
        &ledTaskHandle          /* store TCB handle for GDB inspection          */
    );

    BaseType_t uartStatus = xTaskCreate(
        vTaskUART,              /* task function                                */
        "UART",                 /* task name (visible in 'info threads')        */
        UART_TASK_STACK_WORDS,  /* stack depth in words (256 w = 1024 B)       */
        NULL,                   /* no task parameter                            */
        UART_TASK_PRIORITY,     /* priority 2                                   */
        &uartTaskHandle         /* store TCB handle for GDB inspection          */
    );

    if (ledStatus != pdPASS || uartStatus != pdPASS)
    {
        /* Heap exhausted or invalid parameter - should never happen at these   */
        /* stack sizes with configTOTAL_HEAP_SIZE = 15 KB.                      */
        Error_Handler();
    }

    /* ---- Start the FreeRTOS scheduler ------------------------------------- */
    /* vTaskStartScheduler() should never return.  If it does (heap too small  */
    /* to create the IDLE task) treat it as a fatal error.                      */
    vTaskStartScheduler();

    /* Should never reach here */
    Error_Handler();
    return 0;
}

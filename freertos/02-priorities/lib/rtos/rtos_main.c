/* ESP-IDF starts FreeRTOS before it calls app_main(). On an STM32 we do it here. */
#if defined(USE_HAL_DRIVER)

#include "rtos.h"

int main(void)
{
    app_main();
    vTaskStartScheduler(); /* starts the tasks and does not return */
}

#endif

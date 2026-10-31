/***************************************************************************************************
 * @file    : main.c
 * @brief   : Main program source file
 * @author  : Janis Zaharans
 * @date    : Oct 31, 2026
 **************************************************************************************************/

/* > Includes *************************************************************************************/
#include "main.h"
#include "board.h"
#include "game.h"


/* > Function Definitions *************************************************************************/

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  // Initialize Board
  Board_init();

  uint32_t start = HAL_GetTick();
  bool turnOn = false;
  while((Key_getState(0) || Key_getState(1) || Key_getState(2) || Key_getState(3)) && !turnOn) {
    if((HAL_GetTick() - start) > 1000) {
      turnOn = true;
    }
  }

  if(!turnOn) {
    Board_standby();
  }

  Buzzer_beep(1000);
  HAL_Delay(50);
  Buzzer_stop();

  Game_init();
    
  // Infinite loop
  while (1)
  {
    Game_task();
    Board_sleep();
  }
}



void HAL_SYSTICK_Callback(void) {
  Key_process();
}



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


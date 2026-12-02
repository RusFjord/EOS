/**
 * @file screen.h
 * @author Федор Ендовицкий (f.endovitskiy@ulteam8.ru)
 * @brief Работа с экраном в текстовом режиме
 * @version 0.1
 * @date 27-04-2020
 * 
 */
#ifndef SCREEN_H
#define SCREEN_H

#include "../include/types.h"

/** @fn screen_init()
* @brief Инициализация экрана
*/
extern void screen_init();

/** @fn clear_screen()
* @brief Очистка экрана
*/
extern void clear_screen();

/** @brief Вывод символа в текущую позицию экрана */
extern void putchar(char c);

/** @brief Запись символа с отложенным обновлением аппаратного курсора */
extern void screen_write_char(char c);

/** @brief Перемещение аппаратного курсора в текущую позицию вывода */
extern void screen_update_cursor(void);

/** @fn set_cursor(uint8 row, uint8 col)
* @brief Установка курсора
* @param row Строка курсора
* @param col Колонка курсора
*/
extern void set_cursor(uint8 row, uint8 col);

#endif // SCREEN_H

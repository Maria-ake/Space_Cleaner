#include "Input.h"

uint8_t Input::state = 0;

/// @brief Выполняет операцию побитового ИЛИ для сохранения нажатой кнопки.
/// @param key Конкретный бит (кнопка), который нужно установить.
void Input::SetKey(Input::KeyFlag key) { 
    state |= static_cast<uint8_t>(key); 
}

/// @brief Выполняет побитовое И с инверсией для очистки флага отпущенной кнопки.
/// @param key Конкретный бит (кнопка), который нужно сбросить.
void Input::ClearKey(Input::KeyFlag key) { 
    state &= ~static_cast<uint8_t>(key); 
}

/// @brief Проверяет наличие конкретного бита в переменной состояния с помощью побитового И.
/// @param key Флаг (кнопка) для проверки.
/// @return true, если кнопка зажата в данный момент.
bool Input::IsKeyDown(Input::KeyFlag key) { 
    return (state & static_cast<uint8_t>(key)) != 0; 
}
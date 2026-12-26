#pragma once
#include <cstdint>

class Input {
public:
    enum KeyFlag : uint8_t {
        NONE   = 0,
        UP     = 1 << 0,
        DOWN   = 1 << 1,
        LEFT   = 1 << 2,
        RIGHT  = 1 << 3,
        SHIFT  = 1 << 4,
        ENTER  = 1 << 5,
        ESCAPE = 1 << 6
    };

    static uint8_t state;

    /// @brief Устанавливает флаг нажатой клавиши в байте состояния
    /// @param key Флаг клавиши из перечисления KeyFlag.
    static void SetKey(KeyFlag key);

    /// @brief Сбрасывает флаг отпущенной клавиши в байте состояния
    /// @param key Флаг клавиши из перечисления KeyFlag.
    static void ClearKey(KeyFlag key);

    /// @brief Проверяет, установлена ли указанная клавиша.
    /// @param key Флаг клавиши для проверки
    /// @return true, если бит установлен, иначе false
    static bool IsKeyDown(KeyFlag key); 
};
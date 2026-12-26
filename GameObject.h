#pragma once
#include <cstdint>

class GameObject {
public:
    /// @brief Виртуальный деструктор по умолчанию
    virtual ~GameObject() = default;

    /// @brief Виртуальный метод, вызываемый каждый кадр для обработки логики
    virtual void Update() = 0; 

    /// @brief Виртуальный метод, вызываемый каждый кадр для отрисовки
    virtual void Draw() = 0;   
};
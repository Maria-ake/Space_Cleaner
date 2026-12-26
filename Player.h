#pragma once
#include "GameObject.h"

class Player : public GameObject {
private:
    float x, y;
    float base_speed;
    int size;
    int animTimer;
    int flameState; // 0 - стоп, 1 - обычный ход, 2 - ускорение (Shift)

public:
    /// @brief Конструктор объекта игрока. Задает начальные координаты и габариты.
    /// @param start_x Начальная координата по оси X.
    /// @param start_y Начальная координата по оси Y.
    Player(float start_x, float start_y);

    /// @brief Обновляет координаты игрока и таймер анимации каждый кадр.
    void Update() override;

    /// @brief Отрисовывает детализированный 16x16 пиксель-арт робота и пламя реактивных сопел.
    void Draw() override;

    /// @brief Устанавливает новую позицию игрока на экране.
    /// @param new_x Новая координата по оси X.
    /// @param new_y Новая координата по оси Y.
    void SetPosition(float new_x, float new_y);

    /// @brief Возвращает текущую координату X игрока.
    /// @return Координата X.
    float GetX() const;

    /// @brief Возвращает текущую координату Y игрока.
    /// @return Координата Y.
    float GetY() const;

    /// @brief Возвращает размер игрока для проверки столкновений.
    /// @return Размер стороны квадрата в пикселях.
    int GetSize() const;
};
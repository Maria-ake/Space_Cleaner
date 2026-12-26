#pragma once
#include "GameObject.h"
#include "Observer.h"

/// @brief Класс космического мусора с поддержкой нескольких процедурных пиксель-арт спрайтов.
class Debris : public GameObject, public Subject {
private:
    float x, y;
    int size;
    bool active;
    int spriteType; // 0 - спутник, 1 - топливная бочка, 2 - астероид

public:
    /// @brief Конструктор объекта космического мусора.
    /// @param start_x Координата появления по оси X.
    /// @param start_y Координата появления по оси Y.
    /// @param debris_size Размер объекта в пикселях (по умолчанию 36px для сетки 12x12).
    Debris(float start_x, float start_y, int debris_size = 36);

    /// @brief Обновляет состояние мусора каждый кадр.
    void Update() override;

    /// @brief Отрисовывает выбранный тип пиксельного спрайта 12x12 с мигающим маячком.
    void Draw() override;

    /// @brief Уничтожает мусор и оповещает наблюдателей о событии.
    void Collect();

    /// @brief Проверяет, активен ли еще объект мусора на сцене.
    /// @return true, если мусор еще не убран, иначе false.
    bool IsActive() const;

    /// @brief Возвращает координату X объекта
    /// @return Значение координаты X
    float GetX() const;

    /// @brief Возвращает координату Y объекта
    /// @return Значение координаты Y.
    float GetY() const;

    /// @brief Возвращает размер стороны объекта.
    /// @return Размер в пикселях
    int GetSize() const;
};
#pragma once
#include <vector>

/// @brief Типы игровых событий для паттерна Наблюдатель.
enum class GameEvent {
    DEBRIS_COLLECTED
};

/// @brief Интерфейс Наблюдателя (Observer), принимающего уведомления о событиях.
class IObserver {
public:
    /// @brief Виртуальный деструктор по умолчанию.
    virtual ~IObserver() = default;

    /// @brief Вызывается субъектом при наступлении игрового события.
    /// @param event Тип произошедшего события.
    virtual void OnNotify(GameEvent event) = 0;
};

/// @brief Базовый класс Субъекта (Subject), рассылающего уведомления наблюдателям.
class Subject {
private:
    std::vector<IObserver*> observers;

public:
    /// @brief Виртуальный деструктор по умолчанию.
    virtual ~Subject() = default;

    /// @brief Подписывает наблюдателя на получение уведомлений.
    /// @param observer Указатель на объект-наблюдатель.
    void AddObserver(IObserver* observer) {
        observers.push_back(observer);
    }

    /// @brief Оповещает всех подписанных наблюдателей о наступлении события.
    /// @param event Тип произошедшего события.
    void Notify(GameEvent event) {
        for (auto* obs : observers) {
            obs->OnNotify(event);
        }
    }
};
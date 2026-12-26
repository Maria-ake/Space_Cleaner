#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <vector>
#include "GameObject.h"
#include "Observer.h"
#include "Player.h"
#include "Debris.h"

/// @brief Состояния конечного автомата (стейт-машины) игры.
enum class GameState {
    MENU,
    PLAYING,
    LEVEL_TRANSITION,
    VICTORY
};

class Game : public IObserver {
private:
    const int WIDTH = 800;
    const int HEIGHT = 600;
    const float FPS = 60.0;
    const int MAX_LEVELS = 3;

    ALLEGRO_DISPLAY* display;
    ALLEGRO_TIMER* timer;
    ALLEGRO_EVENT_QUEUE* queue;
    ALLEGRO_FONT* font;

    bool running;
    bool redraw;
    GameState currentState;

    Player* player;
    std::vector<Debris*> debrisList;
    std::vector<GameObject*> objects;

    int currentLevel;
    int debrisRemaining;

    /// @brief Очищает память от объектов мусора предыдущего уровня.
    void ClearLevelDebris();

    /// @brief Загружает указанный уровень, сбрасывает позицию игрока и генерирует новый мусор.
    /// @param level Номер загружаемого уровня.
    void LoadLevel(int level);

    /// @brief Генерирует заданное количество космического мусора в случайных точках экрана.
    /// @param count Количество объектов мусора для создания.
    void SpawnDebris(int count);

    /// @brief Проверяет пересечение двух прямоугольных областей (AABB-коллизия).
    /// @param p Ссылка на объект игрока.
    /// @param d Ссылка на объект мусора.
    /// @return true, если объекты пересекаются, иначе false.
    bool IsColliding(const Player& p, const Debris& d) const;

    /// @brief Проверяет взаимодействия игрока со всеми активными объектами мусора на сцене.
    void CheckInteractions();

    /// @brief Обрабатывает ввод с клавиатуры и системные события.
    /// @param event Ссылка на событие Allegro для обработки.
    void ProcessInput(ALLEGRO_EVENT& event);

    /// @brief Обновляет основную логику игры каждый кадр.
    void Update();

    /// @brief Обрабатывает логику в зависимости от текущего состояния (стейт-машина).
    void HandleState();

    /// @brief Проверяет условие выхода из текущего состояния (нажатие Enter).
    /// @return true, если условие выхода выполнено, иначе false.
    bool IsExitCondition() const;

    /// @brief Отрисовывает графику и интерфейс на экране в зависимости от состояния.
    void Render();

public:
    /// @brief Конструктор класса Game. Инициализирует базовые параметры.
    Game();

    /// @brief Деструктор класса Game. Освобождает выделенную память и ресурсы.
    ~Game();

    /// @brief Инициализирует подсистемы Allegro, создает окно и игровые объекты.
    /// @return true в случае успеха, false при ошибке инициализации.
    bool Init();

    /// @brief Запускает главный игровой цикл (Game Loop).
    void Run();

    /// @brief Реализация метода наблюдателя: реагирует на сбор мусора и переключает уровни.
    /// @param event Тип произошедшего игрового события.
    void OnNotify(GameEvent event) override;
};
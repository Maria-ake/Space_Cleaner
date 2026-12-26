#include "Game.h"
#include "Input.h"
#include <allegro5/allegro_primitives.h>
#include <cstdlib>
#include <ctime>

/// @brief Конструктор класса Game. Инициализирует указатели и начальное состояние.
Game::Game() : display(nullptr), timer(nullptr), queue(nullptr), font(nullptr), 
               running(true), redraw(true), currentState(GameState::MENU),
               player(nullptr), currentLevel(1), debrisRemaining(0) {}

/// @brief Деструктор класса Game. Очищает память объектов и уничтожает ресурсы Allegro.
Game::~Game() {
    for (auto obj : objects) delete obj;
    if (font) al_destroy_font(font);
    if (display) al_destroy_display(display);
    if (timer) al_destroy_timer(timer);
    if (queue) al_destroy_event_queue(queue);
}

/// @brief Удаляет объекты мусора из динамической памяти и оставляет в списке объектов только игрока.
void Game::ClearLevelDebris() {
    for (auto* debris : debrisList) {
        delete debris;
    }
    debrisList.clear();
    objects.clear();

    if (player) {
        objects.push_back(player);
    }
}

/// @brief Генерирует мусор на сцене и подписывает Game как наблюдателя на каждый объект.
/// @param count Количество создаваемых объектов мусора.
void Game::SpawnDebris(int count) {
    debrisRemaining = count;
    for (int i = 0; i < count; ++i) {
        float rand_x = static_cast<float>(40 + rand() % (WIDTH - 80));
        float rand_y = static_cast<float>(40 + rand() % (HEIGHT - 80));

        Debris* debris = new Debris(rand_x, rand_y);
        debris->AddObserver(this);

        debrisList.push_back(debris);
        objects.push_back(debris);
    }
}

/// @brief Подготавливает сцену для нового уровня: центрирует игрока и спавнит мусор.
/// @param level Номер уровня (количество мусора увеличивается с каждым уровнем).
void Game::LoadLevel(int level) {
    ClearLevelDebris();
    player->SetPosition(WIDTH / 2.0f, HEIGHT / 2.0f);
    SpawnDebris(level * 5); // 1 уровень: 5 шт, 2 уровень: 10 шт, 3 уровень: 15 шт.
}

/// @brief Инициализирует ядро Allegro, окно, таймеры, игрока и первый уровень.
/// @return true, если инициализация прошла успешно.
bool Game::Init() {
    if (!al_init()) return false;
    al_install_keyboard();
    al_init_primitives_addon();
    al_init_font_addon();

    srand(static_cast<unsigned>(time(nullptr)));

    display = al_create_display(WIDTH, HEIGHT);
    timer = al_create_timer(1.0 / FPS);
    queue = al_create_event_queue();
    font = al_create_builtin_font();

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    player = new Player(WIDTH / 2.0f, HEIGHT / 2.0f);
    LoadLevel(currentLevel);

    return true;
}

/// @brief Проверяет AABB-пересечение координат игрока и мусора.
/// @param p Константная ссылка на игрока.
/// @param d Константная ссылка на объект мусора.
/// @return true, если хитбоксы объектов пересеклись.
bool Game::IsColliding(const Player& p, const Debris& d) const {
    return p.GetX() < d.GetX() + d.GetSize() &&
           p.GetX() + p.GetSize() > d.GetX() &&
           p.GetY() < d.GetY() + d.GetSize() &&
           p.GetY() + p.GetSize() > d.GetY();
}

/// @brief Обходит весь активный мусор и вызывает его уборку при столкновении с игроком.
void Game::CheckInteractions() {
    for (auto* debris : debrisList) {
        if (debris->IsActive() && IsColliding(*player, *debris)) {
            debris->Collect();
        }
    }
}

/// @brief Обработчик событий Наблюдателя. Уменьшает счетчик и переводит стейт-машину при очистке уровня.
/// @param event Пришедшее событие от субъекта.
void Game::OnNotify(GameEvent event) {
    if (event == GameEvent::DEBRIS_COLLECTED) {
        debrisRemaining--;
        if (debrisRemaining <= 0) {
            if (currentLevel < MAX_LEVELS) {
                currentState = GameState::LEVEL_TRANSITION;
            } else {
                currentState = GameState::VICTORY;
            }
        }
    }
}

/// @brief Обрабатывает системные события и нажатия клавиш, обновляя класс Input.
/// @param event Ссылка на объект события Allegro.
void Game::ProcessInput(ALLEGRO_EVENT& event) {
    if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
        running = false;
        return;
    }

    if (event.type == ALLEGRO_EVENT_KEY_DOWN || event.type == ALLEGRO_EVENT_KEY_UP) {
        bool isDown = (event.type == ALLEGRO_EVENT_KEY_DOWN);
        Input::KeyFlag flag = Input::NONE;

        switch (event.keyboard.keycode) {
            case ALLEGRO_KEY_UP:    flag = Input::UP; break;
            case ALLEGRO_KEY_DOWN:  flag = Input::DOWN; break;
            case ALLEGRO_KEY_LEFT:  flag = Input::LEFT; break;
            case ALLEGRO_KEY_RIGHT: flag = Input::RIGHT; break;
            case ALLEGRO_KEY_LSHIFT:
            case ALLEGRO_KEY_RSHIFT: flag = Input::SHIFT; break;
            case ALLEGRO_KEY_ENTER:  flag = Input::ENTER; break;
            case ALLEGRO_KEY_ESCAPE: flag = Input::ESCAPE; break;
        }

        if (isDown) Input::SetKey(flag);
        else Input::ClearKey(flag);
    }
}

/// @brief Проверяет условие для перехода между экранами состояний.
/// @return true, если нажат Enter.
bool Game::IsExitCondition() const {
    return Input::IsKeyDown(Input::ENTER);
}

/// @brief Обрабатывает переходы между экранами и обновление объектов в зависимости от состояния.
void Game::HandleState() {
    switch (currentState) {
        case GameState::MENU:
            if (IsExitCondition()) {
                Input::ClearKey(Input::ENTER);
                currentState = GameState::PLAYING;
            }
            break;

        case GameState::PLAYING:
            for (auto obj : objects) {     
                obj->Update();
            }
            CheckInteractions();
            break;

        case GameState::LEVEL_TRANSITION:
            if (IsExitCondition()) {
                Input::ClearKey(Input::ENTER);
                currentLevel++;
                LoadLevel(currentLevel);
                currentState = GameState::PLAYING;
            }
            break;

        case GameState::VICTORY:
            if (IsExitCondition()) {
                Input::ClearKey(Input::ENTER);
                currentLevel = 1;
                LoadLevel(currentLevel);
                currentState = GameState::PLAYING;
            }
            break;
    }
}

/// @brief Обновляет общую логику игры и делегирует работу стейт-машине.
void Game::Update() {
    if (Input::IsKeyDown(Input::ESCAPE)) running = false;
    HandleState();
}

/// @brief Очищает экран, рисует объекты, экраны переходов и игровой интерфейс.
void Game::Render() {
    al_clear_to_color(al_map_rgb(20, 20, 40));

    switch (currentState) {
        case GameState::MENU:
            al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "SPACE CLEANER: PRESS ENTER TO START (SHIFT TO BOOST)");
            break;

        case GameState::PLAYING:
            for (auto obj : objects) {
                obj->Draw();
            }
            al_draw_textf(font, al_map_rgb(255, 255, 255), 15, 15, ALLEGRO_ALIGN_LEFT, "LEVEL: %d / %d", currentLevel, MAX_LEVELS);
            al_draw_textf(font, al_map_rgb(0, 255, 255), 15, 30, ALLEGRO_ALIGN_LEFT, "DEBRIS REMAINING: %d", debrisRemaining);
            break;

        case GameState::LEVEL_TRANSITION:
            al_draw_textf(font, al_map_rgb(0, 255, 128), WIDTH / 2, HEIGHT / 2 - 15, ALLEGRO_ALIGN_CENTER, "SECTOR %d CLEARED!", currentLevel);
            al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2 + 15, ALLEGRO_ALIGN_CENTER, "PRESS ENTER FOR NEXT SECTOR");
            break;

        case GameState::VICTORY:
            al_draw_text(font, al_map_rgb(255, 215, 0), WIDTH / 2, HEIGHT / 2 - 15, ALLEGRO_ALIGN_CENTER, "ALL SPACE SECTORS CLEANED! MISSION ACCOMPLISHED!");
            al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2 + 15, ALLEGRO_ALIGN_CENTER, "PRESS ENTER TO PLAY AGAIN OR ESC TO EXIT");
            break;
    }

    al_flip_display();
}

/// @brief Основной игровой цикл, контролирующий частоту кадров и вызовы обновлений.
void Game::Run() {
    al_start_timer(timer);

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        ProcessInput(event);

        if (event.type == ALLEGRO_EVENT_TIMER) {
            Update();
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            Render();
            redraw = false;
        }
    }
}
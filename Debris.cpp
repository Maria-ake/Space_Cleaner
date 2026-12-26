#include "Debris.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <cstdlib>

/// @brief Конструктор мусора. Случайно выбирает один из 3 видов пиксель-арта
/// @param start_x Начальная координата X
/// @param start_y Начальная координата Y
/// @param debris_size Размер объекта
Debris::Debris(float start_x, float start_y, int debris_size)
    : x(start_x), y(start_y), size(debris_size), active(true) {
    spriteType = rand() % 3;
}

/// @brief Обновление логики мусора.
void Debris::Update() {
    if (!active) return;
}

/// @brief Отрисовывает 12x12 пиксельный спрайт (спутник, бочку или обломок) с анимацией маячка.
void Debris::Draw() {
    if (!active) return;

    // 3 разных спрайта 12x12:
    // 0: Сломанный спутник 
    // 1: Космическая бочка
    // 2: Обломок
    static const char* sprites[3][12] = {
        {
            "KKKK....KKKK",
            "KBBSK..KSBBK",
            "KSBBKKKKBBSK",
            "KBBSKMMKSBBK",
            "KKKKMRRMKKKK",
            "...KMRRMK...",
            "...KMDDMK...",
            "KKKKMDDMKKKK",
            "KBBSKDDKSBBK",
            "KSBBKKKKBBSK",
            "KBBSK..KSBBK",
            "KKKK....KKKK"
        },
        {
            "..KKKKKKKK..",
            ".KLLLLLLLLK.",
            ".KMMMMMMMMK.",
            ".KDDDDDDDDK.",
            ".KOOOOOOOOK.",
            ".KOORRRROOK.",
            ".KOOOOOOOOK.",
            ".KDDDDDDDDK.",
            ".KMMMMMMMMK.",
            ".KDDDDDDDDK.",
            ".KLLLLLLLLK.",
            "..KKKKKKKK.."
        },
        {
            "....KKKK....",
            "..KKMMMMKK..",
            ".KMMLLLLMMK.",
            "KMLMDDDDMMLK",
            "KMDDRRRRDDMK",
            "KMDRRRRRRDMK",
            "KMDDRRRRDDMK",
            "KMMMDDDDMMMK",
            ".KMMMMMMMMK.",
            "..KMDDDDMK..",
            "...KKKKKK...",
            "............"
        }
    };

    const int pixel = 3; // 12 * 3 = 36px
    bool blink = (static_cast<int>(al_get_time() * 5 + x) % 2) == 0;

    for (int r = 0; r < 12; ++r) {
        for (int c = 0; c < 12; ++c) {
            char ch = sprites[spriteType][r][c];
            if (ch == '.') continue;

            ALLEGRO_COLOR col;
            switch (ch) {
                case 'K': col = al_map_rgb(20, 25, 38); break;
                case 'L': col = al_map_rgb(205, 215, 230); break;
                case 'M': col = al_map_rgb(135, 145, 165); break;
                case 'D': col = al_map_rgb(85, 95, 115); break;
                case 'B': col = al_map_rgb(35, 100, 195); break;
                case 'S': col = al_map_rgb(85, 165, 245); break;
                case 'O': col = al_map_rgb(235, 115, 25); break;
                case 'R': col = blink ? al_map_rgb(255, 55, 55) : al_map_rgb(120, 20, 30); break;
                default:  col = al_map_rgb(255, 255, 255); break;
            }

            al_draw_filled_rectangle(
                x + c * pixel, y + r * pixel,
                x + (c + 1) * pixel, y + (r + 1) * pixel,
                col
            );
        }
    }
}

/// @brief Деактивирует объект мусора и отправляет событие DEBRIS_COLLECTED всем наблюдателям.
void Debris::Collect() {
    if (active) {
        active = false;
        Notify(GameEvent::DEBRIS_COLLECTED);
    }
}

/// @brief Проверяет активность объекта на сцене.
/// @return true, если мусор еще находится на экране.
bool Debris::IsActive() const { return active; }

/// @brief Получает текущую координату X.
/// @return Координата X.
float Debris::GetX() const { return x; }

/// @brief Получает текущую координату Y.
/// @return Координата Y.
float Debris::GetY() const { return y; }

/// @brief Получает размер объекта для расчета 
/// @return Размер объекта
int Debris::GetSize() const { return size; }
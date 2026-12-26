#include "Player.h"
#include "Input.h"
#include <allegro5/allegro_primitives.h>

/// @brief Конструктор объекта игрока. Размер 48x48 соответствует сетке 16x16 по 3 пикселя.
/// @param start_x Координата появления X.
/// @param start_y Координата появления Y.
Player::Player(float start_x, float start_y) 
    : x(start_x), y(start_y), base_speed(4.0f), size(48), animTimer(0), flameState(0) {}

/// @brief Обрабатывает перемещение со Shift и обновляет фазу анимации двигателей.
void Player::Update() {
    bool isBoost = Input::IsKeyDown(Input::SHIFT);
    float current_speed = isBoost ? (base_speed * 2.0f) : base_speed;
    bool moving = false;

    if (Input::IsKeyDown(Input::UP) && y > 0) { y -= current_speed; moving = true; }
    if (Input::IsKeyDown(Input::DOWN) && y < 600 - size) { y += current_speed; moving = true; }
    if (Input::IsKeyDown(Input::LEFT) && x > 0) { x -= current_speed; moving = true; }
    if (Input::IsKeyDown(Input::RIGHT) && x < 800 - size) { x += current_speed; moving = true; }

    animTimer++;
    if (moving) {
        flameState = isBoost ? 2 : 1;
    } else {
        flameState = 0;
    }
}

/// @brief Отрисовывает многоцветный пиксельный спрайт робота 16x16 и двухслойную анимацию сопел.
void Player::Draw() {
    // Символьная карта 16x16:
    // '.' - прозрачный фон
    // 'K' - темный контур, 'L' - светлый блик металла, 'M' - основной металл, 'D' - тень металла
    // 'C' - неоновая рамка экрана, 'V' - темный экран, 'E' - глаза, 'O' - оранжевые индикаторы, 'A' - маячок антенны
    static const char* sprite[16] = {
        ".......KK.......",
        ".......AA.......",
        "......KKKK......",
        "...KKKKKKKKKK...",
        "..KLLLLLLLLLLK..",
        ".KLCCCCCCCCCCLK.",
        ".KLCVVVVVVVVCLK.",
        "KKLCVEEVVEEVCLKK",
        "KMLCVEEVVEEVCLMK",
        "KMLCVVVVVVVVCLMK",
        ".KLCCCCCCCCCCLK.",
        ".KMMMMMMMMMMMMK.",
        ".KMDOMMMMMMODMK.",
        "..KDDDDDDDDDDK..",
        "..KKKK....KKKK..",
        "..KDDK....KDDK.."
    };

    const int pixel = 3; // 16 * 3 = 48px
    bool antennaBlink = ((animTimer / 15) % 2) == 0;

    for (int row = 0; row < 16; ++row) {
        for (int col = 0; col < 16; ++col) {
            char c = sprite[row][col];
            if (c == '.') continue;

            ALLEGRO_COLOR color;
            switch (c) {
                case 'K': color = al_map_rgb(20, 25, 38); break;
                case 'L': color = al_map_rgb(210, 225, 240); break;
                case 'M': color = al_map_rgb(140, 160, 185); break;
                case 'D': color = al_map_rgb(80, 95, 120); break;
                case 'C': color = al_map_rgb(0, 225, 255); break;
                case 'V': color = al_map_rgb(15, 38, 60); break;
                case 'E': color = al_map_rgb(185, 255, 255); break;
                case 'O': color = al_map_rgb(255, 130, 0); break;
                case 'A': color = antennaBlink ? al_map_rgb(0, 255, 180) : al_map_rgb(20, 90, 80); break;
                default:  color = al_map_rgb(255, 255, 255); break;
            }

            al_draw_filled_rectangle(
                x + col * pixel, y + row * pixel,
                x + (col + 1) * pixel, y + (row + 1) * pixel,
                color
            );
        }
    }

    // Двухслойная анимация реактивной струи из двух сопел
    if (flameState > 0) {
        int flicker = (animTimer / 3) % 3;
        int outerLen = (flameState == 2 ? 15 : 8) + flicker * 2;
        int innerLen = outerLen / 2;

        // При ускорении (Shift) пламя становится сине-голубым (плазма), при обычном ходе — огненным
        ALLEGRO_COLOR outerColor = (flameState == 2) ? al_map_rgb(0, 160, 255) : al_map_rgb(255, 90, 0);
        ALLEGRO_COLOR innerColor = (flameState == 2) ? al_map_rgb(220, 255, 255) : al_map_rgb(255, 230, 80);

        // Левое сопло
        al_draw_filled_rectangle(x + 3 * pixel, y + size, x + 5 * pixel, y + size + outerLen, outerColor);
        al_draw_filled_rectangle(x + 3 * pixel + 1, y + size, x + 5 * pixel - 1, y + size + innerLen, innerColor);

        // Правое сопло
        al_draw_filled_rectangle(x + 11 * pixel, y + size, x + 13 * pixel, y + size + outerLen, outerColor);
        al_draw_filled_rectangle(x + 11 * pixel + 1, y + size, x + 13 * pixel - 1, y + size + innerLen, innerColor);
    }
}

/// @brief Перемещает игрока в заданные координаты.
/// @param new_x Новая координата X.
/// @param new_y Новая координата Y.
void Player::SetPosition(float new_x, float new_y) { x = new_x; y = new_y; }

/// @brief Возвращает координату X левого верхнего угла игрока.
/// @return Координата X.
float Player::GetX() const { return x; }

/// @brief Возвращает координату Y левого верхнего угла игрока.
/// @return Координата Y.
float Player::GetY() const { return y; }

/// @brief Возвращает размер стороны игрока.
/// @return Размер в пикселях.
int Player::GetSize() const { return size; }
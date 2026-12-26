#include "Game.h"

/// @brief Точка входа в программу
/// @return Код завершения программы
int main() {
    Game game;
    if (game.Init()) {
        game.Run();
    }
    return 0;
}
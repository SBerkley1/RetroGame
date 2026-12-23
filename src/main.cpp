#include "Game.h"

int main()
{
    Game game{Environment::dungeon};

    game.Initialize();
    game.Run();

    return 0;
}


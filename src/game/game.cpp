#include "gamecore.h"
#include "Game.h"
#include "Entity.h"

extern Game *game_obj;

Game::Game()
{
    oneent = NULL;
}


Game::~Game()
{
}


bool Game::initializeGame()
{
    oneent = NULL;
    game_obj = this;

    return true;
}


void Game::updateGame(int curtime)
{
    printf("TDP: curtime=%d\n", curtime);
}


void Game::renderGame()
{
    //printf("TDP: we are rendering %p\n", oneent);
    if (oneent) {
        //printf("TDP: trying render\n");
        oneent->render();
    }
}

// Insert an entity into the game.
int Game::addEntity(Entity *entity)
{
    if (oneent == NULL) {
        oneent = entity;
    }
    return 0;
}


// Insert an entity into the game at the specified position.
//int Game::addEntity(Entity *entity, vec pos)
//{
//    return 0;
//}


void Game::start(int argc, char **argv)
{
    engine_main(argc, argv);
}


#include "gamecore.h"
#include "engine.h"
#include "Game.h"
#include "Entity.h"

int engine_main(int argc, char **argv);

Game *game_obj;
vector<Entity *> game_entities;

Game::Game()
{
}


Game::~Game()
{
}


bool Game::initialize()
{
    game_obj = this;

    return true;
}


void Game::update(int curtime)
{
    printf("TDP: curtime=%d\n", curtime);
}


void Game::render()
{
    int len = game_entities.length();
    for (int k=0; k<len; k++) {
        game_entities[k]->render();
    }
}

// Insert an entity into the game.
int Game::addEntity(Entity *entity)
{
    // TODO: Wrap this with exception handling
    game_entities.add(entity);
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

void Game::processKey(int code, bool isdown, int modstate)
{
    processkey(code, isdown, modstate);
}

void Game::processMouseMove(int dx, int dy)
{
    mousemove(dx, dy);
}

void Game::builtinProcessKey(int code, bool isdown, int modstate)
{
    processkey(code, isdown, modstate);
}

void Game::builtinProcessMouseMove(int dx, int dy)
{
    mousemove(dx, dy);
}



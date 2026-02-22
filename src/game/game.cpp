#include "gamecore.h"
#include "engine.h"
#include "Game.h"
#include "Entity.h"

int engine_initialize(int argc, char **argv);
int engine_loop();

Game *cs_game_obj;
bool cs_find_player_spawn = false;
bool cs_show_hudgun = false;
vector<Entity *> cs_game_entities;

Game::Game()
{
}


Game::~Game()
{
}


bool Game::initialize(Game *gamep, int argc, char **argv)
{
    cs_game_obj = gamep;
    engine_initialize(argc, argv);

    return true;
}


void Game::update(int timeslice)
{
    updateEntities(timeslice);
}

void Game::updateEntities(int timeslice)
{
    int len = cs_game_entities.length();
    for (int k=0; k<len; k++) {
        cs_game_entities[k]->update(timeslice);
    }
}

void Game::render()
{
    int len = cs_game_entities.length();
    for (int k=0; k<len; k++) {
        cs_game_entities[k]->render();
    }
}

// Insert an entity into the game.
int Game::addEntity(Entity *entity)
{
    //entity->game_ = cs_game_obj;
    // TODO: Wrap this with exception handling
    entity->setID(cs_game_entities.length());
    cs_game_entities.add(entity);
    return 0;
}


// Insert an entity into the game at the specified position.
int Game::addEntity(Entity *entity, Vector pos, Vector dir)
{
    entity->setPosition(pos);
    entity->setOrientation(dir);
    addEntity(entity);
    return 0;
}

// Replace an existing entity with a new one, preserving the original's
// position, orientation, and velocity.
int Game::replaceEntity(Entity *original, Entity *replacement)
{
    cs_game_entities[original->getID()] = replacement;
    replacement->setID(original->getID());
    replacement->setPosition(*original->getPosition());
    replacement->setOrientation(Vector(original->getYaw(), original->getPitch(), original->getRoll()));
    replacement->setVelocity(*original->getVelocity());
    //delete original;
    original->setEntityType(-1); // mark original for deletion in next update loop

    return 0;
}


void Game::start()
{
    engine_loop();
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

void Game::setCameraPosition(float x, float y, float z)
{
    if (game::player1) {
        game::player1->o.x = x;
        game::player1->o.y = y;
        game::player1->o.z = z;
    }
}

void Game::setCameraDirection(float yaw, float pitch, float roll)
{
    if (game::player1) {
        game::player1->yaw = yaw;
        game::player1->pitch = pitch;
        game::player1->roll = roll;
    }
}


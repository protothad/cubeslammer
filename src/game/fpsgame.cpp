#include "gamecore.h"
#include "engine.h"
#include "FpsGame.h"
#include "Entity.h"

//int engine_main(int argc, char **argv);

extern Game *cs_game_obj;
extern vector<Entity *> cs_game_entities;
extern bool cs_find_player_spawn;
extern bool cs_show_hudgun;

FpsGame::FpsGame()
{
    // TDP TODO: create methods for these
    cs_find_player_spawn = true;
    cs_show_hudgun = true;
}


FpsGame::~FpsGame()
{
}


void FpsGame::update(int curtime)
{
    // Call the original Tesseract update routine
    game::updateworld();
}


void FpsGame::render()
{
    // Call the original Tesseract render routine
    game::rendergame();
    Game::render(); // TDP: maybe move this into rendergame()?
}



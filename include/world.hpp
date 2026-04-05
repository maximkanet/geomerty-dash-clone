#pragma once
#include <vector>
#include "vector2.hpp"

/**
* The game world
*/
class World {
    Vector2 player_spawnpoint;
    // std::vector<Block> blocks;
    // std::vector<Chest> chests;
    // std::vector<Entity> entities;
    // std::vector<Entity> bullets;
public:
    void load(const char* file_name, const char* folder);
    void save(const char* file_name, const char* folder);

};
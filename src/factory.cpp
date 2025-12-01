#include "../include/factory.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"

std::shared_ptr<NPC> NPCFactory::create(NPCType type, const Point& pos, const std::string& name) {
    switch(type) {
        case NPCType::PRINCESS:
            return std::make_shared<Princess>(pos, name);
        case NPCType::DRAGON:
            return std::make_shared<Dragon>(pos, name);
        case NPCType::KNIGHT:
            return std::make_shared<Knight>(pos, name);
    }
    return nullptr; 
}
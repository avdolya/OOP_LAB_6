#pragma once
#include "npc.h"
#include <memory>

class NPCFactory {
public:
    static std::shared_ptr<NPC> create(NPCType type, const Point& pos, const std::string& name);
};

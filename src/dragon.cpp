#include "../include/dragon.h"
#include "../include/visitor.h"

Dragon::Dragon(const Point& pos, const std::string& name) : NPC(pos, NPCType::DRAGON, name) {}
void Dragon::accept(Visitor& visitor) {
    visitor.visit(*this);
}
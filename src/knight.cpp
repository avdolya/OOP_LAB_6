#include "../include/knight.h"
#include "../include/visitor.h"

Knight::Knight(const Point& pos, const std::string& name) : NPC(pos, NPCType::KNIGHT, name) {}
void Knight::accept(Visitor& visitor) {
    visitor.visit(*this);
}
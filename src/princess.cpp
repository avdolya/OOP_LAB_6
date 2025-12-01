#include "../include/princess.h"
#include "../include/visitor.h"

Princess::Princess(const Point& pos, const std::string& name) : NPC(pos, NPCType::PRINCESS, name) {}
void Princess::accept(Visitor& visitor) {
    visitor.visit(*this);
}

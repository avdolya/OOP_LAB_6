#include "../include/npc.h"

Point::Point() {
    this->x = 0;
    this->y = 0;
} 

Point::Point(int x, int y) {
    this->x = x;
    this->y = y;
}

void Point::setter_x(int x) { 
    this->x = x; 
}

void Point::setter_y(int y) { 
    this->y = y; 
}

int Point::getter_x() const { 
    return x; 
}
int Point::getter_y() const {
    return y; 
}

double Point::distance_to(const Point& other) const {
    return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
}

NPC::NPC(const Point& pos, NPCType type, const std::string& name) {
    this->position = pos;
    this->type = type; 
    this->alive = true;
    this->name = name;
}

Point NPC::get_position() const { 
    return position; 
}

NPCType NPC::get_type() const { 
    return type; 
}

std::string NPC::get_name() const { 
    return name; 
}

bool NPC::is_alive() const { 
    return alive; 
}

void NPC::kill() { 
    alive = false; 
}

void NPC::change_position(const Point& new_pos) { 
    position = new_pos; 
}

double NPC::distance_to(const NPC& other) const {
    return position.distance_to(other.position);
}

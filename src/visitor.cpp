#include "../include/visitor.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
BattleVisitor::BattleVisitor(NPC* attacker, int range, DungeonEditor* editor) {
    this->attacker = attacker;
    this->battle_range = range; 
    this->editor = editor;
}

void BattleVisitor::visit(Princess& princess) {
    if (attacker -> get_type() != NPCType::PRINCESS) {
        if (attacker->distance_to(princess) <= battle_range) {
            if (attacker->get_type() == NPCType::DRAGON) {
                princess.kill();
                std::string event = "дракон " + attacker->get_name() + " убил принцессу " + princess.get_name();
                editor->notifyObservers(event);
            }
        }         
    }
}

void BattleVisitor::visit(Dragon& dragon) {
    if (attacker -> get_type() != NPCType::DRAGON) {
        if (attacker->distance_to(dragon) <= battle_range) {
            if (attacker->get_type() == NPCType::KNIGHT) {
                dragon.kill();
                std::string event = "рыцарь " + attacker->get_name() + " убил дракона " + dragon.get_name();
                editor->notifyObservers(event);
            }
        }
    }
}

void BattleVisitor::visit(Knight& knight) {
}
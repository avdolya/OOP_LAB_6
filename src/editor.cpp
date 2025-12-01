#include "../include/editor.h"
#include "../include/observer.h"
#include "../include/visitor.h"
#include <fstream>
void DungeonEditor::addObserver(std::shared_ptr<Observer> observer) {
    observers.push_back(observer);
}

void DungeonEditor::notifyObservers(const std::string& event) {
    for (auto& observer : observers) {
        observer->onFight(event);
    }
}

void DungeonEditor::add_NPC(NPCType type, int x, int y, const std::string& name) {
    if (x >= 0 && x <= 500 && y >= 0 && y <= 500) {
        Point pos(x, y);
        auto npc = NPCFactory::create(type, pos, name);
        npcs.push_back(npc);
    }
}

void DungeonEditor::printAll() const {
    if (npcs.empty()) {
        return;
    }
    for (size_t i = 0; i < npcs.size(); ++i) {
        auto& npc = npcs[i];
        Point pos = npc->get_position();
        std::string type_hero;
        switch(npc->get_type()) {
            case NPCType::PRINCESS: type_hero = "Princess"; break;
            case NPCType::DRAGON: type_hero= "Dragon"; break;
            case NPCType::KNIGHT: type_hero = "Knight"; break;
        }
        std::cout << i+1 << ". " << type_hero << " " << npc->get_name() 
                  << " в (" << pos.getter_x() << "," << pos.getter_y() << ")" 
                  << " - " << (npc->is_alive() ? "Alive" : "Dead") << std::endl;
    }
}

void DungeonEditor::battleMode(int range) {
    notifyObservers("start fight mode");
    for (size_t i = 0; i < npcs.size(); ++i) {
        auto& attacker = npcs[i];
        if (!attacker->is_alive()) continue;
        BattleVisitor visitor(attacker.get(), range, this);
        for (size_t j = 0; j < npcs.size(); ++j) {
            if (i == j) continue; 
            auto& item = npcs[j];
            if (item->is_alive() && attacker->distance_to(*item) <= range) {
                item->accept(visitor);
            }
        }
    }
    delete_dead_npcs();
    notifyObservers("end fight mode");
}

void DungeonEditor::delete_dead_npcs() {
    for (auto it = npcs.begin(); it != npcs.end(); ) {
        if (!(*it)->is_alive()) {
            it = npcs.erase(it);
        }
        else {
            it++;
        }
    }
}

void DungeonEditor::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    for (auto& npc : npcs) { 
        Point pos = npc->get_position();
        file << static_cast<int>(npc->get_type()) << " "
             << pos.getter_x() << " " << pos.getter_y() << " "
             << npc->get_name() << std::endl;
    }
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }
    int type, x, y;
    std::string name;
    while (file >> type >> x >> y >> name) {
        Point pos(x, y);
        auto npc = NPCFactory::create(static_cast<NPCType>(type), pos, name);
        if (npc) {
            npcs.push_back(npc);
        }
    }
}

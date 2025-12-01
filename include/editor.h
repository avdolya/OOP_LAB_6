#pragma once
#include <vector>
#include "factory.h"
#include "observer.h"

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs; 
    std::vector<std::shared_ptr<Observer>> observers;
public:
    void addObserver(std::shared_ptr<Observer> observer);
    void notifyObservers(const std::string& event);
    void add_NPC(NPCType type, int x, int y, const std::string& name);
    void printAll() const;
    size_t getNPCCount() const { 
        return npcs.size(); 
    }
    void delete_dead_npcs();
    void battleMode(int range);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};
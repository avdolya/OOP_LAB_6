#include "include/editor.h"
#include <iostream>

int main() {
    DungeonEditor editor;
    editor.addObserver(std::make_shared<ConsoleObserver>());
    editor.addObserver(std::make_shared<FileObserver>("log.txt"));
    
    editor.add_NPC(NPCType::PRINCESS, 100, 100, "A");
    editor.add_NPC(NPCType::DRAGON, 150, 150, "B");
    editor.add_NPC(NPCType::KNIGHT, 120, 120, "C");

    editor.printAll();
    editor.battleMode(50);
    editor.printAll();
    std::cout << editor.getNPCCount() << std::endl;
}
#pragma once
#include "npc.h"
#include "editor.h"

class Princess;
class Dragon; 
class Knight;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Princess& princess) = 0;
    virtual void visit(Dragon& dragon) = 0;
    virtual void visit(Knight& knight) = 0;
};

class BattleVisitor : public Visitor {
private:
    NPC* attacker;
    int battle_range;
    DungeonEditor* editor;
public:
    BattleVisitor(NPC* attacker, int range, DungeonEditor* editor); 
    void visit(Princess& princess) override;
    void visit(Dragon& dragon) override;
    void visit(Knight& knight) override;
};

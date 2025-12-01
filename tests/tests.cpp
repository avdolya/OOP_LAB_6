#include <gtest/gtest.h>
#include "../include/factory.h"
#include "../include/visitor.h"
#include "../include/editor.h"
#include "../include/dragon.h"
#include "../include/princess.h"
#include "../include/knight.h"

TEST(NPCFactoryTest, CreateAllTypes) {
    Point pos(100, 100);
    auto princess = NPCFactory::create(NPCType::PRINCESS, pos, "Elsa");
    auto dragon = NPCFactory::create(NPCType::DRAGON, pos, "Smaug");
    auto knight = NPCFactory::create(NPCType::KNIGHT, pos, "Arthur");
    ASSERT_NE(princess, nullptr);
    ASSERT_NE(dragon, nullptr);
    ASSERT_NE(knight, nullptr);
    EXPECT_EQ(princess->get_type(), NPCType::PRINCESS);
    EXPECT_EQ(dragon->get_type(), NPCType::DRAGON);
    EXPECT_EQ(knight->get_type(), NPCType::KNIGHT);
}

TEST(EditorTest, CoordinateValidation) {
    DungeonEditor editor;
    editor.add_NPC(NPCType::PRINCESS, 100, 100, "Valid");
    EXPECT_EQ(editor.getNPCCount(), 1);
    editor.add_NPC(NPCType::DRAGON, 600, 600, "Invalid");
    editor.add_NPC(NPCType::KNIGHT, -10, -10, "Invalid2");
    EXPECT_EQ(editor.getNPCCount(), 1);
}

TEST(BattleTest, DragonKillsPrincess) {
    DungeonEditor editor;
    editor.add_NPC(NPCType::PRINCESS, 100, 100, "Elsa");
    editor.add_NPC(NPCType::DRAGON, 105, 105, "Smaug"); 
    editor.battleMode(50);
    EXPECT_EQ(editor.getNPCCount(), 1);
}

TEST(BattleTest, KnightKillsDragon) {
    DungeonEditor editor;
    editor.add_NPC(NPCType::DRAGON, 100, 100, "Smaug");
    editor.add_NPC(NPCType::KNIGHT, 105, 105, "Arthur");
    editor.battleMode(50);
    EXPECT_EQ(editor.getNPCCount(), 1);
}

TEST(BattleTest, PrincessDoesNotAttack) {
    DungeonEditor editor;
    editor.add_NPC(NPCType::PRINCESS, 100, 100, "Elsa");
    editor.add_NPC(NPCType::KNIGHT, 105, 105, "Arthur");
    editor.battleMode(50);
    EXPECT_EQ(editor.getNPCCount(), 2);
}


TEST(DistanceTest, PointDistance) {
    Point p1(0, 0);
    Point p2(3, 4);
    
    EXPECT_DOUBLE_EQ(p1.distance_to(p2), 5.0);
}

TEST(DistanceTest, NPCDistance) {
    Point pos1(0, 0);
    Point pos2(3, 4);
    
    Princess p1(pos1, "Elsa");
    Dragon p2(pos2, "Smaug");
    
    EXPECT_DOUBLE_EQ(p1.distance_to(p2), 5.0);
}


TEST(ObserverTest, ConsoleObserver) {
    ConsoleObserver observer;
    testing::internal::CaptureStdout();
    
    observer.onFight("test event");
    
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("test event") != std::string::npos);
}


TEST(SaveLoadTest, SaveAndLoad) {
    DungeonEditor editor1;
    editor1.add_NPC(NPCType::PRINCESS, 100, 100, "Elsa");
    editor1.add_NPC(NPCType::DRAGON, 200, 200, "Smaug");
    
    editor1.saveToFile("test_save.txt");
    
    DungeonEditor editor2;
    editor2.loadFromFile("test_save.txt");
    
    EXPECT_EQ(editor2.getNPCCount(), 2);
}



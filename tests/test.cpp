#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include "../include/game.hpp"
#include "../include/factory.hpp"
#include "../include/observer.hpp"
#include "../include/npc.hpp"
#include "../include/druid.hpp"
#include "../include/squirrel.hpp"
#include "../include/werewolf.hpp"

TEST(NPCTest, TypesAreCorrect) {
    Squirrel s("S", 0, 0);
    Werewolf w("W", 0, 0);
    Druid d("D", 0, 0);

    EXPECT_EQ(s.get_type(), "Squirrel");
    EXPECT_EQ(w.get_type(), "Werewolf");
    EXPECT_EQ(d.get_type(), "Druid");
}

//  Белка убивает Оборотня и Друида
TEST(BattleTest, SquirrelKillsWerewolfAndDruid) {
    Game game("test_log.txt");

    game.add_NPC("Squirrel", "S1", 0, 0);
    game.add_NPC("Werewolf", "W1", 0, 0);
    game.add_NPC("Druid", "D1", 0, 0);

    EXPECT_EQ(game.count_of_NPC(), 3);

    game.run_battle(1);

    EXPECT_EQ(game.count_of_NPC(), 1);
}

// Оборотень убивает Друида, но не Белку
TEST(BattleTest, WerewolfKillsDruidButNotSquirrel) {
    Game game("test_log.txt");

    game.add_NPC("Squirrel", "S1", 0, 0);
    game.add_NPC("Werewolf", "W1", 0, 0);
    game.add_NPC("Druid", "D1", 0, 0);

    Game game2("test_log2.txt");
    game2.add_NPC("Werewolf", "W2", 10, 10);
    game2.add_NPC("Druid", "D2", 10, 10);
    game2.add_NPC("Squirrel", "S2", 100, 100); 

    EXPECT_EQ(game2.count_of_NPC(), 3);
    game2.run_battle(1);

    EXPECT_EQ(game2.count_of_NPC(), 2); 
}

//  Друид никого не убивал
TEST(BattleTest, DruidDoesNothing) {
    Game game("test_log.txt");

    game.add_NPC("Druid", "D1", 0, 0);
    game.add_NPC("Squirrel", "S1", 0, 0);

    game.run_battle(10);

    EXPECT_EQ(game.count_of_NPC(), 2);
}

TEST(GameTest, SaveAndLoad) {
    Game game1("log1.txt");
    game1.add_NPC("Squirrel", "S1", 50, 60);
    game1.add_NPC("Werewolf", "W1", 70, 80);

    game1.save_to_file("test_save.txt");

    Game game2("log2.txt");
    game2.load_from_file("test_save.txt");

    EXPECT_EQ(game2.count_of_NPC(), 2);
}

TEST(ObserverTest, NotificationWorks) {
    Game game("observer_test.txt");

    std::ostringstream oss;
    game.add_observer(std::make_shared<File_observer>("observer_output.txt"));

    game.add_NPC("Squirrel", "S", 0, 0);
    game.add_NPC("Werewolf", "W", 0, 0);
    game.run_battle(1);

    std::ifstream file("observer_output.txt");
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    EXPECT_FALSE(content.empty());
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
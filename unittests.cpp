#include <gtest/gtest.h>
#include "game.h"
#include "dictionary.h"
#include "board.h"
#include "player.h"
#include "tile.h"

int add(int a, int b) {
    return a + b;
}
//EXAMPLE UNIT TEST
TEST(MathTest, AddTwoPositiveNumbers) {
    EXPECT_EQ(add(2, 3), 5);
}

/* - - - - - WARNING! - - - - -
In order to run the tests correctly, while running them the setting of time for each animation connected in game.cpp and object (g) class game is neccesary. In this version it can be set to any integer value, but 0 or 1 are preferred. It is in order to set the time for animation correctly. Not big of a deal but should be a good adjustment :)*/

//- - - - - GAME TESTS - - - - -

TEST(GameTest, InitializeBagSize) {
    game g;
    auto bag = g.initializeBag();
    EXPECT_EQ(bag.size(), 100); // Scrabble: 100 letters
}

TEST(GameTest, GetLetterValue) {
    game g;
    EXPECT_EQ(g.getLetterValue('A'), 1);
    EXPECT_EQ(g.getLetterValue('B'), 3);
    EXPECT_EQ(g.getLetterValue('D'), 2);
    EXPECT_EQ(g.getLetterValue('K'), 5);
    EXPECT_EQ(g.getLetterValue(' '), 0);
    EXPECT_EQ(g.getLetterValue('Z'), 10);
    EXPECT_EQ(g.getLetterValue('a'), 1);
    EXPECT_EQ(g.getLetterValue('z'), 10);
}

TEST(GameTest, CanFormWordTrue) {
    game g;
    std::vector<char> letters = {'A', 'B', 'C', 'D', 'E'};
    EXPECT_TRUE(g.canFormWord(letters, "BED"));
}

TEST(GameTest, CanFormWordFalse) {
    game g;
    std::vector<char> letters = {'A', 'B', 'C'};
    EXPECT_FALSE(g.canFormWord(letters, "BACK"));
}

// testing extraction of the text from ""
TEST(GameTest, ExtractQuotedText) {
    game g;
    std::string input = R"(PLACEWORD "HELLO" 5 5 H)";
    std::string result = g.extractQuotedText(input);
    EXPECT_EQ(result, "HELLO");
}

TEST(GameTest, ExtractQuotedText_NoQuotes) {
    game g;
    std::string input = "PLACEWORD HELLO 5 5 H";
    std::string result = g.extractQuotedText(input);
    EXPECT_EQ(result, "");
}

TEST(GameTest, ChangeLettersInvalid) {
    game g;
    g.addPlayer("Tester");
    auto bag = g.initializeBag();
    g.drawLetters(bag, g.getPlayers()[0]); //drawLetters should be checked, so it is not about interface here, but drawing letters from the bag 
    EXPECT_FALSE(g.changeLetters("ZZZZZZ")); // very unlikely to have so many 'Z'
}

TEST(GameTest, UpdatePlayerNumberAndNextTurn) {
    game g;
    g.UpdatePlayerNumber(2);
    g.nextTurn(); // 0 -> 1
    g.nextTurn(); // 1 -> 0
    SUCCEED();
}

TEST(GameTest, CheckWordInDictionary_EmptyWord) {
    game g;
    EXPECT_FALSE(g.checkWordInDictionary(""));
}

TEST(GameTest, CheckWordInDictionary_SpacesInvalidCombo) {
    game g;
    EXPECT_FALSE(g.checkWordInDictionary("A   B"));
}

TEST(GameTest, ProcessPlaceWordCommand_InvalidCoordinates) {
    game g;
    g.addPlayer("Tester");
    string cmd = R"(PLACEWORD "HELLO" 0 0 H)";
    EXPECT_EQ(g.processPlaceWordCommand(cmd), 1);
}

TEST(GameTest, ProcessPlaceWordCommand_InvalidDirection) {
    game g;
    g.addPlayer("Tester");
    string cmd = R"(PLACEWORD "TEST" 5 5 X)";
    EXPECT_EQ(g.processPlaceWordCommand(cmd), 1);
}

TEST(GameTest, ProcessPlaceWordCommand_WordTooLongHorizontal) {
    game g;
    g.addPlayer("Tester");
    string cmd = R"(PLACEWORD "THISWORDISTOOLONG" 5 14 H)";
    EXPECT_EQ(g.processPlaceWordCommand(cmd), 1);
}

TEST(GameTest, ProcessPlaceWordCommand_WordTooLongVertical) {
    game g;
    g.addPlayer("Tester");
    string cmd = R"(PLACEWORD "THISWORDISTOOLONG" 14 5 V)";
    EXPECT_EQ(g.processPlaceWordCommand(cmd), 1);
}

TEST(GameTest, ChangeLettersValid) {
    game g;
    g.addPlayer("Tester");
    auto bag = g.initializeBag();
    g.drawLetters(bag, g.getPlayers()[0]);
    g.changeLetters("A");
    SUCCEED();
}

TEST(GameTest, InitializeBagContainsCorrectLetterCount) {
    game g;
    auto bag = g.initializeBag();
    int countE = std::count(bag.begin(), bag.end(), 'E');
    EXPECT_EQ(countE, 12);
}

TEST(GameTest, DrawLettersMaxSeven) {
    game g;
    g.addPlayer("Tester");
    auto bag = g.initializeBag();
    g.drawLetters(bag, g.getPlayers()[0]);
    SUCCEED();
}

// - - - - - - DICTIONARY TESTS - - - - -
class DictionaryTest : public ::testing::Test {
    protected:
        void SetUp() override {
            // basically, the example dictionary file is created
            std::ofstream file("dict.txt");
            file << "apple\nbanana\ncherry\ndate\n";
            file.close();
        }
    
        void TearDown() override {
            //delete the file
            remove("dict.txt");
        }
    };
    
    TEST_F(DictionaryTest, ConstructorAndGetters) {
        dictionary dict("test", "dict.txt");
        EXPECT_EQ(dict.getWord(), "test");
        EXPECT_EQ(dict.getFilename(), "dict.txt");
    }
    
    TEST_F(DictionaryTest, UpdateWord) {
        dictionary dict("initial", "dict.txt");
        dict.updateWord("updated");
        EXPECT_EQ(dict.getWord(), "updated");
    }
    
    TEST_F(DictionaryTest, ExistsPositive) {
        dictionary dict("banana", "dict.txt");
        EXPECT_TRUE(dict.exists("dict.txt", "banana"));
    }
    
    TEST_F(DictionaryTest, ExistsNegative) {
        dictionary dict("nonexistent", "dict.txt");
        EXPECT_FALSE(dict.exists("dict.txt", "nonexistent"));
    }
    
    TEST_F(DictionaryTest, ReverseWord) {
        dictionary dict("hello", "dict.txt");
        dict.reverseWord();
        EXPECT_EQ(dict.getWord(), "olleh");
    }

// - - - - - - - BOARD TESTS - - - - -

    class BoardTest : public ::testing::Test {
        protected:
            board b;
        };
        
        TEST_F(BoardTest, InitialEmptyTile) {
            EXPECT_TRUE(b.isEmpty(7, 7));
        }
        
        TEST_F(BoardTest, PlaceLetterAndCheck) {
            b.placeLetter('H', 7, 7);
            EXPECT_FALSE(b.isEmpty(7, 7));
            
            tile& t = b.getTile(7, 7);
            EXPECT_EQ(t.getLetter(), 'H');
        }
        
        TEST_F(BoardTest, PlaceLetterOutOfBounds) {
            EXPECT_THROW(b.placeLetter('A', -1, 0), std::out_of_range);
        }
        
        TEST_F(BoardTest, GetTileOutOfBounds) {
            EXPECT_THROW(b.getTile(15, 15), std::out_of_range);
        }
        
        TEST_F(BoardTest, IsEmptyOutOfBounds) {
            EXPECT_THROW(b.isEmpty(99, 99), std::out_of_range);
        }
        
        TEST_F(BoardTest, PrintBoard) {
            b.placeLetter('H', 7, 7);
            b.placeLetter('I', 8, 7);
            
            EXPECT_NO_THROW(b.print()); //This is quite an important command, so placeLetter should be tested
        }

//- - - - - - - - TILE TESTS - - - - -
        class TileTest : public ::testing::Test {
            protected:
                tile t;
            };
            
            TEST_F(TileTest, DefaultConstructor) {
                EXPECT_EQ(t.getLetter(), '\0');
                EXPECT_EQ(t.getMultiplier(), 1);
            }
            
            TEST_F(TileTest, SetAndGetLetter) {
                t.setLetter('A');
                EXPECT_EQ(t.getLetter(), 'A');
            }
            
            TEST_F(TileTest, SetAndGetValue) {
                t.setValue(5);
                EXPECT_EQ(t.getValue(), 5);
            }
            
            TEST_F(TileTest, LetterMultiplier) {
                t.setMultiplier(2, false); // letter multiplier
                EXPECT_EQ(t.getLetterMultiplier(), 2);
                EXPECT_EQ(t.getWordMultiplier(), 1); // word shouldn't change
                EXPECT_EQ(t.getMultiplier(), 2); 
            }
            
            TEST_F(TileTest, WordMultiplier) {
                t.setMultiplier(3, true); // word multiplier
                EXPECT_EQ(t.getWordMultiplier(), 3);
                EXPECT_EQ(t.getLetterMultiplier(), 1); 
                EXPECT_EQ(t.getMultiplier(), 3); 
            }
            
            TEST_F(TileTest, SetInvalidLetter) {
                 t.setLetter('1');
                 EXPECT_EQ(t.getLetter(), '1');
            }
            
            TEST_F(TileTest, SetNegativeMultiplier) {
                t.setMultiplier(-2, true);
                EXPECT_EQ(t.getWordMultiplier(), 1); //should be 1 if something went wrong
                t.setMultiplier(2, true); // reset to valid value
                EXPECT_EQ(t.getWordMultiplier(), 2); //should be 2 if something went wrong
            }
            
            TEST_F(TileTest, SetZeroValue) {
                t.setValue(0);
                EXPECT_EQ(t.getValue(), 0);
            }

// - - - - - - - - PLAYER TESTS - - - - -
            class PlayerTest : public ::testing::Test {
            protected:
                player p{"TestPlayer"};
            };
            
            TEST_F(PlayerTest, InitialState) {
                EXPECT_EQ(p.getName(), "TestPlayer");
                EXPECT_EQ(p.getScore(), 0);
                EXPECT_EQ(p.lettersLength(), 0);
            }
            
            TEST_F(PlayerTest, NameManagement) {
                p.setName("Eve");
                EXPECT_EQ(p.getName(), "Eve");
            }
            
            TEST_F(PlayerTest, ScoreManagement) {
                p.setScore(15);
                EXPECT_EQ(p.getScore(), 15);
                
                p.addscore(10);
                EXPECT_EQ(p.getScore(), 25);
            }
            
            TEST_F(PlayerTest, LetterOperations) {
                p.setLetters('A');
                p.setLetters('B');
                p.setLetters('C');
                EXPECT_EQ(p.lettersLength(), 3);
                
                EXPECT_NO_THROW(p.removeLetter('B'));
                EXPECT_EQ(p.lettersLength(), 2);
                
                EXPECT_THROW(p.removeLetter('X'), std::out_of_range);
                
                EXPECT_EQ(p.lettersLength(), 2);
            }
            
            TEST_F(PlayerTest, MultipleSameLetters) {
                p.setLetters('A');
                p.setLetters('A');
                p.setLetters('A');
                EXPECT_EQ(p.lettersLength(), 3);
                
                EXPECT_NO_THROW(p.removeLetter('A'));
                EXPECT_EQ(p.lettersLength(), 2);
            }
            
            TEST_F(PlayerTest, EmptyPlayerOperations) {
                player empty("Empty");
                EXPECT_EQ(empty.lettersLength(), 0);
                
                EXPECT_THROW(empty.removeLetter('A'), std::out_of_range); //removing empty line
            }
            
            TEST_F(PlayerTest, EdgeCases) {
                p.setScore(-100);
                EXPECT_EQ(p.getScore(), -100);
                
                for (char c = 'A'; c <= 'Z'; ++c) {
                    p.setLetters(c);
                }
                EXPECT_EQ(p.lettersLength(), 26);
                
                for (char c = 'A'; c <= 'Z'; ++c) {
                    EXPECT_NO_THROW(p.removeLetter(c));
                }
                EXPECT_EQ(p.lettersLength(), 0);
            }
// - - - - - - - - END OF TESTS - - - - -
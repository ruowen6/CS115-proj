/* gbtest
 *
 * Desc:
 *  This test program aims to test the general use cases for
 * the GameBoard class used in the Path puzzle game.
 *
 *  The test cases cover:
 *   - Valid and invalid button moves (unit tests & data-driven)
 *   - Board initialization (initialFill)
 *   - Validity of user-given location pairs (isValidLocations)
 *   - Game completion detection (isGameOver)
 *
 *  QTest is used with both unit tests and data-driven test.
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *  This file is intended to be placed under student/03/path/gameboard_test/
 * */

#include <QtTest>
// add necessary includes here
#include "../gameboard.hh"
#include "../button.hh"
#include <iostream>

// register the struct Location
Q_DECLARE_METATYPE(Location)

class gbtest : public QObject
{
    Q_OBJECT

public:
    gbtest();
    ~gbtest();

private slots:
    void initTestCase();
    void cleanupTestCase();

    // unit tests for move()
    void testMoveSuccess();
    void testMoveFail();

    // data-driven test for move()
    void testMove();
    void testMove_data();

    // unit test for initialFill() method
    void testInitialFill();

    // data-driven tests for isValidLocations()
    // locations can be:
    // valid; invalid (out of bounds; forbidden loc; start/dest emptiness)
    void testLocations();
    void testLocations_data();

    // data-driven tests for isGameOver()
    void testGameComplete();
    void testGameComplete_data();

private:
    GameBoard testGame_;
};

gbtest::gbtest()
{
}

gbtest::~gbtest()
{
}

void gbtest::initTestCase()
{
    // register the custom type 'Location' for data-driven QTest usage
    qRegisterMetaType<Location>("Location");
}

void gbtest::cleanupTestCase()
{
}
/**
 * @brief gbtest::testMoveSuccess gives only the success move cases
 */
void gbtest::testMoveSuccess()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    bool result1 = testGame_.move({1, 0}, {2, 2});
    QVERIFY2(result1 == true,
             "Move should succeed: locations and path are available");
    // button switched successfully
    QVERIFY2(testGame_.getPiece({1, 0}) == "o",
             "G button should be removed and placed to dest loc.");
    QVERIFY2(testGame_.getPiece({2, 2}) == "G",
             "G button should appear in dest loc.");

    bool result2 = testGame_.move({1, 4}, {1, 0});
    QVERIFY2(result2 == true,
             "Move should succeed: locations and path are available");

    // after the 2 moves, the board should look like below
    std::string expectedOutput
                   =  "===============\n";
    expectedOutput += "|   | 1 2 3 4 |\n";
    expectedOutput += "---------------\n";
    expectedOutput += "| 1 | G R G G |\n";
    expectedOutput += "| 2 |   o     |\n";
    expectedOutput += "| 3 |   o G   |\n";
    expectedOutput += "| 4 |   o     |\n";
    expectedOutput += "| 5 | R o R R |\n";
    expectedOutput += "===============\n";
    QCOMPARE(testGame_.getBoardPrint(), expectedOutput);
}

/**
 * @brief gbtest::testMoveFail gives only the failed move cases;
 * one due to destination pt not empty,
 * one due to destination pt is one of the forbidden loc
 */
void gbtest::testMoveFail()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    bool result1 = testGame_.move({1, 0}, {1, 4}); // dest occupied
    QVERIFY2(result1 == false,
             "Move should fail: dest pt has been occupied.");
    // button remained the same to initial status
    QVERIFY2(testGame_.getPiece({1, 0}) == "G",
             "Move failed; start button should not be changed.");
    QVERIFY2(testGame_.getPiece({1, 4}) == "R",
             "Move failed; dest button should not be changed.");

    bool result2 = testGame_.move({1, 4}, {3, 3}); // dest forbidden
    QVERIFY2(result2 == false,
             "Move should fail: dest pt is forbidden.");

    std::string expectedOutput
                   =  "===============\n";
    expectedOutput += "|   | 1 2 3 4 |\n";
    expectedOutput += "---------------\n";
    expectedOutput += "| 1 | G G G G |\n";
    expectedOutput += "| 2 |   o     |\n";
    expectedOutput += "| 3 |   o o   |\n";
    expectedOutput += "| 4 |   o     |\n";
    expectedOutput += "| 5 | R R R R |\n";
    expectedOutput += "===============\n";
    QCOMPARE(testGame_.getBoardPrint(), expectedOutput);
}

/**
 * @brief gbtest::testMove tests a series of moves
 * containing both successful and failed moves.
 * The final board status is different from the initial status.
 */
void gbtest::testMove()
{
    QFETCH(Location, start);
    QFETCH(Location, destination);
    QFETCH(bool, expectedResult);

    bool result = testGame_.move(start, destination);
    // if visualize the gameboard:
    // std::cout << testGame_.getBoardPrint();

    QCOMPARE(result, expectedResult);
}

/**
 * @brief gbtest::testMove_data supports the testMove data-driven test.
 * The data (previous 5 rows) are same to Plussa auto test #4
 */
void gbtest::testMove_data()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
    QTest::addColumn<bool>("expectedResult");
    // sequential moves
    QTest::newRow("Invalid pos") << Location{1, 1} << Location{2, 2} << false;
    QTest::newRow("valid move 1") << Location{1, 0} << Location{1, 3} << true;
    QTest::newRow("blocked move 2")
            << Location{1, 4} << Location{1, 0} << false;
    QTest::newRow("valid move 2") << Location{1, 3} << Location{2, 2} << true;
    QTest::newRow("valid move 3") << Location{1, 4} << Location{1, 0} << true;
    QTest::newRow("out of bounds")
            << Location{5, 5} << Location{0, 0} << false;

}

/**
 * @brief gbtest::testInitialFill tests the expected visualization
 * of the game board and some specific buttons.
 */
void gbtest::testInitialFill()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    std::string expectedOutput
                   =  "===============\n";
    expectedOutput += "|   | 1 2 3 4 |\n";
    expectedOutput += "---------------\n";
    expectedOutput += "| 1 | G G G G |\n";
    expectedOutput += "| 2 |   o     |\n";
    expectedOutput += "| 3 |   o o   |\n";
    expectedOutput += "| 4 |   o     |\n";
    expectedOutput += "| 5 | R R R R |\n";
    expectedOutput += "===============\n";
    QVERIFY2(testGame_.getBoardPrint() == expectedOutput,
             "The board looks incorrect at the initial status.");
    QVERIFY2(testGame_.getPiece({0, 0}) == "G",
             "Wrong button sign");
    QVERIFY2(testGame_.getPiece({3, 4}) == "R",
             "Wrong button sign");
    QVERIFY2(testGame_.getPiece({2, 2}) == "o",
             "Wrong button sign");
}

/**
 * @brief gbtest::testLocations tests the functionality of
 * isValidLocations method with 5 groups of location pairs:
 * 1. valid;
 * (=== invalid ===)
 * 2. out of bounds;
 * 3. forbidden loc;
 * 4. start/dest emptiness;
 * 5. same locations
 */
void gbtest::testLocations()
{
    QFETCH(Location, start);
    QFETCH(Location, destination);
    QFETCH(bool, expectedResult);

    bool result = testGame_.isValidLocations(start, destination);
    QCOMPARE(result, expectedResult);
}

/**
 * @brief gbtest::testLocations_data supports the
 * testLocations data-driven test.
 */
void gbtest::testLocations_data()
{
    testGame_ = GameBoard();
    testGame_.initialFill();

    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
    QTest::addColumn<bool>("expectedResult");

    // valid start and dest
    QTest::newRow("Valid pair 1") << Location{0, 0} << Location{1, 1} << true;
    QTest::newRow("Valid pair 2") << Location{0, 4} << Location{1, 2} << true;
    QTest::newRow("Valid pair 3") << Location{3, 4} << Location{2, 2} << true;

    // out of bounds
    QTest::newRow("Dest out") << Location{0, 0} << Location{4, 5} << false;
    QTest::newRow("Start out") << Location{4, 4} << Location{1, 2} << false;
    QTest::newRow("Both out") << Location{1, 5} << Location{5, 5} << false;

    // forbidden location
    QTest::newRow("Dest forb.") << Location{0, 0} << Location{0, 1} << false;
    QTest::newRow("Start forb.") << Location{2, 1} << Location{1, 2} << false;
    QTest::newRow("Both forb.") << Location{0, 3} << Location{3, 3} << false;

    // start/dest emptiness
    QTest::newRow("Dest occp.") << Location{0, 0} << Location{0, 4} << false;
    QTest::newRow("Start empt.") << Location{1, 1} << Location{1, 3} << false;
    QTest::newRow("Both invalid")<< Location{2, 2} << Location{1, 4} << false;

    // the same start and destination locations
    QTest::newRow("Same nodes") << Location{0, 0} << Location{0, 0} << false;
    QTest::newRow("Same nodes") << Location{1, 1} << Location{1, 1} << false;
}

/**
 * @brief gbtest::testGameComplete aims to test
 * the isGameOver method, but it is made with quite
 * a series of move operations (contains success and fail moves).
 * It tests move() meanwhile.
 */
void gbtest::testGameComplete()
{
    QFETCH(Location, start);
    QFETCH(Location, destination);
    QFETCH(bool, expectedMoveResult);
    QFETCH(bool, expectedGameStatus);

    bool actualMoveResult = testGame_.move(start, destination);
    bool actualGameStatus = testGame_.isGameOver();
    // if visualize the gameboard:
    // std::cout << testGame_.getBoardPrint();
    QCOMPARE(actualMoveResult, expectedMoveResult);
    QCOMPARE(actualGameStatus, expectedGameStatus);
}

/**
 * @brief gbtest::testGameComplete_data supports the
 * testGameComplete data-driven test.
 * The data (success moves) are same to Plussa auto test #5
 */
void gbtest::testGameComplete_data()
{
    testGame_ = GameBoard();
    testGame_.initialFill();

    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
    QTest::addColumn<bool>("expectedMoveResult");
    QTest::addColumn<bool>("expectedGameStatus");

    QTest::newRow("Valid move 1")
            << Location{1, 0} << Location{2, 2} << true << false;
    QTest::newRow("Valid move 2")
            << Location{1, 4} << Location{1, 0} << true << false;
    QTest::newRow("Valid move 3")
            << Location{0, 4} << Location{1, 1} << true << false;

    QTest::newRow("Valid move 4")
            << Location{2, 2} << Location{0, 4} << true << false;
    QTest::newRow("Valid move 5")
            << Location{1, 1} << Location{1, 4} << true << false;
    QTest::newRow("Valid move 6")
            << Location{1, 0} << Location{2, 2} << true << false;

    QTest::newRow("Valid move 7")
            << Location{0, 0} << Location{1, 3} << true << false;
    QTest::newRow("Valid move 8")
            << Location{2, 2} << Location{0, 0} << true << false;
    QTest::newRow("Valid move 9")
            << Location{1, 3} << Location{2, 2} << true << false;

    QTest::newRow("Valid move 10")
            << Location{1, 4} << Location{1, 0} << true << false;
    QTest::newRow("Valid move 11")
            << Location{2, 4} << Location{1, 1} << true << false;
    QTest::newRow("Valid move 12")
            << Location{3, 4} << Location{1, 2} << true << false;

    QTest::newRow("Valid move 13")
            << Location{0, 4} << Location{3, 4} << true << false;
    QTest::newRow("Valid move 14")
            << Location{1, 2} << Location{0, 4} << true << false;
    QTest::newRow("Valid move 15")
            << Location{2, 2} << Location{2, 4} << true << false;

    QTest::newRow("Valid move 16")
            << Location{1, 1} << Location{1, 4} << true << false;
    QTest::newRow("Valid move 17")
            << Location{1, 0} << Location{1, 3} << true << false;
    QTest::newRow("Valid move 18")
            << Location{2, 0} << Location{2, 2} << true << false;

    QTest::newRow("Valid move 19")
            << Location{3, 0} << Location{1, 2} << true << false;
    QTest::newRow("Valid move 20")
            << Location{0, 0} << Location{3, 0} << true << false;
    QTest::newRow("Valid move 21")
            << Location{1, 2} << Location{0, 0} << true << false;

    QTest::newRow("Valid move 22")
            << Location{1, 3} << Location{2, 0} << true << false;
    QTest::newRow("Valid move 23")
            << Location{1, 4} << Location{1, 0} << true << false;
    QTest::newRow("Valid move 24")
            << Location{0, 4} << Location{1, 1} << true << false;

    QTest::newRow("Valid move 25")
            << Location{2, 2} << Location{0, 4} << true << false;
    QTest::newRow("Valid move 26")
            << Location{1, 1} << Location{1, 4} << true << false;
    QTest::newRow("Valid move 27")
            << Location{1, 0} << Location{1, 3} << true << false;

    QTest::newRow("Valid move 28")
            << Location{0, 0} << Location{2, 2} << true << false;
    QTest::newRow("Valid move 29")
            << Location{1, 3} << Location{0, 0} << true << false;
    QTest::newRow("Valid move 30")
            << Location{1, 4} << Location{1, 0} << true << false;

    QTest::newRow("Invalid move 1")
            << Location{1, 0} << Location{2, 2} << false << false;
    QTest::newRow("Invalid move 2")
            << Location{2, 2} << Location{1, 0} << false << false;
    QTest::newRow("Invalid move 3")
            << Location{3, 3} << Location{2, 2} << false << false;

    QTest::newRow("Valid move 31")
            << Location{2, 2} << Location{1, 4} << true << true;
}


QTEST_APPLESS_MAIN(gbtest)

#include "tst_gbtest.moc"

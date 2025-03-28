#include <QtTest>
// add necessary includes here
#include "../gameboard.hh"
#include "../button.hh"
#include <iostream>

Q_DECLARE_METATYPE(Location)

class tst_gbtest : public QObject
{
    Q_OBJECT

public:
    tst_gbtest();
    ~tst_gbtest();

private slots:
    void initTestCase();
    void cleanupTestCase();

    // void init();
    // void cleanup();

    void testInitialFill();

    void testGameComplete_data();
    void testGameComplete();

    // loc: outside the border; forbidden loc; start/dest emptiness
    void testLocations_data();
    void testLocations();

    void testMoveSuccess();
    void testMoveFail();

    // data driven test
    void testMove_data();
    void testMove();

private:
    GameBoard testGame_;
};

tst_gbtest::tst_gbtest()
{
}

tst_gbtest::~tst_gbtest()
{
}

void tst_gbtest::initTestCase()
{
    qRegisterMetaType<Location>("Location");
}

void tst_gbtest::cleanupTestCase()
{
}


void tst_gbtest::testInitialFill()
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
    QCOMPARE(testGame_.getBoardPrint(), expectedOutput);
    QCOMPARE(testGame_.getPiece({0, 0}), "G");
    QCOMPARE(testGame_.getPiece({3, 4}), "R");
    QCOMPARE(testGame_.getPiece({2, 2}), "o");
}

void tst_gbtest::testGameComplete_data()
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

void tst_gbtest::testGameComplete()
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

void tst_gbtest::testLocations_data()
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
    QTest::newRow("Both invalid") << Location{2, 2} << Location{1, 4} << false;

    // not the same locations
    QTest::newRow("Same nodes") << Location{0, 0} << Location{0, 0} << false;
    QTest::newRow("Same nodes") << Location{1, 1} << Location{1, 1} << false;
}

void tst_gbtest::testLocations()
{
    QFETCH(Location, start);
    QFETCH(Location, destination);
    QFETCH(bool, expectedResult);

    bool result = testGame_.isValidLocations(start, destination);
    QCOMPARE(result, expectedResult);
}

void tst_gbtest::testMoveSuccess()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    bool result1 = testGame_.move({1, 0}, {2, 2});
    // button switched successfully
    QCOMPARE(testGame_.getPiece({1, 0}), "o");
    QCOMPARE(testGame_.getPiece({2, 2}), "G");
    bool result2 = testGame_.move({1, 4}, {1, 0});
    QVERIFY(result1 == true);
    QVERIFY(result2 == true);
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

void tst_gbtest::testMoveFail()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    bool result1 = testGame_.move({1, 0}, {1, 4}); // dest ocupied
    QCOMPARE(testGame_.getPiece({1, 0}), "G");
    QCOMPARE(testGame_.getPiece({1, 4}), "R");
    bool result2 = testGame_.move({1, 4}, {3, 3}); // dest forbidden
    QVERIFY(result1 == false);
    QVERIFY(result2 == false);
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

void tst_gbtest::testMove_data()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
    QTest::addColumn<bool>("expectedResult");

    QTest::newRow("Invalid pos -> blocked move 1")
            << Location{1, 1} << Location{2, 2} << false;
    QTest::newRow("valid move 1") << Location{1, 0} << Location{1, 3} << true;

    QTest::newRow("blocked move 2") << Location{1, 4} << Location{1, 0} << false;

    QTest::newRow("valid move 2") << Location{1, 3} << Location{2, 2} << true;

    QTest::newRow("valid move 3") << Location{1, 4} << Location{1, 0} << true;

    QTest::newRow("out of bounds") << Location{5, 5} << Location{0, 0} << false;

}

void tst_gbtest::testMove()
{
    QFETCH(Location, start);
    QFETCH(Location, destination);
    QFETCH(bool, expectedResult);


    bool result = testGame_.move(start, destination);
    // if visualize the gameboard:
    // std::cout << testGame_.getBoardPrint();

    QCOMPARE(result, expectedResult);
}


QTEST_APPLESS_MAIN(tst_gbtest)

#include "tst_tst_gbtest.moc"

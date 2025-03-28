#include <QtTest>
// add necessary includes here
#include "../gameboard.hh"
#include "../button.hh"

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

    void init();
    // void cleanup();

    void testInitialFill();

    // loc: outside the border; forbidden loc; start/dest emptiness
    void testLocations_data();
    void testLocations();

    void testMoveSuccess();
    void testMoveFail();
    void testMoveSequential();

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

void tst_gbtest::init()
{
    testGame_ = GameBoard();
    testGame_.initialFill();
}

void tst_gbtest::testInitialFill()
{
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

void tst_gbtest::testLocations_data()
{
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

    GameBoard board;
    board.initialFill();

    bool result = board.isValidLocations(start, destination);

    QCOMPARE(result, expectedResult);
}

void tst_gbtest::testMoveSuccess()
{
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

void tst_gbtest::testMoveSequential()
{
    bool result1 = testGame_.move({1, 1}, {2, 2}); // invalid loc
    QVERIFY(result1 == false);
    bool result2 = testGame_.move({1, 0}, {1, 3}); // valid move
    QVERIFY(result2 == true);
    bool result3 = testGame_.move({1, 4}, {1, 0}); // blocked move
    QVERIFY(result3 == false);
    bool result4 = testGame_.move({1, 3}, {2, 2}); // valid move
    QVERIFY(result4 == true);
    bool result5 = testGame_.move({1, 4}, {1, 0}); // valid move
    QVERIFY(result5 == true);
    bool result6 = testGame_.move({5, 5}, {0, 0}); // out of bounds
    QVERIFY(result6 == false);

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

void tst_gbtest::testMove_data()
{
    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
    QTest::addColumn<bool>("expectedResult");

    QTest::newRow("Invalid pos -> blocked move 1")
            << Location{1, 1} << Location{3, 3} << false;
    QTest::newRow("valid move 1") << Location{0, 4} << Location{1, 3} << true;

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

    QCOMPARE(result, expectedResult);
}


QTEST_APPLESS_MAIN(tst_gbtest)

#include "tst_tst_gbtest.moc"

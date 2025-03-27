#include <QtTest>
// add necessary includes here
#include "../gameboard.hh"
#include "../button.hh"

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
    // loc: outside the border; forbidden loc; start/dest emptiness
    void testLocationsValid();
    void testLocationsInvalid();

    // void testMoveSuccess();
    // void testMoveFail();

    // data driven test
    void testMoveData();
    // void testMove();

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
}

void tst_gbtest::cleanupTestCase()
{
}

void tst_gbtest::init()
{
    testGame_.initialFill();
}

void tst_gbtest::testLocationsValid()
{
    bool result1 = testGame_.isValidLocations({0, 0}, {1, 1});
    bool result2 = testGame_.isValidLocations({0, 4}, {1, 2});
    bool result3 = testGame_.isValidLocations({3, 4}, {2, 2});

    QVERIFY(result1 == true);
    QVERIFY(result2 == true);
    QVERIFY(result3 == true);
}

void tst_gbtest::testLocationsInvalid()
{
    // outside the border
    bool result1 = testGame_.isValidLocations({0, 0}, {4, 5}); // dest outside
    bool result2 = testGame_.isValidLocations({4, 4}, {1, 2}); // start outside
    bool result3 = testGame_.isValidLocations({1, 5}, {5, 5}); // all outside

    QVERIFY(result1 == false);
    QVERIFY(result2 == false);
    QVERIFY(result3 == false);

    // forbidden location
    bool result4 = testGame_.isValidLocations({0, 0}, {0, 1}); // dest forbb.
    bool result5 = testGame_.isValidLocations({2, 1}, {1, 2}); // start forbb.
    bool result6 = testGame_.isValidLocations({0, 3}, {3, 3}); // all forbb.

    QVERIFY(result4 == false);
    QVERIFY(result5 == false);
    QVERIFY(result6 == false);

    // start/dest emptiness
    bool result7 = testGame_.isValidLocations({0, 0}, {0, 4}); // dest occp.
    bool result8 = testGame_.isValidLocations({1, 1}, {1, 3}); // start empt.
    bool result9 = testGame_.isValidLocations({2, 2}, {1, 4}); // both invalid

    QVERIFY(result7 == false);
    QVERIFY(result8 == false);
    QVERIFY(result9 == false);
}

void tst_gbtest::testMoveData()
{
    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("destination");
}


QTEST_APPLESS_MAIN(tst_gbtest)

#include "tst_tst_gbtest.moc"

// Automatic tests for viikko2: Arvauspeli oliopohjaisesti.
//
// Only the Game class is tested (main.cpp is not compiled into the tests).
// The tests create a Game, set the maximum with setMaxNumber(), feed guesses
// to play() through std::cin and compare the text written to std::cout line by
// line, exactly, with the expected output. The secret number is random, so
// every possible secret number 1..maxNumber is tried and the test passes if
// the output matches one of them exactly.
//
// Members are called through templates (see "Calling the class" below), so a
// class that is still incomplete compiles and only the related tests fail.

#include <QtTest>

#include <climits>
#include <concepts>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "Game.h"

// ---------------------------------------------------------------------------
// Expected texts, exactly as in the assignment.
// ---------------------------------------------------------------------------
namespace expected {
const std::string constructor = "CONSTRUCTOR: 0"; // maxNumber is still 0 in the constructor
std::string prompt(int max) { return "Anna arvaus 1-" + std::to_string(max); }
const std::string tooSmall = "Liian pieni";
const std::string tooBig = "Liian suuri";
const std::string right = "Oikea vastaus!";
const std::string destructor = "DESTRUCTOR";
} // namespace expected

// ---------------------------------------------------------------------------
// Class structure checks (class diagram). Evaluated at compile time but
// reported as normal test results so that a mismatch does not stop the build.
// (Templates are needed so that a private member gives "false", not a compile error.)
// ---------------------------------------------------------------------------
template<class T> concept PublicDefaultConstructor = std::is_default_constructible_v<T>;
template<class T> concept PublicBoolPlay = requires(T &g) {
    { g.play() } -> std::same_as<bool>;
};
template<class T> concept PublicSetMaxNumber = requires(T &g) {
    { g.setMaxNumber(10) } -> std::same_as<void>;
};
template<class T> concept PublicVoidCreateRandomNumber = requires(T &g) {
    { g.createRandomNumber() } -> std::same_as<void>;
};
template<class T> concept PublicGetResult = requires(T &g) {
    { g.getResult() } -> std::same_as<int>;
};
template<class T> concept PublicMaxNumber = requires(T &g) { g.maxNumber; };
template<class T> concept PublicRandomNumber = requires(T &g) { g.randomNumber; };
template<class T> concept PublicNumOfGuesses = requires(T &g) { g.numOfGuesses; };

constexpr bool hasPublicDefaultConstructor = PublicDefaultConstructor<Game>;
constexpr bool hasIntConstructor = std::is_constructible_v<Game, int>;
constexpr bool playIsPublicBool = PublicBoolPlay<Game>;
constexpr bool setMaxNumberIsPublicVoid = PublicSetMaxNumber<Game>;
constexpr bool createRandomNumberIsPublicVoid = PublicVoidCreateRandomNumber<Game>;
constexpr bool getResultIsPublicInt = PublicGetResult<Game>;
constexpr bool maxNumberIsPublic = PublicMaxNumber<Game>;
constexpr bool randomNumberIsPublic = PublicRandomNumber<Game>;
constexpr bool numOfGuessesIsPublic = PublicNumOfGuesses<Game>;

// The members every game test needs. If one is missing, the test says so
// instead of failing in a confusing way.
static const char *missingForGame()
{
    if (!hasPublicDefaultConstructor)
        return "Game() constructor is missing or wrong (it must be public and take no parameters)";
    if (!setMaxNumberIsPublicVoid)
        return "setMaxNumber(int) is missing or wrong (it must be public and return void)";
    if (!playIsPublicBool)
        return "play() is missing or wrong (it must be public and return bool)";
    return nullptr;
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
using GuessOrder = std::function<std::vector<int>(int max)>;
Q_DECLARE_METATYPE(GuessOrder)

static std::vector<int> ascending(int max)
{
    std::vector<int> v;
    for (int i = 1; i <= max; ++i)
        v.push_back(i);
    return v;
}

static std::vector<int> descending(int max)
{
    std::vector<int> v;
    for (int i = max; i >= 1; --i)
        v.push_back(i);
    return v;
}

static std::vector<std::string> splitLines(const std::string &text)
{
    std::vector<std::string> lines;
    std::string line;
    std::istringstream in(text);
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

// Output the game should print when the secret number is n.
static std::vector<std::string> expectedLines(int max, int n, const std::vector<int> &guesses)
{
    std::vector<std::string> lines{expected::constructor};
    for (int g : guesses) {
        lines.push_back(expected::prompt(max));
        if (g < n) {
            lines.push_back(expected::tooSmall);
        } else if (g > n) {
            lines.push_back(expected::tooBig);
        } else {
            lines.push_back(expected::right);
            break;
        }
    }
    lines.push_back(expected::destructor);
    return lines;
}

// Number of guesses made until (and including) the right one.
static int guessesUntil(int n, const std::vector<int> &guesses)
{
    int count = 0;
    for (int g : guesses) {
        ++count;
        if (g == n)
            break;
    }
    return count;
}

static std::string joinLines(const std::vector<std::string> &lines)
{
    std::string s;
    for (const auto &l : lines)
        s += "    | " + l + "\n";
    return s;
}

// ---------------------------------------------------------------------------
// Calling the class. Everything goes through templates so that a missing or
// private member only makes the related tests fail, not the whole build.
// ---------------------------------------------------------------------------
struct GameRun
{
    std::string output;
    bool ranOutOfInput = false;
    int playReturned = -1;          // 1 = true, 0 = false, -1 = not called
    int resultBeforePlay = INT_MIN; // getResult() before play(); INT_MIN if missing
    int result = INT_MIN;           // getResult() after play();  INT_MIN if missing
};

template<class G> int callGetResult(G &g)
{
    if constexpr (PublicGetResult<G>)
        return g.getResult();
    else
        return INT_MIN;
}

// Creates a Game on the stack, calls setMaxNumber(max) unless max is INT_MIN,
// plays it with the given input and returns everything printed, including the
// destructor's message.
template<class G> GameRun runGameAs(int max, const std::vector<int> &guesses)
{
    GameRun run;
    if constexpr (PublicDefaultConstructor<G> && PublicSetMaxNumber<G> && PublicBoolPlay<G>) {
        std::string input;
        for (int g : guesses)
            input += std::to_string(g) + "\n";

        std::istringstream fakeIn(input);
        std::ostringstream fakeOut;
        std::streambuf *oldIn = std::cin.rdbuf(fakeIn.rdbuf());
        std::streambuf *oldOut = std::cout.rdbuf(fakeOut.rdbuf());
        const auto oldExceptions = std::cin.exceptions();
        std::cin.clear();
        // Reading past the given guesses throws instead of looping forever.
        std::cin.exceptions(std::ios::failbit | std::ios::badbit);

        try {
            G game;
            if (max != INT_MIN)
                game.setMaxNumber(max);
            run.resultBeforePlay = callGetResult(game);
            run.playReturned = game.play() ? 1 : 0;
            run.result = callGetResult(game);
        } catch (const std::ios_base::failure &) {
            run.ranOutOfInput = true;
        }

        std::cin.exceptions(oldExceptions);
        std::cin.clear();
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        run.output = fakeOut.str();
    }
    return run;
}

static GameRun runGame(int max, const std::vector<int> &guesses)
{
    return runGameAs<Game>(max, guesses);
}

// Finds the secret number n (1..max) whose expected output equals the actual
// output. Returns 0 and fills best/bestPrefix with the closest candidate if none does.
static int matchSecret(int max, const std::vector<int> &guesses,
                       const std::vector<std::string> &actual,
                       std::vector<std::string> &best, size_t &bestPrefix)
{
    for (int n = 1; n <= max; ++n) {
        std::vector<std::string> exp = expectedLines(max, n, guesses);
        if (exp == actual)
            return n;
        size_t prefix = 0;
        while (prefix < exp.size() && prefix < actual.size() && exp[prefix] == actual[prefix])
            ++prefix;
        if (best.empty() || prefix > bestPrefix) {
            bestPrefix = prefix;
            best = exp;
        }
    }
    return 0;
}

static QString ranOutMessage(int max, const std::vector<std::string> &actual)
{
    return QString("play() kept asking for guesses after all numbers 1-%1 were guessed. "
                   "It should stop at the right answer (is the secret number between 1 and %1?).\n"
                   "  Output was:\n%2")
        .arg(max)
        .arg(QString::fromStdString(joinLines(actual)));
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------
class TestGame : public QObject
{
    Q_OBJECT

private slots:
    void classStructure();
    void fullGame_data();
    void fullGame();
    void invalidMax_data();
    void invalidMax();
    void getResult_data();
    void getResult();
};

void TestGame::classStructure()
{
    QVERIFY2(hasPublicDefaultConstructor, "Game() constructor must be public and take no parameters");
    QVERIFY2(!hasIntConstructor, "Game should only have the Game() constructor (the maximum is set with setMaxNumber())");
    QVERIFY2(playIsPublicBool, "play() must be public and return bool");
    QVERIFY2(setMaxNumberIsPublicVoid, "setMaxNumber(int) must be public and return void");
    QVERIFY2(createRandomNumberIsPublicVoid, "createRandomNumber() must be public and return void");
    QVERIFY2(getResultIsPublicInt, "getResult() must be public and return int");
    QVERIFY2(!maxNumberIsPublic, "maxNumber must be private");
    QVERIFY2(!randomNumberIsPublic, "randomNumber must be private");
    QVERIFY2(!numOfGuessesIsPublic, "numOfGuesses must be private");
}

void TestGame::fullGame_data()
{
    QTest::addColumn<int>("max");
    QTest::addColumn<GuessOrder>("order");

    QTest::newRow("max 10, guesses 1,2,3...") << 10 << GuessOrder(ascending);
    QTest::newRow("max 10, guesses 10,9,8...") << 10 << GuessOrder(descending);
    QTest::newRow("max 2, guesses 2,1") << 2 << GuessOrder(descending);
    QTest::newRow("max 100, guesses 1,2,3...") << 100 << GuessOrder(ascending);
    QTest::newRow("max 37, guesses 37,36,35...") << 37 << GuessOrder(descending);
}

void TestGame::fullGame()
{
    QFETCH(int, max);
    QFETCH(GuessOrder, order);

    if (const char *missing = missingForGame())
        QFAIL(missing);

    const std::vector<int> guesses = order(max);

    // Play several times so that different secret numbers get tested.
    for (int round = 1; round <= 20; ++round) {
        const GameRun run = runGame(max, guesses);
        const std::vector<std::string> actual = splitLines(run.output);

        if (run.ranOutOfInput)
            QFAIL(qPrintable(ranOutMessage(max, actual)));

        std::vector<std::string> best;
        size_t bestPrefix = 0;
        if (matchSecret(max, guesses, actual, best, bestPrefix) == 0) {
            const size_t i = bestPrefix;
            const QString exp = i < best.size() ? QString::fromStdString(best[i])
                                                : QString("<no more lines>");
            const QString act = i < actual.size() ? QString::fromStdString(actual[i])
                                                  : QString("<no more lines>");
            QFAIL(qPrintable(QString("Output differs on line %1 (setMaxNumber(%2), round %3)\n"
                                     "  Expected: \"%4\"\n"
                                     "  Actual:   \"%5\"\n"
                                     "  Expected output:\n%6"
                                     "  Actual output:\n%7")
                                 .arg(i + 1)
                                 .arg(max)
                                 .arg(round)
                                 .arg(exp, act)
                                 .arg(QString::fromStdString(joinLines(best)),
                                      QString::fromStdString(joinLines(actual)))));
        }

        if (run.playReturned != 1)
            QFAIL(qPrintable(QString("play() returned false after a finished game "
                                     "(setMaxNumber(%1)); it should return true")
                                 .arg(max)));
    }
}

void TestGame::invalidMax_data()
{
    // INT_MIN = setMaxNumber() is not called at all, so maxNumber stays 0.
    QTest::addColumn<int>("max");
    QTest::newRow("setMaxNumber not called") << INT_MIN;
    QTest::newRow("setMaxNumber(1)") << 1;
    QTest::newRow("setMaxNumber(-5)") << -5;
}

void TestGame::invalidMax()
{
    QFETCH(int, max);

    if (const char *missing = missingForGame())
        QFAIL(missing);

    const QString call = max == INT_MIN ? QString("without setMaxNumber()")
                                        : QString("with setMaxNumber(%1)").arg(max);

    // No input at all: play() must not ask anything.
    const GameRun run = runGame(max, {});
    const std::vector<std::string> actual = splitLines(run.output);

    if (run.ranOutOfInput)
        QFAIL(qPrintable(QString("play() %1 asked for guesses, but it should return false "
                                 "right away when maxNumber is less than 2.\n  Output was:\n%2")
                             .arg(call, QString::fromStdString(joinLines(actual)))));

    const std::vector<std::string> exp{expected::constructor, expected::destructor};
    if (actual != exp)
        QFAIL(qPrintable(QString("play() %1 should print nothing.\n"
                                 "  Expected output:\n%2  Actual output:\n%3")
                             .arg(call,
                                  QString::fromStdString(joinLines(exp)),
                                  QString::fromStdString(joinLines(actual)))));

    if (run.playReturned != 0)
        QFAIL(qPrintable(QString("play() %1 returned true; it should return false when "
                                 "maxNumber is less than 2")
                             .arg(call)));

    if (getResultIsPublicInt && run.result != 0)
        QFAIL(qPrintable(QString("getResult() returned %1 after play() %2; no guesses were made, "
                                 "so it should be 0")
                             .arg(run.result)
                             .arg(call)));
}

void TestGame::getResult_data()
{
    QTest::addColumn<int>("max");
    QTest::addColumn<GuessOrder>("order");

    QTest::newRow("max 10, guesses 1,2,3...") << 10 << GuessOrder(ascending);
    QTest::newRow("max 37, guesses 37,36,35...") << 37 << GuessOrder(descending);
    QTest::newRow("max 2, guesses 1,2") << 2 << GuessOrder(ascending);
}

void TestGame::getResult()
{
    QFETCH(int, max);
    QFETCH(GuessOrder, order);

    if (!getResultIsPublicInt)
        QFAIL("getResult() is missing or wrong (it must be public and return int)");
    if (const char *missing = missingForGame())
        QFAIL(missing);

    const std::vector<int> guesses = order(max);

    for (int round = 1; round <= 20; ++round) {
        const GameRun run = runGame(max, guesses);
        const std::vector<std::string> actual = splitLines(run.output);

        if (run.ranOutOfInput)
            QFAIL(qPrintable(ranOutMessage(max, actual)));

        if (run.resultBeforePlay != 0)
            QFAIL(qPrintable(QString("getResult() returned %1 before play() was called, but no "
                                     "guesses had been made yet (is numOfGuesses set to 0 in the "
                                     "constructor?)")
                                 .arg(run.resultBeforePlay)));

        // Which secret number did this game have? (Known only if the output is right;
        // otherwise the guesses are counted from the prompts.)
        std::vector<std::string> best;
        size_t bestPrefix = 0;
        const int n = matchSecret(max, guesses, actual, best, bestPrefix);
        int made = 0;
        if (n > 0) {
            made = guessesUntil(n, guesses);
        } else {
            for (const auto &line : actual)
                if (line == expected::prompt(max))
                    ++made;
        }

        if (run.result != made)
            QFAIL(qPrintable(QString("getResult() returned %1, but %2 guesses were made "
                                     "(setMaxNumber(%3), round %4)")
                                 .arg(run.result)
                                 .arg(made)
                                 .arg(max)
                                 .arg(round)));
    }
}

QTEST_APPLESS_MAIN(TestGame)
#include "tst_game.moc"

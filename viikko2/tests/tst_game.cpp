// Automatic tests for viikko2: Arvauspeli oliopohjaisesti.
//
// The tests feed guesses to Game::play() through std::cin and compare the
// text written to std::cout line by line, exactly, with the expected output.
// The secret number is random, so every possible secret number 1..maxNumber
// is tried and the test passes if the output matches one of them exactly.
// The getters are tested separately: getRandomNumber() must return the number
// that play() accepted as right, and getResult() the number of guesses.
// (main.cpp, which prints the final result line, is not tested.)

#include <QtTest>

#include <climits>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "Game.h"

// ---------------------------------------------------------------------------
// Expected texts, exactly as in the assignment's example screenshot.
// ---------------------------------------------------------------------------
namespace expected {
std::string constructor(int max)
{
    return "GAME CONSTRUCTOR: object initialized with " + std::to_string(max)
           + " as a maximum value";
}
std::string prompt(int max) { return "Give your guess between 1-" + std::to_string(max); }
const std::string tooSmall = "Your guess is too small";
const std::string tooBig = "Your guess is too big";
const std::string rightPrefix = "Your quess is right = ";
std::string right(int n) { return rightPrefix + std::to_string(n); }
const std::string destructor = "GAME DESTRUCTOR: object cleared from stack memory";
} // namespace expected

// ---------------------------------------------------------------------------
// Class structure checks (class diagram). Evaluated at compile time but
// reported as normal test results so that a mismatch does not stop the build.
// ---------------------------------------------------------------------------
constexpr bool hasPublicIntConstructor = std::is_constructible_v<Game, int>;
constexpr bool hasNoDefaultConstructor = !std::is_default_constructible_v<Game>;
// (Templates are needed so that a private member gives "false", not a compile error.)
template<class T> concept PublicVoidPlay = requires(T &g) {
    { g.play() } -> std::same_as<void>;
};
template<class T> concept PublicGetRandomNumber = requires(T &g) {
    { g.getRandomNumber() } -> std::same_as<int>;
};
template<class T> concept PublicGetResult = requires(T &g) {
    { g.getResult() } -> std::same_as<int>;
};
template<class T> concept PublicMaxNumber = requires(T &g) { g.maxNumber; };
template<class T> concept PublicPlayerGuess = requires(T &g) { g.playerGuess; };
template<class T> concept PublicRandomNumber = requires(T &g) { g.randomNumber; };
template<class T> concept PublicNumOfGuesses = requires(T &g) { g.numOfGuesses; };

constexpr bool playIsPublicVoid = PublicVoidPlay<Game>;
constexpr bool getRandomNumberIsPublicInt = PublicGetRandomNumber<Game>;
constexpr bool getResultIsPublicInt = PublicGetResult<Game>;
constexpr bool maxNumberIsPublic = PublicMaxNumber<Game>;
constexpr bool playerGuessIsPublic = PublicPlayerGuess<Game>;
constexpr bool randomNumberIsPublic = PublicRandomNumber<Game>;
constexpr bool numOfGuessesIsPublic = PublicNumOfGuesses<Game>;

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
    std::vector<std::string> lines{expected::constructor(max)};
    int count = 0;
    for (int g : guesses) {
        lines.push_back(expected::prompt(max));
        ++count;
        if (g < n) {
            lines.push_back(expected::tooSmall);
        } else if (g > n) {
            lines.push_back(expected::tooBig);
        } else {
            lines.push_back(expected::right(n));
            break;
        }
    }
    lines.push_back(expected::destructor);
    return lines;
}

struct GameRun
{
    std::string output;
    bool ranOutOfInput = false;
    int randomNumber = INT_MIN; // from getRandomNumber(), INT_MIN if missing
    int result = INT_MIN;       // from getResult(), INT_MIN if missing
};

// Templates: if a getter is missing, these still compile (and return INT_MIN).
template<class G> int callGetRandomNumber(G &g)
{
    if constexpr (PublicGetRandomNumber<G>)
        return g.getRandomNumber();
    else
        return INT_MIN;
}
template<class G> int callGetResult(G &g)
{
    if constexpr (PublicGetResult<G>)
        return g.getResult();
    else
        return INT_MIN;
}

// Creates a Game on the stack, plays it with the given input and returns
// everything printed, including the destructor's message.
static GameRun runGame(int max, const std::vector<int> &guesses)
{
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

    GameRun run;
    try {
        Game game(max);
        game.play();
        run.randomNumber = callGetRandomNumber(game);
        run.result = callGetResult(game);
    } catch (const std::ios_base::failure &) {
        run.ranOutOfInput = true;
    }

    std::cin.exceptions(oldExceptions);
    std::cin.clear();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    run.output = fakeOut.str();
    return run;
}

static std::string joinLines(const std::vector<std::string> &lines)
{
    std::string s;
    for (const auto &l : lines)
        s += "    | " + l + "\n";
    return s;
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
    void getters_data();
    void getters();
};

void TestGame::classStructure()
{
    QVERIFY2(hasPublicIntConstructor, "Game(int) constructor must be public");
    QVERIFY2(hasNoDefaultConstructor, "Game should only have the Game(int) constructor");
    QVERIFY2(playIsPublicVoid, "play() must be public and return void");
    QVERIFY2(getRandomNumberIsPublicInt, "getRandomNumber() must be public and return int");
    QVERIFY2(getResultIsPublicInt, "getResult() must be public and return int");
    QVERIFY2(!maxNumberIsPublic, "maxNumber must be private");
    QVERIFY2(!playerGuessIsPublic, "playerGuess must be private");
    QVERIFY2(!randomNumberIsPublic, "randomNumber must be private");
    QVERIFY2(!numOfGuessesIsPublic, "numOfGuesses must be private");
}

void TestGame::fullGame_data()
{
    QTest::addColumn<int>("max");
    QTest::addColumn<GuessOrder>("order");

    QTest::newRow("max 10, guesses 1,2,3...") << 10 << GuessOrder(ascending);
    QTest::newRow("max 10, guesses 10,9,8...") << 10 << GuessOrder(descending);
    QTest::newRow("max 1, guess 1") << 1 << GuessOrder(ascending);
    QTest::newRow("max 100, guesses 1,2,3...") << 100 << GuessOrder(ascending);
    QTest::newRow("max 37, guesses 37,36,35...") << 37 << GuessOrder(descending);
}

void TestGame::fullGame()
{
    QFETCH(int, max);
    QFETCH(GuessOrder, order);

    const std::vector<int> guesses = order(max);

    // Play several times so that different secret numbers get tested.
    for (int round = 1; round <= 20; ++round) {
        const GameRun run = runGame(max, guesses);
        const std::vector<std::string> actual = splitLines(run.output);

        if (run.ranOutOfInput) {
            QFAIL(qPrintable(QString("play() kept asking for guesses after all numbers 1-%1 "
                                     "were guessed. It should stop at the right answer.\n"
                                     "  Output was:\n%2")
                                 .arg(max)
                                 .arg(QString::fromStdString(joinLines(actual)))));
        }

        // Find the secret number whose expected output matches best.
        std::vector<std::string> best;
        size_t bestPrefix = 0;
        bool matched = false;
        for (int n = 1; n <= max && !matched; ++n) {
            std::vector<std::string> exp = expectedLines(max, n, guesses);
            if (exp == actual) {
                matched = true;
                break;
            }
            size_t prefix = 0;
            while (prefix < exp.size() && prefix < actual.size() && exp[prefix] == actual[prefix])
                ++prefix;
            if (best.empty() || prefix > bestPrefix) {
                bestPrefix = prefix;
                best = exp;
            }
        }

        if (!matched) {
            const size_t i = bestPrefix;
            const QString exp = i < best.size() ? QString::fromStdString(best[i])
                                                : QString("<no more lines>");
            const QString act = i < actual.size() ? QString::fromStdString(actual[i])
                                                  : QString("<no more lines>");
            QFAIL(qPrintable(QString("Output differs on line %1 (round %2)\n"
                                     "  Expected: \"%3\"\n"
                                     "  Actual:   \"%4\"\n"
                                     "  Expected output:\n%5"
                                     "  Actual output:\n%6")
                                 .arg(i + 1)
                                 .arg(round)
                                 .arg(exp, act)
                                 .arg(QString::fromStdString(joinLines(best)),
                                      QString::fromStdString(joinLines(actual)))));
        }
    }
}

void TestGame::getters_data()
{
    QTest::addColumn<int>("max");
    QTest::addColumn<GuessOrder>("order");

    QTest::newRow("max 10, guesses 1,2,3...") << 10 << GuessOrder(ascending);
    QTest::newRow("max 37, guesses 37,36,35...") << 37 << GuessOrder(descending);
    QTest::newRow("max 1, guess 1") << 1 << GuessOrder(ascending);
}

void TestGame::getters()
{
    QFETCH(int, max);
    QFETCH(GuessOrder, order);

    if (!getRandomNumberIsPublicInt)
        QFAIL("getRandomNumber() is missing (it must be public and return int)");
    if (!getResultIsPublicInt)
        QFAIL("getResult() is missing (it must be public and return int)");

    const std::vector<int> guesses = order(max);

    for (int round = 1; round <= 20; ++round) {
        const GameRun run = runGame(max, guesses);
        const std::vector<std::string> actual = splitLines(run.output);

        if (run.ranOutOfInput)
            QFAIL(qPrintable(QString("play() kept asking for guesses after all numbers 1-%1 "
                                     "were guessed. It should stop at the right answer.")
                                 .arg(max)));

        // The guess that play() accepted as right.
        int accepted = INT_MIN;
        for (const auto &line : actual)
            if (line.rfind(expected::rightPrefix, 0) == 0)
                accepted = std::atoi(line.c_str() + expected::rightPrefix.size());
        if (accepted == INT_MIN)
            QFAIL(qPrintable(QString("play() never printed \"%1<number>\".\n  Output was:\n%2")
                                 .arg(QString::fromStdString(expected::rightPrefix),
                                      QString::fromStdString(joinLines(actual)))));

        if (run.randomNumber < 1 || run.randomNumber > max)
            QFAIL(qPrintable(QString("getRandomNumber() returned %1, but it must be between 1 and %2 "
                                     "(round %3)")
                                 .arg(run.randomNumber).arg(max).arg(round)));
        if (run.randomNumber != accepted)
            QFAIL(qPrintable(QString("getRandomNumber() returned %1, but play() accepted %2 as the "
                                     "right answer (round %3)")
                                 .arg(run.randomNumber).arg(accepted).arg(round)));

        // Number of guesses made until the right one.
        int count = 0;
        for (int g : guesses) {
            ++count;
            if (g == accepted)
                break;
        }
        if (run.result != count)
            QFAIL(qPrintable(QString("getResult() returned %1, but %2 guesses were made "
                                     "(guesses %3, right answer %4, round %5)")
                                 .arg(run.result).arg(count)
                                 .arg(max == 1 ? QString("1")
                                               : guesses.front() == 1 ? QString("1,2,3...")
                                                                      : QString("%1,%2,%3...")
                                                                            .arg(max).arg(max - 1).arg(max - 2))
                                 .arg(accepted).arg(round)));
    }
}

QTEST_APPLESS_MAIN(TestGame)
#include "tst_game.moc"

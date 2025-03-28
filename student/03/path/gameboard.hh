/* GameBoard (class)
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *
 * */
#ifndef GAMEBOARD_HH
#define GAMEBOARD_HH

#include <vector>
#include <set>
#include <memory>
#include "button.hh"

// Gameboard size
const unsigned int ROWS = 5;
const unsigned int COLUMNS = 4;

// Given in our Plussa but modified:
// added "!="
struct Location
{
    unsigned int x;
    unsigned int y;
    bool operator==(const Location& rhs) const{
        return (x == rhs.x) && (y == rhs.y);
    }
    bool operator!=(const Location& rhs) const{
        return !((x == rhs.x) && (y == rhs.y));
    }
    bool operator<(const Location& rhs) const{
        return (x < rhs.x) or (x == rhs.x and y < rhs.y);
    }
};

class GameBoard
{
public:
    /**
     * @brief GameBoard - Constructor,
     * makes the ROWS * COLUMNS size of game board
     */
    GameBoard();

    /**
     * @brief ~GameBoard - Destructor
     */
    virtual ~GameBoard();

    /**
     * @brief initialFill - Fill the gameboard initially:
     * all green buttons are put on the top row
     * and all red buttons on the bottom rows, other locations are nullptrs.
     */
    void initialFill();

    /**
     * @brief print - Print the gameboard.
     */
    void print() const;

    /**
     * @brief isGameOver - Check if all red buttons are on the top row
     * and all green buttons are on the bottom row.
     * @return true/false specifying if the game is over.
     */
    bool isGameOver() const;

    /**
     * @brief isValidLocations - Check the validity of given locations.
     * To be valid, a location must be inside the gameboard,
     * it must not be an unused location, and the start
     * must have a button, and the destination must not have a button.
     * (Implicitly also check that p1 and p2 are not the same points.)
     * @param start - the location of start pt
     * @param destination - the location of dest pt
     * @return true only when both the given locations are valid
     */
    bool isValidLocations(const Location& start,
                          const Location& destination) const;

    /**
     * @brief move - If available, move a button from the start location to
     * the destination one. A move may consists of horizontal and
     * vertical steps.
     * @param start - the location of start pt
     * @param destination - the location of dest pt
     * @return true, if move is possible, i.e. if there is a valid path
     * between the given locations.
     */
    bool move(const Location& start, const Location& destination);

    /**
     * @brief getBoardPrint - For test only:
     * use the same logic of print() method to get the string of
     * how the current game board will be printed like
     * @return the string of current game board's visualization
     */
    std::string getBoardPrint();

    /**
     * @brief getPiece - For test only:
     * get the string sign of the specific button with the given location
     * @param node - the position we want to check
     * @return the string sign G/R for GREEN/RED button, o for empty
     */
    std::string getPiece(const Location& node);

private:
    /**
     * @brief board_ is a 2-dim vector, representing our game board.
     * board_[0][0] represents the top left corner position.
     * In this case, the y-coord is the outer index of this 2-dim vector,
     * and the x-coord is the inner index.
     * (And index should be one less than the coord, which has been mapped
     * in the main.cpp. The whole GameBoard class follows this logic.)
     */
    std::vector<std::vector<std::shared_ptr<Button>>> board_;

    /**
     * @brief invalidLoc_ is a set, storing all the locations that
     * are not available but in the range of indexes
     * i.e. all the forbidden (unavailable) locations on the gameboard
     * which are not the out of bounds ones
     * (arranged in a visualized way)
     */
    std::set<Location> invalidLoc_ =
            {{0, 1}, /*o*/ {2, 1}, {3, 1},
             {0, 2}, /*o*/  /*o*/  {3, 2},
             {0, 3}, /*o*/ {2, 3}, {3, 3}};

    /**
     * @brief isValidPath is a helper function
     * checking whether the given start point can form a available path
     * with the destination point, using BFS idea.
     * Each position (node) may either be reachable or blocked.
     * Only when the node is empty and VALID, we consider it as reachable
     * and record. After BFS ends, we have a list of all reachable nodes
     * with the given start node. Then we search for the dest node among
     * the list to determine if the path exists.
     * @param start - the location of start pt
     * @param destination - the location of dest pt
     * @return true only when there is a path between start and dest
     */
    bool isValidPath(const Location& start, const Location& destination);

};

#endif // GAMEBOARD_HH

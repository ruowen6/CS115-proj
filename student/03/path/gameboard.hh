/*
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

// Given in our Plussa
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
    // here the comparison is not as same as what was given in Plussa
    // the y-coord decides far or near
    bool operator<(const Location& rhs) const{
        return (y < rhs.y) || (y == rhs.y && x < rhs.x);
    }
};

class GameBoard
{
public:
    // Constructor
    GameBoard();

    // Destructor
    virtual ~GameBoard();

    // Fill the gameboard initially: all green buttons are put on the top row
    // and all red buttons on the bottom rows, other locations are nullptrs.
    void initialFill();

    // Print the gameboard.
    void print() const;

    // Return true, if the game is over, i.e. if all red buttons are on the
    // top row and all green buttons are on the bottom row.
    bool isGameOver() const;

    // Check the validity of given locations. To be valid, a location must be
    // inside the gameboard, it must not be an unused location, and the start
    // must have a button, and the destination must not have a button.
    // (Implicitly also check that p1 and p2 are not the same points.)
    // Returns true, if both the given locations are valid.
    bool isValidLocations(const Location& start,
                          const Location& destination) const;

    // If possible, move a button from the start location to the destination
    // one. A move may consists of horizontal and vertical steps.
    // Return true, if move is possible, i.e. if there is a path between
    // the given locations.
    bool move(const Location& start, const Location& destination);

    // For test only: use the same logic of print() method to
    // get the string of how the game board will be printed like
    std::string getBoardPrint();

    // For test only: get the string sign of the specific button
    // with the given location
    std::string getPiece(const Location& node);

private:
    // board_[0][0] represents the left up most position
    // In this case, the y-coord is the outer index of this 2-dim vetor,
    // and the x-coord is the inner index.
    // (And index should be one less than the coord, which has been mapped
    // in the main.cpp. The whole GameBoard class follows this logic.)
    std::vector<std::vector<std::shared_ptr<Button>>> board_;

    // Forbidden locations:
    // A set stores all the forbidden locations on the gameboard which
    // are not the out of bounds ones
    std::set<Location> invalidLoc_ =
            {{0, 1}, /*o*/ {2, 1}, {3, 1},
             {0, 2}, /*o*/  /*o*/  {3, 2},
             {0, 3}, /*o*/ {2, 3}, {3, 3}};

    // This helper function checks whether the given start point can
    // form a available path with the destination point, using BFS idea.
    // Each position (node) may either be reachable or blocked.
    // Only when the node is empty and valid, we consider it as reachable
    // and record. After BFS ends, we have a list of all reachable nodes
    // with the given start node. Then we search for the dest node among
    // the list to determine if the path exists.
    bool isValidPath(const Location& start, const Location& destination);

};

#endif // GAMEBOARD_HH

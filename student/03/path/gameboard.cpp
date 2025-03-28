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
#include "gameboard.hh"
#include <iostream>
#include <queue>

// direction offset, to implement the up/down/left/right neighbors
// of the current node in BFS
const int DX[4] = {0, 0, -1, 1};
const int DY[4] = {-1, 1, 0, 0};

GameBoard::GameBoard()
{
    // form a ROWS * COLUMNS size game board
    board_.resize(ROWS);
    for (auto& row : board_) {
        row.resize(COLUMNS, nullptr);
    }
}

GameBoard::~GameBoard()
{
}

void GameBoard::initialFill()
{
    // Initialize the empty game board
    board_.resize(ROWS);
    for (auto& row : board_) {
        row.resize(COLUMNS, nullptr);
    }
    // top row: full of greens
    for(auto& top : board_[0]){
        top = std::make_shared<Button>(ButtonColor::GREEN);
    }
    // bottom row: full of reds
    for(auto& bottom : board_[ROWS - 1]){
        bottom = std::make_shared<Button>(ButtonColor::RED);
    }
}

void GameBoard::print() const
{
    // col head nums
    std::cout << "===============" << std::endl
              << "|   | 1 2 3 4 |" << std::endl
              << "---------------" << std::endl;

    for(unsigned int i = 0; i < ROWS; i++){
        // row head nums
        std::cout << "| " << i + 1 << " | ";
        for(unsigned int j = 0; j < COLUMNS; j++){
            std::string sign;
            Location currentLoc = {j, i};
            // if the current location is forbidden
            if(invalidLoc_.find(currentLoc) != invalidLoc_.end()){
                sign = " ";
            }
            // no button
            else if(board_[i][j] == nullptr){sign = "o";}
            // has button here
            else {sign = board_[i][j]->getSymbol();}
            std::cout << sign << " ";
        }
        std::cout << "|" << std::endl;
    }
    std::cout << "===============" << std::endl;
}

bool GameBoard::isGameOver() const
{
    // check if top row: no empty and full of reds
    for(auto& top : board_[0]){
        if(!top){return false;}
        if(top->getColor() != ButtonColor::RED){
            return false;
        }
    }
    // check if bottom row: no empty and full of greens
    for(auto& top : board_[ROWS - 1]){
        if(!top){return false;}
        if(top->getColor() != ButtonColor::GREEN){
            return false;
        }
    }
    return true;
}

bool GameBoard::isValidLocations(const Location& start,
                                 const Location& destination) const
{
    // case: same points start and des
    if(start == destination){return false;}
    // case: out of bounds
    std::vector<unsigned int> checkListX = {start.x, destination.x};
    std::vector<unsigned int> checkListY = {start.y, destination.y};
    for(auto& i : checkListX){
        if(i >= COLUMNS){return false;}
    }
    for(auto& j : checkListY){
        if(j >= ROWS){return false;}
    }

    // case: at least one of the start/des pt are on the forbidden pos
    if(invalidLoc_.find(start) != invalidLoc_.end()
            || invalidLoc_.find(destination) != invalidLoc_.end()){
        return false;
    }
    // case: start pt is empty
    if(board_[start.y][start.x] == nullptr){return false;}
    // case: dest pt is NOT empty
    if(board_[destination.y][destination.x] != nullptr){return false;}

    return true;
}

bool GameBoard::move(const Location &start, const Location &destination)
{
    if(!isValidLocations(start, destination)){return false;}
    if(!isValidPath(start, destination)){return false;}
    // only when the locations and path are available,
    // remove the button at start; add the same button at dest
    std::shared_ptr<Button> currentButton = board_[start.y][start.x];
    board_[start.y][start.x] = nullptr;
    board_[destination.y][destination.x] = currentButton;
    return true;
}

// for test only; same to print()
std::string GameBoard::getBoardPrint()
{
    std::string toBePrinted = "";
    toBePrinted += "===============\n";
    toBePrinted += "|   | 1 2 3 4 |\n";
    toBePrinted += "---------------\n";

    for(unsigned int i = 0; i < ROWS; i++){
        toBePrinted += "| " + std::to_string(i + 1) + " | ";
        for(unsigned int j = 0; j < COLUMNS; j++){
            std::string sign;
            Location currentLoc = {j, i};
            // if the current location is invalid
            if(invalidLoc_.find(currentLoc) != invalidLoc_.end()){
                sign = " ";
            }
            else if(board_[i][j] == nullptr){sign = "o";}
            else {sign = board_[i][j]->getSymbol();}
            toBePrinted += sign + " ";
        }
        toBePrinted += "|\n";
    }

    toBePrinted += "===============\n";
    return toBePrinted;
}

// for test only
std::string GameBoard::getPiece(const Location& node)
{
    // when the node is one of the forbidden ones
    if(invalidLoc_.find(node) != invalidLoc_.end()){
        return "x"; // NOT the game's logic!! only for easier test
    }
    // when out of the game board bounds
    if(node.x >= COLUMNS || node.y >= ROWS){
        return "x";
    }
    // when the position is valid and empty
    if(!board_[node.y][node.x]){
        return "o";
    }
    // when there is a button here
    return board_[node.y][node.x]->getSymbol();
}


// --- Below is my private function for checking if the path is valid ---

/* Main idea: BFS
 * Only when the neighbor node...
 * 1. ...is still at the gameboard
 * 2. ...is at the valid position
 * 3. ...is not occupied by other buttons
 * then we consider the node as reachable
 * and if it
 * 4. ...is unvisited
 * then we handle it (BFS logic)
 * After BFS, if the destination is not in the visited record,
 * then it's obviously not reachable,
 * thus is an invalid path
 */
bool GameBoard::isValidPath(const Location &start,
                            const Location &destination)
{
    // invalid loc can't form valid path
    if(!isValidLocations(start, destination)){return false;}
    // BFS starts
    // visited record
    std::set<Location> visited;
    // a queue for handling nodes; FIFO
    std::queue<Location> handleQ;
    // initialize the queue
    handleQ.push(start);

    while (!handleQ.empty()) {
        Location currentNode = handleQ.front();
        handleQ.pop();
        // the dest is being accessing right now, i.e. dest must be reachable
        if(currentNode == destination){return true;}

        // visit the neighbor nodes
        for(int i = 0; i < 4; i++){
            // up/down/left/right neighbors of the current node
            int xOfNeighbor = currentNode.x + DX[i];
            int yOfNeighbor = currentNode.y + DY[i];
            // case: out of the border?
            // then it is not a valid neighbor, no need to handle
            if(xOfNeighbor < 0 || xOfNeighbor >= (int)COLUMNS
                    || yOfNeighbor < 0 || yOfNeighbor >= (int)ROWS){
                continue;
            }
            // case: invalid position?
            // then it is not a valid neighbor, no need to handle
            Location currNeighbor
                    = {(unsigned int)xOfNeighbor, (unsigned int)yOfNeighbor};
            if(invalidLoc_.find(currNeighbor) != invalidLoc_.end()){
                continue;
            }
            // case: not empty? (not nullptr)
            // then it is not a valid neighbor, no need to handle
            if(currNeighbor != start // it may happen and should not affect
                    && board_[yOfNeighbor][xOfNeighbor] != nullptr){
                continue;
            }
            // case: visited?
            // then no need to handle again
            if(visited.find(currNeighbor) != visited.end()){
                continue;
            }
            // now we can assure that this neighbor node "exists"
            // and unvisited
            visited.insert(currNeighbor);
            handleQ.push(currNeighbor);
        }
    }// ... BFS ends.

    // If the reachable locations list has our target dest pt
    // i.e. with the given start pt, the dest pt is reachable
    // then it's a valid path
    if(visited.find(destination) != visited.end()){
        return true;
    }
    return false;
}

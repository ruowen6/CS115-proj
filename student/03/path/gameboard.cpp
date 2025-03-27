#include "gameboard.hh"
#include <iostream>
#include <queue>

const int DX[4] = {0, 0, -1, 1};
const int DY[4] = {-1, 1, 0, 0};

GameBoard::GameBoard()
{
}

GameBoard::~GameBoard()
{
}

void GameBoard::initialFill()
{
    // form a ROWS * COLUMNS size game board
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
    std::cout << "===============" << std::endl
              << "|   | 1 2 3 4 |" << std::endl
              << "---------------" << std::endl;

    for(unsigned int i = 0; i < ROWS; i++){
        std::cout << "| " << i + 1 << " | ";
        for(unsigned int j = 0; j < COLUMNS; j++){
            std::string sign;
            Location currentLoc = {j, i};
            // if the current location is invalid
            if(invalidLoc_.find(currentLoc) != invalidLoc_.end()){
                sign = " ";
            }
            else if(board_[i][j] == nullptr){sign = "o";}
            else {sign = board_[i][j]->getSymbol();}
            std::cout << sign << " ";
        }
        std::cout << "|" << std::endl;
    }

    std::cout << "===============" << std::endl;

}

bool GameBoard::isGameOver() const
{
    // top row: full of reds
    for(auto& top : board_[0]){
        if(!top){return false;}
        if(top->getColor() != ButtonColor::RED){
            return false;
        }
    }
    // bottom row: full of greens
    for(auto& top : board_[ROWS - 1]){
        if(!top){return false;}
        if(top->getColor() != ButtonColor::GREEN){
            return false;
        }
    }
    return true;
}

bool GameBoard::isValidLocations(const Location& start, const Location& destination) const
{
    // same points start and des
    if(start == destination){return false;}
    std::vector<unsigned int> checkListX = {start.x, destination.x};
    std::vector<unsigned int> checkListY = {start.y, destination.y};
    for(auto& i : checkListX){
        if(i > 3 /* || i < 0*/ ){return false;}
    }
    for(auto& j : checkListY){
        if(j > 4 /* || j < 0*/){return false;}
    }

    // at least one of the start/des pt are out of the board
    if(invalidLoc_.find(start) != invalidLoc_.end()
            || invalidLoc_.find(destination) != invalidLoc_.end()){
        return false;
    }
    // start pt is empty
    if(board_[start.y][start.x] == nullptr){return false;}
    // des pt is NOT empty
    if(board_[destination.y][destination.x] != nullptr){return false;}

    return true;
}

bool GameBoard::move(const Location &start, const Location &destination)
{
    if(!isValidLocations(start, destination)){return false;}
    if(!isValidPath(start, destination)){return false;}
    // operations: remove the button at start; add same button at des
    std::shared_ptr<Button> currentButton = board_[start.y][start.x];
    board_[start.y][start.x] = nullptr;
    board_[destination.y][destination.x] = currentButton;
    return true;
}


// ---- Below is my private function for checking whether the path is valid
// main idea: BFS
bool GameBoard::isValidPath(const Location &start, const Location &destination)
{
    if(!isValidLocations(start, destination)){return false;}

    std::set<Location> visited;
    std::queue<Location> handleQ;
    handleQ.push(start);

    while (!handleQ.empty()) {
        Location currentNode = handleQ.front();
        handleQ.pop();

        if(currentNode == destination){return true;}

        // visit the neighbor nodes
        for(int i = 0; i < 4; i++){
            int xOfNeighbor = currentNode.x + DX[i];
            int yOfNeighbor = currentNode.y + DY[i];
            // out of the border?
            if(xOfNeighbor < 0 || xOfNeighbor >= (int)COLUMNS
                    || yOfNeighbor < 0 || yOfNeighbor >= (int)ROWS){
                continue;
            }
            // invalid position?
            Location currNeighbor = {(unsigned int)xOfNeighbor, (unsigned int)yOfNeighbor};
            if(invalidLoc_.find(currNeighbor) != invalidLoc_.end()){
                continue;
            }
            // visited?
            if(visited.find(currNeighbor) != visited.end()){
                continue;
            }
            // not empty? (not nullptr)
            if(currNeighbor != start && board_[yOfNeighbor][xOfNeighbor] != nullptr){
                continue;
            }
            // now we can assure that this neighbor node "exists" and unvisited
            visited.insert(currNeighbor);
            handleQ.push(currNeighbor);
        }
    }
    // BFS end
    // if the reachable locations list has our target des pt
    // then it's a valid path
    if(visited.find(destination) != visited.end()){
        return true;
    }
    return false;
}

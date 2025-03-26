#include "gameboard.hh"
#include <iostream>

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
bool GameBoard::isValidPath(const Location &start, const Location &destination)
{
    return isValidLocations(start, destination);
    Location nearComp, farComp;
    if(start < destination){
        nearComp = start;
        farComp = destination;
    }
    else{
        nearComp = destination;
        farComp = start;
    }
    Location firCorner = {1, 0};
    Location secCorner = {1, 4};

    // check the same row: no other buttons between start and des
    if(nearComp.y == farComp.y){
        unsigned int currentRow = nearComp.y;
        for(unsigned int i = nearComp.x + 1; i < farComp.x; i++){
            if(board_[currentRow][i] != nullptr){
                return false;
            }
        }
        return true;
    }
    // check the same col
    // (only when col num == 2, or else it is the 3-phase path situation)
    else if(nearComp.x == 1 && farComp.x == 1){
        for(unsigned int j = nearComp.y + 1; j < farComp.y; j++){
            if(board_[j][1] != nullptr){
                return false;
            }
        }
        return true;
    }
    // check when it is needed to turn a corner
    // ...
    else{
        // isValidPath(nearComp, {2, 1}); // maybe it's trivial since at this stage it won't happen..
        // case 1: nearP at top row, farP at col 2
        if(nearComp < firCorner && firCorner < farComp){
            return isValidPath(nearComp, firCorner) &&
                    isValidPath(firCorner, farComp);
        }
        // case 2: nearP at top row, farP at bottom row
        else if(nearComp < firCorner && secCorner < farComp){
            return isValidPath(nearComp, firCorner) &&
                    isValidPath(firCorner, secCorner) &&
                    isValidPath(secCorner, farComp);
        }
        // case 3: nearP at col 2, farP at bottom row
        else if(firCorner < nearComp && secCorner < farComp){
            return isValidPath(nearComp, secCorner) &&
                    isValidPath(secCorner, farComp);
        }
    }
    return false;
}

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
    for(auto& top : board_[ROWS - 1]){
        top = std::make_shared<Button>(ButtonColor::RED);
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
            Location currentLoc = {j + 1, i + 1};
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
        if(top->getColor() == ButtonColor::GREEN){
            return false;
        }
    }
    // bottom row: full of greens
    for(auto& top : board_[ROWS - 1]){
        if(!top){return false;}
        if(top->getColor() == ButtonColor::RED){
            return false;
        }
    }
    return true;
}

bool GameBoard::isValidLocations(const Location& start, const Location& destination) const
{
    // same points start and des
    if(start == destination){return false;}
    // at least one of the start/des pt are out of the board
    if(invalidLoc_.find(start) != invalidLoc_.end()
            || invalidLoc_.find(destination) != invalidLoc_.end()){
        return false;
    }
    // start pt is empty
    if(board_[start.y - 1][start.x - 1] == nullptr){return false;}
    // des pt is NOT empty
    if(board_[destination.y - 1][destination.x - 1] != nullptr){return false;}

    return true;
}

bool GameBoard::move(const Location &start, const Location &destination)
{
    if(!isValidLocations(start, destination)){return false;}
    if(!isValidPath(start, destination)){return false;}
    // operations: remove the button at start; add same button at des
    std::shared_ptr<Button> currentButton = board_[start.y - 1][start.x - 1];
    board_[start.y - 1][start.x - 1] = nullptr;
    board_[destination.y - 1][destination.x - 1] = currentButton;
    return true;
}

bool GameBoard::isValidPath(const Location &start, const Location &destination)
{
    // check the same row: no other buttons between start and des
    if(start.y == destination.y){
        unsigned int currentRow = start.y;
        for(auto& pos:board_[currentRow - 1]){
            if(!pos){return false;}
        }
    }
    // check the same col
    // (only when col num == 2, or else it is the 3-phase path situation)
    if(start.x == 2 && destination.x == 2){
        unsigned int currentCol = start.x;
        // ...
    }
    // if(board_[2 - 1][start.x - 1] != nullptr){return false;}

}

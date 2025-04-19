#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include <iostream>

const int ICON_SIZE = 50;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    chessgame_.start_game();
    draw_gameboard();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_restartButton_clicked()
{
    chessgame_.start_game();
    std::cout << "new game start!!" << std::endl;
    game_cache_refresh();
    tile_buttons_.clear();
    draw_gameboard();
}

void MainWindow::piece_clicked(Coord clicked)
{
    if(chessgame_.get_game_state() != IN_PROGRESS){
        return;
    }

    ChessBoard curr_board = chessgame_.get_board();
    auto curr_piece = curr_board.get_piece_at(clicked);

    // if it's the first selected button, and the button is a piece
    if(selected_coord_ == NULL_COORD && curr_piece
            // and it's the correct color
            && curr_piece->get_color() == chessgame_.get_current_turn()){
        std::string message = "Selecting: " + curr_piece->get_name() + "; Re-click to cancel...";
        ui->operationLabel->setText(QString::fromStdString(message));
        selected_coord_ = clicked;
        auto curr_piece_button = tile_buttons_.at(clicked);
        curr_piece_button->setStyleSheet("background-color: red;");
        moves_ = curr_piece->get_allowed_moves(curr_board);
        highlighter(moves_);
        return;
    }
    // selected_coord_ now is the source piece, clicked is the target pos
    if(selected_coord_ != NULL_COORD && selected_coord_ != clicked
            && (moves_.find(clicked) != moves_.end())){
        auto source_piece = curr_board.get_piece_at(selected_coord_);
        // if make a success move
        if(chessgame_.make_move(source_piece, clicked)){
            draw_gameboard();
        }
        game_cache_refresh();
        ui->operationLabel->setText("...");
        return;
    }
    if(selected_coord_ != NULL_COORD && selected_coord_ == clicked){
        // cancel the selecting, still the same turn
        draw_original(clicked);
        if(!moves_.empty()){unhighlighter(moves_);}
        game_cache_refresh();
        update_status_text();
        ui->operationLabel->setText("...");
    }
}

void MainWindow::draw_gameboard()
{
    // clear the gameboard
    tile_buttons_.clear();

    QLayoutItem* item;
    while ((item = ui->boardLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    update_status_text();
    ChessBoard current_board = chessgame_.get_board();
    for(int i = 0; i < BOARD_SIZE; i++){
        for(int j = 0; j < BOARD_SIZE; j++){
            Coord current = {i, j};
            draw_grid(current);
        }
    }
}

void MainWindow::update_status_text()
{
    std::string turn_message = "Black’s turn";
    switch (chessgame_.get_game_state()) {
    case IN_PROGRESS:
        if(chessgame_.get_current_turn() == WHITE){
            turn_message = "White’s turn";
        }
        ui->statusLabel->setText(QString::fromStdString(turn_message));
        break;
    case WHITE_WIN:
        ui->statusLabel->setText("White wins!");
        break;
    case BLACK_WIN:
        ui->statusLabel->setText("Black wins!");
        break;
    }
}

// helpers
void MainWindow::draw_grid(Coord pos)
{
    // Coord current_pos = {row, col};
    ChessBoard current_board = chessgame_.get_board();
    auto current_piece = current_board.get_piece_at(pos);

    const std::string PREFIX(":pieces/");
    const std::string SUFFIX(".png");

    std::string icon_path;

    std::string object_name = object_name_generator(pos);

    // make the filename
    icon_path = PREFIX + object_name + SUFFIX;

    QPixmap icon(QString::fromStdString(icon_path));
    icon = icon.scaled(ICON_SIZE, ICON_SIZE);
    QPushButton* piece = new QPushButton;
    piece->setFixedSize(ICON_SIZE, ICON_SIZE);
    piece->setIcon(icon);
    piece->setIconSize(QSize(ICON_SIZE-6, ICON_SIZE-6));
    //piece->setStyleSheet("background-color: red;");
    ui->boardLayout->addWidget(piece, pos.row, pos.col);
    tile_buttons_.insert({pos, piece});
    connect(piece, &QPushButton::clicked, this, [this, pos](){piece_clicked(pos);});
    draw_original(pos);
}

void MainWindow::highlighter(set<Coord> &moves)
{
    for(auto p:moves){
        auto button = tile_buttons_.at(p);
        button->setStyleSheet("background-color: yellow;");
    }
}

void MainWindow::unhighlighter(set<Coord> &moves)
{
    for(auto p:moves){
        draw_original(p);
    }
}

void MainWindow::draw_original(Coord pos)
{
    auto piece = tile_buttons_.at(pos);
    if(is_black_grid(pos)){
        piece->setStyleSheet("background-color: grey;");
    }
    else{
        piece->setStyleSheet("background-color: white;");
    }
}

string MainWindow::object_name_generator(Coord pos)
{
    ChessBoard current_board = chessgame_.get_board();
    auto current_piece = current_board.get_piece_at(pos);

    std::string piece_color;
    std::string piece_type;
    std::string piece_pos_color;

    std::string object_name;

    if(is_black_grid(pos)){piece_pos_color = "bl";}
    else{piece_pos_color = "wt";}

    if(current_piece == nullptr){// empty pos
        object_name = "empty-" + piece_pos_color;
    }
    else{
        if(current_piece->get_color() == ChessColor::BLACK){
            piece_color = "bl";
        }else{piece_color = "wt";}
        piece_type = current_piece->get_name();
        object_name = piece_color + "-" + piece_type + "-on-" + piece_pos_color;
    }
    return object_name;
}

void MainWindow::game_cache_refresh()
{
    selected_coord_ = NULL_COORD;
    moves_.clear();
}

bool MainWindow::is_black_grid(Coord pos)
{
    if((pos.row + pos.col) % 2 == 0){
        return true;
    }
    return false;
}


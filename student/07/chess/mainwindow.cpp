#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include <iostream>

const int ICON_SIZE = 50;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    chessgame_ = Chess();
    // connect(ui->restartButton, &QPushButton::clicked, this, &MainWindow::on_restartButton_clicked);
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
    draw_gameboard();
    ui->statusLabel->setText("White’s turn");
    selected_coord_ = NULL_COORD;
}

void MainWindow::draw_gameboard()
{
    // clear the gameboard
    QLayoutItem* item;
    while ((item = ui->boardLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    ChessBoard current_board = chessgame_.get_board();
    for(int i = 0; i < BOARD_SIZE; i++){
        for(int j = 0; j < BOARD_SIZE; j++){
            Coord current = {i, j};
            draw_grid(current);
        }
    }
}

void MainWindow::draw_grid(Coord pos)
{
    // Coord current_pos = {row, col};
    ChessBoard current_board = chessgame_.get_board();
    auto current_piece = current_board.get_piece_at(pos);

    const std::string PREFIX(":pieces/");
    const std::string SUFFIX(".png");

    std::string icon_path;

    std::string piece_color;
    std::string piece_type;
    std::string piece_pos_color;

    std::string object_name;

    if((pos.row + pos.col) % 2 == 0){piece_pos_color = "bl";}
    else{piece_pos_color = "wt";}

    // make the filename
    if(current_piece == nullptr){
        // empty pos
        object_name = "empty-" + piece_pos_color;
    }
    else{
        //std::string piece_color;
        if(current_piece->get_color() == ChessColor::BLACK){
            piece_color = "bl";
        }else{piece_color = "wt";}
        piece_type = current_piece->get_name();
        object_name = piece_color + "-" + piece_type + "-on-" + piece_pos_color;
    }
    icon_path = PREFIX + object_name + SUFFIX;

    QPixmap icon(QString::fromStdString(icon_path));
    icon = icon.scaled(ICON_SIZE, ICON_SIZE);
    QLabel* label = new QLabel(QString::fromStdString(object_name), this);
    label->setPixmap(icon);
    ui->boardLayout->addWidget(label, pos.row, pos.col);
}


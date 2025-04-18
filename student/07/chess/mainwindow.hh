#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include "chess.hh"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_restartButton_clicked();
    void piece_clicked(Coord clicked);
    void draw_gameboard();


private:
    void draw_grid(/* int row, int col */ Coord pos);
    void highlighter(set<Coord>& moves);
    void unhighlighter(set<Coord>& moves);
    std::string object_name_generator(Coord pos);
    bool is_black_grid(Coord pos);

    Ui::MainWindow *ui;
    QWidget* central_;
    QGridLayout* layout_;

    Chess chessgame_;
    std::map<Coord, QPushButton*> tile_buttons_;
    Coord selected_coord_ = NULL_COORD;


};

#endif // MAINWINDOW_HH

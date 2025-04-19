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
    void update_status_text();


private:
    void draw_grid(/* int row, int col */ Coord pos);
    void group_highlighter(set<Coord>& moves);
    void group_unhighlighter(set<Coord>& moves);
    void draw_original_grid_color(Coord pos);
    void single_highlighter(Coord pos, string button_color);
    std::string object_name_generator(Coord pos);
    void game_cache_refresh();
    bool is_black_grid(Coord pos);

    Ui::MainWindow *ui;
    QWidget* central_;
    QGridLayout* layout_;

    Chess chessgame_;
    std::map<Coord, QPushButton*> tile_buttons_;
    set<Coord> moves_;
    Coord selected_coord_ = NULL_COORD;


};

#endif // MAINWINDOW_HH

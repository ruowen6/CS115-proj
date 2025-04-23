#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <memory>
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
    void on_restart_button_clicked();
    void piece_clicked(Coord clicked);

private:
    void draw_gameboard();
    void update_status_text();

    void draw_grid(Coord pos);
    void draw_original_grid_color(Coord pos);
    void group_highlighter(set<Coord>& moves);
    void group_unhighlighter(set<Coord>& moves);
    void single_highlighter(Coord pos, std::string button_color);
    std::string object_name_generator(Coord pos);
    void game_cache_refresh();
    bool is_black_grid(Coord pos);

    Ui::MainWindow *ui;

    std::shared_ptr<Chess> chessgame_ = std::make_shared<Chess>();
    std::map<Coord, QPushButton*> tile_buttons_;
    set<Coord> moves_;
    Coord selected_coord_ = NULL_COORD;


};

#endif // MAINWINDOW_HH

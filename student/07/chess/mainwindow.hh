#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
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
    void draw_gameboard();
    void draw_grid(/* int row, int col */ Coord pos);

private:
    Ui::MainWindow *ui;
    QWidget* central_;
    QGridLayout* layout_;

    Chess chessgame_;
    Coord selected_coord_;

};

#endif // MAINWINDOW_HH

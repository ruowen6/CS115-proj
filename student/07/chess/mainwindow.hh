/* Chess
 *  - MainWindow
 *
 * Desc:
 *   MainWindow handles all graphical user interface elements using Qt.
 * It draws the chessboard as an 8x8 grid of buttons,
 * assigns icons to each square,
 * and handles user interactions such as selecting and moving pieces.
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

#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include "chess.hh"

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <memory>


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
    /**
     * @brief on_restart_button_clicked refreshes all the game status
     * and the widgets when the restart_botton is clicked.
     */
    void on_restart_button_clicked();

    /**
     * @brief piece_clicked handles the chesspiece when user selects
     * the chess piece.
     * @param clicked is the coord of the selected chesspiece.
     */
    void piece_clicked(Coord clicked);

private:
    /**
     * @brief draw_gameboard draws the 8*8 chessboard, which consists
     * of 8*8 = 64 grids (pieces)
     */
    void draw_gameboard();

    /**
     * @brief update_status_text refreshes the turn messages and the win
     * status when the game status updates.
     */
    void update_status_text();


    /**
     * @brief draw_grid draws a single grid cell of the chessboard,
     * using chesspiece/empty-grid icons if needed.
     * @param pos is the position (coord) of the cell currently being drawn.
     */
    void draw_grid(Coord pos);

    /**
     * @brief draw_original_grid_color makes the color of button (piece)
     * to be black or white, according to its position.
     * @param pos is the coord of the position.
     */
    void draw_original_grid_color(Coord pos);

    /**
     * @brief group_highlighter changes the button color to be yellow
     * or green, as the highlight effect.
     * It is called to tell the user where are the available positions
     * of the movement.
     * @param moves is the set of available positions that the selected
     * piece can move to.
     */
    void group_highlighter(set<Coord>& moves);

    /**
     * @brief group_unhighlighter changes the button color to be black
     * or white, just like what the origin color it should be.
     * It is called when we don't need the previous highlight effect.
     * @param moves is the set of available positions that the selected
     * piece can move to. Since we don't need them to be highlighted now,
     * we need to remove the highlight effect on them.
     */
    void group_unhighlighter(set<Coord>& moves);

    /**
     * @brief single_highlighter make the highlight effect, but only
     * to one button.
     * @param pos is the position of the target button to be highlighted.
     * @param button_color is the highlight color we want.
     */
    void single_highlighter(Coord pos, std::string button_color);

    /**
     * @brief object_name_generator generates the object name of the target
     * chesspiece or the position, which contributes to create the path to
     * the icon of specific piece.
     * @param pos is the position of the target piece. It contributes to
     * identify the grid color.
     * @return the string of piece's object name
     */
    std::string object_name_generator(Coord pos);

    /**
     * @brief game_cache_refresh removes the caches of the game status
     */
    void game_cache_refresh();

    /**
     * @brief is_black_grid
     * @param pos is the position of the target piece.
     * @return a boolean value telling whether the target grid is black.
     * True = black; False = white.
     */
    bool is_black_grid(Coord pos);

    Ui::MainWindow *ui;

    // chessgame_ is the game object
    std::shared_ptr<Chess> chessgame_ = std::make_shared<Chess>();

    /**
     * @brief tile_buttons_ stores the coord and the ptr to button object,
     * which contributes to connect the coord and the button object,
     * helping the highlight operation.
     */
    std::map<Coord, QPushButton*> tile_buttons_;

    /**
     * @brief moves_ stores the available positions of the movement
     * according to the selected button (selected_coord_)
     */
    set<Coord> moves_;

    /**
     * @brief selected_coord_ represents the piece
     * that is holding by the user
     */
    Coord selected_coord_ = NULL_COORD;


};

#endif // MAINWINDOW_HH

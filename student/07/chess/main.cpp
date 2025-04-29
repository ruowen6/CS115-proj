/* Chess
 *
 * Desc:
 *   This is a simplified two-player chess game implemented using Qt.
 *   It features a GUI with interactive chess logic.
 *   Players take turns moving pieces on an 8x8 board.
 *   The game ends immediately when a player's king is captured.
 *
 *   The GUI is built using Qt Designer.
 *   The main components include a 'Chess' controller,
 *   'ChessPiece' subclasses, and a responsive 'MainWindow'
 *   with clickable buttons and status updates.
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and its implementation:
 *   - The program separates logic (Chess, ChessPiece subclasses)
 *       and GUI (MainWindow).
 *   - Piece images are dynamically determined based on
 *      the position and piece type.
 *   - The user can restart the game via the restart button.
 *   - Victory is detected based on capturing the opponent’s king.
 *
 *   NOTE:
 *   For the files from the template,
 *   only the .hh files of previously unimplemented subclasses are changed
 *   for adding the private method declaration.
 *   Otherwise, all other files given from template are not modified.
 */


#include "mainwindow.hh"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}

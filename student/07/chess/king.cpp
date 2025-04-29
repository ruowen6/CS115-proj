/* Chess
 *  - King (inherit from ChessPiece)
 *
 * Desc:
 *   Implements the King piece logic in chess.
 * The king moves exactly one square in all 8 directions.
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *   - Uses is_step_valid to check the valid 1-square move.
 *   - Stops when encountering another piece or board edge.
 *   - Legal move set is returned via get_allowed_moves().
 * */

#include "king.hh"

King::King(ChessColor col): ChessPiece(col, KING, "king")
{
}

set<Coord> King::get_allowed_moves(const ChessBoard& board) const
{
    set<Coord> moves;
    Coord start = get_position();
    ChessColor color = get_color();

    const set<pair<int, int>> directions = {
        {1, 0}, {-1, 0}, {0, -1}, {0, 1},
        // up,   down,    left,   right
        {1, -1}, {-1, -1}, {1, 1}, {-1, 1}
      // upleft, downleft, upright, downright
    };
    // for each direction, we check if the piece can move the step
    for (auto dir : directions){
        is_step_valid(board, dir, moves, start, color);
    }
    return moves;
}

/**
 * @brief King::is_step_valid checks if the piece can move exactly 1 square
 * on the given direction dir,
 * then add it to the set of valid position of movement.
 * @param board gameboard's object
 * @param dir is the direction of movement.
 * @param moves is a set of valid movement position.
 * @param start is the start point (the selected piece).
 * @param self_color is the color of the selected piece.
 * @return a boolean value showing if this step is valid.
 * True = valid, False is invalid.
 */
bool King::is_step_valid(const ChessBoard& board, pair<int, int> dir,
                         set<Coord>& moves, Coord start,
                         ChessColor self_color) const
{
    Coord current = start;
    // the new position which is one square forward on the given direction
    current.row += dir.first;
    current.col += dir.second;

    if (!board.coord_in_bounds(current)) {
        return false;  // out of bounds
    }

    auto piece = board.get_piece_at(current);

    if (piece == nullptr) {
        moves.insert(current);  // empty piece
        return true;
    } else if (piece->get_color() != self_color) {
        moves.insert(current);  // enemy piece, valid but not further
        return false;
    } else {
        return false;  // own piece, invalid pos
    }
}


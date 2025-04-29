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

    for (auto dir : directions){
        is_step_valid(board, dir.first, dir.second, moves, start, color);
    }
    return moves;
}

bool King::is_step_valid(const ChessBoard& board, int dr, int dc,
                      set<Coord>& moves, Coord start, ChessColor self_color) const
{
    Coord current = start;
    current.row += dr;
    current.col += dc;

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


/* Chess
 *  - Queen (inherit from ChessPiece)
 *
 * Desc:
 *   Implements the Queen piece logic in chess.
 * The queen combines the movement patterns of both rook and bishop,
 * moves in all 8 directions until blocked.
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *   - Uses check_slide() to move in all eight directions.
 *   - Stops when encountering another piece or board edge.
 *   - Legal move set is returned via get_allowed_moves().
 * */

#include "queen.hh"

Queen::Queen(ChessColor col): ChessPiece(col, QUEEN, "queen")
{
}

set<Coord> Queen::get_allowed_moves(const ChessBoard& board) const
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
    for (auto dir : directions)
    {
        check_slide(board, dir.first, dir.second, moves, start, color);
    }
    return moves;
}

void Queen::check_slide(const ChessBoard& board, int dr, int dc,
                        set<Coord>& moves, Coord start, ChessColor self_color) const
{
    {
        Coord current = start;

        while (true)
        {
            current.row += dr;
            current.col += dc;

            if (!board.coord_in_bounds(current)) {
                break;  // out of bounds
            }

            auto piece = board.get_piece_at(current);

            if (piece == nullptr) {
                moves.insert(current);  // empty piece
            } else if (piece->get_color() != self_color) {
                moves.insert(current);  // enemy piece, valid but not further
                break;
            } else {
                break;  // own piece, invalid pos
            }
        }
    }
}

/* Chess
 *  - Rook (inherit from ChessPiece)
 *
 * Desc:
 *   Implements the Rook piece logic in chess.
 * The rook moves vertically and horizontally until blocked.
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *   - Uses check_slide() to move
 *          in four directions (up, down, left, right).
 *   - Stops at board edges or blocking pieces.
 *   - Legal move set is returned via get_allowed_moves().
 * */

#include "rook.hh"

Rook::Rook(ChessColor col): ChessPiece(col, ROOK, "rook")
{
}

set<Coord> Rook::get_allowed_moves(const ChessBoard& board) const
{
    set<Coord> moves;
    Coord start = get_position();
    ChessColor color = get_color();

    const set<pair<int, int>> directions = {
        {1, 0}, {-1, 0}, {0, -1}, {0, 1}
        // up,   down,    left,   right
    };
    for (auto dir : directions)
    {
        check_slide(board, dir.first, dir.second, moves, start, color);
    }
    return moves;
}

void Rook::check_slide(ChessBoard const& board, int dr, int dc,
                       set<Coord>& moves, Coord start, ChessColor self_color) const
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

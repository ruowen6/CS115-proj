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
    // for each direction, we check if the piece can continue to slide
    for (auto dir : directions)
    {
        check_slide(board, dir, moves, start, color);
    }
    return moves;
}

/**
 * @brief Queen::check_slide checks if the piece can slide on board
 * on the given direction dir,
 * then add the valid ones to the set of valid position of movement.
 * @param board gameboard's object
 * @param dir is the direction of movement.
 * @param moves is a set of valid movement position.
 * @param start is the start point (the selected piece).
 * @param self_color is the color of the selected piece.
 */
void Queen::check_slide(const ChessBoard& board, pair<int, int> dir,
                        set<Coord>& moves, Coord start,
                        ChessColor self_color) const
{
    Coord current = start;

    while (true)
    {
        // the new position which is one square forward on the given direction
        current.row += dir.first;
        current.col += dir.second;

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

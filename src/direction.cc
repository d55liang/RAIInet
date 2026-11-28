// Direction: the 4 ways a link can move.
//
// Directions are absolute. That is, up means towards
//   row 0, regardless of the current player.
export module direction;

export enum class Direction {
    Up,
    Down,
    Left,
    Right
};

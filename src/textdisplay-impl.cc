module textdisplay;

import <iostream>;
import game;
import constants;

using namespace std;

// Textdisplay ctor to assign game has A relationship to itself
TextDisplay::TextDisplay(Game &game) : game{game} {}

// notify the screen user abt the game's current state
void TextDisplay::notify() {
    int viewer = game.currentPlayerId();

    cout << game.playerView(viewer, PLAYER_1) << '\n';
    cout << "========\n";

    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            cout << game.cellView(row, col);
        }
        cout << '\n';
    }

    cout << "========\n";
    cout << game.playerView(viewer, PLAYER_2) << '\n';
}

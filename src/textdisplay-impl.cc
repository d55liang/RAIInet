module textdisplay;

import <iostream>;
import game;

using namespace std;

// Textdisplay ctor to assign game has A relationship to itself
TextDisplay::TextDisplay(Game &game) : game{game} {}

// notify the screen user abt the game's current state
void TextDisplay::notify() {
    int viewer = game.currentPlayerId();

    cout << game.playerView(viewer, 1) << '\n';
    cout << "========\n";

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            cout << game.cellView(viewer, row, col);
        }
        cout << '\n';
    }

    cout << "========\n";
    cout << game.playerView(viewer, 2) << '\n';
}

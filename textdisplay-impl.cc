module textdisplay;

import <iostream>;
import game;

using namespace std;

TextDisplay::TextDisplay(Game &game) : game{game} {}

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

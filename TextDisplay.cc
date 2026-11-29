export module textdisplay;

import <iostream>;
import game;
import observer;

using namespace std;

export class TextDisplay : public Observer {
    Game &game;

    public:
    TextDisplay(Game &game) : game{game} {}
    void notify() override {
        int viewer = game.currentPlayerId();
        cout << game.playerView(viewer, 1) << endl;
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
}
export module textdisplay;

import game;
import observer;

export class TextDisplay : public Observer {
    Game &game;

public:
    TextDisplay(Game &game);
    void notify() override;
};

export module textdisplay;

import game;
import observer;

export class TextDisplay : public Observer {
        Game &game;

    public:
        explicit TextDisplay(Game &game);
        void notify() override;
};

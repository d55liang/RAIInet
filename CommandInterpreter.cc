export module commandinterpreter;

import <iostream>;
import game;
import graphicaldisplay;

export class CommandInterpreter {
        Game &game;
        GraphicalDisplay *display; // keep track of the display
        bool quitRequested = false; // if game is quit, let the game know
        bool readingSequence = false; // disallow nested sequence calls!

    public:
        CommandInterpreter(Game &game, GraphicalDisplay *display = nullptr); // ctor
        void run(std::istream &in); // run the main game command loop
};

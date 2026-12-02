export module commandinterpreter;

import <iostream>;
import game;

export class CommandInterpreter {
        Game &game;
        bool quitRequested = false; // if game is quit, let the game know
        bool readingSequence = false; // disallow nested sequence calls!

    public:
        explicit CommandInterpreter(Game &game); // ctor
        void run(std::istream &in); // run the main game command loop
};

export module commandinterpreter;

import <iostream>;
import game;

using namespace std;

export class CommandInterpreter {
    Game &game;
    bool quitRequested = false;
    bool readingSequence = false;

public:
    CommandInterpreter(Game &game);
    void run(std::istream &in);
};

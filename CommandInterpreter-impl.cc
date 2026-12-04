module commandinterpreter;

import <iostream>;
import <vector>;
import <string>;
import <stdexcept>;
import <fstream>;
import <sstream>;
import game;
import direction;
import invalidcommand;
import graphicaldisplay;
import constants;

using namespace std;

// ctor declaration
CommandInterpreter::CommandInterpreter(Game &game, GraphicalDisplay *display) : game{game}, display{display} {}

void CommandInterpreter::run(istream &in) {
    string line;
    
    while (!quitRequested && !game.isOver() && getline(in, line)) {
        istringstream input{line};
        string command;

        // raiinet.pdf says to keep the game from breaking on misspelled commands.
        if (!(input >> command)) {
            continue;
        }

        if (display) {
            display->showMessage("");
        }

        try {
            if (command == "quit") {
                quitRequested = true;
                return;
            } else if (command == "move") {
                string link, direction, extra;

                // once again, look out for invalid input or EXTRA input!
                if (!(input >> link >> direction) ||
                    link.size() != 1 || (input >> extra)) {
                    throw InvalidCommand{"Usage: move <link> <direction>"};
                }

                // direction handling
                if (direction == "up") {
                    game.move(link[0], Direction::Up);
                } else if (direction == "down") {
                    game.move(link[0], Direction::Down);
                } else if (direction == "left") {
                    game.move(link[0], Direction::Left);
                } else if (direction == "right") {
                    game.move(link[0], Direction::Right);
                } else {
                    throw InvalidCommand{"Invalid direction: " + direction};
                }
            } else if (command == "ability") {
                int id;

                // once again, look out for invalid input or out of bounds!
                if (!(input >> id) || id < 1 || id > ABILITIES_PER_PLAYER) {
                    throw InvalidCommand{"Usage: ability <1-5> [arguments]"};
                }
                vector<string> args;
                string arg;
                while (input >> arg) {
                    args.push_back(arg);
                }
                game.useAbility(id, args);
            } else if (command == "abilities") {
                cout << game.abilityList(game.currentPlayerId()) << '\n';
            } else if (command == "board") {
                game.refresh();
            } else if (command == "sequence") {

                // disallow nested sequence reads!
                if (readingSequence) {
                    throw InvalidCommand{"A sequence file cannot start another sequence"};
                }

                string filename, extra;
                // catch extra input or invalid filename!
                if (!(input >> filename) || (input >> extra)) {
                    throw InvalidCommand{"Usage: sequence <filename>"};
                }

                ifstream file{filename};

                // catch bad file
                if (!file) {
                    throw InvalidCommand{"Could not open sequence file: " + filename + '\n'};
                }
                readingSequence = true;
                run(file); // IMPORTAT step to recurse the whole file again
                readingSequence = false;

            } else {
                // catch bad command and raise exception class
                throw InvalidCommand{"Unknown command"};
            }
            // handle all bad exceptions
        } catch (const InvalidCommand &error) {
            cout << error.what() << endl;
            if (display) {
                display->showMessage(error.what());
            }
        } // catch errors
    } // end of while loop
} // end of commandinterpreter



// existing module imports
import <fstream>;
import <iostream>;
import <memory>;
import <sstream>;
import <stdexcept>;
import <string>;
import <cstdlib>;
import <ctime>;
import <vector>;

// custom module imports
import game;
import linkfactory;
import abilityfactory;
import commandinterpreter;
import textdisplay;
import graphicaldisplay;
import player;
import invalidcommand;
import constants;

using namespace std;

auto makeLinks(const string &filename, int playerID) {
    if (filename.empty()) {
        return LinkFactory::createRandomLinks(playerID);
    }
    // if default randomizer aint needed, use the normalcreatelinks
    return LinkFactory::createLinks(filename, playerID);

}

// setup the game and start it
int main(int argc, char* argv[]) {

    // initialize defaults for 5 possible arguments
    string link1File, link2File;
    string ability1 = "LFDSP";
    string ability2 = "LFDSP";
    bool graphicsEnable = false;

    // go through each item in argv
    for (int index = 1; index < argc; ++index) {
        string option = argv[index];

        if (option == "-graphics") {
            graphicsEnable = true;
        } else if (option == "-link1" || option == "-link2" || option == "-ability1" || option == "-ability2") {
            if (index + 1 == argc || argv[index + 1][0] == '-') {
                cerr << "Missing argument for " << option << endl;
                return 1;
            }

            ++index;
            if (option == "-link1") {
                link1File = argv[index];
            } else if (option == "-link2") {
                link2File = argv[index];
            } else if (option == "-ability1") {
                ability1 = argv[index];
            } else {
                ability2 = argv[index];
            }
        } else {
            cerr << "Invalid option: " << option << endl;
            return 1;
        }
    }

    // seed the random sequence
    srand(time(nullptr));

    vector<unique_ptr<Player>> players;

    try {
        auto player1Links = makeLinks(link1File, PLAYER_1);
        auto player2Links = makeLinks(link2File, PLAYER_2);

        auto player1Cards = AbilityFactory::createCards(ability1);
        auto player2Cards = AbilityFactory::createCards(ability2);
    
        players.push_back(make_unique<Player>(PLAYER_1, std::move(player1Cards), std::move(player1Links)));
        players.push_back(make_unique<Player>(PLAYER_2, std::move(player2Cards), std::move(player2Links)));
    } catch (const InvalidCommand &e) {
        cerr << e.what() << endl;
        return 1;
    }
    
    Game game{std::move(players)};

    TextDisplay textDisplay(game);
    game.attach(&textDisplay);
    unique_ptr<GraphicalDisplay> x11Display;
    if (graphicsEnable) {
        x11Display = make_unique<GraphicalDisplay>(game);
        game.attach(x11Display.get());
    }

    game.refresh();

    CommandInterpreter commands{game, x11Display.get()};
    commands.run(cin);

    if (game.isOver()) {
    string message = "Player " + to_string(game.winner()) + " wins!";
    cout << message << endl;

    if (x11Display) {
        x11Display->showMessage(message + " Press Enter in the terminal to close.");
        string line;
        getline(cin, line);
    }
}

    if (x11Display) {
        game.detach(x11Display.get());
    }
    game.detach(&textDisplay);

}   

// existing module imports
import <fstream>;
import <iostream>;
import <memory>;
import <sstream>;
import <stdexcept>;
import <string>;

// custom module imports
import game;
import linkfactory;
import abilityfactory;
import commandinterpreter;
import textdisplay;
import graphicaldisplay;

using namespace std;

auto makeLinks(const string &filename, int playerID) {
    if (filename.empty()) {
        return LinkFactory::createRandomLinks(playerID);
    }
    ifstream file{filename};
    // if (!file) {
    //     throw runtime_error{"Could not open placement file: " + filename};
    // }
    ostringstream contents;
    string link;
    while (file >> link) {
        contents << link << ' ';
    }
    return LinkFactory::createLinks(contents.str(), playerID);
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

    auto player1Links = makeLinks(link1File, 1);
    auto player2Links = makeLinks(link2File, 2);
    auto player1Cards = AbilityFactory::createCards(ability1);
    auto player2Cards = AbilityFactory::createCards(ability2);
    
    // TODO: once Game ctor has been made, pass these 4 values to em below:

    // TODO: after TODO 1, attach game displays and run command interpreter
}   

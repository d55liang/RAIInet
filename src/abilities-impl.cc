// Abilities: module containing subclasses for each ability card in the game
module abilities;

import <string>;
import <vector>;
import invalidcommand;
import link;
import gameoperations;

using namespace std;

LinkBoost::LinkBoost(string name) : Ability(name) {}

void LinkBoost::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"LinkBoost expects one link ID"};
    }
    
    Link &link = game.getLink(args[0][0]);
    link.boost();
}

Polarize::Polarize(string name) : Ability(name) {}

void Polarize::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Polarize expects one link ID"};
    }
    
    Link &link = game.getLink(args[0][0]);
    link.polarize();
}

FireWall::FireWall(string name) : Ability(name) {}

void FireWall::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        throw InvalidCommand{"Firewall expects a row and column"};
    }

    // parsing the row and column from the given arguments
    int row = args[0][0] - '0'; 
    int col = args[1][0] - '0';

    // checking if row and column are within bounds
    if (row < 0 || row > 7 || col < 0 || col > 7) {
        throw InvalidCommand{"Firewall expects a row and column from 0 to 7"};
    }

    game.placeFirewall(row, col);
}

Upgrade::Upgrade(string name) : Ability(name) {}

void Upgrade::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Upgrade expects one link ID"};
    }

    Link &link = game.getLink(args[0][0]);
    link.upgrade();
}

Download::Download(string name) : Ability(name) {}

void Download::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Download expects one link ID"};
    }

    // download the given link for the current player
    game.download(game.getLink(args[0][0]), game.currentPlayerId());
}

Scan::Scan(string name) : Ability(name) {}

void Scan::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Scan expects one link ID"};
    }

    // reveal the given link for the current player
    Link &link = game.getLink(args[0][0]);
    game.reveal(link, game.currentPlayerId());
}

Extension::Extension(string name) : Ability(name) {}

void Extension::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 0) {
        throw InvalidCommand{"Extension expects no arguments"};
    }
    game.grantExtraMove();
}

Exchange::Exchange(string name) : Ability(name) {}

void Exchange::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        throw InvalidCommand{"Exchange expects two link IDs"};
    }

    // swap two given links
    Link &link1 = game.getLink(args[0][0]);
    Link &link2 = game.getLink(args[1][0]);
    game.swap(link1, link2);
}

module abilities;

import <string>;
import <sstream>;
import <vector>;
import invalidcommand;
import ability;
import link;
import gameoperations;

using namespace std;

LinkBoost::LinkBoost(string name) : Ability(name) {} ///

void LinkBoost::apply(GameOperations &game, const vector<string> &args) {

    // added by aarav (pls check rena)
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Expected one link ID"};
    }
    
    Link &link = game.getLink(args[0][0]);
    link.boost();
}

Polarize::Polarize(string name) : Ability(name) {}

void Polarize::apply(GameOperations &game, const vector<string> &args) {

    // added by aarav (pls check rena)
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Expected one link ID"};
    }
    
    Link &link = game.getLink(args[0][0]);
    link.polarize();
}

FireWall::FireWall(string name) : Ability(name) {}

void FireWall::apply(GameOperations &game, const vector<string> &args) {
    // added by aarav (pls check rena)
    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        throw InvalidCommand{"Firewall expects a row and column from 0 to 7"};
    }

    int row = (int) args[0][0] - '0'; 
    int col = (int) args[1][0] - '0';

    // added by aarav (pls check rena)
    if (row < 0 || row > 7 || col < 0 || col > 7) {
        throw InvalidCommand{"Firewall expects a row and column from 0 to 7"};
    }

    game.placeFirewall(row, col);
}

Upgrade::Upgrade(string name) : Ability(name) {}

void Upgrade::apply(GameOperations &game, const vector<string> &args) {
    Link &link = game.getLink(args[0][0]);
    link.upgrade();
}

Download::Download(string name) : Ability(name) {}

void Download::apply(GameOperations &game, const vector<string> &args) {
    game.download(game.getLink(args[0][0]), game.currentPlayerId());
}

Scan::Scan(string name) : Ability(name) {}

void Scan::apply(GameOperations &game, const vector<string> &args) {

    // added by aarav (pls check rena)
    if (args.size() != 1 || args[0].size() != 1) {
        throw InvalidCommand{"Scan expects one link ID"};
    }

    Link &link = game.getLink(args[0][0]);
    // link.revealTo(link, game.currentPlayerId());
    game.reveal(link, game.currentPlayerId()); // reveal on the game board
}

Extension::Extension(string name) : Ability(name) {}

void Extension::apply(GameOperations &game, const vector<string> &args) {
    game.grantExtraMove();
}

Exchange::Exchange(string name) : Ability(name) {}

void Exchange::apply(GameOperations &game, const vector<string> &args) {

    // added by aarav (pls check rena)
    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        throw InvalidCommand{"Exchange expects two link IDs"};
    }

    Link &link1 = game.getLink(args[0][0]);
    Link &link2 = game.getLink(args[1][0]);
    game.swap(link1, link2);
}

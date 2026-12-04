module abilities;

import <string>;
import <vector>;
import invalidcommand;
import link;
import gameoperations;
import constants;

using namespace std;

LinkBoost::LinkBoost(string name) : Ability(name) {}

void LinkBoost::apply(GameOperations &game, const vector<string> &args) {
    if (!isGivenOneLinkId(args)) {
        throw InvalidCommand{"LinkBoost expects one link ID"};
    }
    
    Link &link = getLinkInPlay(game, args[0][0]);
    if (link.getOwner() != game.currentPlayerId()) {
        throw InvalidCommand{"Cannot boost opponent's link"};
    }
    link.boost();
}

Polarize::Polarize(string name) : Ability(name) {}

void Polarize::apply(GameOperations &game, const vector<string> &args) {
    if (!isGivenOneLinkId(args)) {
        throw InvalidCommand{"Polarize expects one link ID"};
    }
    
    Link &link = getLinkInPlay(game, args[0][0]);
    link.polarize();
}

Firewall::Firewall(string name) : Ability(name) {}

void Firewall::apply(GameOperations &game, const vector<string> &args) {
    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        throw InvalidCommand{"Firewall expects a row and column"};
    }

    // parsing the row and column from the given arguments
    int row = args[0][0] - '0'; 
    int col = args[1][0] - '0';

    game.placeFirewall(row, col);
}

Upgrade::Upgrade(string name) : Ability(name) {}

void Upgrade::apply(GameOperations &game, const vector<string> &args) {
    if (!isGivenOneLinkId(args)) {
        throw InvalidCommand{"Upgrade expects one link ID"};
    }

    Link &link = getLinkInPlay(game, args[0][0]);
    if (link.getOwner() != game.currentPlayerId()) {
        throw InvalidCommand{"Cannot upgrade opponent's link"};
    }
    if (link.getStrength() >= MAX_STRENGTH) {
        throw InvalidCommand{"Link already at max strength"};
    }
    link.upgrade();
}

Download::Download(string name) : Ability(name) {}

void Download::apply(GameOperations &game, const vector<string> &args) {
    if (!isGivenOneLinkId(args)) {
        throw InvalidCommand{"Download expects one link ID"};
    }

    Link &link = game.getLink(args[0][0]);
    if (link.getOwner() == game.currentPlayerId()) {
        throw InvalidCommand{"Cannot download your own link"};
    }
    // download the given link for the current player
    game.download(link, game.currentPlayerId());
}

Scan::Scan(string name) : Ability(name) {}

void Scan::apply(GameOperations &game, const vector<string> &args) {
    if (!isGivenOneLinkId(args)) {
        throw InvalidCommand{"Scan expects one link ID"};
    }

    Link &link = getLinkInPlay(game, args[0][0]);
    if (link.getOwner() == game.currentPlayerId()) {
        throw InvalidCommand{"Cannot scan your own link"};
    }
    // reveal the given link for the current player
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

    if (link1.getOwner() == link2.getOwner()) {
        throw InvalidCommand{"Cannot exchange links of the same player"};
    }

    game.swap(link1, link2);
}

module abilities;

import <string>;
import <sstream>;
import ability;
import player;
import board;

using namespace std;

LinkBoost::LinkBoost(string name) : Ability(name) {} ///

void LinkBoost::apply(Game &game, const vector<string> &args) {
    Link &link = game.getLink(args[0]);
    link.boost();
}

Polarize::Polarize(string name) : Ability(name) {}

void Polarize::apply(Game &game, const vector<string> &args) {
    Link &link = game.getLink(args[0]);
    link.polarize();
}

FireWall::FireWall(string name) : Ability(name) {}

void FireWall::apply(Game &game, const vector<string> &args) {
    int r = (int) args[0] - '0'; // first argument is the row, second is the column
    int c = (int) args[1] - '0';
    game.triggerFirewall(r, c);
}

Upgrade::Upgrade(string name) : Ability(name) {}

void Upgrade::apply(Game &game, const vector<string> &args) {
    Link &link = game.getLink(args[0]);
    link.upgrade();
}

Download::Download(string name) : Ability(name) {}

void Download::apply(Game &game, const vector<string> &args) {
    game.download(game.getLink(args[0]), game.currentPlayerId());
}

Scan::Scan(string name) : Ability(name) {}

void Scan::apply(Game &game, const vector<string> &args) {
    Link &link = game.getLink(args[0]);
    link.revealTo(link, game.currentPlayerId());
}

Extension::Extension(string name) : Ability(name) {}

void Extension::apply(Game &game, const vector<string> &args) {
    game.grantExtraMove();
}

Exchange::Exchange(string name) : Ability(name) {}

void Exchange::apply(Game &game, const vector<string> &args) {
    Link &link1 = game.getLink(args[0]);
    Link &link2 = game.getLink(args[1]);
    game.swap(link1, link2);
}

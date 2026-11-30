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
    /* Player &player = game.getCurrentPlayer();
    Player &opponent = game.getOpponent();
    Board &board = game.getBoard();
    Link &link = *player.getLink(args);
    if (link == nullptr || link.isDownloaded()) return false; // if the link is not owned by the player or already downloaded, return false
    int r = link.getPosition().x;
    int c = link.getPosition().y;
    // check all adjacent cells for an opponent's link to swap with
    for (int xOffset = -1; xOffset <= 1; xOffset++) {
        for (int yOffset = -1; yOffset <= 1; yOffset++) {
            if (xOffset == 0 && yOffset == 0) continue; // do nothing if the position points to the same cell as the link
            int newR = r + xOffset;
            int newC = c + yOffset;
            // if the adjacent cell is in bounds, and has an opponent's link
            if (board.linkAt(newR, newC) != nullptr && inBounds(newR, newC) && board.linkAt(newR, newC)->getOwner() == opponent.getId()) {
                board.swap(r, c, newR, newC);
            }
            return true;
        }
    } */
}

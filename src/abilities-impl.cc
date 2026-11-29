module abilities;

import <string>;
import <sstream>;
import ability;
import player;
import board;

using namespace std;

LinkBoost::LinkBoost() : Ability('L') {}

bool LinkBoost::use(Player &player, Player &opponent, Board &board, string args) {
    Link *link = player.getLink(args);
     // if the link is not owned by the player or already downloaded, return false
    if (link == nullptr || link->isDownloaded()) return false;
    link->boost();
    return true;
}

Polarize::Polarize() : Ability('P') {}

bool Polarize::use(Player &player, Player &opponent, Board &board, string args) {
    Link *linkP1 = player.getLink(args);
    Link *linkP2 = opponent.getLink(args);
    // if the link is not owned by either player or already downloaded, return false
    if ((linkP1 == nullptr && linkP2 == nullptr) || linkP1->isDownloaded() || linkP2->isDownloaded()) return false;
    // polarize the link
    if (linkP1 != nullptr) linkP1->polarize();
    else linkP2->polarize();
    return true;
}

FireWall::FireWall() : Ability('F') {}

bool FireWall::use(Player &player, Player &opponent, Board &board, string args) {
    int r, c;
    istringstream iss(args);
    iss >> r >> c;
    // if out of bounds or not an empty cell, return false
    if (!inBounds(r, c) || board.linkAt(r, c) != nullptr || !board.isEmpty(r, c)) return false;
    board.placeFirewall(r, c, player.getId());
    return true;
}

Upgrade::Upgrade() : Ability('U') {}

bool Upgrade::use(Player &player, Player &opponent, Board &board, string args) {
    Link *link = player.getLink(args);
     // if the link is not owned by the player or already downloaded, return false
    if (link == nullptr || link->isDownloaded()) return false;
    link->upgrade();
    return true;
}

Download::Download() : Ability('D') {}

bool Download::use(Player &player, Player &opponent, Board &board, string args) {
    Link *link = opponent.getLink(args);
    // if the link is owned by the player or already downloaded, return false
    if (link == nullptr || link->isDownloaded()) return false;
    player.downloadLink(*link);
    return true;
}

Scan::Scan() : Ability('S') {}

bool Scan::use(Player &player, Player &opponent, Board &board, string args) {
    Link *link = opponent.getLink(args);
    // if the link is not owned by the opponent or already downloaded, return false
    if (link == nullptr || link->isDownloaded()) return false;
    link->revealTo(player.getId());
    return true;
}

Extension::Extension() : Ability('E') {}

bool Extension::use(Player &player, Player &opponent, Board &board, string args) {
    player.setExtensionActive(true);
    return true;
}

Exchange::Exchange() : Ability('X') {}

bool Exchange::use(Player &player, Player &opponent, Board &board, string args) {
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
    }
}

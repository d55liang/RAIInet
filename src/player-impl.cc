module player;

import <vector>;
import <string>;
import <memory>;
import link;
import abilities;

using namespace std;

// Constructor:
Player::Player(int id, vector<unique_ptr<Ability>> abilities, vector<unique_ptr<Link>> links) 
    : id{id}, abilities{move(abilities)}, links{move(links)} {}

void Player::downloadLink(Link &l) {
    if (l.isDownloaded()) return; // if the link is already downloaded, do nothing
    if (l.getType() == Link::LinkType::Data) {
        dataDownloaded++;
    } else {
        virusesDownloaded++;
    }
    l.setDownloaded();
}

void Player::useAbility(int abilityIndex, string targetArgs, Player &opponent, Board &board) {
    Ability &ability = *abilities[abilityIndex];
    if (ability.isUsed()) return;
    if (ability.use(*this, opponent, board, targetArgs)) { // if the ability was successfully used
        ability.setUsed(true);
        abilitiesLeft--;
    }
}

bool Player::hasWon() const {
    return dataDownloaded >= 4;
}

bool Player::hasLost() const {
    return virusesDownloaded >= 4;
}

int Player::getDataDownloaded() const {
    return dataDownloaded;
}

int Player::getVirusesDownloaded() const {
    return virusesDownloaded;
}

int Player::getAbilitiesLeft() const {
    return abilitiesLeft;
}

bool Player::getExtensionActive() const {
    return extensionActive;
}

int Player::getId() const {
    return id;
}

Ability &Player::getAbility(int id) const {
    return *abilities[id];
}

Link *Player::getLink(char id) const {
    for (const auto &link : links) {
        if (link->getId() == id) {
            return link.get();
        }
    }
    return nullptr; // return nullptr if no link with the given id is found
}

void Player::setExtensionActive(bool active) {
    extensionActive = active;
}
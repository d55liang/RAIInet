module player;

import <vector>;
import <string>;
import <memory>;
import link;
import abilities

using namespace std;

Player::Player(int id, vector<unique_ptr<Ability>> abilities, vector<unique_ptr<Link>> links) 
    : id{id}, abilities{move(abilities)}, links{move(links)} {}

void Player::downloadLink(Link &l) {
    if (l.getOwner() != id) return;
    for (auto it = links.begin(); it != links.end(); ++it) {
        if (l.getOwner() == (*it)->getOwner() && !(*it)->isDownloaded()) {
            if ((*it)->getType() == Link::LinkType::Data) {
                dataDownloaded++;
            } else {
                virusesDownloaded++;
            }
            l.setDownloaded();
            return;
        }
    }
}

void Player::useAbility(int abilityIndex, string targetArgs, Board &board) {
    if (abilityIndex < 0 || abilityIndex > 4) return;
    Ability &ability = *abilities[abilityIndex];
    if (ability.isUsed()) return;
    if (ability.useAbility(targetArgs, board, *this)) {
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

Link &Player::getLink(char id) const {
    for (const auto &link : links) {
        if (link->getId() == id) {
            return *link;
        }
    }
    throw runtime_error("Link not found");
}

void Player::setExtensionActive(bool active) {
    extensionActive = active;
}
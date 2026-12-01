module player;

import <vector>;
import <string>;
import <memory>;
import ability;
import link;
import invalidcommand;

using namespace std;

// Constructor:
Player::Player(int id, vector<unique_ptr<Ability>> abilities, vector<unique_ptr<Link>> links) 
    : id{id}, abilities{move(abilities)}, links{move(links)} {}

void Player::downloadLink(Link &l) {
    if (l.isDownloaded()) throw InvalidCommand{"Link has already been downloaded"};
    if (l.getType() == Link::LinkType::Data) {
        dataDownloaded++;
    } else {
        virusesDownloaded++;
    }
    l.setDownloaded();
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
    int abilitiesLeft = 0;
    for (const auto &ability : abilities) {
        if (!(ability->getUsed())) {
            ++abilitiesLeft; // if not used, then do not update the remaining count!
        }
    }
    return abilitiesLeft;
}

bool Player::getExtensionActive() const {
    return extensionActive;
}

int Player::getId() const {
    return id;
}

Ability &Player::getAbility(int index) const {
    if (index < 0 || index >= abilities.size()) {
        throw InvalidCommand("Ability index out of range");
    }
    return *abilities[index];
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


module link;

import <vector>;
import position;

// Constructor:
Link::Link(char id, int strength, int owner, Position position, LinkType type) 
    : id(id), strength(strength), owner(owner), position(position), type(type) {
        // playersRevealedTo = vector<int>(); // initialize empty vector of players that know what this link is
        playersRevealedTo.emplace_back(owner); // the owner of the link always knows what it is
    }

// switches the link's type from Data to Virus or vice versa
void Link::polarize() {
    bool isData = (type == LinkType::Data);
    type = isData ? LinkType::Virus : LinkType::Data;
}

void Link::boost() {
    movementDistance++;
}

void Link::upgrade() {
    strength++;
}

void Link::revealTo(int p) {
    if (!isRevealedTo(p)) { // if the link is not already revealed to player p, add p to the list of players that know what this link is
        playersRevealedTo.emplace_back(p);
    }
}

int Link::getStrength() const {
    return strength;
}

int Link::getOwner() const {
    return owner;
}

int Link::getMovementDistance() const {
    return movementDistance;
}

char Link::getId() const {
    return id;
}

Position Link::getPosition() const {
    return position;
}
void Link::setDownloaded() {
    downloaded = true;
}

bool Link::isDownloaded() const {
    return downloaded;
}

// checks through all players that know what this link is and returns true if player p is in that list, false otherwise
bool Link::isRevealedTo(int p) const {
    for (int player : playersRevealedTo) {
        if (player == p) {
            return true;
        }
    }
    return false;
}

Link::LinkType Link::getType() const {
    return type;
}

// setter to set the Position of the private field position;
void Link::setPosition(Position p) {
    position = p;
}

module link;

import <vector>;
import position;

Link::Link(char id, int strength, int owner, Position position, LinkType type) 
    : id(id), strength(strength), owner(owner), position(position), type(type) {
        playersRevealedTo = vector<int>();
        playersRevealedTo.emplace_back(owner);
    }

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
    if (!isRevealedTo(p)) {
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

bool Link::isRevealedTo(int p) const {
    for (int player : playersRevealedTo) {
        if (player == p) {
            return true;
        }
    }
    return false;
}


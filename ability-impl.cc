module ability;

import <string>;
import <memory>;
import <vector>;
import invalidcommand;
import gameoperations;
import link;

using namespace std;

Ability::Ability(string name) : name(name), used(false) {}

bool Ability::isGivenOneLinkId(const vector<string> &args) {
    return args.size() == 1 && args[0].size() == 1;
}

Link &Ability::getLinkInPlay(GameOperations &game, char id) {
    Link &link = game.getLink(id);
    if (link.isDownloaded()) throw InvalidCommand{"Link has already been downloaded"};
    return link;
}

void Ability::use(GameOperations &game, const vector<string> &args) {
    if (used) throw InvalidCommand{"Ability has already been used"};
    apply(game, args);
    setUsed();
}

string Ability::getName() const {
    return name;
}

bool Ability::getUsed() const {
    return used;
}

void Ability::setUsed() {
    used = true;
}

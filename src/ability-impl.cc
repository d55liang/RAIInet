module ability;

import <string>;
import <memory>;
import <vector>;
import gameoperations;

using namespace std;

Ability::Ability(string name) : name(name), used(false) {}

void Ability::use(GameOperations &game, const vector<string> &args) {
    if (used) {
        throw runtime_error("Ability has already been used.");
    }
    apply(game, args);
    used = true;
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

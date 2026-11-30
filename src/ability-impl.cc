module ability;

import <string>;
import <memory>;
import <vector>;

using namespace std;

Ability::Ability(string name) : name(name), used(false) {}

string Ability::getName() const {
    return name;
}

bool Ability::getUsed() const {
    return used;
}

void Ability::setUsed() {
    used = true;
}

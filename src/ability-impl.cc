module ability;

import <string>;
import <memory>;
import <vector>;

using namespace std;

Ability::Ability(char id) : id(id), used(false) {}

char Ability::getId() const {
    return id;
}

bool Ability::getUsed() const {
    return used;
}

void Ability::setUsed() {
    used = true;
}

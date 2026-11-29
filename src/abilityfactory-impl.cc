module abilityfactory;

import <vector>;
import <memory>;
import <string>;
import ability;
import abilities;

using namespace std;

// Creating an instance of the desired subclass of Ability based on the given letter
unique_ptr<Ability> AbilityFactory::create(char letter) {
    switch (letter) {
        case 'L':
            return make_unique<LinkBoost>();
        case 'F':
            return make_unique<FireWall>();
        case 'D':
            return make_unique<Download>();
        case 'S':
            return make_unique<Scan>();
        case 'P':
            return make_unique<Polarize>();
        case 'U':
            return make_unique<Upgrade>();
        case 'E':
            return make_unique<Extension>();
        case 'X':
            return make_unique<Exchange>();
        default:
            return nullptr;
    }
}

vector<unique_ptr<Ability>> AbilityFactory::createAbilities(string s) {
    vector<unique_ptr<Ability>> abilities;
    for (char letter : s) {
        abilities.push_back(create(letter)); // create every ability in the string
    }
    return abilities;
}

vector<unique_ptr<Ability>> AbilityFactory::createDefaultAbilities() {
    return createAbilities("LFDSP"); // default abilities are L, F, D, S, P
}
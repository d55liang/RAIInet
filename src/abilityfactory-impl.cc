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
            return make_unique<LinkBoost>("Link Boost");
        case 'F':
            return make_unique<FireWall>("Firewall");
        case 'D':
            return make_unique<Download>("Download");
        case 'S':
            return make_unique<Scan>("Scan");
        case 'P':
            return make_unique<Polarize>("Polarize");
        case 'U':
            return make_unique<Upgrade>("Upgrade");
        case 'E':
            return make_unique<Extension>("Extension");
        case 'X':
            return make_unique<Exchange>("Exchange");
        default:
            return nullptr;
    }
}

vector<unique_ptr<Ability>> AbilityFactory::createCards(string s) {
    vector<unique_ptr<Ability>> abilities;
    for (char letter : s) {
        abilities.push_back(create(letter)); // create every ability in the string
    }
    return abilities;
}

vector<unique_ptr<Ability>> AbilityFactory::createDefaultCards() {
    return createCards("LFDSP"); // default abilities are L, F, D, S, P
}
module abilityfactory;

import <vector>;
import <memory>;
import <string>;
import ability;
import abilities;
import invalidcommand;
import constants;

using namespace std;

const int MAX_COPIES_PER_ABILITY = 2;

int AbilityFactory::countCards(char letter, string s) {
    int count = 0;
    for (char c : s) {
        if (c == letter) count++;
    }
    return count;
}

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
            throw InvalidCommand{"Invalid ability letter"};
    }
}

vector<unique_ptr<Ability>> AbilityFactory::createCards(string s) {
    if (s.size() != ABILITIES_PER_PLAYER) throw InvalidCommand{"Ability string must be 5 characters long"};

    for (char letter : {'L', 'F', 'D', 'S', 'P', 'U', 'E', 'X'}) {
        if (countCards(letter, s) > MAX_COPIES_PER_ABILITY) {
            throw InvalidCommand{"Cannot have more than 2 of the same ability card"};
        }
    }

    vector<unique_ptr<Ability>> abilities;
    for (char letter : s) {
        abilities.push_back(create(letter)); // create every ability in the string
    }
    return abilities;
}

vector<unique_ptr<Ability>> AbilityFactory::createDefaultCards() {
    return createCards("LFDSP"); // default abilities are L, F, D, S, P
}

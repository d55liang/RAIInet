// AbilityFactory: module for creating ability cards at the start of the game
export module abilityfactory;

import <vector>;
import <memory>;
import <string>;
import ability;

export class AbilityFactory {
        static int countCards(char letter, std::string s);
    public:
        // creating a single ability card based on the given letter
        static std::unique_ptr<Ability> create(char letter);
        // creating all 5 ability cards based on the given string of letters
        static std::vector<std::unique_ptr<Ability>> createCards(std::string s);
        // creating the default 5 ability cards (L, F, D, S, P)
        static std::vector<std::unique_ptr<Ability>> createDefaultCards();
};

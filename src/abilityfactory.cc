export module abilityfactory;

import <vector>;
import <memory>;
import <string>;
import ability;

export class AbilityFactory {
    public:
        static std::unique_ptr<Ability> create(char letter);
        static std::vector<std::unique_ptr<Ability>> createCards(std::string s);
        static std::vector<std::unique_ptr<Ability>> createDefaultCards();
};

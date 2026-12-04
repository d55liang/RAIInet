// Abilities: module containing subclasses for each ability card in the game
export module abilities;

import <vector>;
import <string>;
import ability;
import gameoperations;

// Boosts link movement distance by 1 for the rest of the game
export class LinkBoost : public Ability {
    public:
        LinkBoost(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Turns given link from a Data into a Virus and vice versa
export class Polarize : public Ability {
    public:
        Polarize(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Turns the given cell on the board into a Firewall
// Firewalls reveal links, download viruses to the owner unless the owner is the one who placed the Firewall
export class Firewall : public Ability {
    public:
        Firewall(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Upgrades one of the current player's links to the next strength level, up to MAX_STRENGTH
export class Upgrade : public Ability {
    public:
        Upgrade(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Downloads a link to the current player, removing it from the board
export class Download : public Ability {
    public:
        Download(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Reveals the type and strength of the given opponent link
export class Scan : public Ability {
    public:
        Scan(std::string name);
    private:
        void apply(GameOperations &game, const  std::vector<std::string> &args) override;
};

// Lets the current player move twice in a turn
export class Extension : public Ability {
    public:
        Extension(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

// Swaps the current player's link with an adjacent opponent's link on the board
export class Exchange : public Ability {
    public:
        Exchange(std::string name);
    private:
        void apply(GameOperations &game, const std::vector<std::string> &args) override;
};

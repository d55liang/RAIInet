export module abilities;

import ability;

// Boosts link movement distance by 1 for the rest of the game
export class LinkBoost : public Ability {
    public:
        LinkBoost();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Turns a Data into a Virus and vice versa
export class Polarize : public Ability {
    public:
        Polarize();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Turns the given cell on the board into a Firewall
// Firewalls reveal links, download viruses to the owner unless the owner is the one who placed the Firewall
export class FireWall : public Ability {
    public:
        FireWall();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Upgrades a link to the next strength level
export class Upgrade : public Ability {
    public:
        Upgrade();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Downloads a link to the player, removing it from the board
export class Download : public Ability {
    public:
        Download();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Reveals the type of an opponent's link on the board
export class Scan : public Ability {
    public:
        Scan();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Lets the player move twice in a turn
export class Extension : public Ability {
    public:
        Extension();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

// Swaps a player's link with an adjacent opponent's link on the board
export class Exchange : public Ability {
    public:
        Exchange();
        bool use(Player &player, Player &opponent, Board &board, string args) override;
};

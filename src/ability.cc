export module ability;

import <string>;
import <memory>;
import <vector>;
import player;

export class Ability {
        char id; // capital letter representing the ability
        bool used;
    public:
        // Constructor:
        Ability(char id);
        // virtual overriden function to be implemented by derived ability classes
        // args holds link id for LinkBoost, Polarize, Upgrade, Download, Scan, and Exchange abilities; 
        // holds row and column for FireWall ability; 
        // holds nothing for Extension
        virtual bool use(Player &player, Player &opponent, Board &board, string args) = 0;
        // Getters:
        char getId() const;
        bool getUsed() const;
        void setUsed();
};
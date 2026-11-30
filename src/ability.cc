export module ability;

import <string>;
import <memory>;
import <vector>;
import player;

export class Ability {
        string name; // full name of the ability (ex. Firewall, LinkBoost, etc.)
        bool used;
    public:
        // Constructor:
        Ability(string name);
        // virtual overriden function to be implemented by derived ability classes
        // args holds link id for LinkBoost, Polarize, Upgrade, Download, Scan, and Exchange abilities; 
        // holds row and column for FireWall ability; 
        // holds nothing for Extension
        virtual bool use(Game &game, const vector<string> &args) = 0;
        // Getters:
        string getName() const;
        bool getUsed() const;
        void setUsed();
};
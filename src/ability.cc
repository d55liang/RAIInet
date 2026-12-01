export module ability;

import <string>;
import <memory>;
import <vector>;
import gameoperations;

using namespace std;

export class Ability {
        string name; // full name of the ability (ex. Firewall, LinkBoost, etc.)
        bool used;
    public:
        // Constructor:
        Ability(string name);
        // function checking if ability can be uses or not (if already used, cannot be used again)
        void use(GameOperations &game, const vector<string> &args);
        // virtual overriden function to be implemented by derived ability classes
        // args holds link id for LinkBoost, Polarize, Upgrade, Download, Scan, and Exchange abilities; 
        // holds row and column for FireWall ability; 
        // holds nothing for Extension
        virtual void apply(GameOperations &game, const vector<string> &args) = 0;
        // Getters:
        string getName() const;
        bool getUsed() const;
        void setUsed();
};
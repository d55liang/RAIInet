// Ability: base class for all ability cards in the game
export module ability;

import <string>;
import <memory>;
import <vector>;
import gameoperations;
import link;

export class Ability {
        std::string name; // full name of the ability (ex. Firewall, LinkBoost, etc.)
        bool used;

        // virtual overriden function to be implemented by derived ability classes
        // args holds: 
        // - link id for LinkBoost, Polarize, Upgrade, Download, Scan, and Exchange abilities; 
        // - row and column for Firewall ability; 
        // - nothing for Extension
        virtual void apply(GameOperations &game, const std::vector<std::string> &args) = 0;
    protected:
        //helper function to check if parameters contain exactly one link id (for abilities that require a link id)
        bool isGivenOneLinkId(const std::vector<std::string> &args);
        // helper function returning the link with the given id, throwing if it has already
        // been downloaded (for abilities that must target a link still in play)
        Link &getLinkInPlay(GameOperations &game, char id);
    public:
        // Constructor:
        Ability(std::string name);
        virtual ~Ability() = default;

        // helper function checking if ability can be used or not (if already used, cannot be used again)
        void use(GameOperations &game, const std::vector<std::string> &args);

        // Getters and Setters:
        std::string getName() const;
        bool getUsed() const;
        void setUsed();
};

// Link: represents a piece on the board that is either of type Data or Virus
// Keeps track of its id, strength, owner, and who knows what it is 
export module link;

import <vector>;
import position;

using namespace std;

export class Link {
    public:
        enum class LinkType {
            Data,
            Virus
        };

    private:
        char id; // ex. 'a', 'b, 'c', etc.
        int strength;
        int owner; // player id of the player who owns this link
        LinkType type;
        // holds player id of all players that know what this link is
        vector<int> playersRevealedTo; 
        // how far this link can move in one turn
        int movementDistance = 1;
        // whether this link has been downloaded by a player or not
        int downloaded = false;
    
    public:
        // Constructor:
        Link(char id, int strength, int owner, Position position, LinkType type);

        // Public Methods:
        // switches the link's type from Data to Virus or vice versa
        void polarize();
        // increases the link's movement distance by 1 (for LinkBoost ability)
        void boost();
        // increases the link's strength by 1 (for Upgrade ability)
        void upgrade();
        // reveals the link to player p
        void revealTo(int p);

        // Getters:
        int getStrength() const;
        int getOwner() const;
        int getMovementDistance() const;
        char getId() const;
        bool isDownloaded() const;
        bool isRevealedTo(int p) const;
        LinkType getType() const;

        // Setters:
        void setDownloaded();
};


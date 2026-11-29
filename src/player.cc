export module player;

import <vector>;
import <string>;
import <memory>;
import link;
import abilities;

export class Player {
        int id;
        vector<unique_ptr<Link>> links;
		vector<unique_ptr<Ability>> abilities;
        // number of ability cards left to use
        int abilitiesLeft = 5;
        // number of data links downloaded
		int dataDownloaded = 0;
        // number of virus links downloaded
		int virusesDownloaded = 0;
        // whether the player has activated the extension ability (lets player move twice)
        bool extensionActive = false;
    public:
        // Constructor:
        Player(int id, vector<unique_ptr<Ability>> abilities, vector<unique_ptr<Link>> links);
        
        // Public Methods:
        // downloads the link l and updates the player's stats accordingly
        void downloadLink(Link &l);
        // uses the ability card at index abilityIndex and updates the player's stats accordingly
        void useAbility(int abilityIndex, string targetArgs, Player &opponent, Board &board);
        // checks whether or not the player has won the game
        bool hasWon() const;
        // checks whether or not the player has lost the game
        bool hasLost() const;

        // Getters:
        int getDataDownloaded() const;
        int getVirusesDownloaded() const;
        int getAbilitiesLeft() const;
        bool getExtensionActive() const;
        int getId() const;
        Ability &getAbility(int id) const;
        Link *getLink(char id) const;

        // Setters:
        void setExtensionActive(bool active);      
}

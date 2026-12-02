export module player;

import <vector>;
import <string>;
import <memory>;
import ability;
import link;

export class Player {
        int id;
        std::vector<std::unique_ptr<Link>> links;
		std::vector<std::unique_ptr<Ability>> abilities;
        // number of ability cards left to use
        int abilitiesLeft = 5;
        // number of data links downloaded
		int dataDownloaded = 0;
        // number of virus links downloaded
		int virusesDownloaded = 0;
    public:
        // Constructor:
        Player(int id, std::vector<std::unique_ptr<Ability>> abilities, std::vector<std::unique_ptr<Link>> links);
        
        // Public Methods:
        // downloads the link l and updates the player's stats accordingly
        void downloadLink(Link &l);
        // checks whether or not the player has won the game
        bool hasWon() const;
        // checks whether or not the player has lost the game
        bool hasLost() const;

        // Getters:
        int getDataDownloaded() const;
        int getVirusesDownloaded() const;
        int getAbilitiesLeft() const
        int getId() const;
        Ability &getAbility(int index) const;
        Link *getLink(char id) const;
};

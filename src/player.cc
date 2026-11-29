export module player;

import <vector>;
import <string>;
import <memory>;
import link;
import abilities

export class Player {
        int id;
        vector<unique_ptr<Link>> links;
		vector<unique_ptr<Ability>> abilities;
        int abilitiesLeft = 5;
		int dataDownloaded = 0;
		int virusesDownloaded = 0;
        bool extensionActive = false;
    public:
        Player(int id, vector<unique_ptr<Ability>> abilities, vector<unique_ptr<Link>> links);
        void downloadLink(Link &l);
        void useAbility(int abilityIndex, string targetArgs, Board &board);
        bool hasWon() const;
        bool hasLost() const;

        int getDataDownloaded() const;
        int getVirusesDownloaded() const;
        int getAbilitiesLeft() const;
        bool getExtensionActive() const;
        int getId() const;
        Ability &getAbility(int id) const;
        Link &getLink(char id) const;

        void setExtensionActive(bool active);      
}

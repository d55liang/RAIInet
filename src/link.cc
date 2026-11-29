export module link;

import <vector>;
import position;

export class Link {
        char id;
        int strength;
        int owner;
        Position position;
        LinkType type;
        vector<int> playersRevealedTo;
        int movementDistance = 1;
        int downloaded = false;
    public:
        enum class LinkType {
            Data,
            Virus
        };

        Link(char id, int strength, int owner, Position position, LinkType type);
        void polarize();
        void boost();
        void upgrade();
        void revealTo(int p);

        int getStrength() const;
        int getOwner() const;
        int getMovementDistance() const;
        char getId() const;
        Position getPosition() const;
        bool isDownloaded() const;
        bool isRevealedTo(int p) const;

        void setPosition(Position p);
        void setDownloaded();
}


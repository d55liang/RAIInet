// LinkFactory: class that creates Link objects from a given filename or randomly generates otherwise
// All functions are static since LinkFactory is not meant to be instantiated

export module linkfactory;

import <iostream>;
import <string>;
import <vector>;
import <memory>;
import link;

using namespace std;

export class LinkFactory {
        static const int PLAYER1 = 1;
        // returns the starting y position for a given player 
        // (player 1 starts at the top of the board, player 2 starts at the bottom)
        static int getStartingYPos(int owner);
        // calculates the next y position, accounting for the server ports at x = 3 and x = 4
        static int getNextYPos(int owner, int currentXPos, int currentYPos);
        // generates the vector of Link pointers from a given input stream (file or string)
        static std::vector<unique_ptr<Link>> createLinks(std::istream& source, int owner);
        // generates a random string of 8 links (4 data and 4 virus) to be used for creating Link objects
        static string createRandomLinkString();
    public:
        // public methods that main can call to create links based on given command line arguments
        static std::vector<unique_ptr<Link>> createLinks(std::string s, int owner);
        static std::vector<unique_ptr<Link>> createRandomLinks(int owner);
};

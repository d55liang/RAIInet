// LinkFactory: class that creates Link objects from a given filename or randomly generates otherwise
// All functions are static since LinkFactory is not meant to be instantiated

export module linkfactory;

import <iostream>;
import <string>;
import <vector>;
import <memory>;
import link;

export class LinkFactory {
        static const int PLAYER1 = 1;
        // generates the vector of Link pointers from a given input stream (file or string)
        static std::vector<std::unique_ptr<Link>> createLinks(std::istream& source, int owner);
        // generates a random string of 8 links (4 data and 4 virus) to be used for creating Link objects
        static std::string createRandomLinkString();
    public:
        // public methods that main can call to create links based on given command line arguments
        static std::vector<std::unique_ptr<Link>> createLinks(const std::string &s, int owner); // given links from user
        static std::vector<std::unique_ptr<Link>> createRandomLinks(int owner); // randomly generated links
};

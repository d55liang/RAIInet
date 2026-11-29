export module linkfactory;

import <iostream>;
import <string>;
import <vector>;
import link;

export class LinkFactory {
        static int getStartingYPos(int owner);
        static int getNextYPos(int owner, int currentYPos);
        static std::vector<unique_ptr<Link>> createLinks(std::istream& source, int owner);
        static string createRandomLinkString();
    public:
        static std::vector<unique_ptr<Link>> createLinks(std::string s, int owner);
        static std::vector<unique_ptr<Link>> createRandomLinks(int owner);
}
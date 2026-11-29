module linkfactory;

import <iostream>;
import <string>;
import <vector>;
import <memory>;
import <fstream>;
import <sstream>;
import link;

using namespace std;

int LinkFactory::getStartingYPos(int owner) {
    return (owner == PLAYER1) ? 0 : 7;
}

int LinkFactory::getNextYPos(int owner, int currentXPos, int currentYPos) {
    int offset = (owner == PLAYER1) ? 1 : -1; 
    if (currentXPos == 2) { 
        return currentYPos + offset;
    } else if (currentXPos == 4) { 
        return currentYPos - offset;
    } else { 
        return currentYPos;
    }
}

vector<unique_ptr<Link>> LinkFactory::createLinks(istream& source, int owner) {
    vector<unique_ptr<Link>> links;
    char id = a;
    string link;
    int strength;
    Position pos;
    LinkType type;
    int xPos = 0;
    int yPos = getStartingYPos(owner);

    for (int i = 0; i < 8; i++) {
        source >> link;
        strength = link[1] - '0';
        pos = {xPos, yPos};
        type = (link[0] == 'D') ? LinkType::Data : LinkType::Virus;
        links.push_back(make_unique<Link>(id, strength, owner, pos, type));
        xPos++;
        yPos = getNextYPos(xPos, yPos);
        id++;
    }

    return links;
}

string LinkFactory::createRandomLinkString() {
    vector<string> linkChoices = {"D1", "D2", "D3", "D4", "V1", "V2", "V3", "V4"};
    string linkString = "";
    srand(time{});
    for (int i = 0; i < 8; i++) {
        int index = rand() % linkChoices.size();
        linkString += linkChoices[index] + " ";
        linkChoices.erase(linkChoices.begin() + index);
    }
    return linkString;
}

vector<unique_ptr<Link>> LinkFactory::createLinks(string s, int owner) {
    ifstream file(s);
    return createLinks(file, owner);
}

vector<unique_ptr<Link>> LinkFactory::createRandomLinks(int owner) {
    istringstream randomLinks{createRandomLinkString()};
    return createLinks(randomLinks, owner);
}

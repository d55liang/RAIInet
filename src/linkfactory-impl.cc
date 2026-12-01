module linkfactory;

import <iostream>;
import <string>;
import <vector>;
import <memory>;
import <fstream>;
import <sstream>;
import <cstdlib>;
import link;
import position;

using namespace std;

// starting y position is 0 for player 1 and 7 for player 2
int LinkFactory::getStartingYPos(int owner) {
    return (owner == PLAYER1) ? 0 : 7;
}

int LinkFactory::getNextYPos(int owner, int currentXPos, int currentYPos) {
    int offset = (owner == PLAYER1) ? 1 : -1; // offset that link needs to shift to avoid server port (down for player 1, up for player 2)
    if (currentXPos == 2) { // if the next cell is a server port, shift link
        return currentYPos + offset;
    } else if (currentXPos == 4) { // if the next cell isnt a server port, shift link back to the original row
        return currentYPos - offset;
    } else { // otherwise the y position stays the same
        return currentYPos;
    }
}

// overload one for taking an inout stream
vector<unique_ptr<Link>> LinkFactory::createLinks(istream& source, int owner) {
    vector<unique_ptr<Link>> links;
    char id = (owner == 1) ? 'a' : 'A'; // char ids for links start at a/A, increase for each link created
    string link;
    int strength;
    Position pos;
    Link::LinkType type;
    int xPos = 0; // x position for both players is 0
    int yPos = getStartingYPos(owner);

    for (int i = 0; i < 8; i++) {
        source >> link; // read first link from the input stream
        strength = link[1] - '0'; // convert char to int
        pos = {yPos, xPos}; // create new Position object for the link
        type = (link[0] == 'D') ? Link::LinkType::Data : Link::LinkType::Virus; // set type
        links.push_back(make_unique<Link>(id, strength, owner, pos, type)); // add link pointer

        // update x and y positions and id for the next link
        yPos = getNextYPos(owner, xPos, yPos);
        xPos++; 
        id++;
    }

    return links;
}

string LinkFactory::createRandomLinkString() {
    vector<string> linkChoices = {"D1", "D2", "D3", "D4", "V1", "V2", "V3", "V4"};
    string linkString = "";
    // srand(time{}); // set random generator to use time as seed so that the random string is different each time
    for (int i = 0; i < 8; i++) {
        int index = rand() % linkChoices.size(); // pick a random index from the linkChoices vector
        linkString += linkChoices[index] + " "; // add the link at that index to the linkString
        linkChoices.erase(linkChoices.begin() + index); // remove the link from the linkChoices vector so that it is not chosen again
    }
    return linkString;
}

// overload one for taking a filename
vector<unique_ptr<Link>> LinkFactory::createLinks(string s, int owner) {
    ifstream file(s);
    return createLinks(file, owner); // call createLinks with the file stream as the input stream
}

vector<unique_ptr<Link>> LinkFactory::createRandomLinks(int owner) {
    istringstream randomLinks{createRandomLinkString()};
    return createLinks(randomLinks, owner); // call createLinks with the random string stream as the input stream
}

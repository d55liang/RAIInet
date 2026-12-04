module linkfactory;

import <algorithm>;
import <string>;
import <vector>;
import <memory>;
import <fstream>;
import <sstream>;
import <cstdlib>;
import link;
import invalidcommand;
import constants;

using namespace std;

// Every link a player starts with; data and viruses of each strength
const vector<string> ALL_LINKS = {"D1", "D2", "D3", "D4", "V1", "V2", "V3", "V4"};

// overload createLinks to take an input stream
vector<unique_ptr<Link>> LinkFactory::createLinks(istream& source, int owner) {
    vector<string> linkChoices = ALL_LINKS;
    vector<unique_ptr<Link>> links;
    char id = (owner == PLAYER_1) ? 'a' : 'A'; // char ids for links start at a/A, increase for each link created
    string link;
    int strength;
    Link::LinkType type;

    for (int i = 0; i < LINKS_PER_PLAYER; i++) {
        if (!(source >> link)) { // read link from the input stream
            // stop and throw if file runs out
            throw InvalidCommand{"Not enough links in file"};
        }

        // checking if the given link is in available options; if yes, remove from options, otherwise throw InvalidCommand
        auto it = find(linkChoices.begin(), linkChoices.end(), link);
        if (it == linkChoices.end()) {
            throw InvalidCommand{"Invalid link format: " + link};
        } else {
            linkChoices.erase(it);
        }

        strength = link[1] - '0'; // convert strength char to int
        type = (link[0] == 'D') ? Link::LinkType::Data : Link::LinkType::Virus; // set type
        links.push_back(make_unique<Link>(id, strength, owner, type)); // add link pointer
        id++;
    }

    return links;
}

// generating a random order of the links
string LinkFactory::createRandomLinkString() {
    vector<string> linkChoices = ALL_LINKS;
    string linkString = "";
    for (int i = 0; i < LINKS_PER_PLAYER; i++) {
        int index = rand() % linkChoices.size(); // pick a random index from the linkChoices vector
        linkString += linkChoices[index] + " "; // add the link at that index to the linkString
        linkChoices.erase(linkChoices.begin() + index); // remove the link from the linkChoices vector so that it is not chosen again
    }
    return linkString;
}

// overload createLinks for taking a filename
vector<unique_ptr<Link>> LinkFactory::createLinks(const string &s, int owner) {
    ifstream file(s);

    // if file not readable
    if (!file) {
        throw InvalidCommand{"Could not open file: " + s};
    }
    
    return createLinks(file, owner); // call createLinks with the file stream as the input stream
}

// overload createLinks for taking a string of randomly generated links
vector<unique_ptr<Link>> LinkFactory::createRandomLinks(int owner) {
    istringstream randomLinks{createRandomLinkString()};
    return createLinks(randomLinks, owner); // call createLinks with the random string stream as the input stream
}

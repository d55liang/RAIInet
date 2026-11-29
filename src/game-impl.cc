module game;
import <string>;
import <vector>;
import <memory>;
import <stdexcept>;
import <utility>;
import player;
import board;
import direction;
import link;
import subject;


using namespace std;


const int PLAYER_1 = 1;
const int PLAYER_2 = 2;


// ---------- Constructor ----------
Game::Game(vector<unique_ptr<Player>> ps) : ps{std::move(players)} {
    if (players.size() != 2) throw invalid_argument{"Game needs 2 players"};
    for (int i = PLAYER_1; i <= PLAYER_2; i++) placeLinks(i);
}


// ---------- Commands ----------
void Game::move(char link, Direction dir) {
}


void Game::useAbility(int id, const vector<string> &args) {
}


// ---------- Views ----------
char Game::cellView(int viewer, int r, int c) const {
    if (Link *link = board.linkAt(r, c)) return link->getId();
    if (board.isServerPortOf(r, c, PLAYER_1) ||
        board.isServerPortOf(r, c, PLAYER_2)) return 'S';
    if (board.isFirewallOf(r, c, PLAYER_1)) return 'm';
    if (board.isFirewallOf(r, c, PLAYER_2)) return 'w';
    return '.';
}


string Game::linkView(int viewer, char link) const {
    return "";
}


string Game::playerView(int viewer, int p) const {
    const Player &Player = players[p - 1];
    std::ostringstream out;

    out << "Player " << p << ":" << endl;
    out << "Downloaded: " << player.dataDownloaded() << "D, " << player.virusesDownloaded() << "V" << endl;
    out << "Abilities: " << player.abilitiesLeft() << endl;

    // TODO: print what user can/cannot see for the links, show the player links
    return "";
}


string Game::abilityList(int viewer) const {
    return "";
}


// ---------- Operations ----------
void Game::download(Link &link, int by) {
}


void Game::reveal(Link &link, int to) {
}


void Game::triggerFirewall(int r, int c) {
}


void Game::grantExtraMove() {
}


// ---------- Game State ----------
bool Game::isOver() const {
    return false;
}


int Game::winner() const {
    return -1;
}


void Game::refresh() {
    notifyObservers();
}


// ----- Accessors and Mutators -----
int Game::currentPlayerId() { return currentPlayer; }


// ----- Private Helper Methods ----- 
Player &Game::getPlayer(int p) const { return *players[p - 1]; }


void Game::placeLinks(int p) {
    const int homeRow = p == 1 ? 0 : 7;
    const int forward = p == 1 ? 1 : -1;
    const char start = p == 1 ? 'a' : 'A';
    for (int c = 0; c < 8; c++) {
        int r = homeRow;
        if (board.isServerPortOf(r, c, p)) r += forward;
        board.place(&(getPlayer(p).getLink(start + c)), r, c);
    }
}

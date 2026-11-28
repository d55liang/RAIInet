module game;
import <string>;
import <vector>;
import <memory>;
import player;
import direction;
import link;
import subject;


using namespace std;


// ---------- Constructor ----------
Game::Game(vector<unique_ptr<Player>> players) {
}


// ---------- Commands ----------
void Game::move(char link, Direction dir) {
}


void Game::useAbility(int id, const vector<string> &args) {
}


// ---------- Views ----------
char Game::cellView(int viewer, int r, int c) const {
    return '.';
}


string Game::linkView(int viewer, char link) const {
    return "";
}


string Game::playerView(int viewer, int p) const {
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

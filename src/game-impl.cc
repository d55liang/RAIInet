module game;
import <string>;
import <vector>;
import <memory>;
import <stdexcept>;
import <utility>;
import player;
import board;
import direction;
import position;
import link;
import subject;
import invalidcommand;


using namespace std;


const int PLAYER_1 = 1;
const int PLAYER_2 = 2;


// ---------- Constructor ----------
Game::Game(vector<unique_ptr<Player>> ps) : players{std::move(ps)} {
    if (players.size() != 2) throw invalid_argument{"Game needs 2 players"};
    for (int i = PLAYER_1; i <= PLAYER_2; i++) placeLinks(i);
}


// ---------- Commands ----------
void Game::move(char link, Direction dir) {
    // Check if link is valid for the current player
    const char start = currentPlayer == PLAYER_1 ? 'a' : 'A';
    if (link < start || link > start + 7) {
        throw InvalidCommand{"Not your link"};
    }
    Link &l = getPlayer(currentPlayer).getLink(link);

    // Check if link is on the board
    const Position from = board.find(&l);
    if (from.r == -1) throw InvalidCommand{"Link is not on the board"};

    // Find the cell the link is moving onto
    Position to = from;
    const int dist = l.getMovementDistance();
    if (dir == Direction::Up) to.r -= dist;
    else if (dir == Direction::Down) to.r += dist;
    else if (dir == Direction::Left) to.c -= dist;
    else to.c += dist;

    const int opponent = opponentOf(currentPlayer);

    // Moving off of an edge
    if (!board.inBounds(to.r, to.c)) {
        const bool exits = currentPlayer == PLAYER_1 ? to.r > from.r : to.r < from.r;
        if (exits) download(l, currentPlayer);
        else throw InvalidCommand{"Cannot move off of that edge"};
    // Moving into the player's own server ports
    } else if (board.isServerPortOf(to.r, to.c, currentPlayer)) {
        throw InvalidCommand{"Cannot move onto your own server port"};
    // Moving into the opponents server ports
    } else if (board.isServerPortOf(to.r, to.c, opponent)) {
        download(l, opponent);
    // Moving into a link
    } else if (Link *other = board.linkAt(to.r, to.c)) {
        if (other->getOwner() == currentPlayer) {
            throw InvalidCommand{"Cannot move onto your own link"};
        }
        battle(l, *other, from, to);
    // Moving onto empty cells
    } else {
        board.remove(from.r, from.c);
        board.place(&l, to.r, to.c);
    }
    endTurn();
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
    Link &l = getLink(link);
    if (!(l.isRevealedTo(viewer))) return "?";
    const string type = l.getType() == Link::LinkType::Data ? "D" : "V";
    return type + to_string(l.getStrength());
}


string Game::playerView(int viewer, int p) const {
    const Player &player = getPlayer(p);
    string res = "Player " + to_string(p) + ":\n";
    res += "Downloaded: " + to_string(player.getDataDownloaded()) + "D, "
            + to_string(player.getVirusesDownloaded()) + "V\n";
    res += "Abilities: " + to_string(player.getAbilitiesLeft());

    const char start = p == PLAYER_1 ? 'a' : 'A';
    for (int i = 0; i < 8; i++) {
        const char linkId = start + i;
        if (i % 4 == 0) res += "\n";
        else res += " ";
        res += linkId;
        res += ": " + linkView(viewer, linkId);
    }
    return res;
}


string Game::abilityList(int viewer) const {
    return "";
}


// ---------- Operations ----------
void Game::download(Link &link, int by) {
    Position p = board.find(&link);
    if (p.r != -1) board.remove(p.r, p.c);
    getPlayer(by).downloadLink(link);
}


void Game::reveal(Link &link, int to) { link.revealTo(to); }


void Game::triggerFirewall(int r, int c) {
}


void Game::grantExtraMove() {
}


// ---------- Game State ----------
bool Game::isOver() const { return winner() != -1; }


int Game::winner() const {
    for (int p = PLAYER_1; p <= PLAYER_2; p++) {
        const int opponent = opponentOf(p);
        if (getPlayer(p).hasWon() ||
            getPlayer(opponent).hasLost()) return p;
    }
    return -1;
}


void Game::refresh() {
    notifyObservers();
}


// ----- Accessors and Mutators -----
int Game::currentPlayerId() const { return currentPlayer; }


// ----- Private Helper Methods ----- 
Player &Game::getPlayer(int p) const { return *players[p - 1]; }


Link &Game::getLink(char id) const {
    const int owner = id < 'a' ? PLAYER_2 : PLAYER_1;
    return getPlayer(owner).getLink(id);
}


void Game::placeLinks(int p) {
    const int homeRow = p == PLAYER_1 ? 0 : 7;
    const int forward = p == PLAYER_1 ? 1 : -1;
    const char start = p == PLAYER_1 ? 'a' : 'A';
    for (int c = 0; c < 8; c++) {
        int r = homeRow;
        if (board.isServerPortOf(r, c, p)) r += forward;
        board.place(&(getPlayer(p).getLink(start + c)), r, c);
    }
}


int Game::opponentOf(int p) const { return p == PLAYER_1 ? PLAYER_2 : PLAYER_1; }


void Game::battle(Link &attacker, Link &defender, Position from, Position to) {
    for (int p = PLAYER_1; p <= PLAYER_2; p++) {
        reveal(attacker, p);
        reveal(defender, p);
    }
    if (attacker.getStrength() >= defender.getStrength()) {
        download(defender, attacker.getOwner());
        board.remove(from.r, from.c);
        board.place(&attacker, to.r, to.c);
    } else { download(attacker, defender.getOwner()); }
}


void Game::endTurn() {
    currentPlayer = opponentOf(currentPlayer);
    refresh();
}

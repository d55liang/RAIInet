module game;
import <string>;
import <vector>;
import <memory>;
import <stdexcept>;
import <utility>;
import <cstdlib>;
import player;
import ability;
import board;
import direction;
import position;
import link;
import subject;
import invalidcommand;
import constants;


using namespace std;


// ---------- Constructor ----------
Game::Game(vector<unique_ptr<Player>> ps) : players{std::move(ps)} {
    if (players.size() != NUM_PLAYERS) throw invalid_argument{"Game needs 2 players"};
    for (int i = PLAYER_1; i <= NUM_PLAYERS; i++) placeLinks(i);
}


// ---------- Commands ----------
void Game::move(char link, Direction dir) {
    // Check if link is valid for the current player
    if (!isOwnLink(currentPlayer, link)) {
        if (!isOwnLink(opponentOf(currentPlayer), link)) {
            throw InvalidCommand{"Link does not exist"};
        }
        throw InvalidCommand{"Not your link"};
    }
    Link &l = getLink(link);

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
    // Moving into a link, firewall, or empty cell
    } else {
        Link *other = board.linkAt(to.r, to.c);
        if (other && other->getOwner() == currentPlayer) {
            throw InvalidCommand{"Cannot move onto your own link"};
        }
        // Apply the firewall before a potential battle
        triggerFirewall(l, to.r, to.c);
        if (!isOver() && !l.isDownloaded()) {
            if (other) {
                battle(l, *other, from, to);
            } else {
                board.remove(from.r, from.c);
                board.place(&l, to.r, to.c);
            }
        }
    }
    endTurn();
}


void Game::useAbility(int id, const vector<string> &args) {
    if (abilityUsed) throw InvalidCommand{"Already used ability this turn"};
    Player &cur = getPlayer(currentPlayer);
    cur.getAbility(id - 1).use(*this, args);
    abilityUsed = true;
    refresh();
}


// ---------- Views ----------
char Game::cellView(int r, int c) const {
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
    for (int i = 0; i < LINKS_PER_PLAYER; i++) {
        const char linkId = start + i;
        if (i % 4 == 0) res += "\n";
        else res += " ";
        res += linkId;
        res += ": " + linkView(viewer, linkId);
    }
    return res;
}


string Game::abilityList(int viewer) const {
    const Player &player = getPlayer(viewer);
    string res = "";
    for (int id = 1; id <= ABILITIES_PER_PLAYER; id++) {
        Ability &ability = player.getAbility(id - 1);
        if (id >= 2) res += '\n';
        res += to_string(id) + ": ";
        res += ability.getName();
        res += ability.getUsed() ? " (used)" : " (available)";
    }
    return res;
}


// ---------- Operations ----------
void Game::download(Link &link, int by) {
    if (link.isDownloaded()) throw InvalidCommand{"Link already downloaded"};
    Position p = board.find(&link);
    if (p.r != -1) board.remove(p.r, p.c);
    getPlayer(by).downloadLink(link);
}


void Game::reveal(Link &link, int to) { link.revealTo(to); }


void Game::grantExtraMove() { movesLeft++; }


void Game::placeFirewall(int r, int c) {
    if (!board.inBounds(r, c) || !board.isEmpty(r, c)) {
        throw InvalidCommand{"Firewall must be placed on an empty cell"};
    }
    board.placeFirewall(r, c, currentPlayer);
}


void Game::swap(Link &l1, Link &l2) {
    Position p1 = board.find(&l1);
    Position p2 = board.find(&l2);
    if (p1.r == -1 || p2.r == -1) {
        throw InvalidCommand{"Link not found"};
    }

    const int dr = p1.r - p2.r;
    const int dc = p1.c - p2.c;
    if (abs(dr) + abs(dc) != 1) throw InvalidCommand{"Links must be adjacent"};
    board.swap(p1.r, p1.c, p2.r, p2.c);
    triggerFirewall(l1, p2.r, p2.c);
    triggerFirewall(l2, p1.r, p1.c);
}


// ---------- Game State ----------
bool Game::isOver() const { return winner() != -1; }


int Game::winner() const {
    for (int p = PLAYER_1; p <= NUM_PLAYERS; p++) {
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


Link &Game::getLink(char id) const {
    const int owner = id < 'a' ? PLAYER_2 : PLAYER_1;
    Link *link = getPlayer(owner).getLink(id);
    if (!link) throw InvalidCommand{"Link does not exist"};
    return *link;
}


// ----- Private Helper Methods ----- 
Player &Game::getPlayer(int p) const { return *players[p - 1]; }


// Places one link per column on the home row, so this assumes
//   LINKS_PER_PLAYER == BOARD_SIZE
void Game::placeLinks(int p) {
    const int homeRow = p == PLAYER_1 ? 0 : BOARD_SIZE - 1;
    const int forward = p == PLAYER_1 ? 1 : -1;
    const char start = p == PLAYER_1 ? 'a' : 'A';
    for (int c = 0; c < BOARD_SIZE; c++) {
        int r = homeRow;
        if (board.isServerPortOf(r, c, p)) r += forward;
        board.place(&getLink(start + c), r, c);
    }
}


void Game::triggerFirewall(Link &link, int r, int c) {
    const int owner = link.getOwner();
    if (!board.isFirewallOf(r, c, opponentOf(owner))) return;
    for (int p = PLAYER_1; p <= NUM_PLAYERS; p++) reveal(link, p);
    if (link.getType() == Link::LinkType::Virus) download(link, owner);
}


int Game::opponentOf(int p) const { return p == PLAYER_1 ? PLAYER_2 : PLAYER_1; }


void Game::battle(Link &attacker, Link &defender, Position from, Position to) {
    for (int p = PLAYER_1; p <= NUM_PLAYERS; p++) {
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
    movesLeft--;
    if (movesLeft == 0) {
        currentPlayer = opponentOf(currentPlayer);
        movesLeft = 1;
        abilityUsed = false;
    }
    refresh();
}


bool Game::isOwnLink(int p, char c) const {
    const char start = p == PLAYER_1 ? 'a' : 'A';
    return c >= start && c <= start + LINKS_PER_PLAYER - 1;
}

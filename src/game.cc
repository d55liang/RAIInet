// Game: model and subject. Owns the board and players.
//   Applies the rules and notifies observers to redraw after change.
//
// In the case of 2 players, players are numbered 1 and 2.
// Rows and columns run from 0 to 7, with player 1 at row 0.
export module game;
import <string>;
import <vector>;
import <memory>;
import player;
import board;
import direction;
import position;
import link;
import subject;


export class Game : public Subject {
     Board board;
     std::vector<std::unique_ptr<Player>> players;
     int currentPlayer = 1;
    public:
      // ---------- Constructor ----------
      Game(std::vector<std::unique_ptr<Player>> ps);

      // ---------- Commands ----------
      // Moves the current player's link in dir
      void move(char link, Direction dir);
      // Current player uses ability card id with the given arguments
      void useAbility(int id, const std::vector<std::string> &args);
      
      // ---------- Views ----------
      // Character shown at (r, c) to player viewer
      char cellView(int viewer, int r, int c) const;
      // Link's description as viewer sees it
      std::string linkView(int viewer, char link) const;
      // Player p's stats as viewer sees them
      std::string playerView(int viewer, int p) const;
      // viewer's ability cards and which ones are used
      std::string abilityList(int viewer) const;

      // ---------- Operations ----------
      // Player by downloads the link and takes it off the board
      void download(Link &link, int by);
      // Reveal link to player to
      void reveal(Link &link, int to);
      // Applies the firewall at (r, c) to the link that is on it
      void triggerFirewall(int r, int c);
      // Lets the current player make an extra move in this turn
      void grantExtraMove();

      // ---------- Game State ----------
      // Returns true if a player has won the game
      bool isOver() const ;
      // Returns the winner, and -1 if nobody has won
      int winner() const;
      // Notifies observers to redraw
      void refresh();

      // ----- Accessors and Mutators -----
      // Returns the current player's id
      int currentPlayerId() const;
    private:
      // ----- Private Helper Methods -----
      // Returns reference to player p
      Player &getPlayer(int p) const;
      // Returns reference to link id
      Link &getLink(char id) const;
      // Places player p's links on their starting cells
      void placeLinks(int p);
      // Returns the id of p's opponent
      int opponentOf(int p) const;
      // Attack at from battles defender at to
      void battle(Link &attacker, Link &defender, Position from, Position to);
      // Ends the turn and redraws
      void endTurn();
};

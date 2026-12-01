// GameOperations: abstract class for the Game operations
//   ability cards use. Lets ability call methods on a Game
//   without importing it to avoid import cycle
export module gameoperations;
import link;


export class GameOperations {
    public:
      // Virtual destructor with default implementation
      virtual ~GameOperations() = default;
      
      // ---------- Operations ----------
      // Player by downloads the link and takes it off the board
      virtual void download(Link &link, int by) = 0;
      // Reveal link to player to
      virtual void reveal(Link &link, int to) = 0;
      // Lets the current player make an extra move in this turn
      virtual void grantExtraMove() = 0;
      // Places a firewall belonging to the current player at (r,c)
      virtual void placeFirewall(int r, int c) = 0;
      // Swaps l1 and l2's positions on the board
      virtual void swap(Link &l1, Link &l2) = 0;

      // ----- Accessors and Mutators -----
      // Returns the current player's id
      virtual int currentPlayerId() const = 0;
      // Returns reference to link id and throws if not found
      virtual Link &getLink(char id) const = 0;
};

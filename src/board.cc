// Board: the 8x8 grid of cells
export module board;
import <vector>;
import link;
import cell;
import position;


export class Board {
      inline static const int rows = 8;
      inline static const int cols = 8;
      std::vector<std::vector<Cell>> cells;
    public:
      // Constructor; builds an empty board
      Board();

      // Methods taking (r, c) require inBounds(r, c), except inBounds itself
      // Returns the link at (r, c), or nullptr if there is none
      Link *linkAt(int r, int c) const;
      // Returns l's position, or {-1, -1} if not found
      Position find(Link *l) const;
      // Places l at (r, c)
      void place(Link *l, int r, int c);
      // Clears the cell at (r, c)
      void remove(int r, int c);
      // Swaps the links at (r1, c1) and (r2, c2)
      void swap(int r1, int c1, int r2, int c2);
      // Returns true if (r, c) is on the board
      bool inBounds(int r, int c) const;
      // Returns true if cell at (r, c) is p's server port
      bool isServerPortOf(int r, int c, int p) const;
      // Return true if cell at (r, c) is p's firewall
      bool isFirewallOf(int r, int c, int p) const;
      // Places a firewall belonging to owner at (r, c)
      void placeFirewall(int r, int c, int owner);
      // Returns true if cell at (r, c) is empty
      bool isEmpty(int r, int c) const;
};

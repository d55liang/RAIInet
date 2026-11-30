// Cell: class for a square on a board, which
//   has a pointer to a link that is on the cell
export module cell;
import link;


export class Cell {
      Link *link = nullptr;
      // 0 means nobody, so the cell is not a
      //   server port or firewall
      int serverPortOwner = 0;
      int firewallOwner = 0;
    public:
      // Returns true if no link, server port, or firewall is on the cell
      bool isEmpty() const;
      // Returns true if cell is a server port of player p
      bool isServerPortOf(int p) const;
      // Returns true if cell is a firewall of player p
      bool isFirewallOf(int p) const;

      // ----- Accessors and Mutators -----
      // Returns current link
      Link *getLink() const;
      // Sets the link to l; clears cell if l == nullptr
      void setLink(Link *l);
      // Sets serverPortOwner to owner
      void setServerPort(int owner);
      // Sets firewallOwner to owner
      void setFirewall(int owner);
};

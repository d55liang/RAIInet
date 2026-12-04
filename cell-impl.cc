module cell;
import link;


bool Cell::isEmpty() const { 
    return (
        link == nullptr &&
        serverPortOwner == 0 &&
        firewallOwner == 0
    );
}


bool Cell::isServerPortOf(int p) const { return serverPortOwner == p; }


bool Cell::isFirewallOf(int p) const { return firewallOwner == p; }


Link *Cell::getLink() const { return link; }


void Cell::setLink(Link *l) { link = l; }


void Cell::setServerPort(int owner) { serverPortOwner = owner; }


void Cell::setFirewall(int owner) { firewallOwner = owner; }

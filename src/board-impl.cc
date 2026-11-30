module board;
import <vector>;
import link;
import cell;
import position;


using namespace std;


const int PLAYER_1 = 1;
const int PLAYER_2 = 2;


Board::Board() : cells(rows, vector<Cell>(cols)) {
    for (int i = cols / 2 - 1; i <= cols / 2; i++) {
        // Place server ports for each player at the ends of the board
        cells[0][i].setServerPort(PLAYER_1);
        cells[rows - 1][i].setServerPort(PLAYER_2);
    }
}


Link *Board::linkAt(int r, int c) const { return cells[r][c].getLink(); }


Position Board::find(Link *l) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (cells[i][j].getLink() == l) return Position{i, j};
        }
    }
    return Position{-1, -1};
}


void Board::place(Link *l, int r, int c) { cells[r][c].setLink(l); }


void Board::remove(int r, int c) { cells[r][c].setLink(nullptr); }


void Board::swap(int r1, int c1, int r2, int c2) {
    Link *temp = cells[r1][c1].getLink();
    cells[r1][c1].setLink(cells[r2][c2].getLink());
    cells[r2][c2].setLink(temp);
}


bool Board::inBounds(int r, int c) const {
    return (
        0 <= r && r < rows
        && 0 <= c && c < cols
    );
}


bool Board::isServerPortOf(int r, int c, int p) const {
    return cells[r][c].isServerPortOf(p);
}


bool Board::isFirewallOf(int r, int c, int p) const {
    return cells[r][c].isFirewallOf(p);
}


void Board::placeFirewall(int r, int c, int owner) {
    cells[r][c].setFirewall(owner);
}


bool Board::isEmpty(int r, int c) const { return cells[r][c].isEmpty(); }

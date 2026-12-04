module graphicaldisplay;

import <sstream>;
import <string>;
import game;
import xwindow;
import constants;

using namespace std;

const int CELL_SIZE = 40;     // Width and height of each cell in pixels
const int BOARD_X = 230;      // Left edge of the board
const int BOARD_START_X = 10;  // Starting edge of board X
const int BOARD_Y = 80;       // Top edge of the board, below the title
const int PANEL_WIDTH = 210;  // Width of each player's summary panel
const int PANEL_HEIGHT = 140; // Height of each player's summary panel
const int PANEL_GAP = 20;     // Space between the two summary panels

// The ctor for this class, I'll make a window 800 by 360 for now ( I might change later after testing)
GraphicalDisplay::GraphicalDisplay(Game &game) : game{game}, window{570, 505} {
    window.drawString(BOARD_X + 140, 25, "RAIInet"); // draw the title
    window.fillRectangle(BOARD_X, 32, BOARD_SIZE * CELL_SIZE, 2, Xwindow::Blue); // give it a blue border
    drawLegend();
    for (int i = 0; i < BOARD_SIZE; ++i) {
        string num = to_string(i);
        window.drawString(BOARD_X + i * CELL_SIZE + 17, BOARD_Y - 5, num);
        window.drawString(BOARD_X - 9, BOARD_Y + i * CELL_SIZE + 24, num);
    }
}

void GraphicalDisplay::drawLegend() {
    const int x = 100;
    const int y = BOARD_Y + BOARD_SIZE * CELL_SIZE + 15;

    window.fillRectangle(x, y, 10, 10, Xwindow::Green);
    window.drawString(x + 16, y + 10, "Data");

    window.fillRectangle(x + 75, y, 10, 10, Xwindow::Red);
    window.drawString(x + 91, y + 10, "Virus");

    window.fillRectangle(x + 155, y, 10, 10, Xwindow::Black);
    window.drawString(x + 171, y + 10, "Unknown link");

    window.fillRectangle(x + 285, y, 10, 10, Xwindow::Blue);
    window.drawString(x + 301, y + 10, "Server port");

    window.drawString(x, y + 33, "m: Player 1 firewall");
    window.drawString(x + 240, y + 33, "w: Player 2 firewall");
}

int GraphicalDisplay::getCellColor(int viewer, char symbol) const {
    if (symbol == 'S') {
        return Xwindow::Blue;
    }

    if (symbol == 'm' || symbol == 'w') {
        return Xwindow::Orange;
    }

    if ((symbol >= 'a' && symbol <= 'h') || (symbol >= 'A' && symbol <= 'H')) {
        string link = game.linkView(viewer, symbol);

        if (!link.empty() && link[0] == 'D') {
            return Xwindow::Green;
        }
        if (!link.empty() && link[0] == 'V') {
            return Xwindow::Red;
        }
        return Xwindow::Black;
    }
    return Xwindow::White;
}

void GraphicalDisplay::showMessage(const std::string &message) {
    window.fillRectangle(10, 464, 550, 32, Xwindow::White);
    const int messageWidth = message.size() * 6;
    int x = (570 - messageWidth) / 2;
    if (x < 10) {
        x = 10;
    }
    window.drawString(x, 485, message);
}

void GraphicalDisplay::reDrawCell(int row, int col, char symbol, int color) {
    int x = BOARD_X + col * CELL_SIZE;
    int y = BOARD_Y + row * CELL_SIZE;

    // convert symbol into a string
    ostringstream label;
    label << symbol; 

    // Paint the border and clear the old colors and symbols of the square.
    window.fillRectangle(x, y, CELL_SIZE, CELL_SIZE, Xwindow::Black);
    window.fillRectangle(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, Xwindow::White);

    if (symbol == '.') {
        return;
    }

    if (symbol == 'S') {
        window.fillRectangle(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, color);
        window.drawString(x + 17, y + 25, "S");
        return;
    }

    if (symbol == 'm' || symbol == 'w') {
        // Leave an orange outline around the firewall letter. orange = fire baybee
        window.fillRectangle(x + 10, y + 10, 20, 20, color);
        window.fillRectangle(x + 12, y + 12, 16, 16, Xwindow::White);   
        window.drawString(x + 17, y + 25, label.str());
    } else {
        // Draw the server or link marker beside its letter.
        window.fillRectangle(x + 5, y + 14, 8, 12, color);
        window.drawString(x + 18, y + 25, label.str());
    }
}

void GraphicalDisplay::reDrawSummary(int player, const string &summary) {
    const int x = BOARD_START_X;
    int panelY = BOARD_Y; // If p1, then the summary starting point is right below the title

    if (player % 2 == 0) {
        panelY += PANEL_HEIGHT + PANEL_GAP; // If p2, then just shift the Y coords to start at P2 summary
    }

    // Clear this player's panel before drawing the updated text at the correct player's summary box.
    window.fillRectangle(x, panelY, PANEL_WIDTH, PANEL_HEIGHT, Xwindow::White);

    // get the new summary that was given to us and parse it
    istringstream lines{summary};
    string line;
    int textY = panelY + 15; // the starting point should be 15 pixels below summary box starting
    // draw line by line, the new summary
    while (getline(lines, line)) {

        window.drawString(x, textY, line);
        textY += 18;
    }
}

void GraphicalDisplay::notify() {
    const int viewer = game.currentPlayerId(); // get the current player
    window.fillRectangle(BOARD_X, 38, BOARD_SIZE * CELL_SIZE, 22, Xwindow::White);
    window.drawString(BOARD_X, 54, "Current player: " + to_string(viewer));

    // go cell by cell, to see if anything has changed or not
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            // get the current game cell's symbol and color
            char symbol = game.cellView(row, col);
            int color = getCellColor(viewer, symbol);
            CellDrawing &previous = previousCells[row][col]; // get the previous cell cache!

            // if any new discrepancies in the cell's contents, redraw it!
            if (symbol != previous.symbol || color != previous.color) {
                reDrawCell(row, col, symbol, color);
                previous.symbol = symbol;
                previous.color = color;
            }
        }
    }
    // go through all players (good design for 4 players design btw)
    for (int player = 1; player <= NUM_PLAYERS; ++player) {
        // get the player's new summary
        string summary = game.playerView(viewer, player);
        string &previous = previousSummaries[player - 1]; // get the old summary as well

        // if there is 0 match, redraw the updated summary to the board!
        if (summary != previous) {
            reDrawSummary(player, summary);
            previous = summary; // new summary to be stored
        }
    }
}

module graphicaldisplay;

import game;


GraphicalDisplay::GraphicalDisplay(Game &game) : game{game}, window{800, 360} {}

void GraphicalDisplay::notify() {
    const int viewer = game.currentPlayerId;
    const int cellSize = 40;
    const int boardX = 200;
    const int boardY = 20;
}

int GraphicalCell::getCellColor(int viewer, char symbol) const {
    if (symbol == 'S' || symbol == 'm' || symbol == 'w') {
        return Xwindow::Blue;
    }
}
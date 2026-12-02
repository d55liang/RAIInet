export module graphicaldisplay;

import <string>;
import game;
import observer;
import xwindow;

export class GraphicalDisplay : public Observer {
        struct CellDrawing {
            char symbol = '\0';
            int color = -1;
        };

        Game &game;
        Xwindow window;

        CellDrawing previousCells[8][8]{};
        std::string previousSummaries[2];

        void reDrawCell(int row, int col, char symbol, int color);
        void reDrawSummary(int player, const std::string &summary);
        int getCellColor(int viewer, char symbol) const;

    public:
        explicit GraphicalDisplay(Game &game);
        void notify() override; // Override notify for command "board"
};


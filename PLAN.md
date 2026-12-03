# RAIInet Plan

| Date | Aarav | Daniel | Rena |
|------|-------|--------|------|
| Nov. 26–27 | **All:** finalize the UML and plan, and submit both by 5 p.m. Nov. 27 | | |
| Nov. 28 | The Makefile and a test run of the graphics demo. Then `main` with `-link1`, `-link2` and `-graphics`, and a TextDisplay. | Game's public interface as stubs. Then Board, Cell, Position, and Game setup (placing links, server ports, turn state) | Link, LinkType, Player, and LinkFactory from a placement file or in random order |
| Nov. 29 | CommandInterpreter: `move`, `board`, `quit`, `sequence`; InvalidCommand and misspelled commands; `-ability` options | Moves, battles, downloads, server ports, board exits, turn changes, win check; per-player views; Subject and Observer | Ability base class and AbilityFactory; Link Boost, Scan, Polarize |
| Nov. 30 | `abilities` and `ability <n>` commands | Game operations the abilities use (download, reveal, firewall trigger, extra move, swap) | Firewall, Download, Upgrade |
| Dec. 1 | GraphicalDisplay, redrawing only the changed cells | Work on edge cases: battles on a firewall, boosted links leaving the board, ties, Extension's second move | Extension, Exchange; a test file for every card |
| Dec. 2 | Bug fixes; graphics polish | Bug fixes; full test pass of the rules | valgrind leak check; confirm memory is managed only by smart pointers and containers, for bonus|
| Dec. 3 | **All:** `design.pdf`, `uml-final.pdf`, including final answers to design and resilience questions | | |
| Dec. 4 | **All:** no new code, make sure build is clean, and submit before 5 p.m. | | |

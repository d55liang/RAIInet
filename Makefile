# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            deletes all compiled dependencies and executables

# Target executable
TARGET = raiinet

# Add the remaining game source files before main.cc
SRC = graphicsdemo/window.cc graphicsdemo/window-impl.cc \
      src/observer.cc src/subject.cc src/subject-impl.cc \
      src/position.cc src/direction.cc src/invalidcommand.cc src/invalidcommand-impl.cc \
      src/link.cc src/link-impl.cc src/gameoperations.cc \
      src/cell.cc src/cell-impl.cc \
      src/board.cc src/board-impl.cc \
      src/ability.cc src/ability-impl.cc \
      src/player.cc src/player-impl.cc \
      src/game.cc src/game-impl.cc \
      src/abilities.cc src/abilities-impl.cc \
      src/abilityfactory.cc src/abilityfactory-impl.cc \
      src/linkfactory.cc src/linkfactory-impl.cc \
      src/textdisplay.cc src/textdisplay-impl.cc \
      src/CommandInterpreter.cc src/CommandInterpreter-impl.cc \
      src/graphicaldisplay.cc src/graphicaldisplay-impl.cc src/main.cc 

# Dependencies / Modules
MODULES = iostream cstdlib ctime string fstream memory sstream stdexcept vector utility algorithm

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -Wall -std=c++20 -fmodules-ts
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR) # Dependencies for TARGET: SRC and MODULEDIR
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@ -lX11

$(MODULEDIR): # To create MODULEDIR: compile all modules listed in MODULES
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

demo: $(MODULEDIR)
	@$(COMP) $(COMPFLAGS) graphicsdemo/window.cc graphicsdemo/window-impl.cc graphicsdemo/graphicsdemo.cc -o graphicsdemo/demo -lX11

clean:
	@rm -rf $(TARGET) $(MODULEDIR) 
	
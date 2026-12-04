# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            removes all compiled dependencies and executables

# Target executable
TARGET = raiinet

# Add the remaining game source files before main.cc
SRC = window.cc window-impl.cc constants.cc \
      observer.cc subject.cc subject-impl.cc \
      position.cc direction.cc invalidcommand.cc invalidcommand-impl.cc \
      link.cc link-impl.cc gameoperations.cc \
      cell.cc cell-impl.cc \
      board.cc board-impl.cc \
      ability.cc ability-impl.cc \
      player.cc player-impl.cc \
      game.cc game-impl.cc \
      abilities.cc abilities-impl.cc \
      abilityfactory.cc abilityfactory-impl.cc \
      linkfactory.cc linkfactory-impl.cc \
      textdisplay.cc textdisplay-impl.cc \
      graphicaldisplay.cc graphicaldisplay-impl.cc \
      CommandInterpreter.cc CommandInterpreter-impl.cc \
      main.cc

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

clean:
	@rm -rf $(TARGET) $(MODULEDIR) 
	
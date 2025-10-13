#include "Engine.h"

int main(int argc, char** argv) {
    Engine game(800, 600, 60);

    if (!game.initGraphics()) return -1;
    game.setDisplayMode(false);
    game.setInputDevices(true, true);
    game.setFPS(60);

    game.runGameLoop();
    return 0;
}

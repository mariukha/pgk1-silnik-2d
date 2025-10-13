#ifndef ENGINE_H
#define ENGINE_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <string>

class Engine {
private:
    ALLEGRO_DISPLAY* display;
    ALLEGRO_EVENT_QUEUE* eventQueue;
    ALLEGRO_TIMER* timer;

    int width, height;
    int fps;

    bool running;
    bool fullscreen;
    bool mouseEnabled, keyboardEnabled;

public:
    Engine(int w = 800, int h = 600, int framesPerSecond = 60);
    ~Engine();

    bool initGraphics();
    void setDisplayMode(bool fullscreen = false);
    void setFPS(int framesPerSecond);
    void setInputDevices(bool mouse = true, bool keyboard = true);

    void runGameLoop();
    void clearScreen(int r = 0, int g = 0, int b = 0);
    void logError(const std::string& message);

    bool isRunning() const { return running; }
};

#endif

#include "Engine.h"
#include <iostream>
#include <fstream>

Engine::Engine(int w, int h, int framesPerSecond)
    : display(nullptr),
      eventQueue(nullptr),
      timer(nullptr),
      width(w),
      height(h),
      fps(framesPerSecond),
      running(false),
      fullscreen(false),
      mouseEnabled(false),
      keyboardEnabled(false) {}

Engine::~Engine() {
    if (timer) {
        al_stop_timer(timer);
        al_destroy_timer(timer);
        timer = nullptr;
    }
    if (eventQueue) {
        al_destroy_event_queue(eventQueue);
        eventQueue = nullptr;
    }
    if (display) {
        al_destroy_display(display);
        display = nullptr;
    }

    if (mouseEnabled && al_is_mouse_installed()) {
        al_uninstall_mouse();
    }
    if (keyboardEnabled && al_is_keyboard_installed()) {
        al_uninstall_keyboard();
    }

    al_shutdown_primitives_addon();
    al_uninstall_system();
}

bool Engine::initGraphics() {
    if (!al_init()) {
        logError("Failed to initialize Allegro system");
        return false;
    }
    if (!al_init_primitives_addon()) {
        logError("Failed to initialize Allegro primitives addon");
        return false;
    }

    al_set_new_display_flags(0);
    display = al_create_display(width, height);
    if (!display) {
        logError("Failed to create display");
        return false;
    }

    return true;
}

void Engine::setDisplayMode(bool fullscreenOn) {
    fullscreen = fullscreenOn;

    int flags = fullscreen ? ALLEGRO_FULLSCREEN_WINDOW : 0;
    al_set_new_display_flags(flags);

    if (display) {
        al_destroy_display(display);
        display = nullptr;
    }
    display = al_create_display(width, height);
    if (!display) {
        logError("Failed to create display with requested mode");
        return;
    }
    if (eventQueue) {
        al_register_event_source(eventQueue, al_get_display_event_source(display));
    }
}

void Engine::setFPS(int framesPerSecond) {
    if (framesPerSecond<=0) {
        logError("FPS must be > 0");
        return;
    }
    fps = framesPerSecond;

    if (timer) {
        al_stop_timer(timer);
        al_destroy_timer(timer);
        timer = nullptr;
    }
    timer = al_create_timer(1.0/fps);
    if (!timer) {
        logError("Failed to create timer");
        return;
    }
    if (eventQueue) {
        al_register_event_source(eventQueue, al_get_timer_event_source(timer));
    }
}

void Engine::setInputDevices(bool mouse, bool keyboard) {
    mouseEnabled=mouse;
    keyboardEnabled=keyboard;

    if (mouse && !al_is_mouse_installed()) {
        if (!al_install_mouse()) {
            logError("Failed to install mouse");
        }
    }
    if (keyboard && !al_is_keyboard_installed()) {
        if (!al_install_keyboard()) {
            logError("Failed to install keyboard");
        }
    }

    if (eventQueue) {
        al_destroy_event_queue(eventQueue);
        eventQueue = nullptr;
    }
    eventQueue = al_create_event_queue();
    if (!eventQueue) {
        logError("Failed to create event queue");
        return;
    }

    if (display) {
        al_register_event_source(eventQueue, al_get_display_event_source(display));
    }
    if (mouse && al_is_mouse_installed()) {
        al_register_event_source(eventQueue, al_get_mouse_event_source());
    }
    if (keyboard && al_is_keyboard_installed()) {
        al_register_event_source(eventQueue, al_get_keyboard_event_source());
    }

    if (timer) {
        al_register_event_source(eventQueue, al_get_timer_event_source(timer));
    }
}


void Engine::runGameLoop() {
    if (!display || !eventQueue) {
        logError("Display or event queue is not initialized");
        return;
    }

    if (!timer) {
        timer = al_create_timer(1.0/fps);
        if (!timer) {
            logError("Failed to create timer");
            return;
        }
        al_register_event_source(eventQueue, al_get_timer_event_source(timer));
    }

    al_start_timer(timer);
    running = true;

    bool redraw = false;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(eventQueue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (keyboardEnabled && event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                running = false;
            }
        } else if (mouseEnabled && event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            std::cout << "Mouse at: " << event.mouse.x << ", " << event.mouse.y << std::endl;
        } else if (event.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(eventQueue)) {
            clearScreen(0, 0, 0);
            al_flip_display();
            redraw = false;
        }
    }
}

void Engine::clearScreen(int r, int g, int b) {
    if (display) {
        al_clear_to_color(al_map_rgb(r, g, b));
    }
}


void Engine::logError(const std::string& message) {
    std::cerr << "ERROR: " << message << std::endl;
    std::ofstream ofs("error.log", std::ios::app);
    if (ofs) ofs << message << std::endl;
}

#include "sgg/graphics.h"
#include "GameState.h"
#include "Paddle.h"
#include <iostream>
#include <stdexcept>
#include "ball.h"

GameState gameState;

void updateGame(float dt) {

    // ελεγχος για παυση παιχνιδιου
    static bool pausePressed = false;
    if (graphics::getKeyState(graphics::SCANCODE_P)) {
        if (!pausePressed) {
            gameState.togglePause(); // εναλλαγη παύσης
            pausePressed = true;
        }
    }
    else {
        pausePressed = false; // επαναφορα οταν αφεθει το πληκτρο
    }

    // κινηση ρακετων μονο οταν το παιχνιδι δεν ειναι σε παυση
    if (!gameState.isPaused()) {
        if (graphics::getKeyState(graphics::SCANCODE_W)) {      // ΡΑΚΕΤΑ 1 ΠΑΝΩ
            gameState.getPaddle1()->moveUp(dt);
        }
        if (graphics::getKeyState(graphics::SCANCODE_S)) {      // ΡΑΚΕΤΑ 1 ΚΑΤΩ
            gameState.getPaddle1()->moveDown(dt);
        }
        if (graphics::getKeyState(graphics::SCANCODE_UP)) {     // ΡΑΚΕΤΑ 2 ΠΑΝΩ
            gameState.getPaddle2()->moveUp(dt);
        }
        if (graphics::getKeyState(graphics::SCANCODE_DOWN)) {   // ΡΑΚΕΤΑ 2 ΚΑΤΩ
            gameState.getPaddle2()->moveDown(dt);
        }
    }

    // ενημερωση καταστασης παιχνιδιου (μια φορα ανα frame)
    gameState.update(dt);
}

void drawGame() {
    gameState.draw();
}

int main() {
    try {
        graphics::createWindow(800, 600, "Pong Game");
        graphics::setCanvasSize(800, 600);
        graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

        gameState.showMenu(true, true);  // ενεργοποιηση μενου 
        // δημιουργια ρακετων και μπαλας 
        gameState.addObject(new Paddle(&gameState, 50, 250, 20, 100, 1, "assets/paddle_left.png"));
        gameState.addObject(new Paddle(&gameState, 730, 250, 20, 100, 1, "assets/paddle_right.png"));
        gameState.addObject(new Ball(&gameState, 4, 3, 10, 0.5f));

        graphics::setUpdateFunction(updateGame);
        graphics::setDrawFunction(drawGame);
        graphics::startMessageLoop();
    }
    catch (const std::exception& e) {
        std::cerr << "An exception occurred: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}

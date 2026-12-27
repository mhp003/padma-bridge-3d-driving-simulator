#include "Renderer.h"

#include <GL/glut.h>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <set>

namespace {
Simulation game;
int windowWidth = 1280, windowHeight = 720;
std::set<unsigned char> keys;
std::set<int> specialKeys;
std::chrono::steady_clock::time_point previous = std::chrono::steady_clock::now();
bool fullscreen = false;
int mouseX = -1, mouseY = -1;

void syncControls() {
    game.controls.accelerate = keys.count('w') || keys.count('W') ||
        specialKeys.count(GLUT_KEY_UP);
    game.controls.brake = keys.count('s') || keys.count('S') ||
        specialKeys.count(GLUT_KEY_DOWN);
    game.controls.left = keys.count('a') || keys.count('A') ||
        specialKeys.count(GLUT_KEY_LEFT);
    game.controls.right = keys.count('d') || keys.count('D') ||
        specialKeys.count(GLUT_KEY_RIGHT);
    game.controls.handbrake = keys.count(' ');
}

void display() {
    if (game.screen == Screen::Menu) {
        glClearColor(.03f, .08f, .1f, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        drawMenu(game, windowWidth, windowHeight);
    } else {
        renderScene(game, windowWidth, windowHeight);
        renderHUD(game, windowWidth, windowHeight);
    }
    glutSwapBuffers();
}

void timer(int) {
    const auto now = std::chrono::steady_clock::now();
    float dt = std::chrono::duration<float>(now - previous).count();
    previous = now;
    syncControls();
    game.update(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void resetGame() {
    game.start(game.demonstration);
}

void keyboardDown(unsigned char key, int, int) {
    const bool alreadyDown = keys.count(key) != 0;
    keys.insert(key);
    if (alreadyDown) return;
    switch (key) {
        case 27:
            if (game.screen == Screen::Menu) std::exit(0);
            if (game.screen == Screen::Driving) game.screen = Screen::Menu;
            else game.screen = Screen::Menu;
            keys.clear(); specialKeys.clear(); break;
        case '1': if (game.screen == Screen::Menu) game.start(false); break;
        case '2': if (game.screen == Screen::Menu) game.start(false); break;
        case '3': if (game.screen == Screen::Menu) game.start(true); break;
        case '4': if (game.screen == Screen::Menu) game.selectedColor = (game.selectedColor + 1) % 6; break;
        case '5': game.showHelp = !game.showHelp; break;
        case 'i': case 'I':
            if (game.screen == Screen::Driving) { game.engineOn = !game.engineOn; game.message = game.engineOn ? "Engine started" : "Engine stopped"; game.notificationTime = 2; }
            break;
        case 'e': case 'E': game.payToll(); break;
        case 'c': case 'C': game.cameraMode = (game.cameraMode + 1) % 6; break;
        case 'v': case 'V': game.cameraBack = !game.cameraBack; break;
        case 'l': case 'L': game.headlights = !game.headlights; break;
        case 'q': case 'Q': game.indicatorLeft = !game.indicatorLeft; if (game.indicatorLeft) game.indicatorRight = false; break;
        case 'f': case 'F': game.indicatorRight = !game.indicatorRight; if (game.indicatorRight) game.indicatorLeft = false; break;
        case 'b': case 'B': game.hazards = !game.hazards; break;
        case 'h': case 'H': game.soundHorn = true; game.message = "Horn"; game.notificationTime = .5f; break;
        case 'p': case 'P':
            if (game.screen == Screen::Driving) game.screen = Screen::Paused;
            else if (game.screen == Screen::Paused) game.screen = Screen::Driving;
            break;
        case 'r': case 'R':
            if (game.screen == Screen::Driving || game.screen == Screen::Disabled) resetGame();
            break;
        case 'm': case 'M': game.minimap = !game.minimap; break;
        case 'n': case 'N': game.nightMode = true; game.headlights = true; break;
        case 'j': case 'J': game.nightMode = false; break;
        case 'k': case 'K':
            game.rainEnabled = !game.rainEnabled; game.weather = game.rainEnabled ? Weather::Rain : Weather::Clear;
            game.message = game.rainEnabled ? "Rain started - grip reduced" : "Rain stopped"; game.notificationTime = 2; break;
        case 'g': case 'G':
            game.weather = game.weather == Weather::Fog ? Weather::Clear : Weather::Fog; break;
        case 't': case 'T': game.trafficEnabled = !game.trafficEnabled; break;
        case ' ': break;
        default: break;
    }
    glutPostRedisplay();
}

void keyboardUp(unsigned char key, int, int) {
    keys.erase(key);
    if (key == 'h' || key == 'H') game.soundHorn = false;
}

void specialDown(int key, int, int) {
    const bool alreadyDown = specialKeys.count(key) != 0;
    specialKeys.insert(key);
    if (alreadyDown) return;
    if (key == GLUT_KEY_F1) game.showHelp = !game.showHelp;
    if (key == GLUT_KEY_F2) game.demonstration = !game.demonstration;
    if (key == GLUT_KEY_F3) game.debug = !game.debug;
    if (key == GLUT_KEY_F11) {
        fullscreen = !fullscreen;
        if (fullscreen) glutFullScreen();
        else { glutReshapeWindow(1280, 720); glutPositionWindow(50, 40); }
    }
    glutPostRedisplay();
}
void specialUp(int key, int, int) { specialKeys.erase(key); }

void reshape(int w, int h) { windowWidth = w; windowHeight = h > 0 ? h : 1; glViewport(0, 0, w, h); }

void mouseClick(int button, int state, int x, int y) {
    if (button == 3 && state == GLUT_DOWN) { game.cameraZoom = std::max(.55f, game.cameraZoom - .08f); return; }
    if (button == 4 && state == GLUT_DOWN) { game.cameraZoom = std::min(1.7f, game.cameraZoom + .08f); return; }
    if (state != GLUT_DOWN) return;
    if (game.screen == Screen::Menu && button == GLUT_LEFT_BUTTON) {
        const int bottomY = windowHeight - y;
        const int top = windowHeight / 2 + 40;
        const int left = windowWidth / 2 - 130;
        if (x >= left && x <= left + 260) {
            for (int i = 0; i < 5; ++i) {
                if (bottomY >= top - i * 55 - 34 && bottomY <= top - i * 55 + 8) {
                    if (i == 0) game.start(false);
                    if (i == 1) game.start(false);
                    if (i == 2) game.start(true);
                    if (i == 3) game.selectedColor = (game.selectedColor + 1) % 6;
                    if (i == 4) game.showHelp = !game.showHelp;
                    break;
                }
            }
        }
    }
    mouseX = x; mouseY = y;
}
void mouseMotion(int x, int y) {
    if (mouseX >= 0 && game.screen != Screen::Menu) {
        game.cameraYaw += (x - mouseX) * .008f;
    }
    mouseX = x; mouseY = y;
}
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(40, 40);
    glutCreateWindow("Padma Bridge 3D Driving Simulator");
    initializeOpenGL();
    game.start(true);
    game.screen = Screen::Menu;
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialDown);
    glutSpecialUpFunc(specialUp);
    glutMouseFunc(mouseClick);
    glutMotionFunc(mouseMotion);
    glutPassiveMotionFunc(mouseMotion);
    glutTimerFunc(16, timer, 0);
    std::cout << "Padma Bridge 3D Driving Simulator started.\n"
              << "OpenGL fixed-function renderer; use menu or keyboard controls.\n";
    glutMainLoop();
    return 0;
}

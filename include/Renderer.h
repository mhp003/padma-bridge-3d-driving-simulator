#pragma once
#include "Simulation.h"

void initializeOpenGL();
void renderScene(const Simulation& game, int width, int height);
void renderHUD(const Simulation& game, int width, int height);
void drawMenu(const Simulation& game, int width, int height);
void drawWorld(const Simulation& game);

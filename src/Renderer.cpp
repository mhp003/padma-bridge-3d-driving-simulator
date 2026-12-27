#include "Renderer.h"

#include <GL/glut.h>
#include <GL/glu.h>
#include <cmath>
#include <string>

namespace {
constexpr float PI = 3.14159265358979323846f;

void color(float r, float g, float b) { glColor3f(r, g, b); }
void box(float x, float y, float z, float sx, float sy, float sz,
         float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    color(r, g, b);
    glutSolidCube(1.0);
    glPopMatrix();
}
void text(float x, float y, const std::string& value, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (unsigned char c : value) glutBitmapCharacter(font, c);
}
void drawCarModel(float x, float y, float z, float heading, float r, float g, float b,
                  float wheelAngle, bool player, bool brake) {
    glPushMatrix();
    glTranslatef(x, y + 0.55f, z);
    glRotatef(heading * 57.2958f, 0.0f, 1.0f, 0.0f);
    // Hierarchical primitive modeling: body, cabin, wheels, and lights share the car transform.
    box(0, 0.25f, 0, 2.0f, 0.55f, 4.0f, r, g, b);
    box(0, 0.72f, -0.15f, 1.55f, 0.72f, 1.9f, r * 0.78f, g * 0.78f, b * 0.78f);
    box(0, 0.73f, 0.25f, 1.48f, 0.48f, 0.07f, 0.19f, 0.36f, 0.47f);
    box(-0.77f, 0.68f, -0.1f, 0.04f, 0.42f, 1.15f, 0.24f, 0.46f, 0.55f);
    box(0.77f, 0.68f, -0.1f, 0.04f, 0.42f, 1.15f, 0.24f, 0.46f, 0.55f);
    for (int side : {-1, 1}) for (int axle : {-1, 1}) {
        glPushMatrix();
        glTranslatef(side * 0.98f, -0.05f, axle * 1.25f);
        glRotatef(wheelAngle, 1, 0, 0);
        glRotatef(90.0f, 0, 1, 0);
        color(0.06f, 0.06f, 0.065f);
        glutSolidTorus(0.105, 0.24, 8, 12);
        color(0.65f, 0.68f, 0.7f);
        glutSolidTorus(0.045, 0.13, 6, 10);
        glPopMatrix();
    }
    box(-0.62f, 0.36f, 1.99f, 0.38f, 0.16f, 0.04f, brake ? 1.0f : 0.9f, 0.92f, 0.68f);
    box(0.62f, 0.36f, 1.99f, 0.38f, 0.16f, 0.04f, brake ? 1.0f : 0.9f, 0.92f, 0.68f);
    box(-0.66f, 0.43f, -2.01f, 0.35f, 0.18f, 0.04f, brake ? 1.0f : 0.55f, 0.04f, 0.025f);
    box(0.66f, 0.43f, -2.01f, 0.35f, 0.18f, 0.04f, brake ? 1.0f : 0.55f, 0.04f, 0.025f);
    if (player) {
        box(0.35f, 0.51f, -0.55f, 0.24f, 0.52f, 0.35f, 0.1f, 0.12f, 0.14f);
        glPushMatrix();
        glTranslatef(0.48f, 0.51f, 0.15f);
        glRotatef(90, 1, 0, 0);
        color(0.08f, 0.08f, 0.08f);
        glutSolidTorus(0.025, 0.16, 8, 14);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawLamp(float x, float z, float y) {
    color(0.3f, 0.31f, 0.32f);
    glBegin(GL_QUADS);
    glVertex3f(x - .08f, y, z); glVertex3f(x + .08f, y, z);
    glVertex3f(x + .08f, y + 7, z); glVertex3f(x - .08f, y + 7, z);
    glVertex3f(x, y + 7, z - .08f); glVertex3f(x + 2.0f, y + 7, z - .08f);
    glVertex3f(x + 2.0f, y + 7, z + .08f); glVertex3f(x, y + 7, z + .08f);
    glEnd();
    glPushMatrix();
    glTranslatef(x + 1.8f, y + 6.85f, z);
    color(1.0f, 0.86f, 0.55f);
    glutSolidSphere(.18, 8, 8);
    glPopMatrix();
}

void drawBoat(float x, float y, float z, float phase, bool night) {
    glPushMatrix();
    glTranslatef(x, y + std::sin(phase) * .22f, z);
    color(.34f, .16f, .06f);
    glBegin(GL_TRIANGLES);
    glVertex3f(-2, 0, -5); glVertex3f(2, 0, -5); glVertex3f(0, .35f, 5);
    glEnd();
    box(0, .35f, -0.5f, 2.8f, .6f, 3.5f, .68f, .32f, .12f);
    box(0, .9f, -1.0f, 1.5f, .75f, 1.65f, .83f, .78f, .62f);
    if (night) {
        glPointSize(5);
        glBegin(GL_POINTS); color(1.0f, .8f, .15f); glVertex3f(0, 1.4f, 0); glEnd();
    }
    glPopMatrix();
}

void drawWorldInternal(const Simulation& g) {
    const float center = g.car.z;
    const bool bridge = center > 210.0f && center < g.destinationZ - 100.0f;
    const float ground = g.car.y;
    // Sky and lighting palette interpolate from day toward night without external assets.
    const float nightBlend = g.nightMode ? 0.78f :
        ((g.dayTime < 6.0f || g.dayTime > 19.0f) ? .65f : 0.0f);
    glClearColor(.47f * (1 - nightBlend) + .025f * nightBlend,
                 .72f * (1 - nightBlend) + .045f * nightBlend,
                 .93f * (1 - nightBlend) + .12f * nightBlend, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    const GLfloat ambient[] = {.25f, .25f, .28f, 1};
    const GLfloat diffuse[] = {1 - nightBlend * .72f, 1 - nightBlend * .7f, 1 - nightBlend * .55f, 1};
    const GLfloat lightPos[] = {-40, 100, -20, 0};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    if (g.weather == Weather::Fog) {
        glEnable(GL_FOG);
        const GLfloat fogColor[] = {.68f, .72f, .73f, 1};
        glFogfv(GL_FOG_COLOR, fogColor);
        glFogi(GL_FOG_MODE, GL_LINEAR);
        glFogf(GL_FOG_START, 45.0f);
        glFogf(GL_FOG_END, 170.0f);
    } else glDisable(GL_FOG);

    const float lookX = g.car.x + std::sin(g.car.heading) * 24.0f;
    const float lookZ = center + std::cos(g.car.heading) * 24.0f;
    float eyeX = g.car.x - std::sin(g.car.heading) * (g.cameraMode == 3 ? 0 : 11 * g.cameraZoom);
    float eyeY = g.car.y + (g.cameraMode == 3 ? 27 : 5.6f);
    float eyeZ = center - std::cos(g.car.heading) * (g.cameraMode == 3 ? 0 : 11 * g.cameraZoom);
    if (g.cameraMode == 1) { eyeX = g.car.x + .45f; eyeY = g.car.y + 1.25f; eyeZ = center + .4f; }
    if (g.cameraMode == 2) { eyeX = g.car.x; eyeY = g.car.y + 1.65f; eyeZ = center + 2.0f; }
    if (g.cameraMode == 4) {
        const float angle = g.cameraYaw + g.elapsed * .12f;
        eyeX = g.car.x + std::sin(angle) * 22.0f;
        eyeY = g.car.y + 9.0f;
        eyeZ = center - std::cos(angle) * 22.0f;
    }
    if (g.cameraMode == 5) {
        eyeX = g.car.x + g.cameraYaw * 0.08f;
        eyeY = g.car.y + 14.0f;
        eyeZ = center - 16.0f * g.cameraZoom;
    }
    if (g.cameraBack) {
        eyeZ = center + 12.0f;
        gluLookAt(eyeX, eyeY, eyeZ, g.car.x, g.car.y + 1.0f, center - 18.0f, 0, 1, 0);
    } else {
        gluLookAt(eyeX, eyeY, eyeZ, lookX, g.car.y + 1.0f, lookZ, 0, 1, 0);
    }

    // The broad river and green banks establish the bridge scale; ground planes are procedurally colored.
    box(0, -19.0f, center + 80.0f, 340.0f, 1.2f, 430.0f, .04f, .35f, .42f);
    box(0, -20.0f, center + 290.0f, 900.0f, 1.0f, 60.0f, .17f, .4f, .14f);
    box(-120, -19.5f, center + 105.0f, 100.0f, 1.0f, 130.0f, .15f, .39f, .16f);
    box(120, -19.5f, center + 105.0f, 100.0f, 1.0f, 130.0f, .15f, .39f, .16f);
    // Road + opposing carriageway; repeated marks are translated relative to the moving player.
    box(0, ground - .25f, center + 55.0f, 22.0f, .5f, 300.0f, .16f, .17f, .18f);
    box(0, ground - .02f, center + 55.0f, .38f, .12f, 300.0f, .78f, .73f, .55f);
    for (int i = -10; i <= 21; ++i) {
        const float z = center + i * 9.0f;
        box(-7.35f, ground + .02f, z, .13f, .035f, 4.8f, .9f, .9f, .87f);
        box(-2.0f, ground + .02f, z, .13f, .035f, 4.8f, .88f, .88f, .85f);
        box(2.0f, ground + .02f, z, .13f, .035f, 4.8f, .88f, .88f, .85f);
        box(7.35f, ground + .02f, z, .13f, .035f, 4.8f, .9f, .9f, .87f);
        if (i % 2 == 0) {
            drawLamp(-10.2f, z, ground);
            drawLamp(8.7f, z, ground);
        }
    }
    box(0, ground + .18f, center + 55, .55f, .36f, 300, .62f, .61f, .57f);

    // Toll canopy and four independently represented booth lanes.
    if (center < 235 && center > 65) {
        box(0, ground + 5.0f, 142.0f, 23.0f, .5f, 15.0f, .72f, .68f, .52f);
        for (int i = 0; i < 4; ++i) {
            const float x = -8.0f + i * 5.2f;
            box(x, ground + 2.1f, 142.0f, 4.0f, 3.4f, 5.0f, .82f, .8f, .68f);
            box(x, ground + 4.25f, 142.0f, 4.2f, .18f, 5.2f, .2f, .32f, .35f);
            color((g.tollPaidForRun && i == 0) ? .1f : .85f,
                  (g.tollPaidForRun && i == 0) ? .9f : .08f, .05f);
            glPushMatrix();
            glTranslatef(x, ground + 4.7f, 146);
            glutSolidSphere(.22, 8, 8);
            glPopMatrix();
        }
        // Boom barrier: rotation around the hinge is the core animated toll gate.
        glPushMatrix();
        glTranslatef(-8.0f, ground + 1.5f, kBarrierZ);
        glRotatef(-g.barrierAngle, 0, 0, 1);
        box(1.7f, 0, 0, 3.4f, .12f, .16f, .88f, .08f, .06f);
        glPopMatrix();
        text(0, 0, "");
    }

    if (bridge) {
        // Bridge piers, lower rail deck, and repeated triangular trusses use fixed world spacing.
        box(0, ground - 3.3f, center + 55, 17.0f, .7f, 300, .25f, .27f, .28f);
        for (int i = -5; i <= 18; ++i) {
            const float z = center + i * 14.0f;
            box(-9.0f, ground - 10.0f, z, 2.6f, 20.0f, 2.0f, .65f, .66f, .63f);
            box(9.0f, ground - 10.0f, z, 2.6f, 20.0f, 2.0f, .65f, .66f, .63f);
            box(0, ground - 3.0f, z, 4.4f, .35f, 10.5f, .3f, .31f, .32f);
            for (int side : {-1, 1}) {
                const float x = side * 8.2f;
                box(x, ground + 2.0f, z, .25f, 4.0f, .3f, .68f, .69f, .67f);
                box(x, ground + 4.0f, z, .18f, .18f, 14.0f, .68f, .69f, .67f);
                box(side * 8.2f, ground + 7.0f, z, .22f, 14.0f, .24f, .38f, .4f, .42f);
                box(0, ground + 9.0f, z, 16.5f, .25f, .24f, .42f, .43f, .45f);
                box(side * 4.0f, ground + 4.4f, z, .22f, 9.0f, .23f, .42f, .43f, .45f);
                box(side * 6.1f, ground + 4.4f, z + 7.0f, .22f, 9.0f, .23f, .42f, .43f, .45f);
            }
        }
        // Railway rails and sleepers run beneath the road deck, visible in cinematic/free views.
        box(-1.0f, ground - 2.72f, center + 55, .12f, .12f, 300, .45f, .42f, .35f);
        box(1.0f, ground - 2.72f, center + 55, .12f, .12f, 300, .45f, .42f, .35f);
        for (int i = -15; i < 30; ++i)
            box(0, ground - 2.8f, center + i * 6.5f, 3.4f, .12f, .35f, .38f, .24f, .12f);
        // Green/red train with connected coaches and rotating wheel primitives.
        const float trainZ = center + std::fmod(g.elapsed * 18.0f, 280.0f) - 70.0f;
        for (int coach = 0; coach < 5; ++coach) {
            const float z = trainZ - coach * 9.0f;
            box(0, ground - 1.45f, z, 2.8f, 2.1f, 8.2f,
                coach == 0 ? .68f : .08f, coach == 0 ? .08f : .42f, .06f);
            box(0, ground - .75f, z, 2.6f, .16f, 8.0f, .85f, .75f, .11f);
            for (int side : {-1, 1})
                for (int w : {-1, 1}) {
                    glPushMatrix();
                    glTranslatef(side * 1.35f, ground - 2.55f, z + w * 2.8f);
                    color(.08f, .08f, .08f);
                    glutSolidTorus(.14, .25, 7, 10);
                    glPopMatrix();
                }
        }
    } else {
        // Approaching rural Bangladesh scenery: fields, houses, roadside trees and flags.
        for (int i = -3; i <= 10; ++i) {
            const float z = center + i * 25.0f;
            for (int side : {-1, 1}) {
                const float x = side * (18.0f + (i % 3) * 2.0f);
                glPushMatrix();
                glTranslatef(x, ground + 2.0f, z);
                color(.26f, .43f, .18f);
                glutSolidSphere(2.0, 8, 6);
                box(0, -1.8f, 0, .55f, 4.0f, .55f, .32f, .2f, .1f);
                glPopMatrix();
                if (i % 3 == 0)
                    box(side * 24.0f, ground + 1.8f, z, 6.0f, 3.5f, 5.0f,
                        .66f, .48f, .31f);
            }
        }
    }

    // Animated river traffic and distant boat silhouettes.
    drawBoat(-36.0f + std::sin(g.elapsed * .12f) * 16.0f, -18.1f,
             center + 72.0f + std::fmod(g.elapsed * 2.0f, 190.0f), g.elapsed, nightBlend > .3f);
    drawBoat(48.0f - std::sin(g.elapsed * .08f) * 12.0f, -18.1f,
             center + 130.0f - std::fmod(g.elapsed * 1.2f, 180.0f), g.elapsed * 1.4f, nightBlend > .3f);

    if (g.trafficEnabled) {
        for (const auto& v : g.traffic) {
            if (std::abs(v.z - center) > 160) continue;
            drawCarModel(v.x, g.roadHeight(v.z), v.z, 0, v.r, v.g, v.b, 0, false, false);
        }
    }
    const float bodyColor[6][3] = {{.8f,.06f,.04f},{.04f,.16f,.72f},{.86f,.86f,.82f},
        {.06f,.07f,.08f},{.5f,.52f,.54f},{.05f,.38f,.12f}};
    drawCarModel(g.car.x, g.car.y, g.car.z, g.car.heading, bodyColor[g.selectedColor][0],
                 bodyColor[g.selectedColor][1], bodyColor[g.selectedColor][2],
                 g.car.wheelAngle, true, g.controls.brake);

    if (g.rainEnabled || g.weather == Weather::Rain) {
        glDisable(GL_LIGHTING);
        glColor4f(.7f, .8f, 1.0f, .55f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_LINES);
        for (int i = 0; i < 100; ++i) {
            const float x = g.car.x + std::fmod(i * 7.13f + g.elapsed * 9.0f, 50.0f) - 25.0f;
            const float z = center + std::fmod(i * 11.7f + g.elapsed * 16.0f, 70.0f) - 15.0f;
            glVertex3f(x, g.car.y + 15.0f, z);
            glVertex3f(x - 1.2f, g.car.y + 11.0f, z + .6f);
        }
        glEnd();
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }
    glDisable(GL_FOG);
}

void drawPanel(int x, int y, int w, int h, float alpha = .72f) {
    glColor4f(.025f, .04f, .055f, alpha);
    glBegin(GL_QUADS);
    glVertex2i(x, y); glVertex2i(x + w, y); glVertex2i(x + w, y + h); glVertex2i(x, y + h);
    glEnd();
}
}

void initializeOpenGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void drawWorld(const Simulation& game) { drawWorldInternal(game); }

void renderScene(const Simulation& game, int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(62.0, height ? static_cast<double>(width) / height : 1.0, 0.15, 900.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawWorldInternal(game);
}

void renderHUD(const Simulation& g, int width, int height) {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity(); gluOrtho2D(0, width, 0, height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();
    glEnable(GL_BLEND);
    drawPanel(16, height - 122, 275, 104);
    color(.98f, .97f, .9f);
    text(30, height - 42, "PADMA BRIDGE 3D");
    text(30, height - 66, "Balance: " + std::to_string(static_cast<int>(g.balance)) + " BDT");
    text(30, height - 89, "Health: " + std::to_string(static_cast<int>(g.car.health)) +
         "%   Fuel: " + std::to_string(static_cast<int>(g.car.fuel)) + "%");
    text(30, height - 111, "Score: " + std::to_string(g.score));

    drawPanel(width - 248, height - 118, 230, 98);
    text(width - 232, height - 42, "SPEED");
    text(width - 230, height - 83, std::to_string(static_cast<int>(g.speedKmh())) + " km/h",
         GLUT_BITMAP_HELVETICA_18);
    text(width - 230, height - 106, "RPM " + std::to_string(static_cast<int>(800 + g.speedKmh() * 32)));
    text(width / 2 - 115, height - 35,
         g.car.z < 135 ? "HIGHWAY  | LIMIT 80" : (g.car.z < 185 ? "TOLL  | LIMIT 30" : "BRIDGE | LIMIT 60"));
    std::string objective = g.car.z < 130 ? "Objective: Reach toll plaza" :
        (!g.tollPaidForRun ? "Objective: Stop and pay toll (E)" :
        (g.car.z < g.destinationZ ? "Objective: Cross Padma Bridge" : "Destination reached"));
    drawPanel(width / 2 - 160, 18, 320, 38, .68f);
    text(width / 2 - 146, 42, objective);
    if (g.minimap) {
        drawPanel(18, 22, 170, 96);
        text(29, 99, "ROUTE MAP");
        const int px = 103, baseY = 37;
        color(.68f, .7f, .66f);
        glBegin(GL_LINES); glVertex2i(px, baseY); glVertex2i(px, baseY + 58); glEnd();
        color(.9f, .72f, .16f);
        glBegin(GL_POINTS); glPointSize(8); glVertex2i(px, baseY + static_cast<int>(std::min(g.car.z / g.destinationZ, 1.0f) * 58)); glEnd();
        color(.9f, .18f, .12f); glBegin(GL_POINTS); glVertex2i(px, baseY + 7); glEnd();
        color(.18f, .9f, .45f); glBegin(GL_POINTS); glVertex2i(px, baseY + 58); glEnd();
        text(34, 30, "Toll -> Bridge -> Finish");
    }
    if (g.notificationTime > 0.0f) {
        drawPanel(width / 2 - 210, height / 2 - 20, 420, 42, .88f);
        color(1.0f, .88f, .46f);
        text(width / 2 - 195, height / 2 - 4, g.message);
    }
    if (g.atPaymentZone() && !g.tollPaidForRun) {
        drawPanel(width / 2 - 205, height / 2 + 30, 410, 140, .94f);
        color(.98f, .94f, .77f);
        text(width / 2 - 175, height / 2 + 145, "PADMA BRIDGE TOLL");
        text(width / 2 - 175, height / 2 + 115, "Vehicle Type: Private Car");
        text(width / 2 - 175, height / 2 + 89, "Illustrative gameplay toll: 750 BDT");
        text(width / 2 - 175, height / 2 + 63, "Available balance: " + std::to_string(static_cast<int>(g.balance)) + " BDT");
        text(width / 2 - 175, height / 2 + 39, "Press E to pay (stop below 1 km/h)");
    }
    if (g.showHelp) {
        drawPanel(width / 2 - 250, height / 2 - 150, 500, 300, .95f);
        color(.96f, .96f, .9f);
        text(width / 2 - 225, height / 2 + 120, "DRIVING CONTROLS");
        const char* lines[] = {"W / Up: accelerate     S / Down: brake/reverse",
            "A/D or arrows: steer     Space: handbrake",
            "I: engine  E: toll  C: camera  V: rear view",
            "L: headlights  Q/F: indicators  B: hazards",
            "K: rain  G: fog  N/J: night/day  M: minimap",
            "P: pause  R: reset  F11: fullscreen  ESC: menu",
            "Mouse drag / wheel: camera look / zoom",
            "F2: demo mode setting  F3: debug  F1: close help"};
        for (int i = 0; i < 8; ++i) text(width / 2 - 225, height / 2 + 82 - i * 27, lines[i]);
    }
    if (g.debug) {
        drawPanel(width - 250, 18, 232, 78);
        color(.5f, 1, .6f);
        text(width - 235, 76, "DEBUG / FPS approx 60");
        text(width - 235, 52, "x " + std::to_string(g.car.x) + " z " + std::to_string(g.car.z));
        text(width - 235, 30, "traffic " + std::to_string(g.traffic.size()));
    }
    if (g.screen == Screen::Paused || g.screen == Screen::Completed || g.screen == Screen::Disabled) {
        drawPanel(width / 2 - 240, height / 2 - 105, 480, 210, .94f);
        color(.98f, .92f, .62f);
        const std::string title = g.screen == Screen::Paused ? "PAUSED" :
            (g.screen == Screen::Disabled ? "VEHICLE DISABLED" : "MISSION COMPLETED");
        text(width / 2 - 105, height / 2 + 62, title);
        color(1, 1, 1);
        text(width / 2 - 180, height / 2 + 24, "Distance: " + std::to_string(static_cast<int>(g.distance)) +
             " m   Overtakes: " + std::to_string(g.overtakes));
        text(width / 2 - 180, height / 2 - 4, "Score: " + std::to_string(g.score) +
             "   Accidents: " + std::to_string(g.collisions));
        text(width / 2 - 180, height / 2 - 36, "P: resume   R: restart   ESC: main menu");
        if (g.screen == Screen::Completed) text(width / 2 - 180, height / 2 - 68, "Toll paid: 750 BDT   Balance: " + std::to_string(static_cast<int>(g.balance)));
    }
    glDisable(GL_BLEND);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
}

void drawMenu(const Simulation& g, int width, int height) {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity(); gluOrtho2D(0, width, 0, height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();
    glColor3f(.03f, .1f, .15f);
    glBegin(GL_QUADS); glVertex2i(0,0); glVertex2i(width,0); glVertex2i(width,height); glVertex2i(0,height); glEnd();
    color(.2f, .52f, .54f);
    glBegin(GL_QUADS); glVertex2i(0,0); glVertex2i(width,0); glVertex2i(width,height/3); glVertex2i(0,height/3); glEnd();
    color(.97f, .94f, .79f);
    text(width / 2 - 260, height - 105, "PADMA BRIDGE 3D DRIVING SIMULATOR", GLUT_BITMAP_HELVETICA_18);
    text(width / 2 - 173, height - 140, "C++17 | OpenGL | FreeGLUT");
    const int left = width / 2 - 130, top = height / 2 + 40;
    const char* buttons[] = {"START MISSION", "FREE DRIVE", "DEMO DRIVE", "CAR COLOR", "CONTROLS / HELP"};
    for (int i = 0; i < 5; ++i) {
        glColor4f(.03f, .06f, .08f, .9f);
        glBegin(GL_QUADS);
        glVertex2i(left, top - i * 55 - 34); glVertex2i(left + 260, top - i * 55 - 34);
        glVertex2i(left + 260, top - i * 55 + 8); glVertex2i(left, top - i * 55 + 8);
        glEnd();
        color(.96f, .9f, .64f);
        text(left + 35, top - i * 55 - 19, buttons[i]);
    }
    color(.96f,.95f,.89f);
    text(width / 2 - 220, 48, "Click an option or press 1-5. Escape exits.");
    text(width / 2 - 238, 25, "Toll values shown are illustrative gameplay values, not official rates.");
    if (g.showHelp) {
        glColor4f(.015f, .025f, .035f, .96f);
        glBegin(GL_QUADS);
        glVertex2i(width / 2 - 265, height / 2 - 175);
        glVertex2i(width / 2 + 265, height / 2 - 175);
        glVertex2i(width / 2 + 265, height / 2 + 180);
        glVertex2i(width / 2 - 265, height / 2 + 180);
        glEnd();
        color(.98f, .94f, .78f);
        text(width / 2 - 230, height / 2 + 145, "CONTROLS");
        const char* controls[] = {
            "W / Up accelerate | S / Down brake or reverse",
            "A/D or arrows steer | Space handbrake | I engine",
            "E pay toll | C camera | V rear view | mouse drag look",
            "L lights | Q/F indicators | K rain | G fog | T traffic",
            "N/J night/day | M minimap | P pause | R restart | ESC menu"
        };
        for (int i = 0; i < 5; ++i)
            text(width / 2 - 230, height / 2 + 102 - i * 36, controls[i]);
    }
    glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
}

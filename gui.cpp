//  NAME : MUHAMMAD TOQEER AKBAR
// REG No : 260201031
// SUBMITTED TO : MS SHAKIRA MUSA BAIG
//  20 DEC 2026

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <cstdlib>
const int GRID_SIZE = 70;
int arr[GRID_SIZE][GRID_SIZE] = {};
int sizebox = 12;

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
void GameDisplay() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            arr[i][j] = j < 18 ? FOREST_GREEN :
                        (j < 34 ? NAVY : MIDNIGHT_BLUE);

            int mountainTop = 15 + (i <= 15 ? i : 30 - i);
            if (i >= 1 && i <= 30 && j >= 15 && j <= mountainTop)
                arr[i][j] = SLATE_GRAY;
            if (i >= 10 && i <= 20 && j >= mountainTop - 4 && j <= mountainTop)
                arr[i][j] = LIGHT_STEEL_BLUE;

            int dx = i - 40, dy = j - 10;
            if (dx * dx * 49 + dy * dy * 169 <= 169 * 49)
                arr[i][j] = SANDY_BROWN;
            if (dx * dx * 25 + dy * dy * 121 <= 121 * 25)
                arr[i][j] = DEEP_SKY_BLUE;

            dx = i - 56;
            dy = j - 54;
            if (dx * dx + dy * dy <= 25 &&
                (dx + 2) * (dx + 2) + dy * dy > 16)
                arr[i][j] = GOLD;

            int trees[] = {50, 58, 66};
            int tops[] = {39, 34, 41};
            for (int t = 0; t < 3; t++) {
                int width = (tops[t] - j) / 2;
                if (j >= 18 && j <= tops[t] &&
                    i >= trees[t] - width && i <= trees[t] + width)
                    arr[i][j] = t == 1 ? GREEN : DARK_GREEN;
                if (i >= trees[t] - 1 && i <= trees[t] + 1 &&
                    j >= 12 && j < 20)
                    arr[i][j] = SADDLE_BROWN;
            }
        }
    }

    int stars[][2] = {{5, 48}, {12, 59}, {22, 43}, {33, 56},
                      {38, 48}, {46, 61}, {63, 53}, {26, 63}};
    for (int s = 0; s < 8; s++) {
        arr[stars[s][0]][stars[s][1]] = WHITE;
        arr[stars[s][0] - 1][stars[s][1]] = YELLOW;
        arr[stars[s][0] + 1][stars[s][1]] = YELLOW;
        arr[stars[s][0]][stars[s][1] - 1] = YELLOW;
        arr[stars[s][0]][stars[s][1] + 1] = YELLOW;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            DrawSquare(i * sizebox, j * sizebox, sizebox, colors[arr[i][j]]);
        }
    }

    DrawRectangle(840, 0, 460, 840, colors[MIDNIGHT_BLUE]);
    DrawString(870, 750, "NIGHT SKY", colors[YELLOW]);
    DrawString(870, 705, "COLOR", colors[LIGHT_SKY_BLUE]);
    DrawString(1005, 705, "USE", colors[LIGHT_SKY_BLUE]);
    DrawString(1150, 705, "ARRAY", colors[LIGHT_SKY_BLUE]);

    int legendColors[] = {NAVY, MIDNIGHT_BLUE, SLATE_GRAY, LIGHT_STEEL_BLUE,
                          DEEP_SKY_BLUE, DARK_GREEN, SADDLE_BROWN, GOLD, WHITE, YELLOW};
    const char* names[] = {"NAVY", "MIDNIGHT", "SLATE", "ICE BLUE", "SKY BLUE",
                           "DK GREEN", "BROWN", "GOLD", "WHITE", "YELLOW"};
    const char* uses[] = {"sky", "night", "mountain", "snow", "pond",
                          "forest", "tree trunk", "moon", "star", "star shine"};
    for (int i = 0; i < 10; i++) {
        int y = 665 - i * 40;
        DrawSquare(870, y, 14, colors[legendColors[i]]);
        DrawString(892, y, names[i], colors[WHITE]);
        DrawString(1005, y, uses[i], colors[WHITE]);
        DrawString(1150, y, "arr[i][j]", colors[WHITE]);
    }
    DrawString(870, 285, "RGB values: colors[]", colors[LIGHT_SKY_BLUE]);

    glutSwapBuffers();
}

void PrintableKeys(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
}
int main(int argc, char* argv[]) {
    int windowWidth  = GRID_SIZE * sizebox + 460;
    int windowHeight = 840;

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("GUI ART - TOQEER AKABR"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutKeyboardFunc(PrintableKeys);

    glutMainLoop();

    return 0;
}


// to run this install liberay in   explain in the install-libarary file
// then simply go to terminal write " make" and file name the
//    "./gui"  and the  art run 
//  20 dec 2026
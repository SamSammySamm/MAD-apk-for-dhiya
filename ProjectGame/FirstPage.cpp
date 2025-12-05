#include <cstdlib>
#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <string>
#include <iostream>

//group 4
// 1. DHIYA NAJWA ATMA BINTI DRAHMAN (98724)
// 2. SAMUEL AGAL DICKY (100933)
// 3. HANIS HASMIRA BINTI HALIZA (99090)
// 4. PUTERI NUR LIYANA IMANINA ABDULLAH (100804)
// 5. ODILON CORINO ANAK JUNIT (100722)
// 6. RIFFLONIE EDDA FANPIRAN (100874)


using namespace std;

// Current page (0 = Main Menu, 1 = New Game)
int currentPage = 0;

//------------------------------------------------------------------------FOR CLOUD -----------------------------------------------------------------------

// Struct to represent a cloud
struct Cloud {
    float x, y;  // Position of the cloud
    float speed; // Movement speed of the cloud
};

// Store clouds in a vector
std::vector<Cloud> clouds;

// Initialize clouds
void initClouds() {
    clouds.push_back({ -100.0f, 800.0f, 3.2f }); //  cloud 1
    clouds.push_back({ 1050.0f, 800.0f, 3.2f }); //  cloud 1.1
    clouds.push_back({ 300.0f, 900.0f, 1.15f }); //  cloud 2
    clouds.push_back({ 700.0f, 750.0f, 3.5f }); //  cloud 3
    clouds.push_back({ -150.0f, 750.0f, 3.5f }); //  cloud 3.1
    clouds.push_back({ -500.0f, 750.0f, 3.5f }); //  cloud 3.2
    clouds.push_back({ 100.0f, 500.0f, 2.00f }); //  cloud 4
    clouds.push_back({ 1338.0f, 500.0f, 2.00f }); //  cloud 4.1
    clouds.push_back({ 550.0f, 548.0f, 1.75f }); //  cloud 5
    clouds.push_back({ 950.0f, 1008.0f, 2.75f }); //  cloud 6
    clouds.push_back({ 250.0f, 308.0f, 2.75f }); //  cloud 7
}

// Draw a cloud
void drawCloud(float x, float y) {
    float blockSize = 17.0f; // Size of each pixel block

    glColor3f(0.7f, 0.85f, 1.0f); // Light blue outline color

    // Outline of the cloud
    glBegin(GL_QUADS);
    // Top
    glVertex2f(x + blockSize * 3, y + blockSize * 6);
    glVertex2f(x + blockSize * 5, y + blockSize * 6);
    glVertex2f(x + blockSize * 5, y + blockSize * 7);
    glVertex2f(x + blockSize * 3, y + blockSize * 7);

    // Middle top
    glVertex2f(x + blockSize * 2, y + blockSize * 5);
    glVertex2f(x + blockSize * 6, y + blockSize * 5);
    glVertex2f(x + blockSize * 6, y + blockSize * 6);
    glVertex2f(x + blockSize * 2, y + blockSize * 6);

    // Left
    glVertex2f(x + blockSize * 1, y + blockSize * 4);
    glVertex2f(x + blockSize * 2, y + blockSize * 4);
    glVertex2f(x + blockSize * 2, y + blockSize * 5);
    glVertex2f(x + blockSize * 1, y + blockSize * 5);

    // Right
    glVertex2f(x + blockSize * 6, y + blockSize * 4);
    glVertex2f(x + blockSize * 7, y + blockSize * 4);
    glVertex2f(x + blockSize * 7, y + blockSize * 5);
    glVertex2f(x + blockSize * 6, y + blockSize * 5);

    // Bottom
    glVertex2f(x + blockSize * 1, y + blockSize * 3);
    glVertex2f(x + blockSize * 7, y + blockSize * 3);
    glVertex2f(x + blockSize * 7, y + blockSize * 4);
    glVertex2f(x + blockSize * 1, y + blockSize * 4);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); // White fill color

    // Inner fill of the cloud
    glBegin(GL_QUADS);
    // Middle top
    glVertex2f(x + blockSize * 3, y + blockSize * 5);
    glVertex2f(x + blockSize * 5, y + blockSize * 5);
    glVertex2f(x + blockSize * 5, y + blockSize * 6);
    glVertex2f(x + blockSize * 3, y + blockSize * 6);

    // Bottom fill
    glVertex2f(x + blockSize * 2, y + blockSize * 4);
    glVertex2f(x + blockSize * 6, y + blockSize * 4);
    glVertex2f(x + blockSize * 6, y + blockSize * 5);
    glVertex2f(x + blockSize * 2, y + blockSize * 5);

    // Base
    glVertex2f(x + blockSize * 2, y + blockSize * 3);
    glVertex2f(x + blockSize * 6, y + blockSize * 3);
    glVertex2f(x + blockSize * 6, y + blockSize * 4);
    glVertex2f(x + blockSize * 2, y + blockSize * 4);
    glEnd();
}
// Update cloud positions
void updateClouds() {
    for (auto& cloud : clouds) {
        cloud.x += cloud.speed; // Move cloud horizontally

        // Wrap cloud around when it moves off-screen
        if (cloud.x > 1920.0f) {
            cloud.x = -100.0f; // Reset to the left
        }
    }

    glutPostRedisplay(); // Request a redraw
}

std::vector<float> grassYCoordinates = { 107.0f, 427.2f, 638.2f, 853.2f }; // Add all platform grass Y-coordinates
std::vector<float> grassYCoordinates_2 = { 87.0f, 237.2f, 400.2f, 619.2f, 833.0f }; // Add all platform grass Y-coordinates

struct Ladder {
    float xStart, xEnd;  // Horizontal boundaries of the ladder
    float yStart, yEnd;  // Vertical boundaries of the ladder
};

std::vector<Ladder> ladders = {
    {672.0f, 768.0f, 378.0f, 594.0f},  // Example ladder 1 (adjust these values as needed)
    {1150.0f, 1230.0f, 69.0f, 378.0f}, // Example ladder 2
    // Add more ladders as needed
};

std::vector<Ladder> laddersLevel2 = {
    {300.0f, 650.0f, 40.0f, 108.0f},  // Ladder 1
    {400.0f, 450.0f, 120.0f, 203.0f}, // Ladder 2
    {200.0f, 250.0f, 210.0f, 320.0f}, // Ladder 3
    {500.0f, 550.0f, 325.0f, 436.0f}, // Ladder 4
    // Add more ladders as needed for Level 2
};


bool atLadder = false;
const std::vector<Ladder>& activeLadders = (currentPage == 3) ? ladders : laddersLevel2;



// -----------------------------------------------------------------------FOR BARREL START GAME-------------------------------------------------------------
// Global variables for barrel animation
float barrelX = 768.0f;  // Initial X position of the barrel
float barrelY = 607.2f; // Y position of the barrel (on the bottom platform grass level)
float barrelSpeed = 700.0f; // Speed of the barrel
bool movingRight = true; // Direction of movement

// Global variables for the second barrel on the middle platform start game
float secondBarrelX = 960.0f;  // Initial X position of the second barrel (middle platform)
float secondBarrelY = 378.0f;  // Y position of the second barrel (middle platform level)
bool secondBarrelMovingRight = true; // Direction of second barrel movement

// Global variables for the third barrel on the bottom platform start game
float thirdBarrelX = 1700.0f;  // Initial X position of the second barrel (middle platform)
float thirdBarrelY = 69.0f;  // Y position of the second barrel (middle platform level)
bool thirdBarrelMovingRight = true; // Direction of second barrel movement

//-----------------------------------------------------------------------FOR BARREL LEVEL 2------------------------------------------------------------------
// Global variables for first barrel level 2 
float level2barrelX_1 = 398.0f;  // Initial X position of the barrel
float level2barrelY_1 = 583.0f; // Y position of the barrel (on the bottom platform grass level)
bool level2movingRight_1 = true; // Direction of movement

//second barrel level 2 
float level2barrelX_2 = 983.0f;  // Initial X position of the barrel
float level2barrelY_2 = 365.0f; // Y position of the barrel (on the bottom platform grass level)
bool level2movingRight_2 = true; // Direction of movement


//third barrel level 2
float level2barrelX_3 = 1083.0f;  // Initial X position of the barrel
float level2barrelY_3 = 53.0f; // Y position of the barrel (on the bottom platform grass level)
bool level2movingRight_3 = true; // Direction of movement

//-----------------------------------------------------------------------FOR MOVEMENT----------------------------------------------------------
float characterX = 300.0f; // Initial X position
float characterY = 107.0f; // Initial Y position

float barneyX_Level2 = 300.0f;  // Initial x-coordinate for Level 2
float barneyY_Level2 = 87.0f;   // Initial y-coordinate for Level 2

float moveSpeed = 10.0f;   // Movement speed

bool isJumping = false;
float jumpVelocity = 0.0f;
const float gravity = -0.5f; // Gravity effect
const float jumpStrength = 10.0f; // Initial jump velocity
const float groundY = 107.0f; // Y-position of the ground


bool isPopupVisible = false;

// Window dimensions
int window_width = 1920;
int window_height = 1080;

// Global variables for Barney's default coordinates
float barneyX = 300.0f;  // Initial x-coordinate for Start Game (Platform 1)
float barneyY = 105.0f;   // Initial y-coordinate for Start Game (Platform 1)


// Function to draw a string
void drawText(const char* text, float x, float y, float r, float g, float b) {
    glColor3f(r, g, b); // Set text color
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *text++);
    }
}

// Function to draw a rectangle for buttons
void drawButton(const char* label, float x, float y, float width, float height, float r, float g, float b) {


    /*// Filled button with dark brown color
     glColor3f(r, g, b); // Set fill color to dark brown
     glBegin(GL_QUADS);
     glVertex2f(x, y);
     glVertex2f(x + width, y);
     glVertex2f(x + width, y + height);
     glVertex2f(x, y + height);
     glEnd();*/

     // Draw the button label
    float labelX = x + width / 2.0f - (strlen(label) * 5.5f); // Center text horizontally
    float labelY = y + height / 2.0f - 5.0f; // Center text vertically
    drawText(label, labelX, labelY, r, g, b);

    // Button outline (optional)
    glColor3f(0.0f, 0.0f, 0.0f); // Black outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void DrawCircle(float x, float y, float radius, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y); // Center of the circle
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14159f * i / segments;
        float dx = radius * cos(angle);
        float dy = radius * sin(angle);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}


//Main Character 
void barney() {



    float scaleX = window_width / 800.0f;  // Original width assumed to be 800
    float scaleY = window_height / 600.0f; // Original height assumed to be 600

    // Body (draw first so other parts overlap it)
    glBegin(GL_QUADS);
    glColor3f(0.22, 1.0, 0.08);
    glVertex2f(characterX - 10 * scaleX, characterY - 10 * scaleY); // Bottom left
    glVertex2f(characterX + 10 * scaleX, characterY - 10 * scaleY); // Bottom right
    glVertex2f(characterX + 10 * scaleX, characterY + 10 * scaleY); // Top right
    glVertex2f(characterX - 10 * scaleX, characterY + 10 * scaleY); // Top left
    glEnd();

    // Head - Now positioned to overlap with body top
    glColor3f(0.81, 0.58, 0.85);
    // Changed Y coordinate to characterY + 10 to place it right at the top of the body

    // Head - Square shaped and connected to body
    glBegin(GL_QUADS);
    glColor3f(0.81, 0.58, 0.85);
    glVertex2f(characterX - 8 * scaleX, characterY + 10 * scaleY); // Bottom left (connects to body)
    glVertex2f(characterX + 8 * scaleX, characterY + 10 * scaleY); // Bottom right (connects to body)
    glVertex2f(characterX + 8 * scaleX, characterY + 25 * scaleY); // Top right
    glVertex2f(characterX - 8 * scaleX, characterY + 25 * scaleY); // Top left
    glEnd();

    // Arms - Connected to sides of body
    // Left Hand
    glBegin(GL_QUADS);
    glColor3f(0.81, 0.58, 0.85);
    glVertex2f(characterX - 20 * scaleX, characterY); // Bottom left
    glVertex2f(characterX - 10 * scaleX, characterY); // Bottom right (connects to body)
    glVertex2f(characterX - 10 * scaleX, characterY + 5 * scaleY); // Top right
    glVertex2f(characterX - 20 * scaleX, characterY + 5 * scaleY); // Top left
    glEnd();

    // Right Hand
    glBegin(GL_QUADS);
    glColor3f(0.81, 0.58, 0.85);
    glVertex2f(characterX + 10 * scaleX, characterY); // Bottom left (connects to body)
    glVertex2f(characterX + 20 * scaleX, characterY); // Bottom right
    glVertex2f(characterX + 20 * scaleX, characterY + 5 * scaleY); // Top right
    glVertex2f(characterX + 10 * scaleX, characterY + 5 * scaleY); // Top left
    glEnd();

    // Legs - Connected to bottom of body
    // Left Leg
    glBegin(GL_QUADS);
    glColor3f(0.3, 0.50, 1.0);
    glVertex2f(characterX - 7 * scaleX, characterY - 20 * scaleY); // Bottom left
    glVertex2f(characterX - 2 * scaleX, characterY - 20 * scaleY); // Bottom right
    glVertex2f(characterX - 2 * scaleX, characterY - 10 * scaleY); // Top right (connects to body)
    glVertex2f(characterX - 7 * scaleX, characterY - 10 * scaleY); // Top left
    glEnd();

    // Right Leg
    glBegin(GL_QUADS);
    glColor3f(0.3, 0.50, 1.0);
    glVertex2f(characterX + 2 * scaleX, characterY - 20 * scaleY); // Bottom left
    glVertex2f(characterX + 7 * scaleX, characterY - 20 * scaleY); // Bottom right
    glVertex2f(characterX + 7 * scaleX, characterY - 10 * scaleY); // Top right
    glVertex2f(characterX + 2 * scaleX, characterY - 10 * scaleY); // Top left (connects to body)
    glEnd();
}


// Display callback
void displayMainMenu() {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    // Background
    glColor3f(0.53f, 0.81f, 0.98f); // Light blue color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1920.0f, 0.0f);
    glVertex2f(1920.0f, 1080.0f);
    glVertex2f(0.0f, 1080.0f);
    glEnd();

    // Green ground
    glColor3f(0.0f, 0.5f, 0.0f); // Green color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 250.0f);
    glVertex2f(1920.0f, 250.0f);
    glVertex2f(1920.0f, 300.0f);
    glVertex2f(0.0f, 300.0f);
    glEnd();

    // Brown ground
    glColor3f(0.54f, 0.27f, 0.07f); // saddle brown color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1920.0f, 0.0f);
    glVertex2f(1920.0f, 250.0f);
    glVertex2f(0.0f, 250.0f);
    glEnd();

    // Draw the clouds
    for (const auto& cloud : clouds) {
        drawCloud(cloud.x, cloud.y);
    }


    // Title
    drawText("CATCH THE PEMBALAK", 780.0f, 850.0f, 0.8f, 0.4f, 0.1f); // Orange color

    // Buttons
    drawButton("Start Game (G) ", 820.0f, 600.0f, 200.0f, 50.0f, 0.5f, 0.25f, 0.0f);
    //drawText("Start Game (G) ", 820.0f, 600.0f, 1.5f, 1.25f, 0.0f);
    drawButton("Instruction (N)", 820.0f, 500.0f, 200.0f, 50.0f, 0.5f, 0.25f, 0.0f);
    //rawButton("Setting (X)", 820.0f, 400.0f, 200.0f, 50.0f, 0.5f, 0.25f, 0.0f);

    glFlush(); // Render the frame
}

// Display callback for the New Game page
void displayNewGamePage() {

    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    // Background
    glColor3f(0.53f, 0.81f, 0.98f); // Light blue color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1920.0f, 0.0f);
    glVertex2f(1920.0f, 1080.0f);
    glVertex2f(0.0f, 1080.0f);
    glEnd();

    // Green ground
    glColor3f(0.0f, 0.5f, 0.0f); // Green color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 250.0f);
    glVertex2f(1920.0f, 250.0f);
    glVertex2f(1920.0f, 300.0f);
    glVertex2f(0.0f, 300.0f);
    glEnd();

    // Brown ground
    glColor3f(0.54f, 0.27f, 0.07f); // saddle brown color
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1920.0f, 0.0f);
    glVertex2f(1920.0f, 250.0f);
    glVertex2f(0.0f, 250.0f);
    glEnd();

    // Draw the clouds
    for (const auto& cloud : clouds) {
        drawCloud(cloud.x, cloud.y);
    }


    glColor3f(0.960784f, 0.960784f, 0.862745f); // beign background for the story box
    glBegin(GL_QUADS);
    glVertex2f(400.0f, 300.0f);
    glVertex2f(1520.0f, 300.0f);
    glVertex2f(1520.0f, 780.0f);
    glVertex2f(400.0f, 780.0f);
    glEnd();

    drawText("WHAT IS HAPPENING IN MALAYSIA?!", 760.0f, 740.0f, 0.0f, 0.0f, 0.0f); // Title text

    drawText("Illegal logging remains a significant environmental and socio-economic issue in Malaysia.", 470.0f, 655.0f, 0.0f, 0.0f, 0.0f);
    drawText("The practice persists due to high global demand for timber, corruption, and insufficient", 478.0f, 620.0f, 0.0f, 0.0f, 0.0f);
    drawText("monitoring in remote forest areas. Malaysia's rich biodiversity, including iconic forests,", 478.0f, 585.0f, 0.0f, 0.0f, 0.0f);
    drawText("in Sabah, Sarawak, and Peninsular Malaysia, makes it a hotspot for illegal timber harvesting.", 465.0f, 550.0f, 0.0f, 0.0f, 0.0f);

    drawText("INSTRUCTION", 860.0f, 500.0f, 0.0f, 0.0f, 0.0f); // Title text

    drawText("W = Climb Up   S = Climb Down", 778.0f, 470.0f, 0.0f, 0.0f, 0.0f);
    drawText("A = Left  D = Right", 840.0f, 435.0f, 0.0f, 0.0f, 0.0f); 
    drawText("SPACEBAR = Jump      P = Pause      ESC = Exit game", 540.0f, 400.0f, 0.0f, 0.0f, 0.0f);

    drawText("Help Barney to report this activity to the authority to stop this illegal activity.", 550.0f, 350.0f, 0.0f, 0.0f, 0.0f);

    drawButton("Back (1) ", 860.0f, 200.0f, 200.0f, 50.0f, 0.3f, 0.2f, 0.1f);
   
}




// Function to render text on the screen
void renderText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}



void navigatetoLevel2() {
    currentPage = 4;
    characterX = barneyX_Level2; // Set Barney's X-coordinate
    characterY = barneyY_Level2; // Set Barney's Y-coordinate
    glutPostRedisplay();
}

void navigateToMainMenu() {
    currentPage = 0; // Set the new current page if still needed
    glutPostRedisplay();
}

void updateBarrel(int value) {
    if (isPopupVisible) {
        // Skip updates when popup menu is visible
        glutTimerFunc(16, updateBarrel, 0);
        return;
    }

    // Update the barrel's position based on its direction
    if (movingRight) {
        barrelX += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (barrelX >= 1440.0f) {       // Right boundary of the platform
            movingRight = false;        // Reverse direction
        }
    }
    else {
        barrelX -= barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (barrelX <= 480.0f) {        // Left boundary of the platform
            movingRight = true;         // Reverse direction
        }
    }

    // Update the second barrel's position
    if (secondBarrelMovingRight) {
        secondBarrelX += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (secondBarrelX >= 1632.0f) {       // Right boundary of the platform
            secondBarrelMovingRight = false;  // Reverse direction
        }
    }
    else {
        secondBarrelX -= barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (secondBarrelX <= 288.0f) {        // Left boundary of the platform
            secondBarrelMovingRight = true;   // Reverse direction
        }
    }

    // Update the third barrel's position
    if (thirdBarrelMovingRight) {
        thirdBarrelX += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (thirdBarrelX >= 1824.0f) {       // Right boundary of the platform
            thirdBarrelMovingRight = false;  // Reverse direction
        }
    }
    else {
        thirdBarrelX -= barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (thirdBarrelX <= 96.0f) {        // Left boundary of the platform
            thirdBarrelMovingRight = true;   // Reverse direction
        }
    }

    //Update first barrel position on level 2
    if (level2movingRight_1) {
        level2barrelX_1 += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (level2barrelX_1 >= 1684.0f) {       // Right boundary of the platform
            level2movingRight_1 = false;  // Reverse direction
        }
    }
    else {
        level2barrelX_1 -= barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (level2barrelX_1 <= 184.0f) {        // Left boundary of the platform
            level2movingRight_1 = true;   // Reverse direction
        }
    }

    // Update second barrel position on level 2
    if (level2movingRight_2) {
        level2barrelX_2 += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (level2barrelX_2 >= 1349.0f) {       // Right boundary of the platform
            level2movingRight_2 = false;  // Reverse direction
        }
    }
    else {
        level2barrelX_2 -= barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (level2barrelX_2 <= 165.0f) {        // Left boundary of the platform
            level2movingRight_2 = true;   // Reverse direction
        }
    }

    // Update third barrel position on level 2
    if (level2movingRight_3) {
        level2barrelX_3 += barrelSpeed * 0.016f; // Adjust for 16ms frame time
        if (level2barrelX_3 >= 1669.0f) {       // Right boundary of the platform
            level2movingRight_3 = false;  // Reverse direction
        }
    }
    else {
        level2barrelX_3 -= barrelSpeed * 0.016f; // Correctly update the third barrel's X position
        if (level2barrelX_3 <= 195.0f) {        // Left boundary of the platform
            level2movingRight_3 = true;   // Reverse direction
        }
    }

    // Check collision between Barney and the barrels
    auto checkCollision = [](float barrelX, float barrelY, float barrelWidth, float barrelHeight) {
        return characterX < barrelX + barrelWidth / 2 &&
            characterX > barrelX - barrelWidth / 2 &&
            characterY < barrelY + barrelHeight &&
            characterY > barrelY;
        };

    float barrelWidth = 50.0f;
    float barrelHeight = 75.0f;

    // Level 1 barrels
    if (currentPage == 3 &&
        (checkCollision(barrelX, barrelY, barrelWidth, barrelHeight) ||
            checkCollision(secondBarrelX, secondBarrelY, barrelWidth, barrelHeight) ||
            checkCollision(thirdBarrelX, thirdBarrelY, barrelWidth, barrelHeight))) {
        // Reset Barney's position for Level 1
        characterX = barneyX;
        characterY = barneyY;
    }

    // Level 2 barrels
    if (currentPage == 4 &&
        (checkCollision(level2barrelX_1, level2barrelY_1, barrelWidth, barrelHeight) ||
            checkCollision(level2barrelX_2, level2barrelY_2, barrelWidth, barrelHeight) ||
            checkCollision(level2barrelX_3, level2barrelY_3, barrelWidth, barrelHeight))) {
        // Reset Barney's position for Level 2
        characterX = barneyX_Level2;
        characterY = barneyY_Level2;
    }

    if (currentPage == 3) { // Level 1 logic
        // Existing gravity and collision checks for Level 1
        if (isJumping) {
            characterY += jumpVelocity;
            jumpVelocity += gravity;

            for (float ground : grassYCoordinates) {
                if (characterY <= ground && characterY > ground - 20.0f) {
                    characterY = ground;
                    isJumping = false;
                    jumpVelocity = 0;
                    break;
                }
            }
        }

        // Check if Barney reaches the last platform in Level 1
        if (characterY >= 823.2f && characterX >= 864.0f && characterX <= 1056.0f) {
            navigatetoLevel2(); // Transition to Level 2
        }
    }
    else if (currentPage == 4) { // Level 2 logic
        if (isJumping) {
            characterY += jumpVelocity;
            jumpVelocity += gravity;

            for (float ground : grassYCoordinates_2) {
                if (characterY <= ground && characterY > ground - 20.0f) {
                    characterY = ground;
                    isJumping = false;
                    jumpVelocity = 0;
                    break;
                }
            }
        }
        
        }
    if (characterY >= 833.2f && characterX >= 864.0f && characterX <= 1056.0f) {
        navigateToMainMenu(); // Transition to Level 2
    }

    glutPostRedisplay();                 // Request to redraw the screen
    glutTimerFunc(16, updateBarrel, 0);  // Call this function again after 16ms (~60 FPS)
}





void displayDemoGame() {
    glClear(GL_COLOR_BUFFER_BIT);


    // Draw sky background (Light blue color to match the main menu)
    glColor3f(0.53f, 0.81f, 0.98f); // Light blue
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);       // Bottom-left corner
    glVertex2f(1920.0f, 0.0f);    // Bottom-right corner
    glVertex2f(1920.0f, 1080.0f); // Top-right corner
    glVertex2f(0.0f, 1080.0f);    // Top-left corner
    glEnd();

    // Draw the clouds
    for (const auto& cloud : clouds) {
        drawCloud(cloud.x, cloud.y);
    }

    // Draw platforms
    glColor3f(0.6f, 0.4f, 0.2f); // Brown for the base
    glBegin(GL_QUADS);

    // Bottom platform
    glVertex2f(96.0f, 0.0f);
    glVertex2f(1824.0f, 0.0f);
    glVertex2f(1824.0f, 40.0f);
    glVertex2f(96.0f, 40.0f);

    // Middle platform
    glVertex2f(288.0f, 324.0f);
    glVertex2f(1632.0f, 324.0f);
    glVertex2f(1632.0f, 378.0f);
    glVertex2f(288.0f, 378.0f);

    // Lowered upper platform
    glVertex2f(480.0f, 540.0f);
    glVertex2f(1440.0f, 540.0f);
    glVertex2f(1440.0f, 594.0f);
    glVertex2f(480.0f, 594.0f);

    // Button platform
    glVertex2f(768.0f, 756.0f);
    glVertex2f(1152.0f, 756.0f);
    glVertex2f(1152.0f, 810.0f);
    glVertex2f(768.0f, 810.0f);

    glEnd();

    // Draw grass on platforms
    glColor3f(0.4f, 0.8f, 0.4f); // Green
    glBegin(GL_QUADS);

    // Bottom grass
    glVertex2f(96.0f, 40.0f);
    glVertex2f(1824.0f, 40.0f);
    glVertex2f(1824.0f, 69.0f);
    glVertex2f(96.0f, 69.0f);

    // Middle grass
    glVertex2f(288.0f, 378.0f);
    glVertex2f(1632.0f, 378.0f);
    glVertex2f(1632.0f, 391.2f);
    glVertex2f(288.0f, 391.2f);

    // Lowered upper grass
    glVertex2f(480.0f, 594.0f);
    glVertex2f(1440.0f, 594.0f);
    glVertex2f(1440.0f, 607.2f);
    glVertex2f(480.0f, 607.2f);

    // Grass for button platform
    glVertex2f(768.0f, 810.0f);
    glVertex2f(1152.0f, 810.0f);
    glVertex2f(1152.0f, 823.2f);
    glVertex2f(768.0f, 823.2f);

    glEnd();

    // Draw ladders
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    // Right ladder
    glVertex2f(1230.0f, 378.0f);
    glVertex2f(1230.0f, 69.0f);
    glVertex2f(1150.0f, 378.0f);
    glVertex2f(1150.0f, 69.0f);

    // Ladder steps
    glVertex2f(1230.0f, 324.0f);
    glVertex2f(1150.0f, 324.0f);
    glVertex2f(1230.0f, 270.0f);
    glVertex2f(1150.0f, 270.0f);
    glVertex2f(1230.0f, 216.0f);
    glVertex2f(1150.0f, 216.0f);
    glVertex2f(1230.0f, 150.0f);
    glVertex2f(1150.0f, 150.0f);

    // Left ladder
    glVertex2f(768.0f, 378.0f);
    glVertex2f(768.0f, 594.0f);
    glVertex2f(672.0f, 378.0f);
    glVertex2f(672.0f, 594.0f);

    // Ladder steps
    glVertex2f(768.0f, 540.0f);
    glVertex2f(672.0f, 540.0f);
    glVertex2f(768.0f, 486.0f);
    glVertex2f(672.0f, 486.0f);
    glVertex2f(768.0f, 432.0f);
    glVertex2f(672.0f, 432.0f);

    //Upper ladder
    glVertex2f(1034.0f, 594.0f);
    glVertex2f(1034.0f, 826.0f);
    glVertex2f(1134.0f, 594.0f);
    glVertex2f(1134.0f, 826.0f);

    // Ladder steps
    glVertex2f(1134.0f, 664.0f);
    glVertex2f(1034.0f, 664.0f);
    glVertex2f(1134.0f, 724.0f);
    glVertex2f(1034.0f, 724.0f);
    glVertex2f(1134.0f, 800.0f);
    glVertex2f(1034.0f, 800.0f);

    glEnd();

    // Draw the square (background for button)
    glColor3f(0.5f, 0.5f, 0.5f); // Gray
    glBegin(GL_QUADS);
    glVertex2f(864.0f, 864.0f);
    glVertex2f(1056.0f, 864.0f);
    glVertex2f(1056.0f, 972.0f);
    glVertex2f(864.0f, 972.0f);
    glEnd();

    // Draw the circle (foreground)
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    float cx = 960.0f, cy = 918.0f;
    float radius = 48.0f;
    int num_segments = 100;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy); // Center of the circle
    for (int i = 0; i <= num_segments; i++) {
        float angle = i * 2.0f * 3.14159f / num_segments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();

    // Draw the moving barrel
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the barrel
    float barrelWidth = 50.0f;    // Width of the barrel
    float barrelHeight = 75.0f;  // Height of the barrel
    glBegin(GL_QUADS);
    glVertex2f(barrelX - barrelWidth / 2, barrelY); // Bottom-left corner
    glVertex2f(barrelX + barrelWidth / 2, barrelY); // Bottom-right corner
    glVertex2f(barrelX + barrelWidth / 2, barrelY + barrelHeight); // Top-right corner
    glVertex2f(barrelX - barrelWidth / 2, barrelY + barrelHeight); // Top-left corner
    glEnd();

    // Draw the moving second barrel (middle platform)
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the second barrel
    float secondBarrelWidth = 50.0f;   // Width of the second barrel
    float secondBarrelHeight = 75.0f;  // Height of the second barrel
    glBegin(GL_QUADS);
    glVertex2f(secondBarrelX - secondBarrelWidth / 2, secondBarrelY); // Bottom-left corner
    glVertex2f(secondBarrelX + secondBarrelWidth / 2, secondBarrelY); // Bottom-right corner
    glVertex2f(secondBarrelX + secondBarrelWidth / 2, secondBarrelY + secondBarrelHeight); // Top-right corner
    glVertex2f(secondBarrelX - secondBarrelWidth / 2, secondBarrelY + secondBarrelHeight); // Top-left corner
    glEnd();

    // Draw the moving third moving barrel (bottom platorm)
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the second barrel
    float thirdBarrelWidth = 50.0f;   // Width of the second barrel
    float thirdBarrelHeight = 75.0f;  // Height of the second barrel
    glBegin(GL_QUADS);
    glVertex2f(thirdBarrelX - thirdBarrelWidth / 2, thirdBarrelY); // Bottom-left corner
    glVertex2f(thirdBarrelX + thirdBarrelWidth / 2, thirdBarrelY); // Bottom-right corner
    glVertex2f(thirdBarrelX + thirdBarrelWidth / 2, thirdBarrelY + thirdBarrelHeight); // Top-right corner
    glVertex2f(thirdBarrelX - thirdBarrelWidth / 2, thirdBarrelY + thirdBarrelHeight); // Top-left corner
    glEnd();

    barney();

    glFlush();
}

//idk why this here but if i remove it somehow the game crash
void DrawCircle(float cx, float cy, float r, int num_segments);



void tree()
{
    float scaleX = window_width / 800.0f; // Assuming original width was 800
    float scaleY = window_height / 600.0f; // Assuming original height was 600

    glPushMatrix();

    glBegin(GL_QUADS); // Tree trunk
    glColor3f(1.2, 0.5, 0.4);
    glVertex2i(330 * scaleX, 441 * scaleY); // Bottom-left
    glVertex2i(360 * scaleX, 441 * scaleY); // Bottom-right
    glVertex2i(360 * scaleX, 505 * scaleY); // Top-right
    glVertex2i(330 * scaleX, 505 * scaleY); // Top-left
    glEnd();

    glColor3f(0.0, 0.8, 0.1);

    // Tree canopy circles
    DrawCircle(328 * scaleX, 505 * scaleY, 20 * scaleX, 1000);
    DrawCircle(348 * scaleX, 505 * scaleY, 20 * scaleX, 1000);
    DrawCircle(368 * scaleX, 505 * scaleY, 20 * scaleX, 1000);
    DrawCircle(318 * scaleX, 525 * scaleY, 20 * scaleX, 1000);
    DrawCircle(338 * scaleX, 525 * scaleY, 20 * scaleX, 1000);
    DrawCircle(358 * scaleX, 525 * scaleY, 20 * scaleX, 1000);
    DrawCircle(378 * scaleX, 525 * scaleY, 20 * scaleX, 1000);
    DrawCircle(328 * scaleX, 545 * scaleY, 20 * scaleX, 1000);
    DrawCircle(348 * scaleX, 545 * scaleY, 20 * scaleX, 1000);
    DrawCircle(368 * scaleX, 545 * scaleY, 20 * scaleX, 1000);
    DrawCircle(348 * scaleX, 560 * scaleY, 20 * scaleX, 1000);

    glPopMatrix();
}

//LADDER 1-2
void drawLadder(float baseX, float baseY, float width, float height, int numRungs) {
    float scaleX = window_width / 800.0f; // Assuming original width was 800
    float scaleY = window_height / 600.0f; // Assuming original height was 600

    float scaledBaseX = baseX * scaleX;
    float scaledBaseY = baseY * scaleY;
    float scaledWidth = width * scaleX;
    float scaledHeight = height * scaleY;

    float sideWidth = scaledWidth * 0.1f;       // Width of the ladder's side rails
    float rungHeight = scaledHeight / numRungs; // Vertical spacing between rungs

    // Draw the left side rail
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.3f, 0.1f); // Brown color for the ladder
    glVertex2f(scaledBaseX, scaledBaseY);                     // Bottom-left
    glVertex2f(scaledBaseX + sideWidth, scaledBaseY);         // Bottom-right
    glVertex2f(scaledBaseX + sideWidth, scaledBaseY + scaledHeight); // Top-right
    glVertex2f(scaledBaseX, scaledBaseY + scaledHeight);            // Top-left
    glEnd();

    // Draw the right side rail
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.3f, 0.1f); // Brown color for the ladder
    glVertex2f(scaledBaseX + scaledWidth - sideWidth, scaledBaseY);            // Bottom-left
    glVertex2f(scaledBaseX + scaledWidth, scaledBaseY);                        // Bottom-right
    glVertex2f(scaledBaseX + scaledWidth, scaledBaseY + scaledHeight);         // Top-right
    glVertex2f(scaledBaseX + scaledWidth - sideWidth, scaledBaseY + scaledHeight);   // Top-left
    glEnd();

    // Draw the rungs
    for (int i = 0; i <= numRungs; ++i) {
        float rungY = scaledBaseY + i * rungHeight;

        glBegin(GL_QUADS);
        glColor3f(0.7f, 0.5f, 0.3f); // Lighter brown for the rungs
        glVertex2f(scaledBaseX + sideWidth, rungY - 0.01f * scaledHeight);            // Bottom-left
        glVertex2f(scaledBaseX + scaledWidth - sideWidth, rungY - 0.01f * scaledHeight);    // Bottom-right
        glVertex2f(scaledBaseX + scaledWidth - sideWidth, rungY + 0.01f * scaledHeight);    // Top-right
        glVertex2f(scaledBaseX + sideWidth, rungY + 0.01f * scaledHeight);            // Top-left
        glEnd();
    }
}


void treelog()
{
    float scaleX = window_width / 800.0f; // Assuming original width was 800
    float scaleY = window_height / 600.0f;

    // Outer log
    glColor3f(0.5, 0.25, 0.0);
    DrawCircle(250 * scaleX, 450 * scaleY, 10 * scaleX, 1000);
    glColor3f(0.5, 0.25, 0.0);
    DrawCircle(270 * scaleX, 450 * scaleY, 10 * scaleX, 1000);
    glColor3f(0.5, 0.25, 0.0);
    DrawCircle(290 * scaleX, 450 * scaleY, 10 * scaleX, 1000);
    glColor3f(0.5, 0.25, 0.0);
    DrawCircle(260 * scaleX, 465 * scaleY, 10 * scaleX, 1000);
    glColor3f(0.5, 0.25, 0.0);
    DrawCircle(280 * scaleX, 465 * scaleY, 10 * scaleX, 1000);

    // Inner log
    glColor3f(0.8, 0.3, 0.0);
    DrawCircle(250 * scaleX, 450 * scaleY, 7 * scaleX, 1000);
    glColor3f(0.8, 0.3, 0.0);
    DrawCircle(270 * scaleX, 450 * scaleY, 7 * scaleX, 1000);
    glColor3f(0.8, 0.3, 0.0);
    DrawCircle(290 * scaleX, 450 * scaleY, 7 * scaleX, 1000);
    glColor3f(0.8, 0.3, 0.0);
    DrawCircle(260 * scaleX, 465 * scaleY, 7 * scaleX, 1000);
    glColor3f(0.8, 0.3, 0.0);
    DrawCircle(280 * scaleX, 465 * scaleY, 7 * scaleX, 1000);
}



void Win()
{
    float scaleX = window_width / 800.0f; // Assuming original width was 800
    float scaleY = window_height / 600.0f; // Assuming original height was 600

    glBegin(GL_QUADS); // Left leg
    glColor3f(1.0, 1.0, 1.0);
    glVertex2i(370 * scaleX, 445 * scaleY); // Bottom-left
    glVertex2i(410 * scaleX, 445 * scaleY); // Bottom-right
    glVertex2i(410 * scaleX, 480 * scaleY); // Top-right
    glVertex2i(370 * scaleX, 480 * scaleY); // Top-left
    glEnd();

    glColor3f(0.81, 0.58, 0.85);
    DrawCircle(390 * scaleX, 462 * scaleY, 14 * scaleX, 1000); // Circle on the leg
}



void displayLevel2() {
    // Clear the window with the background color
    glClear(GL_COLOR_BUFFER_BIT);

    // Set up viewport and projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, window_width, 0, window_height); // Set 2D orthographic projection

    //----------------------------FIRST FLOOR (1)--------------------------------------
    // Calculate panel dimensions (10% of window height)
    float panelHeight = window_height * 0.03f;
    float panelWidth = window_width * 0.8f;

    // Calculate the vertical offset for the brown rectangle (soil)
    float offsetY = window_height * 0.01f; // 10% from the bottom (adjust as needed)
    float centerX = window_width / 2 - panelWidth / 2;

    // Draw sky background (Light blue color to match the main menu)
    glColor3f(0.53f, 0.81f, 0.98f); // Light blue
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);       // Bottom-left corner
    glVertex2f(1920.0f, 0.0f);    // Bottom-right corner
    glVertex2f(1920.0f, 1080.0f); // Top-right corner
    glVertex2f(0.0f, 1080.0f);    // Top-left corner
    glEnd();

    // Draw the brown rectangle (soil)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.0f); // Set rectangle color to brown
    glVertex2i(centerX, offsetY);              // Bottom-left corner
    glVertex2i(centerX, offsetY + panelHeight); // Top-left corner
    glVertex2i(centerX + panelWidth, offsetY + panelHeight); // Top-right corner
    glVertex2i(centerX + panelWidth, offsetY);             // Bottom-right corner
    glEnd();

    // Make the green rectangle thinner (grass)
    float panelHeight2 = window_height * 0.01f;  // Make the green rectangle smaller in height
    float panelWidth2 = window_width * 0.8f;    // Same width as the brown rectangle

    // Calculate the vertical offset for the green rectangle (grass)
    float offsetY2 = offsetY + panelHeight; // Place it right above the brown rectangle
    float centerX2 = window_width / 2 - panelWidth2 / 2;

    // Draw the green rectangle (grass)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); // Set rectangle color to green
    glVertex2i(centerX2, offsetY2);              // Bottom-left corner
    glVertex2i(centerX2, offsetY2 + panelHeight2); // Top-left corner
    glVertex2i(centerX2 + panelWidth2, offsetY2 + panelHeight2); // Top-right corner
    glVertex2i(centerX2 + panelWidth2, offsetY2);             // Bottom-right corner
    glEnd();

    //--------------------------SECOND FLOOR (2)---------------------------------------
    float panelHeight3 = window_height * 0.03f;
    float panelWidth3 = window_width * 0.45f;
    float offsetY3 = window_height * 0.15f; // from bottom
    float offsetX1 = (centerX + panelWidth) - panelWidth3;

    // Draw the brown rectangle (soil)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.0f); // Set rectangle color to brown
    glVertex2i(offsetX1, offsetY3);              // Bottom-left corner
    glVertex2i(offsetX1, offsetY3 + panelHeight3); // Top-left corner
    glVertex2i(offsetX1 + panelWidth3, offsetY3 + panelHeight3); // Top-right corner
    glVertex2i(offsetX1 + panelWidth3, offsetY3);             // Bottom-right corner
    glEnd();

    // Make the green rectangle thinner (grass)
    float panelHeight4 = window_height * 0.01f;  // Make the green rectangle smaller in height
    float panelWidth4 = panelWidth3;    // Same width as the brown rectangle
    float offsetY4 = offsetY3 + panelHeight3; // Place it right above the brown rectangle
    float offsetX2 = offsetX1;

    // Draw the green rectangle (grass)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); // Set rectangle color to green
    glVertex2i(offsetX2, offsetY4);              // Bottom-left corner
    glVertex2i(offsetX2, offsetY4 + panelHeight4); // Top-left corner
    glVertex2i(offsetX2 + panelWidth4, offsetY4 + panelHeight4); // Top-right corner
    glVertex2i(offsetX2 + panelWidth4, offsetY4);             // Bottom-right corner
    glEnd();

    //----------------------------THIRD FLOOR (3)----------------------------------------
    float panelHeight5 = window_height * 0.03f;
    float panelWidth5 = window_width * 0.6f;
    float offsetY5 = window_height * 0.3f; // from bottom
    float centerX3 = centerX;

    // Draw the brown rectangle (soil)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.0f); // Set rectangle color to brown
    glVertex2i(centerX3, offsetY5);              // Bottom-left corner
    glVertex2i(centerX3, offsetY5 + panelHeight5); // Top-left corner
    glVertex2i(centerX3 + panelWidth5, offsetY5 + panelHeight5); // Top-right corner
    glVertex2i(centerX3 + panelWidth5, offsetY5);             // Bottom-right corner
    glEnd();

    // Make the green rectangle thinner (grass)
    float panelHeight6 = window_height * 0.01f;  // Make the green rectangle smaller in height
    float panelWidth6 = panelWidth5;    // Same width as the brown rectangle
    float offsetY6 = offsetY5 + panelHeight5; // Place it right above the brown rectangle
    float centerX4 = centerX3;

    // Draw the green rectangle (grass)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); // Set rectangle color to green
    glVertex2i(centerX4, offsetY6);              // Bottom-left corner
    glVertex2i(centerX4, offsetY6 + panelHeight6); // Top-left corner
    glVertex2i(centerX4 + panelWidth6, offsetY6 + panelHeight6); // Top-right corner
    glVertex2i(centerX4 + panelWidth6, offsetY6);             // Bottom-right corner
    glEnd();

    //----------------------------------FOURTH FLOOR (4)---------------------------------
    float panelHeight7 = window_height * 0.03f;
    float panelWidth7 = window_width * 0.8f;
    float offsetY7 = window_height * 0.5f; // from bottom
    float centerX5 = window_width / 2 - panelWidth7 / 2;

    // Draw the brown rectangle (soil)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.0f); // Set rectangle color to brown
    glVertex2i(centerX5, offsetY7);              // Bottom-left corner
    glVertex2i(centerX5, offsetY7 + panelHeight7); // Top-left corner
    glVertex2i(centerX5 + panelWidth7, offsetY7 + panelHeight7); // Top-right corner
    glVertex2i(centerX5 + panelWidth7, offsetY7);             // Bottom-right corner
    glEnd();

    // Make the green rectangle thinner (grass)
    float panelHeight8 = window_height * 0.01f;  // Make the green rectangle smaller in height
    float panelWidth8 = window_width * 0.8f;    // Same width as the brown rectangle
    float offsetY8 = offsetY7 + panelHeight7; // Place it right above the brown rectangle
    float centerX6 = window_width / 2 - panelWidth8 / 2;

    // Draw the green rectangle (grass)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); // Set rectangle color to green
    glVertex2i(centerX6, offsetY8);              // Bottom-left corner
    glVertex2i(centerX6, offsetY8 + panelHeight8); // Top-left corner
    glVertex2i(centerX6 + panelWidth8, offsetY8 + panelHeight8); // Top-right corner
    glVertex2i(centerX6 + panelWidth8, offsetY8);             // Bottom-right corner
    glEnd();

    //----------------------------------FIFTH FLOOR (5)---------------------------------
    float panelHeight9 = window_height * 0.03f;
    float panelWidth9 = window_width * 0.45f;
    float offsetY9 = window_height * 0.70f; // from bottom
    float centerX9 = window_width / 2 - panelWidth9 / 2;

    // Draw the brown rectangle (soil)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.0f); // Set rectangle color to brown
    glVertex2i(centerX9, offsetY9);              // Bottom-left corner
    glVertex2i(centerX9, offsetY9 + panelHeight9); // Top-left corner
    glVertex2i(centerX9 + panelWidth9, offsetY9 + panelHeight9); // Top-right corner
    glVertex2i(centerX9 + panelWidth9, offsetY9);  // Bottom-right corner
    glEnd();

    // Make the green rectangle thinner (grass)
    float panelHeight10 = window_height * 0.01f;  // Make the green rectangle smaller in height
    float panelWidth10 = window_width * 0.45f;    // Same width as the brown rectangle
    float offsetY10 = offsetY9 + panelHeight9; // Place it right above the brown rectangle
    float offsetX4 = window_width / 2 - panelWidth10 / 2;

    // Draw the green rectangle (grass)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); // Set rectangle color to green
    glVertex2i(offsetX4, offsetY10);              // Bottom-left corner
    glVertex2i(offsetX4, offsetY10 + panelHeight10); // Top-left corner
    glVertex2i(offsetX4 + panelWidth10, offsetY10 + panelHeight10); // Top-right corner
    glVertex2i(offsetX4 + panelWidth10, offsetY10);             // Bottom-right corner
    glEnd();

    //---------------------------------------------LADDER-------------------------------------------------
    //LADDER 1
    float ladderBaseX = 600.0f;   // X-coordinate of the ladder's base
    float ladderBaseY = 30.0f;    // Y-coordinate of the ladder's base
    float ladderWidth = 50.0f;    // Width of the ladder
    float ladderHeight = 78.0f;  // Height of the ladder
    int numRungs = 7;            // Number of rungs on the ladder

    drawLadder(ladderBaseX, ladderBaseY, ladderWidth, ladderHeight, numRungs);

    //LADDER 2
    float ladderBaseX2 = 390.0f;
    float ladderBaseY2 = 114.0f;
    float ladderWidth2 = 50.0f;
    float ladderHeight2 = 83.0f;
    int numRungs2 = 7;

    drawLadder(ladderBaseX2, ladderBaseY2, ladderWidth2, ladderHeight2, numRungs2);

    //LADDER 3
    float ladderBaseX3 = 180.0f;
    float ladderBaseY3 = 204.0f;
    float ladderWidth3 = 50.0f;
    float ladderHeight3 = 110.0f;
    int numRungs3 = 8;

    drawLadder(ladderBaseX3, ladderBaseY3, ladderWidth3, ladderHeight3, numRungs3);

    //LADDER 4
    float ladderBaseX4 = 500.0f;
    float ladderBaseY4 = 325.0f;
    float ladderWidth4 = 50.0f;
    float ladderHeight4 = 111.0f;
    int numRungs4 = 8;

    //barrel first platform
    // Draw the moving barrel
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the barrel
    float barrelWidth = 50.0f;    // Width of the barrel
    float barrelHeight = 75.0f;  // Height of the barrel
    glBegin(GL_QUADS);
    glVertex2f(level2barrelX_1 - barrelWidth / 2, level2barrelY_1); // Bottom-left corner
    glVertex2f(level2barrelX_1 + barrelWidth / 2, level2barrelY_1); // Bottom-right corner
    glVertex2f(level2barrelX_1 + barrelWidth / 2, level2barrelY_1 + barrelHeight); // Top-right corner
    glVertex2f(level2barrelX_1 - barrelWidth / 2, level2barrelY_1 + barrelHeight); // Top-left corner
    glEnd();

    //barrel second platform
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the barrel
    float level2barrelWidth_2 = 50.0f;    // Width of the barrel
    float level2barrelHeight_2 = 75.0f;  // Height of the barrel
    glBegin(GL_QUADS);
    glVertex2f(level2barrelX_2 - barrelWidth / 2, level2barrelY_2); // Bottom-left corner
    glVertex2f(level2barrelX_2 + barrelWidth / 2, level2barrelY_2); // Bottom-right corner
    glVertex2f(level2barrelX_2 + barrelWidth / 2, level2barrelY_2 + barrelHeight); // Top-right corner
    glVertex2f(level2barrelX_2 - barrelWidth / 2, level2barrelY_2 + barrelHeight); // Top-left corner
    glEnd();

    //

    //barrel third platform
    glColor3f(0.5f, 0.2f, 0.0f); // Brown for the barrel
    float level2barrelWidth_3 = 50.0f;    // Width of the barrel
    float level2barrelHeight_3 = 75.0f;  // Height of the barrel
    glBegin(GL_QUADS);
    glVertex2f(level2barrelX_3 - barrelWidth / 2, level2barrelY_3); // Bottom-left corner
    glVertex2f(level2barrelX_3 + barrelWidth / 2, level2barrelY_3); // Bottom-right corner
    glVertex2f(level2barrelX_3 + barrelWidth / 2, level2barrelY_3 + barrelHeight); // Top-right corner
    glVertex2f(level2barrelX_3 - barrelWidth / 2, level2barrelY_3 + barrelHeight); // Top-left corner
    glEnd();



    drawLadder(ladderBaseX4, ladderBaseY4, ladderWidth4, ladderHeight4, numRungs4);
    tree();
    Win();
    treelog();


    barney();


    glFlush(); // Render the scene

}

void displayPopupMenu() {
    if (!isPopupVisible) return;

    // Draw a semi-transparent background
    glColor4f(0.0f, 0.0f, 0.0f, 0.8f); // Black with transparency
    glBegin(GL_QUADS);
    glVertex2f(465.0f, 360.0f);
    glVertex2f(1440.0f, 360.0f);
    glVertex2f(1440.0f, 690.0f);
    glVertex2f(465.0f, 690.0f);
    glEnd();

    // Draw buttons
    drawButton("Back to Menu (1)", 760.0f, 600.0f, 300.0f, 50.0f, 0.7f, 0.0f, 0.0f);
    drawButton("Continue Game (2)", 760.0f, 500.0f, 300.0f, 50.0f, 0.0f, 0.7f, 0.0f);
    drawButton("Skip to Next Level (3)", 760.0f, 400.0f, 300.0f, 50.0f, 1.0f, 1.0f, 1.0f); // Blue button
}



// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen


    if (currentPage == 0) {
        displayMainMenu();
    }
    else if (currentPage == 1) {
        displayNewGamePage();
    }
    else if (currentPage == 2) {
        //displaySettings();
    }
    else if (currentPage == 3)
    {
        displayDemoGame();
    }
    else if (currentPage == 4) {
        displayLevel2();
    }

    if (isPopupVisible) {
        displayPopupMenu();
    }


    glFlush(); // Render the frame
}

// Timer callback for updating clouds
void timer(int value) {
    updateClouds();
    glutTimerFunc(16, timer, 0); // Call again after ~16ms (60 FPS)
}

void navigateToNewGame() {
    currentPage = 1; // Set the new current page if still needed
    glutPostRedisplay();
}

void navigateToSettings() {
    currentPage = 2; // Set the new current page if still needed
    glutPostRedisplay();
}



void navigateToDemoGame() {
    currentPage = 3;
    glutPostRedisplay();
}




void keyboard(unsigned char key, int x, int y) {


    if (isPopupVisible) {
        // Handle keys for the popup menu
        switch (key) {
        case '1': // Back to menu
            isPopupVisible = false;
            navigateToMainMenu();
            break;
        case '2': // Continue game
            isPopupVisible = false;
            glutPostRedisplay();
            break;
        case '3': // Skip to next level
            isPopupVisible = false;
            navigatetoLevel2();
            break;
        case 27: // Escape key
            std::cout << "Exiting the application." << std::endl;
            exit(0); // Exit the application
            break;
        default:
            break;

        }
    }
    else switch (key) {

    case 'w': // Move up
    case 'W':

        for (const auto& ladder : activeLadders) {
            if (characterX >= ladder.xStart && characterX <= ladder.xEnd &&
                characterY >= ladder.yStart && characterY <= ladder.yEnd) {
                atLadder = true;
                break;
            }
        }
        if (atLadder) {
            characterY += moveSpeed;
        }
        break;
    case 'a': // Move left
    case 'A':
        characterX -= moveSpeed;
        break;
    case 's': // Move down
    case 'S':
        for (const auto& ladder : activeLadders) {
            if (characterX >= ladder.xStart && characterX <= ladder.xEnd &&
                characterY >= ladder.yStart && characterY <= ladder.yEnd) {
                atLadder = true;
                break;
            }
        }
        if (atLadder) {
            characterY -= moveSpeed;
        }
    case 'd': // Move right
    case 'D':
        characterX += moveSpeed;
        break;
    case ' ': // Spacebar to jump
        if (!isJumping) {
            isJumping = true;
            jumpVelocity = jumpStrength;
        }
        break;
    case 'g':
        navigateToDemoGame();
        break;
    case 'n':
        navigateToNewGame();
        break;
    case 'x':
        navigateToSettings();
        break;
    case 'p':
        isPopupVisible = !isPopupVisible;
        glutPostRedisplay();
        break;
    case 27: //escape key
        std::cout << "Exiting the application." << std::endl;
        exit(0); // Exit the application
        break;
    case '1':
        navigateToMainMenu();
        break;
    default: break;
    }

}



// Reshape callback
void reshape(int w, int h) {
    glViewport(0, 0, w, h); // Match the viewport to the window size
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1920.0, 0.0, 1080.0); // Set orthographic projection to match the design resolution
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv); // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // Set the display mode
    glutInitWindowSize(1920, 1080); // Set the initial window size
    glutCreateWindow("Catch the Pembalak"); // Create the window with a title

    initClouds();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // Register callback functions
    glutDisplayFunc(display); // Display callback
    glutReshapeFunc(reshape); // Reshape callback
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, updateBarrel, 0);
    glutTimerFunc(16, timer, 0);     // Set timer callback


    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Set the clear color to black

    glutMainLoop(); // Start the GLUT main loop
    return 0; // This line will never be reached
}




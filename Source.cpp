//#define GLEW_STATIC
//#include <iostream>
//#include <GL/glew.h>
//#include <GLFW/glfw3.h>//INPUT KEYBOARD,mousw
//#include <cmath>
//#include <vector>
//#include <cstdlib>
//#include <ctime>
//#include <string>
//
//// ============================================================
//// GAME SETTINGS - Global configuration variables
//// ============================================================
//// I chose to use global variables for game state management because
//// they need to be accessible across multiple functions (render, update, etc.)
//// In a larger project, I would encapsulate these in a Game class.
//
//const float PI = 3.14159265359f;  // Mathematical constant for angle calculations
//float planetX = 0.0f, planetY = 0.0f;  // Planet position (center of screen)
//float gunAngle = 0.0f;  // Current cannon angle in radians, updated by mouse position
//
//int kills = 0;  // Track number of enemies destroyed
//int level = 1;  // Current difficulty level
//const int MAX_LEVEL = 10;  // Game win condition: reach level 10
//
//float baseSpeed = 0.4f;  // Base movement speed for enemies
//float spawnRate = 1.8f;  // Time between enemy spawns (in seconds)
//
//bool gameOver = false;  // Flag: true when enemy reaches planet
//bool gameWon = false;   // Flag: true when player reaches level 10
//bool showLevelUp = false;  // Controls the "LEVEL UP!" banner display
//float levelUpTimer = 0.0f;  // Countdown timer for the level-up banner i mean by it when level up message appear
//
//// Game balance constants - carefully tuned for increasing difficulty
//const int KILLS_PER_LEVEL = 10;  // Enemies to destroy before leveling up
//const float SPEED_INCREASE_PER_LEVEL = 0.05f;  // Small speed boost each level
//
//// ============================================================
//// STRUCTS - Data structures for game entities
//// ============================================================
//// I used structs instead of classes because they're simpler and
//// all members are public by default, which is fine for these data containers.
//
//struct Bullet {
//    float x, y;      // Position in 2D space i mean the bullet on screen
//    float dx, dy;    // Velocity vector (direction + speed) // if dx=2 bulletmove 2 unit
//    bool active;     // If false, bullet is "dead" and should be ignored
//    // I use an 'active' flag instead of deleting from the vector
//    // to avoid memory allocation overhead during gameplay
//};
//
//struct Enemy {
//    float x, y;      // Position in 2D space
//    float speed;     // How fast this enemy moves toward the planet
//    bool active;     // If false, enemy is destroyed
//    float r, g, b;   // RGB color values for visual variety
//    // Each enemy stores its own color so it stays consistent
//    // throughout its lifetime (doesn't change every frame)
//};
//
//struct Button {
//    float x, y;  // Center position
//    float w, h;  // Width and height
//    // Simple rectangle struct for click detection
//};
//
//// Dynamic containers for game entities
//std::vector<Bullet> bullets;  // All active bullets
//std::vector<Enemy> enemies;   // All active enemies
//float spawnTimer = 0.0f;  // Accumulator for spawn timing
//
//// Restart button - positioned below the game-over panel
//// Coordinates are in normalized space (-1 to 1)
//Button restartBtn = { 0.0f, -0.22f, 0.6f, 0.2f };
//
//// ============================================================
//// HELPER FUNCTIONS - Reusable drawing utilities
//// ============================================================
//// These functions abstract away low-level OpenGL calls
//// making the main rendering code cleaner and more readable.
//
///**
// * Draws a filled circle using a triangle fan.
// *
// * @param cx, cy - Center coordinates
// * @param r - Radius of the circle
// * @param num_segments - Number of triangles (higher = smoother)
// *
// * Technique: I approximate a circle by drawing many triangles
// * radiating from the center. This is a common technique in
// * legacy OpenGL for drawing smooth shapes.
// */
//void drawCircle(float cx, float cy, float r, int num_segments) {
//    glBegin(GL_TRIANGLE_FAN);
//    // Start at the center, then draw triangles around the perimeter
//    for (int ii = 0; ii < num_segments; ii++) {
//        // Calculate angle for this vertex
//        float theta = 2.0f * PI * float(ii) / float(num_segments);//give the x and y cordinate
//        // Convert polar coordinates to Cartesian
//        glVertex2f(r * cosf(theta) + cx, r * sinf(theta) + cy);
//    }
//    glEnd();
//}
//
///**
// * Draws a single line segment between two points.
// *
// * @param x1, y1 - Starting point
// * @param x2, y2 - Ending point
// *
// * Used as a primitive for building text characters.
// */
//void drawLine(float x1, float y1, float x2, float y2) {
//    glBegin(GL_LINES);
//    glVertex2f(x1, y1);
//    glVertex2f(x2, y2);
//    glEnd();
//}
//
//// Forward declaration: tells compiler drawText exists
//// This allows drawTextCentered to call drawText even though
//// drawText is defined later in the file.
//void drawText(float x, float y, std::string text, float scale);
//
///**
// * Draws a filled rectangle centered at (x, y).
// *
// * @param x, y - Center position
// * @param w, h - Width and height
// *
// * Used for the cannon body, game panels, and buttons.
// */
//void drawRect(float x, float y, float w, float h) {
//    glBegin(GL_QUADS);
//    // Draw four corners in counter-clockwise order
//    glVertex2f(x - w / 2, y - h / 2);  // Bottom-left
//    glVertex2f(x + w / 2, y - h / 2);  // Bottom-right
//    glVertex2f(x + w / 2, y + h / 2);  // Top-right
//    glVertex2f(x - w / 2, y + h / 2);  // Top-left
//    glEnd();
//}
//
///**
// * Draws just the outline of a rectangle (not filled).
// *
// * @param x, y - Center position
// * @param w, h - Width and height
// *
// * Used for the game-over panel border and button outlines
// * to give a cleaner, more polished look.
// */
//void drawRectOutline(float x, float y, float w, float h) {
//    glBegin(GL_LINE_LOOP);  // LINE_LOOP automatically connects last vertex to first
//    glVertex2f(x - w / 2, y - h / 2);
//    glVertex2f(x + w / 2, y - h / 2);
//    glVertex2f(x + w / 2, y + h / 2);
//    glVertex2f(x - w / 2, y + h / 2);
//    glEnd();
//}
//
///**
// * Calculates the approximate width of a text string.
// *
// * @param text - The string to measure
// * @param scale - The scale factor used for rendering
// * @return Width in world coordinates
// *
// * This is used for centering text. Without knowing the width,
// * we couldn't center text because drawText draws from left to right.
// *
// * Note: Each character is 1 unit wide, spaces are 0.8 units wide.
// * This matches the glTranslatef calls in drawText().
// */
//float getTextWidth(const std::string& text, float scale) {
//    float width = 0.0f;
//    for (char c : text) {
//        // Spaces are slightly narrower than other characters
//        width += (c == ' ') ? 0.8f * scale : 1.0f * scale;
//    }
//    return width;
//}
//
///**
// * Draws text centered at position (x, y).
// *
// * @param x, y - Center position for the text
// * @param text - The string to draw
// * @param scale - Size multiplier
// *
// * This is a convenience wrapper around drawText that
// * automatically calculates the left offset needed for centering.
// */
//void drawTextCentered(float x, float y, const std::string& text, float scale) {
//    float w = getTextWidth(text, scale);
//    // Shift left by half the width to center the text
//    drawText(x - w / 2.0f, y, text, scale);
//}
//
//// ============================================================
//// TEXT DRAWING - Custom bitmap font implementation
//// ============================================================
//// I built a complete text rendering system from scratch using
//// only line segments and circles. This demonstrates understanding
//// of coordinate systems and matrix transformations.
//// 
//// Each character is drawn inside a 1x1 bounding box.
//// After drawing each character, we translate right by 1 unit
//// (or 0.8 for spaces) so characters don't overlap.
////
//// This approach avoids needing external font files or libraries
//// and works purely with OpenGL primitives.
//
//void drawText(float x, float y, std::string text, float scale) {
//    glPushMatrix();  // Save current transformation state
//    glTranslatef(x, y, 0.0f);  // Move to text start position
//    glScalef(scale, scale, 1.0f);  // Apply uniform scaling
//
//    // Process each character in the string
//    for (char c : text) {
//        if (c == ' ') {
//            // Space: just skip ahead without drawing
//            glTranslatef(0.8f, 0.0f, 0.0f);
//            continue;
//        }
//
//        // Each digit fits inside a 1x1 box with (0,0) at bottom-left
//        if (c == '0') {
//            drawLine(0, 0, 0, 1); drawLine(0, 1, 1, 1);
//            drawLine(1, 1, 1, 0); drawLine(1, 0, 0, 0);
//        }
//        if (c == '1') { drawLine(0.5, 0, 0.5, 1); }
//        if (c == '2') {
//            drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0.5);
//            drawLine(1, 0.5, 0, 0.5); drawLine(0, 0.5, 0, 0);
//            drawLine(0, 0, 1, 0);
//        }
//        if (c == '3') {
//            drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0);
//            drawLine(1, 0, 0, 0); drawLine(0, 0.5, 1, 0.5);
//        }
//        if (c == '4') {
//            drawLine(0, 1, 0, 0.5); drawLine(0, 0.5, 1, 0.5);
//            drawLine(1, 1, 1, 0);
//        }
//        if (c == '5') {
//            drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0.5);
//            drawLine(0, 0.5, 1, 0.5); drawLine(1, 0.5, 1, 0);
//            drawLine(1, 0, 0, 0);
//        }
//        if (c == '6') {
//            drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0);
//            drawLine(0, 0, 1, 0); drawLine(1, 0, 1, 0.5);
//            drawLine(1, 0.5, 0, 0.5);
//        }
//        if (c == '7') { drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0); }
//        if (c == '8') {
//            drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0);
//            drawLine(1, 0, 0, 0); drawLine(0, 0, 0, 1);
//            drawLine(0, 0.5, 1, 0.5);
//        }
//        if (c == '9') {
//            drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0);
//            drawLine(1, 0, 0, 0); drawLine(0, 0, 0, 0.5);
//            drawLine(0, 0.5, 1, 0.5);
//        }
//
//        // UPPERCASE LETTERS - I added all letters needed for game messages
//        // 'C' is new - needed for "CONGRATULATIONS"
//        if (c == 'Y') { drawLine(0, 1, 0.5, 0.5); drawLine(0.5, 0.5, 1, 1); drawLine(0.5, 0.5, 0.5, 0); }
//        if (c == 'O') { drawLine(0, 0, 0, 1); drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0); drawLine(1, 0, 0, 0); }
//        if (c == 'U') { drawLine(0, 1, 0, 0); drawLine(0, 0, 1, 0); drawLine(1, 0, 1, 1); }
//        if (c == 'L') { drawLine(0, 1, 0, 0); drawLine(0, 0, 1, 0); }
//        if (c == 'S') { drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0.5); drawLine(0, 0.5, 1, 0.5); drawLine(1, 0.5, 1, 0); drawLine(1, 0, 0, 0); }
//        if (c == 'E') { drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0); drawLine(0, 0, 1, 0); drawLine(0, 0.5, 0.8, 0.5); }
//        if (c == 'R') { drawLine(0, 1, 0, 0); drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0.5); drawLine(1, 0.5, 0, 0.5); drawLine(0.5, 0.5, 1, 0); }
//        if (c == 'A') { drawLine(0, 0, 0.5, 1); drawLine(0.5, 1, 1, 0); drawLine(0.2, 0.5, 0.8, 0.5); }
//        if (c == 'G') { drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0); drawLine(0, 0, 1, 0); drawLine(1, 0, 1, 0.5); drawLine(1, 0.5, 0.7, 0.5); }
//        if (c == 'N') { drawLine(0, 0, 0, 1); drawLine(0, 1, 1, 0); drawLine(1, 0, 1, 1); }
//        if (c == 'T') { drawLine(0, 1, 1, 1); drawLine(0.5, 0, 0.5, 1); }
//        if (c == 'K') { drawLine(0, 0, 0, 1); drawLine(0, 0.5, 1, 1); drawLine(0, 0.5, 1, 0); }
//        if (c == 'I') { drawLine(0.5, 0, 0.5, 1); }
//        if (c == 'P') { drawLine(0, 0, 0, 1); drawLine(0, 1, 1, 1); drawLine(1, 1, 1, 0.5); drawLine(1, 0.5, 0, 0.5); }
//        if (c == 'D') { drawLine(0, 0, 0, 1); drawLine(0, 1, 0.7, 1); drawLine(0.7, 1, 1, 0.7); drawLine(1, 0.7, 1, 0.3); drawLine(1, 0.3, 0.7, 0); drawLine(0.7, 0, 0, 0); }
//        if (c == 'M') { drawLine(0, 0, 0, 1); drawLine(0, 1, 0.5, 0.4); drawLine(0.5, 0.4, 1, 1); drawLine(1, 1, 1, 0); }
//        if (c == 'V') { drawLine(0, 1, 0.5, 0); drawLine(0.5, 0, 1, 1); }
//        if (c == 'C') { drawLine(1, 1, 0, 1); drawLine(0, 1, 0, 0); drawLine(0, 0, 1, 0); }
//
//        // Punctuation - for game messages
//        if (c == '!') { drawLine(0.5, 0.0, 0.5, 0.7); drawLine(0.4, 0.9, 0.6, 0.9); }
//        if (c == '.') { drawCircle(0.5, 0.0, 0.1, 10); }
//
//        // Move to the right for the next character
//        glTranslatef(1.0f, 0.0f, 0.0f);
//    }
//    glPopMatrix();  // Restore the previous transformation state
//}
//
//// ============================================================
//// GAME INITIALIZATION
//// ============================================================
///**
// * Resets all game state to initial values.
// * Called when the game starts and when the player clicks "TRY AGAIN".
// *
// * This function ensures a clean slate by:
// * 1. Seeding the random number generator with current time
// * 2. Resetting all position, score, and level variables
// * 3. Clearing all bullets and enemies
// */
//void initGame() {
//    // Seed random number generator with current time
//    // This ensures different random values each game session
//    srand(static_cast<unsigned>(time(0)));
//
//    // Reset game state
//    planetX = 0.0f; planetY = 0.0f;
//    gunAngle = 0.0f;
//    kills = 0;
//    level = 1;
//    gameOver = false;
//    gameWon = false;
//    baseSpeed = 0.4f;
//    spawnRate = 1.8f;
//
//    // Clear all dynamic entities
//    bullets.clear();
//    enemies.clear();
//}
//
//// ============================================================
//// WINDOW RESIZE HANDLING
//// ============================================================
///**
// * Handles window resize events to maintain a square aspect ratio.
// *
// * @param window - The GLFW window
// * @param width, height - New framebuffer dimensions in pixels
// *
// * This is critical for the game's visual consistency. Without this,
// * the game would stretch or squash when the window is resized.
// *
// * My approach:
// * 1. Find the smallest dimension (width or height)
// * 2. Use that as the size of a square viewport
// * 3. Center the square in the window with offsets
// *
// * This keeps the game looking exactly the same regardless of
// * window size, including fullscreen mode.
// */
//void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
//    int squareSize = (width < height) ? width : height;
//    int xOffset = (width - squareSize) / 2;
//    int yOffset = (height - squareSize) / 2;
//    glViewport(xOffset, yOffset, squareSize, squareSize);
//}
//
///**
// * Converts screen pixel coordinates to game world coordinates.
// *
// * @param window - The GLFW window
// * @param mouseX, mouseY - Raw pixel coordinates from GLFW
// * @param worldX, worldY - Output: normalized coordinates (-1 to 1)
// *
// * This function is essential for:
// * 1. Aiming the cannon with the mouse
// * 2. Detecting button clicks
// *
// * The conversion accounts for the square viewport centering
// * done in framebuffer_size_callback(), so mouse position
// * always maps correctly to the game world.
// */
//void getWorldCoords(GLFWwindow* window, double mouseX, double mouseY, float& worldX, float& worldY) {
//    int width, height;
//    glfwGetWindowSize(window, &width, &height);
//
//    // Calculate square viewport dimensions (same as in framebuffer_size_callback)
//    int squareSize = (width < height) ? width : height;
//    int xOffset = (width - squareSize) / 2;
//    int yOffset = (height - squareSize) / 2;
//
//    // Convert to coordinates relative to the viewport
//    double relX = mouseX - xOffset;
//    double relY = mouseY - yOffset;
//
//    // Map from pixel coordinates to normalized device coordinates (-1 to 1)
//    worldX = (float)((relX / squareSize) * 2.0 - 1.0);
//    worldY = (float)(1.0 - (relY / squareSize) * 2.0);  // Y is inverted (screen origin at top-left)
//}
//
//// ============================================================
//// MOUSE BUTTON HANDLER
//// ============================================================
///**
// * Handles mouse click events for the restart button.
// *
// * @param window - The GLFW window
// * @param button - Which mouse button was pressed
// * @param action - GLFW_PRESS or GLFW_RELEASE
// * @param mods - Modifier keys (shift, ctrl, etc.)
// *
// * This callback only activates when:
// * 1. Left mouse button is pressed
// * 2. Game is in game-over or game-won state
// * 3. Click is within the restart button's bounding box
// *
// * When all conditions are met, it calls initGame() to restart.
// */
//void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
//    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && (gameOver || gameWon)) {
//        double mouseX, mouseY;
//        glfwGetCursorPos(window, &mouseX, &mouseY);
//
//        float worldX, worldY;
//        getWorldCoords(window, mouseX, mouseY, worldX, worldY);
//
//        // Check if click is inside the restart button rectangle
//        if (worldX >= restartBtn.x - restartBtn.w / 2 &&
//            worldX <= restartBtn.x + restartBtn.w / 2 &&
//            worldY >= restartBtn.y - restartBtn.h / 2 &&
//            worldY <= restartBtn.y + restartBtn.h / 2) {
//            initGame();  // Reset the game
//        }
//    }
//}
//
//// ============================================================
//// RENDER FUNCTION
//// ============================================================
///**
// * Draws everything to the screen, called once per frame.
// *
// * Rendering order matters: objects drawn later appear on top.
// * The rendering sequence is carefully ordered to achieve proper layering:
// *
// * 1. Background (stars) - deepest layer
// * 2. Bullets - projectiles
// * 3. Enemies - targets
// * 4. Planet and cannon - player assets
// * 5. HUD (Level/Kills) - always visible overlay
// * 6. Level-up banner - temporary notification
// * 7. Game over/win overlay - topmost layer when game ends
// */
//void render() {
//    // --- 1. BACKGROUND ---
//    // Dark blue deep-space background
//    glClearColor(0.05f, 0.05f, 0.15f, 1.0f);
//    glClear(GL_COLOR_BUFFER_BIT);
//
//    // Draw random twinkling stars (50 white dots)
//    // Each frame, random positions are regenerated, creating a twinkle effect
//    glColor3f(1.0f, 1.0f, 1.0f);
//    for (int i = 0; i < 50; i++) {
//        glPointSize(1.5f);
//        glBegin(GL_POINTS);
//        // Generate random positions in the range -1 to 1
//        glVertex2f((rand() % 200 - 100) / 100.0f, (rand() % 200 - 100) / 100.0f);
//        glEnd();
//    }
//
//    // --- 2. BULLETS ---
//    // Yellow laser projectiles
//    glColor3f(1.0f, 1.0f, 0.0f);
//    for (const auto& b : bullets) {
//        if (b.active) drawCircle(b.x, b.y, 0.03f, 10);
//    }
//
//    // --- 3. ENEMIES ---
//    // Each enemy has its own color stored in the struct
//    for (const auto& e : enemies) {
//        if (e.active) {
//            glColor3f(e.r, e.g, e.b);  // Use enemy's stored color
//            glBegin(GL_TRIANGLES);
//            // Draw an equilateral triangle pointing upward
//            glVertex2f(e.x, e.y + 0.08f);          // Top vertex
//            glVertex2f(e.x - 0.08f, e.y - 0.08f);  // Bottom-left
//            glVertex2f(e.x + 0.08f, e.y - 0.08f);  // Bottom-right
//            glEnd();
//        }
//    }
//
//    // --- 4. PLANET ---
//    // Blue planet with a highlight for depth
//    glColor3f(0.2f, 0.5f, 1.0f);  // Main blue color
//    drawCircle(planetX, planetY, 0.15f, 30);
//    glColor3f(0.8f, 0.9f, 1.0f);  // Light blue highlight
//    drawCircle(planetX - 0.05f, planetY + 0.05f, 0.04f, 10);  // Offset to simulate 3D
//
//    // --- 5. CANNON ---
//    // Rotate to follow mouse cursor
//    glColor3f(0.8f, 0.8f, 0.8f);  // Light gray
//    glPushMatrix();
//    glTranslatef(planetX, planetY, 0.0f);  // Move to planet center
//    glRotatef(gunAngle * 180.0f / PI, 0.0f, 0.0f, 1.0f);  // Rotate by gun angle
//    drawRect(0.12f, 0.0f, 0.15f, 0.04f);  // Barrel shape
//    glPopMatrix();
//
//    // --- 6. HUD (Heads-Up Display) ---
//    // Always visible in top-left corner
//    glColor3f(1.0f, 1.0f, 1.0f);  // White text
//    drawText(-0.95f, 0.90f, "LEVEL " + std::to_string(level), 0.08f);
//    drawText(-0.95f, 0.78f, "KILLS " + std::to_string(kills), 0.08f);
//
//    // --- 7. LEVEL-UP BANNER ---
//    // Flashes briefly when player levels up
//    if (showLevelUp) {
//        glColor3f(0.0f, 1.0f, 1.0f);  // Cyan text
//        drawText(-0.45f, 0.2f, "LEVEL UP!", 0.15f);
//        glColor3f(0.8f, 0.8f, 0.8f);  // Gray subtext
//        drawText(-0.22f, -0.1f, "Level " + std::to_string(level), 0.1f);
//    }
//
//    // --- 8. GAME OVER / WIN OVERLAY ---
//    if (gameOver || gameWon) {
//        // Enable blending for transparent overlay
//        glEnable(GL_BLEND);
//        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//        // Dark semi-transparent overlay covering the whole screen
//        glColor4f(0.0f, 0.0f, 0.0f, 0.65f);
//        drawRect(0.0f, 0.0f, 2.2f, 2.2f);
//
//        // Panel background - dark rounded box
//        glColor4f(0.08f, 0.08f, 0.18f, 0.95f);
//        drawRect(0.0f, 0.05f, 1.3f, 0.9f);
//
//        // Panel border - cyan outline for sci-fi look
//        glColor3f(0.2f, 0.9f, 1.0f);
//        drawRectOutline(0.0f, 0.05f, 1.3f, 0.9f);
//
//        if (gameWon) {
//            // --- WIN SCREEN ---
//            // Gold "CONGRATULATIONS!" message
//            glColor3f(1.0f, 0.9f, 0.0f);
//            drawTextCentered(0.0f, 0.32f, "CONGRATULATIONS!", 0.10f);
//            drawTextCentered(0.0f, 0.18f, "YOU FINISHED THE GAME!", 0.09f);
//
//            // Final stats
//            glColor3f(0.85f, 0.9f, 1.0f);
//            drawTextCentered(0.0f, 0.04f, "LEVEL " + std::to_string(level), 0.08f);
//            drawTextCentered(0.0f, -0.08f, "KILLS " + std::to_string(kills), 0.08f);
//        }
//        else {
//            // --- GAME OVER SCREEN ---
//            // Red warning text
//            glColor3f(1.0f, 0.3f, 0.2f);
//            drawTextCentered(0.0f, 0.32f, "GAME OVER", 0.13f);
//
//            // Stats
//            glColor3f(0.85f, 0.9f, 1.0f);
//            drawTextCentered(0.0f, 0.12f, "LEVEL " + std::to_string(level), 0.08f);
//            drawTextCentered(0.0f, 0.0f, "KILLS " + std::to_string(kills), 0.08f);
//        }
//
//        // --- RESTART BUTTON ---
//        // Green button with lighter border
//        glColor3f(0.1f, 0.65f, 0.25f);  // Dark green fill
//        drawRect(restartBtn.x, restartBtn.y, restartBtn.w, restartBtn.h);
//        glColor3f(0.7f, 1.0f, 0.8f);  // Light green border
//        drawRectOutline(restartBtn.x, restartBtn.y, restartBtn.w, restartBtn.h);
//
//        // Button label
//        glColor3f(1.0f, 1.0f, 1.0f);  // White text
//        drawTextCentered(restartBtn.x, restartBtn.y - 0.025f, "TRY AGAIN", 0.05f);
//
//        glDisable(GL_BLEND);
//    }
//}
//
//// ============================================================
//// UPDATE LOGIC
//// ============================================================
///**
// * Updates game state each frame.
// *
// * @param deltaTime - Time elapsed since last frame (in seconds)
// *
// * This is where all the game logic happens:
// * - Level progression
// * - Movement of bullets and enemies
// * - Collision detection
// * - Enemy spawning
// * - Win/loss conditions
// *
// * Using deltaTime ensures consistent behavior at any frame rate.
// */
//void update(float deltaTime) {
//    // Don't update if game is over or won
//    if (gameOver || gameWon) return;
//
//    // --- LEVEL PROGRESSION ---
//    // Check if player has killed enough enemies to level up
//    if (kills > 0 && kills % KILLS_PER_LEVEL == 0) {
//        if (level >= MAX_LEVEL) {
//            gameWon = true;  // Player reached level 10 - they win!
//            return;  // Stop updating
//        }
//
//        // Apply level-up changes
//        level++;
//        baseSpeed += SPEED_INCREASE_PER_LEVEL;  // Enemies get faster
//        spawnRate -= 0.1f;  // Enemies spawn more frequently
//        if (spawnRate < 0.8f) spawnRate = 0.8f;  // Cap minimum spawn interval
//        kills++;  // Increment kills to prevent immediate re-triggering
//        showLevelUp = true;
//        levelUpTimer = 2.0f;  // Show banner for 2 seconds
//    }
//
//    // Countdown the level-up banner timer
//    if (showLevelUp) {
//        levelUpTimer -= deltaTime;
//        if (levelUpTimer <= 0.0f) showLevelUp = false;
//    }
//
//    // --- UPDATE BULLETS ---
//    for (auto& b : bullets) {
//        if (b.active) {
//            // Move by velocity * time
//            b.x += b.dx * deltaTime;
//            b.y += b.dy * deltaTime;
//            // Deactivate if off-screen (with some margin)
//            if (b.x < -1.5f || b.x > 1.5f || b.y < -1.5f || b.y > 1.5f) {
//                b.active = false;
//            }
//        }
//    }
//
//    // --- UPDATE ENEMIES ---
//    for (auto& e : enemies) {
//        if (e.active) {
//            // Calculate vector pointing toward planet
//            float dx = planetX - e.x;
//            float dy = planetY - e.y;
//            float dist = sqrtf(dx * dx + dy * dy);
//
//            if (dist > 0.01f) {
//                // Normalize and move toward planet
//                e.x += (dx / dist) * e.speed * deltaTime;
//                e.y += (dy / dist) * e.speed * deltaTime;
//            }
//
//            // Check if enemy reached planet
//            if (dist < 0.25f) {
//                gameOver = true;  // Enemy reached planet -> game over
//            }
//        }
//    }
//
//    // --- COLLISION DETECTION: Bullets vs Enemies ---
//    for (auto& b : bullets) {
//        if (!b.active) continue;
//        for (auto& e : enemies) {
//            if (!e.active) continue;
//
//            // Calculate distance between bullet and enemy
//            float dx = b.x - e.x;
//            float dy = b.y - e.y;
//            if (sqrtf(dx * dx + dy * dy) < 0.15f) {
//                // Hit! Deactivate both
//                b.active = false;
//                e.active = false;
//                kills += 1;  // Increment kill counter
//                break;  // Bullet can only hit one enemy
//            }
//        }
//    }
//
//    // --- SPAWN NEW ENEMIES ---
//    spawnTimer += deltaTime;
//    if (spawnTimer > spawnRate) {
//        spawnTimer = 0.0f;  // Reset timer
//
//        Enemy e;
//        // Spawn from random edge of screen
//        int side = rand() % 3;
//        if (side == 0) {
//            e.x = -1.0f;  // Left edge
//            e.y = (rand() % 200 - 100) / 100.0f;  // Random Y
//        }
//        else if (side == 1) {
//            e.x = 1.0f;  // Right edge
//            e.y = (rand() % 200 - 100) / 100.0f;
//        }
//        else {
//            e.x = (rand() % 200 - 100) / 100.0f;  // Random X
//            e.y = 1.0f;  // Top edge
//        }
//
//        // Speed: base + random variation
//        e.speed = baseSpeed + (rand() % 30 / 100.0f);
//        e.active = true;
//
//        // Assign random color from 4 options: Red, Blue, Green, Yellow
//        int colorChoice = rand() % 4;
//        if (colorChoice == 0) { e.r = 1.0f; e.g = 0.0f; e.b = 0.0f; }  // Red
//        else if (colorChoice == 1) { e.r = 0.0f; e.g = 0.0f; e.b = 1.0f; }  // Blue
//        else if (colorChoice == 2) { e.r = 0.0f; e.g = 1.0f; e.b = 0.0f; }  // Green
//        else { e.r = 1.0f; e.g = 1.0f; e.b = 0.0f; }  // Yellow
//
//        enemies.push_back(e);  // Add to vector
//    }
//}
//
//// ============================================================
//// MAIN FUNCTION
//// ============================================================
///**
// * Program entry point.
// *
// * Sets up:
// * 1. GLFW window and input handling
// * 2. GLEW for OpenGL function loading
// * 3. OpenGL projection and viewport
// * 4. Game initialization
// * 5. Main game loop
// *
// * The game loop follows the classic pattern:
// * - Process input
// * - Update game state
// * - Render frame
// * - Swap buffers
// * - Handle events
// */
//int main() {
//    // --- INITIALIZE GLFW ---
//    if (!glfwInit()) return -1;
//
//    // Create 800x800 window
//    GLFWwindow* window = glfwCreateWindow(800, 800, "Cosmic Defender", NULL, NULL);
//    if (!window) {
//        glfwTerminate();
//        return -1;
//    }
//    glfwMakeContextCurrent(window);
//
//    // --- SETUP CALLBACKS ---
//    // Keyboard: SPACE to shoot
//    glfwSetKeyCallback(window, [](GLFWwindow* w, int key, int s, int a, int m) {
//        if (a == GLFW_PRESS && key == GLFW_KEY_SPACE && !gameOver && !gameWon) {
//            Bullet b;
//            // Spawn at cannon tip (0.25 units from center)
//            b.x = planetX + 0.25f * cosf(gunAngle);
//            b.y = planetY + 0.25f * sinf(gunAngle);
//            // Velocity: 4 units/second in cannon direction
//            b.dx = 4.0f * cosf(gunAngle);
//            b.dy = 4.0f * sinf(gunAngle);
//            b.active = true;
//            bullets.push_back(b);
//        }
//        });
//
//    // Mouse: click handler for restart button
//    glfwSetMouseButtonCallback(window, mouse_button_callback);
//
//    // Window resize: maintain square aspect ratio
//    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
//
//    // --- INITIALIZE GLEW ---
//    if (glewInit() != GLEW_OK) return -1;
//
//    // --- SETUP 2D PROJECTION ---
//    // Use orthographic projection with coordinates -1 to 1
//    // This makes drawing independent of window resolution
//    glMatrixMode(GL_PROJECTION);
//    glLoadIdentity();
//    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
//    glMatrixMode(GL_MODELVIEW);
//
//    // Apply viewport fix for initial window size
//    int initialWidth, initialHeight;
//    glfwGetFramebufferSize(window, &initialWidth, &initialHeight);
//    framebuffer_size_callback(window, initialWidth, initialHeight);
//
//    // --- INITIALIZE GAME ---
//    initGame();
//    float lastTime = (float)glfwGetTime();  // For deltaTime calculation
//
//    // --- MAIN GAME LOOP ---
//    while (!glfwWindowShouldClose(window)) {
//        // Calculate deltaTime for frame-independent movement
//        float currentTime = (float)glfwGetTime();
//        float deltaTime = currentTime - lastTime;
//        lastTime = currentTime;
//
//        // Get mouse position for aiming
//        double mouseX, mouseY;
//        glfwGetCursorPos(window, &mouseX, &mouseY);
//        float worldMouseX, worldMouseY;
//        getWorldCoords(window, mouseX, mouseY, worldMouseX, worldMouseY);
//
//        // Update cannon angle to follow mouse
//        gunAngle = atan2f(worldMouseY - planetY, worldMouseX - planetX);
//
//        // Update and render
//        update(deltaTime);
//        render();
//
//        // Swap buffers and process events
//        glfwSwapBuffers(window);
//        glfwPollEvents();
//    }
//
//    // --- CLEANUP ---
//    glfwTerminate();
//    return 0;
//}
#include <iostream>

#define GLEW_STATIC 
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// --- ≈⁄œ«œ«  «·‰«›–… ---
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// --- „ €Ì—«  «·ﬂ«„Ì—« Ê«·‘Œ’Ì… ---
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// --- „ €Ì—«  «·›√—… Ê«·“Ê«Ì« ---
bool firstMouse = true;
float yaw = -90.0f;
float pitch = 0.0f;
float lastX = 800.0f / 2.0;
float lastY = 600.0 / 2.0;

// --- „ €Ì—«  «·Êﬁ  ---
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// --- ‰’Ê’ «·„Ÿ·«  (Shaders) «·„⁄œ·… ---
// Vertex Shader: «·¬‰ Ì” ﬁ»· «··Ê‰ ﬂ„œŒ· À«‰Ì (location = 1) ÊÌ„——Â
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aColor;\n"
"out vec3 ourColor;\n"
"uniform mat4 model;\n"
"uniform mat4 view;\n"
"uniform mat4 projection;\n"
"void main()\n"
"{\n"
"   gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
"   ourColor = aColor;\n"
"}\0";

// Fragment Shader: «·¬‰ Ì” ﬁ»· «··Ê‰ „‰ Vertex Shader ÊÌ⁄—÷Â
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec3 ourColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(ourColor, 1.0f);\n"
"}\n\0";

// --- «· ’«—ÌÕ «·„”»ﬁ… ··œÊ«· ---
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void processInput(GLFWwindow* window);

int main()
{
    //  ÂÌ∆… „ﬂ »… GLFW Ê≈⁄œ«œ «·‰«›–…
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "„‘—Ê⁄ «·ﬂ«„Ì—« Ê«·„ﬂ⁄» - „·Ê‰", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "›‘· ›Ì ≈‰‘«¡ ‰«›–… GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // —»ÿ œÊ«· «·«” œ⁄«¡ (Callbacks)
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);

    // ≈Œ›«¡ „ƒ‘— «·›√—… Ê«· ﬁ«ÿÂ œ«Œ· «·‰«›–…
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //  ÂÌ∆… „ﬂ »… GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cout << "›‘· ›Ì  ÂÌ∆… „ﬂ »… GLEW" << std::endl;
        return -1;
    }

    //  ›⁄Ì· «Œ »«— «·⁄„ﬁ (Depth Testing)
    glEnable(GL_DEPTH_TEST);

    // --- »‰«¡ «·„Ÿ·«  (Compile Shaders) ---
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // --- ≈⁄œ«œ ‰ﬁ«ÿ «·„ﬂ⁄» Ê«·√·Ê«‰ «·ÃœÌœ… ---
    // ﬂ· ”ÿ— Ì„À· ‰ﬁÿ…: 3 ≈Õœ«ÀÌ«  (x, y, z) + 3 √·Ê«‰ (r, g, b)
    float vertices[] = {
        // «·ÊÃÂ «·Œ·›Ì (√Õ„—)
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,

        // «·ÊÃÂ «·√„«„Ì (√Œ÷—)
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,

        // «·ÊÃÂ «·√Ì”— (√“—ﬁ)
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,

        // «·ÊÃÂ «·√Ì„‰ (√’›—)
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,

         // «·ÊÃÂ «·”›·Ì (”„«ÊÌ)
         -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
          0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
          0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
          0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
         -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
         -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,

         // «·ÊÃÂ «·⁄·ÊÌ (»‰›”ÃÌ)
         -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
          0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
          0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
          0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
         -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
         -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 1. „ƒ‘— «·≈Õœ«ÀÌ«  («·„Êﬁ⁄)
    // «·ŒÿÊ… (Stride) √’»Õ  6 «·¬‰ »œ·« „‰ 3 (3 ≈Õœ«ÀÌ«  + 3 √·Ê«‰)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 2. „ƒ‘— «·√·Ê«‰ «·ÃœÌœ
    // Ì»œ√ „‰ «·≈“«Õ… (Offset) —ﬁ„ 3
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // --- Õ·ﬁ… «·—”„ «·√”«”Ì… (Render Loop) ---
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
        unsigned int projLoc = glGetUniformLocation(shaderProgram, "projection");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //  ‰ŸÌ› «·–«ﬂ—… ﬁ»· «·≈€·«ﬁ
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

// --- „⁄«·Ã… „œŒ·«  ·ÊÕ… «·„›« ÌÕ («·√”Â„) ---
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float cameraSpeed = 2.5f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}

// --- „⁄«·Ã… Õ—ﬂ… «·›√—… («·«· ›«› «·Õ—) ---
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    cameraFront = glm::normalize(front);
}

// --- „⁄«·Ã…  €Ì— ÕÃ„ «·‰«›–… ---
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
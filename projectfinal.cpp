#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace sf;
using namespace std;









// Function Prototypes

// These functions handle specific game subsystems.
// Constants are passed as arguments..


void handle_input(RenderWindow& window, int& game_state, bool& is_new_game, int& player_character, int& level_won);
void draw(RenderWindow& window, int game_state, Sprite& background_sprite);
void load_level_1(char level_grid[28][36]);
void generate_level_2_random(char level_grid[][36]);
void display_level_2(RenderWindow& window, char level_grid[][36], Sprite& background_sprite, Sprite& block_sprite, Sprite& diagonal_sprite, const int cell_size);
void update_player(float& x, float& y, float& vx, float& vy, bool& onGround, int& animState, float& animTimer, bool& facingRight, char level_grid[28][36], int character_type, float GRAVITY, float JUMP_FORCE, float MOVE_SPEED, int PLAYER_WIDTH, int PLAYER_HEIGHT, int TILE_SIZE, int SCREEN_WIDTH, int SCREEN_HEIGHT, int ROWS, int COLS, float SPEED_GREEN, float SPEED_YELLOW);
void draw_player(RenderWindow& window, Sprite& sprite, float x, float y, int character_type, int animState, float animTimer, bool facingRight, int player_state, int player_aim_direction, int PLAYER_WIDTH, int PLAYER_HEIGHT);
void initialize_enemies(float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], int MAX_ENEMIES);
void spawn_enemies_on_platforms(char level_grid[28][36], int numGhosts, int numSkeletons, int numInvisibleMen, int numChelnovs, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], float enemy_attack_timer[], int MAX_ENEMIES, int TILE_SIZE, int PLAYER_HEIGHT, int ROWS, int COLS);

void update_enemies(float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], float enemy_attack_timer[], char level_grid[28][36], float fireball_pos_x[], float fireball_pos_y[], float fireball_vel_x[], float fireball_vel_y[], bool fireball_active[], float player_pos_x, int MAX_ENEMIES, float GRAVITY, int TILE_SIZE, int ROWS, int COLS, int SCREEN_WIDTH, int SCREEN_HEIGHT, int MAX_PROJECTILES, float PROJ_SPEED);
void draw_enemies(RenderWindow& window, Sprite& sprite, Texture& ghostTex, Texture& skelTex, Texture& imanTex, Texture& chelnovTex, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], int MAX_ENEMIES);
void update_projectiles(float fireball_pos_x[], float fireball_pos_y[], float fireball_vel_x[], float fireball_vel_y[], bool fireball_active[], char level_grid[28][36], float player_pos_x, float player_pos_y, int& player_state, int& player_lives, float& player_anim_timer, int MAX_PROJECTILES, int TILE_SIZE, int ROWS, int COLS, int PLAYER_WIDTH, int PLAYER_HEIGHT);
void draw_projectiles(RenderWindow& window, Sprite& sprite, Texture& chelnovTex, float fireball_pos_x[], float fireball_pos_y[], bool fireball_active[], float animTimer, int MAX_PROJECTILES);
void check_collisions(float& player_pos_x, float& player_pos_y, int& player_state, int& player_lives, float& player_anim_timer, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], int& player_captured_count, int& score, int& comboStreak, bool& tookDamageThisFrame, char level_grid[28][36], int game_state, int MAX_ENEMIES, int PLAYER_WIDTH, int PLAYER_HEIGHT, int TILE_SIZE, int SCREEN_WIDTH, int SCREEN_HEIGHT, int ROWS, int COLS);
void check_enemy_collisions(float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], float enemy_anim_timer[], int MAX_ENEMIES);
void check_vacuum(float player_pos_x, float player_pos_y, int& player_state, bool player_facing_right, int player_aim_direction, float player_aim_angle, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], float enemy_vel_x[], int& player_captured_count, int player_captured_enemies[], int character_type, int& score, int& totalCapturedInVacuum, int MAX_ENEMIES, float VACUUM_RANGE_YELLOW, float VACUUM_RANGE_GREEN, float VACUUM_POWER_YELLOW, float VACUUM_POWER_GREEN);
void throw_enemies(float player_pos_x, float player_pos_y, bool player_facing_right, int player_aim_direction, float player_aim_angle, int& player_captured_count, int player_captured_enemies[], float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_state[], int enemy_type[], float enemy_anim_timer[], int& score, float enemy_vel_y_stored[], int& enemiesInAir, int POINTS_GHOST, int POINTS_SKELETON, int POINTS_MULTI_KILL_2, int POINTS_MULTI_KILL_3, int character_type, int MAX_ENEMIES);
void throw_last_enemy(int& player_captured_count, int player_captured_enemies[], int player_aim_direction, float player_aim_angle, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_state[], int enemy_type[], float player_pos_x, float player_pos_y, int character_type, int MAX_ENEMIES);
void teleport_invisible_man(int index_enemy, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], float enemy_teleport_timer[], char level_grid[28][36], int ROWS, int COLS, int TILE_SIZE);
void find_safe_spawn(char level_grid[28][36], float& x, float& y, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], int ROWS, int COLS, int TILE_SIZE, int PLAYER_HEIGHT, int MAX_ENEMIES, int SCREEN_WIDTH, int SCREEN_HEIGHT);
void draw_hud(RenderWindow& window, Font& font, int score, int lives, int activeEnemies);
string int_to_string(int num);




// Scans the level_grid for a safe platform location to spawn the player or enemies.
// Ensures the spawn point is not colliding with existing entities.

void find_safe_spawn(char level_grid[28][36], float& x, float& y, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], int ROWS, int COLS, int TILE_SIZE, int PLAYER_HEIGHT, int MAX_ENEMIES, int SCREEN_WIDTH, int SCREEN_HEIGHT) {
    for (int i = 5; i < ROWS - 1; i++) { // Start searching from row 5
        for (int j = 1; j < COLS - 3; j++) {
            // Look for a platform segment of at least 3 tiles
            if (level_grid[i][j] == '#' && level_grid[i][j+1] == '#' && level_grid[i][j+2] == '#') {
                float spawn_x = (j + 1) * TILE_SIZE; // Calculate spawn X
                float spawn_y = i * TILE_SIZE - PLAYER_HEIGHT; // Calculate spawn Y

                // Check if this location is clear of enemies
                bool safe = true;
                FloatRect playerRect(spawn_x, spawn_y, 60, PLAYER_HEIGHT); // Create player hitbox
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemy_type[k] != 0 && enemy_state[k] == 0) { // Check active enemies
                        FloatRect enemyRect(enemy_pos_x[k], enemy_pos_y[k], 60, 60); // Create enemy hitbox
                        if (playerRect.intersects(enemyRect)) { // Check collision
                            safe = false; // Location is not safe
                            break;
                        }
                    }
                }

                if (safe) {
                    x = spawn_x; // Set safe X
                    y = spawn_y; // Set safe Y
                    return; // Found a safe spawn, exit
                }
            }
        }
    }
    // Fallback if no platform is found (should be rare)
    x = SCREEN_WIDTH / 2;
    y = SCREEN_HEIGHT - TILE_SIZE - PLAYER_HEIGHT;
}


// level 1 

void load_level_1(char level_grid[28][36]) {
    for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 36; j++) {
            // Initialize with empty space
            level_grid[i][j] = ' ';

        
            if (i == 27) level_grid[i][j] = '#'; // Ground
            if (j == 0 || j == 35) level_grid[i][j] = '#'; // Walls

            // Platforms
            if ((i == 4 && (((j > 0 && j < 9) || (j < 35 && j > 26) || (j > 13 && j < 22)))))
                level_grid[i][j] = '#';

            if ((i == 9 && (((j > 6 && j < 15) || (j < 28 && j > 20)))))
                level_grid[i][j] = '#';

            if ((i == 14 && (((j > 0 && j < 9) || (j < 35 && j > 26) || (j > 13 && j < 22)))))
                level_grid[i][j] = '#';

            if ((i == 19 && (((j > 6 && j < 15) || (j < 28 && j > 20)))))
                level_grid[i][j] = '#';

            if ((i == 23 && (((j > 0 && j < 9) || (j < 35 && j > 26) || (j > 13 && j < 22)))))
                level_grid[i][j] = '#';
        }
    }
}






// Level 2 Generation

// Procedurally generates Level 2 with random platforms and slopes.

void generate_level_2_random(char level_grid[][36])
{
    int diagonal = rand() % 4;

    // 1. Initialize level_grid + borders 
    for (int level2_row = 0; level2_row < 28; level2_row++)
    {
        for (int level2_col = 0; level2_col < 36; level2_col++)
        {
            level_grid[level2_row][level2_col] = ' ';
            level_grid[level2_row][0] = '#';  // Left Wall
            level_grid[level2_row][35] = '#'; // Right Wall
            level_grid[27][level2_col] = '#'; // Bottom Row (Ground)
            
        
           
        }
    }

    // 2. Platforms
    int row_selector = rand() % 2; // Select starting row (even or odd)
    for (int row = row_selector; row < 28; row += 4) // Iterate through rows with spacing
    {
        if (row < 3 || row > 24) continue; // Skip top and bottom buffer zones

        int platformCount = 2 + rand() % 3; // Generate 2 to 4 platforms per row
        for (int i = 0; i < platformCount; i++)
        {
            int platformWidth = 4 + rand() % 4; // Platform width between 4 and 7 tiles
            int startCol = 1 + rand() % (36 - platformWidth - 2); // Random start column with padding

            for (int j = 0; j < platformWidth; j++)
            {
                level_grid[row][startCol + j] = '#'; // Place platform block
            }
        }
    }

    if(diagonal==0||diagonal==1){
    for (int level2_row = 1; level2_row < 26; level2_row++)
    {
        for (int level2_col = 1; level2_col < 35; level2_col++)
        {
           if (diagonal == 0 && level2_row == level2_col && level2_row < 25)
                level_grid[level2_row][level2_col] = 'L'; // Left-Down slope (\)

            if (diagonal == 1 && level2_col == (35 - level2_row) && level2_row > 3)
                level_grid[level2_row][level2_col] = 'R'; // Right-Down slope (/)
            
        }
    
    }
}
if(diagonal==2){
for (int level2_row = 1; level2_row < 16; level2_row++)
    {
        for (int level2_col = 1; level2_col < 35; level2_col++)
        {
           if (diagonal == 2 && level2_row == level2_col && level2_row < 25)
                level_grid[level2_row][level2_col] = 'L'; // Place Left-Down slope (\)
        }
    }
}
if(diagonal==3){
for (int level2_row = 12; level2_row < 25; level2_row++)
    {
        for (int level2_col = 1; level2_col < 35; level2_col++)
        {
            if (diagonal == 3 && level2_col == (35 - level2_row) && level2_row > 3)
                level_grid[level2_row][level2_col] = 'R'; // Right-Down slope (/)

        }
    
    }

}



    for (int i = 1; i < 28 - 1; i++) {
        for (int j = 1; j < 36 - 1; j++) {
            if (level_grid[i][j] == 'L' || level_grid[i][j] == 'R') {
                for (int k = -2; k <= 2; k++) { // Clear 2 tiles left and 2 tiles right
                    if (j + k > 0 && j + k < 36 -1) {
                        if (level_grid[i][j+k] == '#') {
                            level_grid[i][j+k] = ' ';
                        }
                    }
                }
            }
        }
    }
}

// Display Level 2

// Renders the procedurally generated Level 2 level_grid.

void display_level_2(RenderWindow& window, char level_grid[][36], Sprite& background_sprite, Sprite& block_sprite, Sprite& diagonal_sprite, const int cell_size)
{
	window.draw(background_sprite);

	for (int i = 0; i < 28; i++)
	{
		for (int j = 0; j < 36; j++)
		{
			if (level_grid[i][j] == '#')
			{
				block_sprite.setPosition(j * cell_size, i * cell_size);
				window.draw(block_sprite);
			}
            else if (level_grid[i][j] == 'L') // Left-Down (\)
            {
                diagonal_sprite.setScale(1.0f, 1.0f);
                diagonal_sprite.setPosition(j * cell_size, i * cell_size);
                window.draw(diagonal_sprite);
            }
            else if (level_grid[i][j] == 'R') // Right-Down (/)
            {
                diagonal_sprite.setScale(-1.0f, 1.0f);
                // Flip horizontally: draw from right edge
                diagonal_sprite.setPosition((j + 1) * cell_size, i * cell_size);
                window.draw(diagonal_sprite);
            }
		}
	}
}


// Level 3 Generation

// Generates Level 3 with a simple layout for the Cloud and DynamEnemies.

void generate_level_3(char level_grid[][36]) {
    for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 36; j++) {
            level_grid[i][j] = ' ';
            if (j == 0 || j == 35) level_grid[i][j] = '#'; // Walls
            if (i == 27) level_grid[i][j] = '#'; // Ground
        }
    }
    
    // 4 Rows of Side Platforms (Left and Right attached to walls)
    int platformRows[] = {8, 13, 18, 23}; // 4 rows
    for (int r : platformRows) {
        // Left Platform (Attached to wall j=0, length 12)
        for (int j = 1; j <= 12; j++) level_grid[r][j] = '#';
        
        // Right Platform (Attached to wall j=35, length 12)
        for (int j = 23; j <= 34; j++) level_grid[r][j] = '#';
    }

    // Top Center Platform (Below ceiling, above gap)
    // Ceiling is row 0. "Little below ceiling" -> Row 4 or 5.
    // Length 6-7 tiles. Center is ~18.
    for (int j = 15; j <= 21; j++) level_grid[4][j] = '#'; 
}


// Display Level 3

void display_level_3(RenderWindow& window, char level_grid[][36], Sprite& background_sprite, Sprite& block_sprite, int TILE_SIZE) {
    window.draw(background_sprite);
    for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 36; j++) {
            if (level_grid[i][j] == '#') {
                block_sprite.setPosition(j * TILE_SIZE, i * TILE_SIZE);
                window.draw(block_sprite);
            }
        }
    }
}


// Throw Last Enemy

// Throws the most recently captured enemy from the vacuum stack.

void throw_last_enemy(int& player_captured_count, int player_captured_enemies[], int player_aim_direction, float player_aim_angle, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_state[], int enemy_type[], float player_pos_x, float player_pos_y, int character_type, int MAX_ENEMIES) {
    if (player_captured_count <= 0) return; // Exit if no enemies are captured

    player_captured_count--; // Decrement captured count
    int typeToThrow = player_captured_enemies[player_captured_count]; // Get the TYPE of the last captured enemy
    
  
    if (player_captured_count == 0) { }
        else 

    {
       
    
    int slot = -1;
    for(int i=0; i<MAX_ENEMIES; i++) {
        if (enemy_type[i] == 0 || enemy_state[i] == 2) { // NONE or DEAD
            slot = i;
            break;
        }
    }

    if (slot != -1) { // Check if slot found
        enemy_type[slot] = typeToThrow;
        enemy_state[slot] = 4; // Set state to THROWN
        enemy_pos_x[slot] = player_pos_x; // Set position to player's X
        enemy_pos_y[slot] = player_pos_y; // Set position to player's Y

        // Set velocity based on aim direction
        const float throwSpeed = 15.0f;
        
        if (character_type == 1) { // Yellow: 360 Aiming
            enemy_vel_x[slot] = throwSpeed * cos(player_aim_angle);
            enemy_vel_y[slot] = throwSpeed * sin(player_aim_angle);
        } else { // Green: Fixed
            switch (player_aim_direction) {
                case 0: // Right
                    enemy_vel_x[slot] = throwSpeed;
                    enemy_vel_y[slot] = -5.0f; // Add slight upward arc
                    break;
                case 1: // Left
                    enemy_vel_x[slot] = -throwSpeed;
                    enemy_vel_y[slot] = 0;
                    break;
                case 2: // Up
                    enemy_vel_x[slot] = 0;
                    enemy_vel_y[slot] = -throwSpeed; // Throw straight up
                    break;
                case 3: // Down
                    enemy_vel_x[slot] = 0;
                    enemy_vel_y[slot] = throwSpeed; // Throw straight down
                    break;
            }
        }
    }
}
}


// Throw All Enemies

// Throws all captured enemies at once.
// Calculates score multipliers for multi-kills.

void throw_enemies(float player_pos_x, float player_pos_y, bool player_facing_right, int player_aim_direction, float player_aim_angle, int& player_captured_count, int player_captured_enemies[], float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_state[], int enemy_type[], float enemy_anim_timer[], int& score, float enemy_vel_y_stored[], int& enemiesInAir, int POINTS_GHOST, int POINTS_SKELETON, int POINTS_MULTI_KILL_2, int POINTS_MULTI_KILL_3, int character_type, int MAX_ENEMIES) {
    if (player_captured_count <= 0) return;

    // Apply multi-kill score bonuses
    if (player_captured_count == 2) score += POINTS_MULTI_KILL_2;
    else if (player_captured_count >= 3) score += POINTS_MULTI_KILL_3;

    const float throwSpeed = 15.0f;
    float vx = 0, vy = 0;
    
    if (character_type == 1) { // Yellow: 360 Aiming
        vx = throwSpeed * cos(player_aim_angle);
        vy = throwSpeed * sin(player_aim_angle);
    } else { // Green: Fixed
        switch (player_aim_direction) {
            case 0: vx = throwSpeed; break; // Right
            case 1: vx = -throwSpeed; break; // Left
            case 2: vy = -throwSpeed; break; // Up
            case 3: vy = throwSpeed; break; // Down
        }
    }

    // Throw all captured enemies
    for (int k = 0; k < player_captured_count; k++) {
        int typeToThrow = player_captured_enemies[k];
        
        // Find a free slot to spawn the projectile
        int slot = -1;
        for(int i=0; i<MAX_ENEMIES; i++) {
            if (enemy_type[i] == 0 || enemy_state[i] == 2) { // NONE or DEAD
                slot = i;
                break;
            }
        }
        
        if (slot != -1) {
            enemy_type[slot] = typeToThrow;
            enemy_state[slot] = 4; // E_STATE_THROWN
            enemy_pos_x[slot] = player_pos_x;
            enemy_pos_y[slot] = player_pos_y;
            enemy_vel_x[slot] = vx;
            enemy_vel_y[slot] = vy;
            enemy_anim_timer[slot] = 0;
            
            enemiesInAir++;
            
            int throwPoints = 0;
            if (typeToThrow == 1) throwPoints = POINTS_GHOST * 2;
            else if (typeToThrow == 2) throwPoints = POINTS_SKELETON * 2;
            score += throwPoints;
        }
    }


    player_captured_count = 0;
}





// Draw Enemies

// Renders all active enemies with correct animations and states.
// Handles all enemy types (Ghost, Skeleton, Invisible Man, Chelnov).

void draw_enemies(RenderWindow& window, Sprite& sprite, Texture& ghostTex, Texture& skelTex, Texture& imanTex, Texture& chelnovTex, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], int MAX_ENEMIES) {
    // Chelnov Rects
    const IntRect CH_IDLE(20, 0, 36, 35);
    const IntRect CH_MOVE(10, 5, 155, 40);       // 5 frames
    const IntRect CH_SUCKED(5, 95, 135, 35);      // 4 frames
    const IntRect CH_FADE(5, 95, 135, 35);        // 4 frames
    const IntRect CH_THROWN(5, 135, 275, 30);     // 8 frames
    const IntRect CH_ATTACK(140, 90, 130, 45);    // 3 frames
    const IntRect CH_FIREBALL(215, 45, 65, 15);   // 4 frames

    // Skeleton Rects
    const IntRect SK_IDLE(20, 230, 30, 35);
    const IntRect SK_MOVE(200, 225, 140, 45);
    const IntRect SK_SUCKED(780, 225, 220, 41);
    const IntRect SK_THROWN(1015, 235, 305, 31); 
    const IntRect SK_FADE(855, 230, 150, 40); // 4 frames

    // Ghost Rects
    const IntRect GH_IDLE(35, 180, 35, 30);
    const IntRect GH_MOVE(30, 180, 195, 30);
    const IntRect GH_SUCKED(655, 180, 240, 30);
    const IntRect GH_THROWN(960, 185, 260, 30); 
    const IntRect GH_FADE(450, 185, 185, 25); // 4 frames

    // Invisible Man Rects 
    const IntRect IM_IDLE(4, 0, 30, 55);
    const IntRect IM_MOVE(189, 0, 145, 55); 
    const IntRect IM_SUCKED(764, 0, 220, 55); 
    const IntRect IM_THROWN(999, 0, 275, 55); 
    const IntRect IM_FADE(515, 15, 245, 40); // 6 frames 

    for(int i=0; i<MAX_ENEMIES; i++) { 
        if (enemy_type[i] == 0 || enemy_state[i] == 2 || enemy_state[i] == 3) continue; // NONE, DEAD, IN_VACUUM

        IntRect rect;
        int w = 0, h = 0;
        int frameCount = 1;
        Texture* useTex = &skelTex;

        if (enemy_state[i] == 1) { // SUCKED
             if (enemy_type[i] == 2) { rect = SK_SUCKED; useTex = &skelTex; } // SKELETON
             else if (enemy_type[i] == 3) { rect = IM_SUCKED; useTex = &imanTex; } // INVISIBLE_MAN
             else if (enemy_type[i] == 4) { rect = CH_SUCKED; useTex = &chelnovTex; } // CHELNOV
             else { rect = GH_SUCKED; useTex = &ghostTex; }
             frameCount = 4; 
             w = rect.width / frameCount; h = rect.height;
        } else if (enemy_state[i] == 4) { // THROWN
             if (enemy_type[i] == 2) {
                 rect = SK_THROWN;
                 useTex = &skelTex;
                 frameCount = 9; 
             } else if (enemy_type[i] == 3) { 
                 rect = IM_THROWN; 
                 useTex = &imanTex; 
                 frameCount = 8; 
             } else if (enemy_type[i] == 4) { 
                 rect = CH_THROWN; 
                 useTex = &chelnovTex;
                 frameCount = 8; 
             } else { // GHOST
                 rect = GH_THROWN;
                 useTex = &ghostTex;
                 frameCount = 8; 
             }
             h = rect.height;
        } else if (enemy_state[i] == 5) { // FADING
            if (enemy_type[i] == 2) {
                rect = SK_FADE;
                useTex = &skelTex;
            } else if (enemy_type[i] == 4) {
                rect = CH_FADE;
                useTex = &chelnovTex;
                frameCount = 4;
            } else if (enemy_type[i] == 3) { // INVISIBLE MAN
                rect = IM_FADE;
                useTex = &imanTex;
                frameCount = 6;
            }
            else { // GHOST
                rect = GH_FADE;
                useTex = &ghostTex;
                frameCount = 4;
            }
            w = rect.width / frameCount; h = rect.height;
        } else if (enemy_state[i] == 6) { // ATTACKING
            if (enemy_type[i] == 4) {
                rect = CH_ATTACK;
                useTex = &chelnovTex;
                frameCount = 3;
                w = rect.width / frameCount; h = rect.height;
            }
        }
        else { 
            if (enemy_type[i] == 2) {
                if (enemy_vel_x[i] != 0) { rect = SK_MOVE; frameCount = 4; }
                else { rect = SK_IDLE; frameCount = 1; }
                useTex = &skelTex;
            } else if (enemy_type[i] == 3) {
                if (enemy_vel_x[i] != 0) { rect = IM_MOVE; frameCount = 4; }
                else { rect = IM_IDLE; frameCount = 1; }
                useTex = &imanTex;
            } else if (enemy_type[i] == 4) {                useTex = &chelnovTex;
                if (enemy_vel_x[i] != 0) { rect = CH_MOVE; frameCount = 5; }
                else { rect = CH_IDLE; frameCount = 1; }
            } else { // GHOST
                if (enemy_vel_x[i] != 0) { rect = GH_MOVE; frameCount = 4; }
                else { rect = GH_IDLE; frameCount = 1; }
                useTex = &ghostTex;
            }
            w = rect.width / frameCount; h = rect.height;
        }
        
        sprite.setTexture(*useTex);
        int frame;
        if (enemy_state[i] == 5) { // FADING
            frame = (int)enemy_anim_timer[i];
            if (frame >= frameCount) frame = frameCount - 1;
        } else {
            frame = (int)enemy_anim_timer[i] % frameCount;
        }

        if (enemy_state[i] == 4 || enemy_state[i] == 5 || enemy_state[i] == 6 || (enemy_type[i] == 1 && enemy_vel_x[i] != 0) || (enemy_type[i] == 2 && enemy_vel_x[i] != 0) || (enemy_type[i] == 3 && enemy_vel_x[i] !=0) || (enemy_type[i] == 4 && enemy_vel_x[i] != 0)) { 
            int frame_start_x = rect.left + (frame * rect.width) / frameCount;
            int next_frame_start_x = rect.left + ((frame + 1) * rect.width) / frameCount;
            w = next_frame_start_x - frame_start_x; 
            sprite.setTextureRect(IntRect(frame_start_x, rect.top, w, h));
        } else {
            w = rect.width / frameCount;
            sprite.setTextureRect(IntRect(rect.left + frame * w, rect.top, w, h));
        }
        
        float y_offset = 0;
        float x_offset = 0;
        if (enemy_type[i] == 3) { // INVISIBLE_MAN 
            y_offset = 60 - (rect.height * 2.0f);
            if (enemy_state[i] == 0 && enemy_vel_x[i] == 0) {
                 x_offset = 0.0f; // Idle frame is correct
            } else {
                 x_offset = -5.0f; // Shift left slightly for other frames
            }
        }
        

        
        if (enemy_facing_right[i]) {
            // Logic for Facing Right :
            sprite.setScale(-2.0f, 2.0f);
            sprite.setPosition(enemy_pos_x[i] + (w * 2.0f) + x_offset, enemy_pos_y[i] + y_offset);
        } else {
            //Logic for Facing Left :
            sprite.setScale(2.0f, 2.0f);
            sprite.setPosition(enemy_pos_x[i] + x_offset, enemy_pos_y[i] + y_offset);
        }
        window.draw(sprite);
    }
}


// Handle Input

// Manages game state transitions based on user input (Start -> Menu -> Game -> Won/Lost).

void handle_input(RenderWindow& window, int& game_state, bool& is_new_game, int& player_character, int& level_won) {
    //bool to prevent key spamming
    
    static bool enterPressed = false;
    static bool lPressed = false;
    static bool gPressed = false;
    static bool yPressed = false;
    static bool rPressed = false;
    static bool num2Pressed = false;

    if (game_state == 0) { // STATE_START_SCREEN
        if (Keyboard::isKeyPressed(Keyboard::Enter)) {
            if (!enterPressed) {
                game_state = 1; // STATE_MENU_LOAD
                enterPressed = true;
            }
        } else {
            enterPressed = false;
        }
    }
    else if (game_state == 1) { // STATE_MENU_LOAD
        if (Keyboard::isKeyPressed(Keyboard::Enter)) { // New Game
             if (!enterPressed) {
                is_new_game = true;
                game_state = 2; // STATE_CHAR_SELECT
                enterPressed = true;
            }
        } else {
            enterPressed = false;
        }

        if (Keyboard::isKeyPressed(Keyboard::L)) { // Load Game
             if (!lPressed) {
                is_new_game = false;
              
                
                game_state = 2; // STATE_CHAR_SELECT
                lPressed = true;
            }
        } else {
            lPressed = false;
        }

        if (Keyboard::isKeyPressed(Keyboard::Num2)) { // Shortcut to Level 2
             if (!num2Pressed) {
                game_state = 4; // STATE_LEVEL_2
                num2Pressed = true;
            }
        } else {
            num2Pressed = false;
        }

        static bool num3Pressed = false;
        if (Keyboard::isKeyPressed(Keyboard::Num3)) { // Shortcut to Level 3
             if (!num3Pressed) {
                game_state = 7; // STATE_LEVEL_3
                num3Pressed = true;
            }
        } else {
            num3Pressed = false;
        }
    }
    else if (game_state == 2) { // STATE_CHAR_SELECT
        if (Keyboard::isKeyPressed(Keyboard::G)) {
            if (!gPressed) {
                player_character = 0; // Green
                game_state = 3; // STATE_LEVEL_1
                gPressed = true;
            }
        } else {
            gPressed = false;
        }
        if (Keyboard::isKeyPressed(Keyboard::Y)) {
            if (!yPressed) {
                player_character = 1; // Yellow
                game_state = 3; // STATE_LEVEL_1
                yPressed = true;
            }
        } else {
            yPressed = false;
        }
    }
    else if (game_state == 6) { // STATE_GAME_LOST
        if (Keyboard::isKeyPressed(Keyboard::R)) {
            if (!rPressed) {
                // Reset game 
                
                game_state = 0; // STATE_START_SCREEN
                rPressed = true;
            }
        } else {
            rPressed = false;
        }
        if (Keyboard::isKeyPressed(Keyboard::Enter)) {
             if (!enterPressed) {
                 game_state = 1; // STATE_MENU_LOAD
                 enterPressed = true;
             }
        } else {
            enterPressed = false;
        }
    } else if (game_state == 5) { // STATE_GAME_WON
        if (Keyboard::isKeyPressed(Keyboard::Enter)) {
            if (!enterPressed) {
                if (level_won == 1) {
                    game_state = 4; // STATE_LEVEL_2
                } else if (level_won == 2) {
                    game_state = 7; // STATE_LEVEL_3
                } else if (level_won == 3) {
                    game_state = 1; // STATE_MENU_LOAD
                }
                level_won = 0; // Reset flag
                enterPressed = true;
            }
        } else {
            enterPressed = false;
        }
    }
}



// Update Player

// Handles player physics, movement, jumping, and collision detection with the level_grid.
// Applies character-specific stats (speed, jump force).

void update_player(float& x, float& y, float& vx, float& vy, bool& onGround, int& animState, float& animTimer, bool& facingRight, char level_grid[28][36], int character_type, float GRAVITY, float JUMP_FORCE, float MOVE_SPEED, int PLAYER_WIDTH, int PLAYER_HEIGHT, int TILE_SIZE, int SCREEN_WIDTH, int SCREEN_HEIGHT, int ROWS, int COLS, float SPEED_GREEN, float SPEED_YELLOW) {
    // Input
    bool left = Keyboard::isKeyPressed(Keyboard::Left);   // Check Left Arrow key
    bool right = Keyboard::isKeyPressed(Keyboard::Right); // Check Right Arrow key
    bool jump = Keyboard::isKeyPressed(Keyboard::Up);     // Check Up Arrow key
    bool down = Keyboard::isKeyPressed(Keyboard::Down);   // Check Down Arrow key

    // Calculate character-specific movement speed
    float moveSpeed = MOVE_SPEED;  // Base speed = 5.0f
    if (character_type == 0) {           // Green character
        moveSpeed = MOVE_SPEED * SPEED_GREEN;  // 5.0 * 1.5 = 7.5
    } else if (character_type == 1) {    // Yellow character
        moveSpeed = MOVE_SPEED * SPEED_YELLOW; // 5.0 * 1.0 = 5.0
    }

    // Horizontal Movement
    if (left) {
        vx = -moveSpeed;  // Move left with calculated speed
        facingRight = false; // Update facing direction
        animState = 1; // Set animation state to Moving
    } else if (right) {
        vx = moveSpeed;   // Move right with calculated speed
        facingRight = true; // Update facing direction
        animState = 1; // Set animation state to Moving
    } else {
        vx = 0; // Stop movement if no key is pressed
        animState = 0; // Set animation state to Idle
    }

    // Jumping
    if (jump && onGround) {
        vy = JUMP_FORCE; // Apply upward force
        onGround = false; // Player is no longer on the ground
    }

    // Gravity
    vy += GRAVITY; // Apply gravity to vertical velocity

    // Apply Velocity
    x += vx; // Update X position
    
    // Horizontal Collision
    int player_left = x / TILE_SIZE;
    int player_right = (x + PLAYER_WIDTH) / TILE_SIZE; 
    int player_top = y / TILE_SIZE;
    int player_bottom = (y + PLAYER_HEIGHT) / TILE_SIZE;
    int player_bottom_check = (y + PLAYER_HEIGHT - 1) / TILE_SIZE; // Check slightly above feet for walls

    // Check Wall Collisions (Left/Right)
    if (vx < 0) { // Moving Left
        // Check Top, Center, and Bottom-1 for collision with '#' blocks
        if (level_grid[player_top][player_left] == '#' || level_grid[(player_top+player_bottom_check)/2][player_left] == '#' || level_grid[player_bottom_check][player_left] == '#') {

            x = (player_left + 1) * TILE_SIZE;
            vx = -vx; // Bounce off the wall
        }
    } else if (vx > 0) { // Moving Right
        if (level_grid[player_top][player_right] == '#' || level_grid[(player_top+player_bottom_check)/2][player_right] == '#' || level_grid[player_bottom_check][player_right] == '#') {
            x = player_right * TILE_SIZE - PLAYER_WIDTH;
            vx = -vx; // Bounce off the wall
        }
    }

    y += vy;
    
    // Vertical Collision
    player_left = x / TILE_SIZE;
    player_right = (x + PLAYER_WIDTH) / TILE_SIZE;
    player_top = y / TILE_SIZE;
    player_bottom = (y + PLAYER_HEIGHT) / TILE_SIZE;

    onGround = false;
    if (vy >= 0) { // Falling or on ground
        // Slope Logic
        int center_x = x + PLAYER_WIDTH / 2;
        int feet_y = y + PLAYER_HEIGHT;
        int col = center_x / TILE_SIZE;
        int row = feet_y / TILE_SIZE;
        
        char slope_tile = level_grid[row][col];
        int slope_row = row;
        
        // Check below (snapping down to slope)
        if (slope_tile != 'L' && slope_tile != 'R' && row < ROWS-1) {
             if (level_grid[row+1][col] == 'L' || level_grid[row+1][col] == 'R') {
                 slope_tile = level_grid[row+1][col];
                 slope_row = row + 1;
             }
        }
        
        // Check above (snapping up to slope) 
        if (slope_tile != 'L' && slope_tile != 'R' && row > 0) {
             if (level_grid[row-1][col] == 'L' || level_grid[row-1][col] == 'R') {
              
                 slope_tile = level_grid[row-1][col];
                 slope_row = row - 1;
             }
        }

        if (slope_tile == 'L') { // Left-Down (\)
            int local_x = center_x % TILE_SIZE;
            float floor_y = slope_row * TILE_SIZE + local_x;
            if (feet_y >= floor_y - 15 && feet_y <= floor_y + 35) { // Increased range slightly
                // Allow drop-down when pressing down arrow
                if (!down) {
                    y = floor_y - PLAYER_HEIGHT;
                    vy = 0;
                    onGround = true;
                    if (!left && !right) vx += 3.0f; // Idle Glide
                    else if (right) vx += 2.0f; // Active Glide Down
                }
            }
        } else if (slope_tile == 'R') { // Right-Down (/)
            int local_x = center_x % TILE_SIZE;
            float floor_y = slope_row * TILE_SIZE + (TILE_SIZE - local_x);
            if (feet_y >= floor_y - 15 && feet_y <= floor_y + 35) {
                // Allow drop-down when pressing down arrow
                if (!down) {
                    y = floor_y - PLAYER_HEIGHT;
                    vy = 0;
                    onGround = true;
                    if (!left && !right) vx -= 3.0f; // Idle Glide
                    else if (left) vx -= 2.0f; // Active Glide Down
                }
            }
        }

        // Standard Floor Collision
        if (!onGround) {
            if (level_grid[player_bottom][player_left] == '#' || level_grid[player_bottom][player_right] == '#') {
                bool isGround = (player_bottom == 27);
                if (!down || isGround) {
                    y = player_bottom * TILE_SIZE - PLAYER_HEIGHT;
                    vy = 0;
                    onGround = true;
                }
            }
        }
    } else if (vy < 0) { // Jumping up
        
    }
    
    // Screen Bounds
    if (x < 0) x = 0;
    if (x > SCREEN_WIDTH - PLAYER_WIDTH) x = SCREEN_WIDTH - PLAYER_WIDTH;
    if (y > SCREEN_HEIGHT) { 
        y = 0; 
        vy = 0;
    }
    
    // Animation Timer
    animTimer += 0.1f;
}




// Check Collisions

// Checks for collisions between the player and enemies.
// Handles player damage and death logic.

void check_collisions(float& player_pos_x, float& player_pos_y, int& player_state, int& player_lives, float& player_anim_timer, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], int& player_captured_count, int& score, int& comboStreak, bool& tookDamageThisFrame, char level_grid[28][36], int game_state, int MAX_ENEMIES, int PLAYER_WIDTH, int PLAYER_HEIGHT, int TILE_SIZE, int SCREEN_WIDTH, int SCREEN_HEIGHT, int ROWS, int COLS) {
    if (player_state == 2) { // Pplayer_STATE_DYING
        player_anim_timer += 0.1f;
        if (player_anim_timer > 10.0f) { // Respawn delay
            player_lives--;
            score += -200; // PENALTY_DEATH
            comboStreak = 0;  // Reset combo on death
            
            if (player_lives > 0) {
                player_state = 0; // P_STATE_NORMAL
                if (game_state == 4) { // STATE_LEVEL_2
                    find_safe_spawn(level_grid, player_pos_x, player_pos_y, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, ROWS, COLS, TILE_SIZE, PLAYER_HEIGHT, MAX_ENEMIES, SCREEN_WIDTH, SCREEN_HEIGHT);
                } else {
                    player_pos_x = 550; player_pos_y = 40; // Safe respawn for Level 1
                }
                player_anim_timer = 0;
            } 
        }
        return;
    }

    FloatRect pRect(player_pos_x, player_pos_y, PLAYER_WIDTH, PLAYER_HEIGHT);
    for(int i=0; i<MAX_ENEMIES; i++) {
        if (enemy_type[i] == 0 || enemy_state[i] != 0) continue; // ENEMY_NONE, E_STATE_NORMAL

        int enemy_width = 30, enemy_height = 40;
        if (enemy_type[i] == 1) { enemy_width = 35; enemy_height = 50; } // ENEMY_GHOST
        else if (enemy_type[i] == 2) { enemy_width = 30; enemy_height = 60; } // ENEMY_SKELETON

        FloatRect eRect(enemy_pos_x[i], enemy_pos_y[i], enemy_width, enemy_height); 
        if (pRect.intersects(eRect)) {
            player_state = 2; // P_STATE_DYING
            player_anim_timer = 0;
            tookDamageThisFrame = true;
            score += -50; // PENALTY_DAMAGE
            comboStreak = 0;  // Reset combo on hit
        }
    }
}


// Check Enemy Collisions

// Checks for collisions between thrown enemies (projectiles) and other enemies.
// Handles enemy-to-enemy damage logic.

void check_enemy_collisions(float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], float enemy_anim_timer[], int MAX_ENEMIES) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        // Check if this enemy is a projectile
        if (enemy_state[i] == 4) { // E_STATE_THROWN
            int eW_i = (enemy_type[i] == 2) ? 30 : 35; // SKELETON
            int eH_i = (enemy_type[i] == 2) ? 60 : 50;
            FloatRect projectileRect(enemy_pos_x[i], enemy_pos_y[i], eW_i, eH_i);

            // Check against all other normal enemies
            for (int j = 0; j < MAX_ENEMIES; j++) {
                if (i == j) continue; // Don't collide with self

                if (enemy_state[j] == 0) { // E_STATE_NORMAL
                    int eW_j = (enemy_type[j] == 2) ? 30 : 35;
                    int eH_j = (enemy_type[j] == 2) ? 60 : 50;
                    FloatRect targetRect(enemy_pos_x[j], enemy_pos_y[j], eW_j, eH_j);

                    if (projectileRect.intersects(targetRect)) {
                        enemy_state[j] = 5; // E_STATE_FADING
                        enemy_anim_timer[j] = 0.0f; // Reset animation timer for fading
                        // Projectile (i) continues its motion
                    }
                }
            }
        }
    }
}




// Check Vacuum

// Handles the vacuum mechanic: sucking enemies in, capturing them, and applying pull force.

void check_vacuum(float player_pos_x, float player_pos_y, int& player_state, bool player_facing_right, int player_aim_direction, float player_aim_angle, float enemy_pos_x[], float enemy_pos_y[], int enemy_type[], int enemy_state[], float enemy_vel_x[], int& player_captured_count, int player_captured_enemies[], int character_type, int& score, int& totalCapturedInVacuum, int MAX_ENEMIES, float VACUUM_RANGE_YELLOW, float VACUUM_RANGE_GREEN, float VACUUM_POWER_YELLOW, float VACUUM_POWER_GREEN) 
{
    if (player_state != 1) { // P_STATE_VACUUM
        for(int i=0; i<MAX_ENEMIES; i++) {
            if (enemy_state[i] == 1) enemy_state[i] = 0; // Release enemies if vacuum stops
        }
        return; // Exit if not vacuuming
    }

    float vacuumRange = 120.0f;
    if (character_type == 0) { vacuumRange *= VACUUM_RANGE_GREEN; }  // Apply Green range multiplier
    else if (character_type == 1) { vacuumRange *= VACUUM_RANGE_YELLOW; } // Apply Yellow range multiplier

    for(int i=0; i<MAX_ENEMIES; i++) {
        if (enemy_type[i] == 0 || enemy_state[i] >= 2 || enemy_state[i] == 6) continue; // NONE, DEAD, ATTACKING
        
        float dx = enemy_pos_x[i] - player_pos_x;
        float dy = enemy_pos_y[i] - player_pos_y;
        
        bool inRange = (sqrt(dx*dx + dy*dy) < vacuumRange); // Check distance
        bool correctDir = false;
        
        if (character_type == 1) { // Yellow: 360 degree check
             float angleToEnemy = atan2(dy, dx);
             // Normalize angles to -PI to PI
             float diff = angleToEnemy - player_aim_angle;
             while (diff <= -3.14159f) diff += 6.28318f;
             while (diff > 3.14159f) diff -= 6.28318f;
             
             if (abs(diff) < 0.785f) correctDir = true; // Within 45 degrees (PI/4)
        } else { // Green: Fixed 4 directions
            switch (player_aim_direction) {
                case 0: if (dx > 0 && abs(dy) < 50) correctDir = true; break;
                case 1: if (dx < 0 && abs(dy) < 50) correctDir = true; break;
                case 2: if (dy < 0 && abs(dx) < 50) correctDir = true; break;
                case 3: if (dy > 0 && abs(dx) < 50) correctDir = true; break;
            }
        }

        if (inRange && correctDir) { 
            enemy_state[i] = 1; // Set enemy state to SUCKED
            
            float pullSpeed = 8.0f;
            if (character_type == 0) { pullSpeed *= VACUUM_POWER_GREEN; } // Apply Green power multiplier
            else if (character_type == 1) { pullSpeed *= VACUUM_POWER_YELLOW; } // Apply Yellow power multiplier
            
            // Pull towards player
            float dist = sqrt(dx*dx + dy*dy);
            if (dist > 0) {
                enemy_pos_x[i] -= (dx / dist) * pullSpeed;
                enemy_pos_y[i] -= (dy / dist) * pullSpeed;
            }

            float captureDistance = dist;
            if (captureDistance < 50) { // If close enough, capture the enemy
                if (enemy_state[i] != 3) { // E_STATE_IN_VACUUM
                    enemy_state[i] = 3; // Set state to IN_VACUUM (Hidden)
                    
                    //  Static Array Capture 
                    if (player_captured_count < MAX_ENEMIES) {
                        player_captured_enemies[player_captured_count] = enemy_type[i]; // Store TYPE
                        player_captured_count++;
                        
                        // Mark enemy as DEAD immediately to free the slot (since we stored its Type)
                        enemy_state[i] = 2; // E_STATE_DEAD
                    }
                  
                    
                    totalCapturedInVacuum++;
                    
                    if (enemy_type[i] == 1) 
                        score += 50; // POINTS_GHOST
                    else if (enemy_type[i] == 2) 
                        score += 75; // POINTS_SKELETON
                    
                    if (totalCapturedInVacuum == 3) 
                        score += 300; // POINTS_VACUUM_BURST
                }
            }
        } else {
            if (enemy_state[i] == 1) 
                enemy_state[i] = 0; // E_STATE_SUCKED -> E_STATE_NORMAL
        }
    }
}





// Draw Player

// Renders the player sprite with correct animations (Idle, Move, Die, Vacuum).
// Handles character-specific sprites (Green/Yellow).

void draw_player(RenderWindow& window, Sprite& sprite, float x, float y, int character_type, int animState, float animTimer, bool facingRight, int player_state, int player_aim_direction, int PLAYER_WIDTH, int PLAYER_HEIGHT) 
{
    // Animation Rects (Left, Top, Width, Height)
    // Green
    const IntRect G_IDLE(15, 40, 30, 40);
    const IntRect G_MOVE(50, 40, 130, 40);
    const IntRect G_DIE(20, 85, 345, 45); 

    // Yellow
    const IntRect Y_IDLE(15, 230, 30, 40);
    const IntRect Y_MOVE(50, 230, 130, 40);
    const IntRect Y_DIE(20, 275, 340, 40); 

    // Vacuum Rects
    const IntRect P_VACUUM(350, 175, 45, 25); 
    const IntRect P_VACUUM_UP(1109, 252, 24, 44);
    const IntRect P_VACUUM_DOWN(1110, 310, 25, 44);

    IntRect rect;
    int w = 30, h = 40;
    int frameCount = 1;

    // Determine Character Animation and frame count
    if (player_state == 2) { // P_STATE_DYING
        rect = (character_type == 0) ? G_DIE : Y_DIE;
        frameCount = 7; // Use  7 frames for dying animation
        w = rect.width / frameCount; h = rect.height;
    } else {
        // Normal or Vacuum states (Player uses IDLE/MOVE)
        if (animState == 0) {
             rect = (character_type == 0) ? G_IDLE : Y_IDLE;
             frameCount = 1; 
        }
        else {
             rect = (character_type == 0) ? G_MOVE : Y_MOVE;
             frameCount = 4;
        }
        w = rect.width / frameCount; h = rect.height;
    }

    int frame;
    if (player_state == 2) { // P_STATE_DYING
        frame = (int)animTimer;
        if (frame >= frameCount) frame = frameCount - 1;
        int frame_start_x = rect.left + (frame * rect.width) / frameCount;
        int next_frame_start_x = rect.left + ((frame + 1) * rect.width) / frameCount;
        w = next_frame_start_x - frame_start_x;
        h = rect.height;
        sprite.setTextureRect(IntRect(frame_start_x, rect.top, w, h));
    } else {
        frame = (int)animTimer % frameCount;
        sprite.setTextureRect(IntRect(rect.left + frame * w, rect.top, w, h));
    }

    // Set player sprite position and orientation based on movement
    float x_offset = 0, y_offset = 0;
    // Center the sprite visually
    if (character_type == 0) { // Green
         y_offset = 15;
    } else { // Yellow
         y_offset = 15;
    }

    
    
    if (facingRight) {
        // Flipped orientation (Sprite is Left-facing)
        sprite.setScale(-2.0f, 2.0f);
        sprite.setPosition(x + x_offset + (w * 2.0f), y + y_offset);// to flip and change direction so, 
    } else {
        // Normal orientation (Left)
        sprite.setScale(2.0f, 2.0f);
        sprite.setPosition(x + x_offset, y + y_offset);
    }

    window.draw(sprite);

    // Draw Vacuum sprite based on aim direction
    if (player_state == 1) { // P_STATE_VACUUM
        float vac_scaled_width;
        
        if (player_aim_direction == 0) { 
            sprite.setTextureRect(P_VACUUM);
            
            sprite.setScale(-2.0f, 2.0f);        // Negative scale flips it to face right
            //  x + PLAYER_WIDTH + (width * 2.0f)
            sprite.setPosition(x + PLAYER_WIDTH + (P_VACUUM.width * 2.0f), y + 30); 
            window.draw(sprite);
        } else if (player_aim_direction == 1) { // Aim Left (Draw the left-facing source sprite normally)
            sprite.setTextureRect(P_VACUUM);
            vac_scaled_width = P_VACUUM.width * 2;
                     
            sprite.setScale(2.0f, 2.0f);           
            sprite.setPosition(x - vac_scaled_width, y + 30);  // Position to the left of player
            window.draw(sprite);
        } else if (player_aim_direction == 2) { // Aim Up
            sprite.setTextureRect(P_VACUUM_UP);
            vac_scaled_width = P_VACUUM_UP.width * 2;
            
            sprite.setScale(2.0f, 2.0f);
            sprite.setPosition(x + (PLAYER_WIDTH / 2) - (vac_scaled_width / 2), y - (P_VACUUM_UP.height * 2));
            window.draw(sprite);
        } else if (player_aim_direction == 3) { // Aim Down
            sprite.setTextureRect(P_VACUUM_DOWN);
            vac_scaled_width = P_VACUUM_DOWN.width * 2;
            
            sprite.setScale(2.0f, 2.0f);
            sprite.setPosition(x + (PLAYER_WIDTH / 2) - (vac_scaled_width / 2), y + PLAYER_HEIGHT);
            window.draw(sprite);
        }
    }
}

// to convert into string, the scores and lives for displaying
string int_to_string(int num) {
    if (num == 0) return "0";
    
    bool negative = false;
    if (num < 0) {
        negative = true;
        num = -num;
    }
    
    string res = "";
    while (num > 0) {
        char digit = '0' + (num % 10);
        res = digit + res;
        num /= 10;
    }
    
    if (negative) res = "-" + res;
    return res;
}






void draw_hud(RenderWindow& window, Font& font, int score, int lives, int activeEnemies, int SCREEN_WIDTH) {
    // Score
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Score: " + int_to_string(score));
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 10);
    window.draw(scoreText);

    // Lives
    Text livesText;
    livesText.setFont(font);
    livesText.setString("Lives: " + int_to_string(lives));
    livesText.setCharacterSize(20);
    livesText.setFillColor(Color::White);
    livesText.setPosition(10, 35);
    window.draw(livesText);
    
   

}



// Custom function to add dynamic enemy (Level 3)
void add_dynamic_enemy(float x, float y, float vx, float vy, int type, int state, bool facingRight,
                       float*& dyn_pos_x, float*& dyn_pos_y,
                       float*& dyn_vel_x, float*& dyn_vel_y,
                       int*& dyn_type, int*& dyn_state,
                       float*& dyn_anim_timer, bool*& dyn_facing_right,
                       float*& dyn_jump_timer, float*& dyn_teleport_timer,
                       float*& dyn_attack_timer,
                       int& dyn_active_count) {
    
    float* new_pos_x = new float[dyn_active_count + 1];
    float* new_pos_y = new float[dyn_active_count + 1];
    float* new_vel_x = new float[dyn_active_count + 1];
    float* new_vel_y = new float[dyn_active_count + 1];
    int* new_type = new int[dyn_active_count + 1];
    int* new_state = new int[dyn_active_count + 1];
    float* new_anim_timer = new float[dyn_active_count + 1];
    bool* new_facing_right = new bool[dyn_active_count + 1];
    float* new_jump_timer = new float[dyn_active_count + 1];
    float* new_teleport_timer = new float[dyn_active_count + 1];
    float* new_attack_timer = new float[dyn_active_count + 1];
    
    for (int i = 0; i < dyn_active_count; i++) {
        new_pos_x[i] = dyn_pos_x[i];
        new_pos_y[i] = dyn_pos_y[i];
        new_vel_x[i] = dyn_vel_x[i];
        new_vel_y[i] = dyn_vel_y[i];
        new_type[i] = dyn_type[i];
        new_state[i] = dyn_state[i];
        new_anim_timer[i] = dyn_anim_timer[i];
        new_facing_right[i] = dyn_facing_right[i];
        new_jump_timer[i] = dyn_jump_timer[i];
        new_teleport_timer[i] = dyn_teleport_timer[i];
        new_attack_timer[i] = dyn_attack_timer[i];
    }
    
    new_pos_x[dyn_active_count] = x;
    new_pos_y[dyn_active_count] = y;
    new_vel_x[dyn_active_count] = vx;
    new_vel_y[dyn_active_count] = vy;
    new_type[dyn_active_count] = type;
    new_state[dyn_active_count] = state;
    new_anim_timer[dyn_active_count] = 0.0f;
    new_facing_right[dyn_active_count] = facingRight;
    new_jump_timer[dyn_active_count] = 0.0f;
    new_teleport_timer[dyn_active_count] = 0.0f;
    new_attack_timer[dyn_active_count] = 0.0f;
    
    if (dyn_active_count > 0) {
        delete[] dyn_pos_x; delete[] dyn_pos_y;
        delete[] dyn_vel_x; delete[] dyn_vel_y;
        delete[] dyn_type; delete[] dyn_state;
        delete[] dyn_anim_timer; delete[] dyn_facing_right;
        delete[] dyn_jump_timer; delete[] dyn_teleport_timer;
        delete[] dyn_attack_timer;
    }
    
    dyn_pos_x = new_pos_x; dyn_pos_y = new_pos_y;
    dyn_vel_x = new_vel_x; dyn_vel_y = new_vel_y;
    dyn_type = new_type; dyn_state = new_state;
    dyn_anim_timer = new_anim_timer; dyn_facing_right = new_facing_right;
    dyn_jump_timer = new_jump_timer; dyn_teleport_timer = new_teleport_timer;
    dyn_attack_timer = new_attack_timer;
    
    dyn_active_count++;
}

void remove_dynamic_enemy(int index,
                       float*& dyn_pos_x, float*& dyn_pos_y,
                       float*& dyn_vel_x, float*& dyn_vel_y,
                       int*& dyn_type, int*& dyn_state,
                       float*& dyn_anim_timer, bool*& dyn_facing_right,
                       float*& dyn_jump_timer, float*& dyn_teleport_timer,
                       float*& dyn_attack_timer,
                       int& dyn_active_count) {
    if (dyn_active_count <= 0) return;
    
    if (dyn_active_count == 1) {
        delete[] dyn_pos_x; delete[] dyn_pos_y;
        delete[] dyn_vel_x; delete[] dyn_vel_y;
        delete[] dyn_type; delete[] dyn_state;
        delete[] dyn_anim_timer; delete[] dyn_facing_right;
        delete[] dyn_jump_timer; delete[] dyn_teleport_timer;
        delete[] dyn_attack_timer;
        
        dyn_pos_x = nullptr; dyn_pos_y = nullptr;
        dyn_vel_x = nullptr; dyn_vel_y = nullptr;
        dyn_type = nullptr; dyn_state = nullptr;
        dyn_anim_timer = nullptr; dyn_facing_right = nullptr;
        dyn_jump_timer = nullptr; dyn_teleport_timer = nullptr;
        dyn_attack_timer = nullptr;
        dyn_active_count = 0;
        return;
    }

    float* new_pos_x = new float[dyn_active_count - 1];
    float* new_pos_y = new float[dyn_active_count - 1];
    float* new_vel_x = new float[dyn_active_count - 1];
    float* new_vel_y = new float[dyn_active_count - 1];
    int* new_type = new int[dyn_active_count - 1];
    int* new_state = new int[dyn_active_count - 1];
    float* new_anim_timer = new float[dyn_active_count - 1];
    bool* new_facing_right = new bool[dyn_active_count - 1];
    float* new_jump_timer = new float[dyn_active_count - 1];
    float* new_teleport_timer = new float[dyn_active_count - 1];
    float* new_attack_timer = new float[dyn_active_count - 1];
    
    int j = 0;
    for (int i = 0; i < dyn_active_count; i++) {
        if (i == index) continue;
        new_pos_x[j] = dyn_pos_x[i];
        new_pos_y[j] = dyn_pos_y[i];
        new_vel_x[j] = dyn_vel_x[i];
        new_vel_y[j] = dyn_vel_y[i];
        new_type[j] = dyn_type[i];
        new_state[j] = dyn_state[i];
        new_anim_timer[j] = dyn_anim_timer[i];
        new_facing_right[j] = dyn_facing_right[i];
        new_jump_timer[j] = dyn_jump_timer[i];
        new_teleport_timer[j] = dyn_teleport_timer[i];
        new_attack_timer[j] = dyn_attack_timer[i];
        j++;
    }
    
    delete[] dyn_pos_x; delete[] dyn_pos_y;
    delete[] dyn_vel_x; delete[] dyn_vel_y;
    delete[] dyn_type; delete[] dyn_state;
    delete[] dyn_anim_timer; delete[] dyn_facing_right;
    delete[] dyn_jump_timer; delete[] dyn_teleport_timer;
    delete[] dyn_attack_timer;
    
    dyn_pos_x = new_pos_x; dyn_pos_y = new_pos_y;
    dyn_vel_x = new_vel_x; dyn_vel_y = new_vel_y;
    dyn_type = new_type; dyn_state = new_state;
    dyn_anim_timer = new_anim_timer; dyn_facing_right = new_facing_right;
    dyn_jump_timer = new_jump_timer; dyn_teleport_timer = new_teleport_timer;
    dyn_attack_timer = new_attack_timer;
    
    dyn_active_count--;
}


// Main Function


// Initializes the window, resources, game variables, and runs the main game loop.


int main() 
{
    srand(time(0)); // Seed random number generator

    // Background Music
    Music bgMusic;
    if (!bgMusic.openFromFile("Asset/Sound/mus.ogg")) {
        cout << "Error loading music" << endl;
    } else {
        bgMusic.setLoop(true);
        bgMusic.play();
    }

    // Game Constants
    const int SCREEN_WIDTH = 1136;
    const int SCREEN_HEIGHT = 896;
    const int TILE_SIZE = 32;
    const int ROWS = 28;
    const int COLS = 36;

    // Enemy Constants
    const int MAX_ENEMIES = 20;
    const int ENEMY_NONE = 0;
    const int ENEMY_GHOST = 1;
    const int ENEMY_SKELETON = 2;
    const int ENEMY_INVISIBLE_MAN = 3;
    const int ENEMY_CHELNOV = 4;
    const int ENEMY_DYNAM = 5; // DynamEnemy (Producer)
    const int OBJECT_CLOUD = 6; // Cloud Object

    // Projectile Constants
    const int MAX_PROJECTILES = 20;
    const float PROJ_SPEED = 6.0f;

    // Game States
    const int STATE_START_SCREEN = 0;
    const int STATE_MENU_LOAD = 1;
    const int STATE_CHAR_SELECT = 2;
    const int STATE_LEVEL_1 = 3;
    const int STATE_LEVEL_2 = 4;
    const int STATE_LEVEL_3 = 7; // New Level 3
    const int STATE_GAME_WON = 5;
    const int STATE_GAME_LOST = 6;

    // Player States
    const int P_STATE_NORMAL = 0;
    const int P_STATE_VACUUM = 1;
    const int P_STATE_DYING = 2;

    // Player Constants
    const float GRAVITY = 0.8f;
    const float JUMP_FORCE = -16.0f;
    const float MOVE_SPEED = 5.0f;
    const int PLAYER_WIDTH = 60;
    const int PLAYER_HEIGHT = 80;

    // Character Speed & Vacuum Multipliers
    const float SPEED_YELLOW = 1.0f;
    const float SPEED_GREEN = 1.5f;
    const float VACUUM_RANGE_YELLOW = 1.2f;
    const float VACUUM_RANGE_GREEN = 1.0f;
    const float VACUUM_POWER_YELLOW = 1.2f;
    const float VACUUM_POWER_GREEN = 1.0f;

    // Enemy States
    const int E_STATE_NORMAL = 0;
    const int E_STATE_SUCKED = 1;
    const int E_STATE_DEAD = 2;
    const int E_STATE_IN_VACUUM = 3;
    const int E_STATE_THROWN = 4;
    const int E_STATE_FADING = 5;
    const int E_STATE_ATTACKING = 6;

    // Scoring Constants
    const int POINTS_GHOST = 50;
    const int POINTS_SKELETON = 75;
    const int POINTS_MULTI_KILL_2 = 200;
    const int POINTS_MULTI_KILL_3 = 500;
    const int POINTS_VACUUM_BURST = 300;
    const int POINTS_LEVEL_CLEAR = 1000;
    const int PENALTY_DAMAGE = -50;
    const int PENALTY_DEATH = -200;

    // (Window and Texture loading)
    RenderWindow window(VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Tumble Pop");
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true); // Try to force 60 FPS cap

    //  Resources 
    Texture startBgTex, menuBgTex, charSelectBgTex, lvl1BgTex;
    Sprite background_sprite;

    if (!startBgTex.loadFromFile("Asset/Sprite/starting_bg.png")) cout << "Error loading starting_bg.png" << endl;
    if (!menuBgTex.loadFromFile("Asset/Sprite/gameNorL_bg.png")) cout << "Error loading gameNorL_bg.png" << endl;
    if (!charSelectBgTex.loadFromFile("Asset/Sprite/selectCharacter_background.png")) cout << "Error loading characterSelection_background.png" << endl;
    if (!lvl1BgTex.loadFromFile("Asset/Sprite/lvl1_background.png")) cout << "Error loading lvl1_background.png" << endl;
    Texture lvl2BgTex;
    if (!lvl2BgTex.loadFromFile("Asset/Sprite/level2_grid.png")) cout << "Error loading level2_grid.png for level 2" << endl;
    Texture lvl3BgTex;
    if (!lvl3BgTex.loadFromFile("Asset/Sprite/level3_background.png")) cout << "Error loading level3_background.png" << endl;
    
    Texture wonBgTex, lostBgTex;
    if (!wonBgTex.loadFromFile("Asset/Sprite/won_background.png")) cout << "Error loading won_background.png" << endl;
    if (!lostBgTex.loadFromFile("Asset/Sprite/lost_background.png")) cout << "Error loading lost_background.png" << endl;
    
    Texture blockTex, diagonalBlockTex;
    if (!blockTex.loadFromFile("Asset/Sprite/block1.png")) cout << "Error loading block1.png" << endl;
    if (!diagonalBlockTex.loadFromFile("Asset/Sprite/diagonal box(1).png")) cout << "Error loading diagonal box(1).png for diagonal" << endl;

    Sprite block_sprite, diagonal_sprite;
    block_sprite.setTexture(blockTex);
    block_sprite.setScale(0.5f, 0.5f);
    diagonal_sprite.setTexture(diagonalBlockTex);
    diagonal_sprite.setScale(0.858f, 0.858f); 

    Texture charTex;
    if (!charTex.loadFromFile("Asset/Sprite/characters_animations.png")) cout << "Error loading characters_animations.png" << endl;
    Sprite player_sprite;
    player_sprite.setTexture(charTex);
    
    // Enemy Textures
    Texture ghostTex, skelTex, imanTex;
    if (!ghostTex.loadFromFile("Asset/Sprite/ghost_animation.png")) cout << "Error loading ghost_animation.png" << endl;
    if (!skelTex.loadFromFile("Asset/Sprite/skeleton_animations.png")) cout << "Error loading skeleton_animations.png" << endl;
    if (!imanTex.loadFromFile("Asset/Sprite/i_man_animations.png")) cout << "Error loading i_man_animations.png" << endl;
    Texture chelnovTex;
    if (!chelnovTex.loadFromFile("Asset/Sprite/chelnov_animations.png")) cout << "Error loading chelnov_animations.png" << endl;
    
    Texture cloudTex;
    if (!cloudTex.loadFromFile("Asset/Sprite/cloud.png")) cout << "Error loading cloud.png" << endl;
    Sprite cloud_sprite;
    cloud_sprite.setTexture(cloudTex);
    cloud_sprite.setScale(1.5f, 1.5f);
    
    Sprite enemy_sprite; 
    Sprite projectile_sprite;
    
    // Load font
    Font gameFont;
    if (!gameFont.loadFromFile("Asset/Font/04B_19__.TTF")) {
        cout << "Error loading font file" << endl;
    }

    // Game Variables
    int game_state = STATE_START_SCREEN;
    bool is_new_game = true;
    int player_character = 0; 
    int level_won = 0;
    int level2_wave = 0;
    int level3_phase = 0; // 0: Cloud with Producer, 1: Cloud Platform
    
    // Cloud Variables
    float cloud_x = 500.0f; // Center X
    float cloud_y = 200.0f;
    float cloud_vy = 2.0f;
    int cloud_health = 5;
    bool cloud_active = true;
    float cloud_spawn_timer = 0.0f;
    int cloud_direction = 1; // 1 = Down, -1 = Up
    
    // Player State
    float player_pos_x = 550, player_pos_y = 40; // Safe spawn (Top Platform, y=40 
    float player_vel_x = 0, player_vel_y = 0;
    bool player_on_ground = false;
    int player_anim_state = 0; 
    float player_anim_timer = 0;
    bool player_facing_right = true;
    int player_aim_direction = 0; // 0=R, 1=L, 2=U, 3=D
    float player_aim_angle = 0.0f; // For Yellow Character 360 aiming
    
    int player_state = P_STATE_NORMAL;
    int player_lives = 3;
    int player_captured_count = 0;
    int player_captured_enemies[MAX_ENEMIES]; 
    for(int i=0; i<MAX_ENEMIES; i++)
         player_captured_enemies[i] = -1; // Initialize
    bool shiftPressed = false;

    // SCORING VARIABLES
    int score = 0;
    int comboStreak = 0;
    bool tookDamageThisFrame = false;
    int totalCapturedInVacuum = 0;
    float enemy_vel_y_stored[MAX_ENEMIES];
    int enemiesInAir = 0;

    // Enemy Arrays (Static for Level 1 & 2)
    float enemy_pos_x[MAX_ENEMIES];
    float enemy_pos_y[MAX_ENEMIES];
    float enemy_vel_x[MAX_ENEMIES];
    float enemy_vel_y[MAX_ENEMIES];
    int enemy_type[MAX_ENEMIES]; 
    int enemy_state[MAX_ENEMIES]; 
    float enemy_anim_timer[MAX_ENEMIES];
    bool enemy_facing_right[MAX_ENEMIES];
    float enemy_jump_timer[MAX_ENEMIES] = {0.0f};
    float enemy_teleport_timer[MAX_ENEMIES] = {0.0f};
    float enemy_attack_timer[MAX_ENEMIES] = {0.0f};

    // Dynamic Enemy Pointers (For Level 3)
    int dyn_active_count = 0;
    float* dyn_pos_x = nullptr;
    float* dyn_pos_y = nullptr;
    float* dyn_vel_x = nullptr;
    float* dyn_vel_y = nullptr;
    int* dyn_type = nullptr;
    int* dyn_state = nullptr;
    float* dyn_anim_timer = nullptr;
    bool* dyn_facing_right = nullptr;
    float* dyn_jump_timer = nullptr;
    float* dyn_teleport_timer = nullptr;
    float* dyn_attack_timer = nullptr;
    
    

    // Projectile Arrays
    float fireball_pos_x[MAX_PROJECTILES];
    float fireball_pos_y[MAX_PROJECTILES];
    float fireball_vel_x[MAX_PROJECTILES];
    float fireball_vel_y[MAX_PROJECTILES];
    bool fireball_active[MAX_PROJECTILES];

    // Initialize Projectiles
    for(int i=0; i<MAX_PROJECTILES; i++) fireball_active[i] = false;

    // Level Grid
    char level_grid[ROWS][COLS];
    char level2grid[ROWS][COLS];
    char level3grid[ROWS][COLS];
    load_level_1(level_grid); 
    generate_level_2_random(level2grid);
    generate_level_3(level3grid);
    
    // Main Loop
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) window.close();
        }

        // Aiming Input
        if (player_character == 1) { // Yellow Character (360 Aiming)
            float dx = 0, dy = 0;
            if (Keyboard::isKeyPressed(Keyboard::D)) dx = 1;
            if (Keyboard::isKeyPressed(Keyboard::A)) dx = -1;
            if (Keyboard::isKeyPressed(Keyboard::W)) dy = -1;
            if (Keyboard::isKeyPressed(Keyboard::S)) dy = 1;

            if (dx != 0 || dy != 0) {
                player_aim_angle = atan2(dy, dx); // Calculate angle in radians
                
                // Update discrete direction for sprite selection
                if (abs(dx) > abs(dy)) {
                    player_aim_direction = (dx > 0) ? 0 : 1;
                } else {
                    player_aim_direction = (dy > 0) ? 3 : 2;
                }
            }
        } else { // Green Character ( 4 Directions)
            if (Keyboard::isKeyPressed(Keyboard::D)) player_aim_direction = 0; // Right
            else if (Keyboard::isKeyPressed(Keyboard::A)) player_aim_direction = 1; // Left
            else if (Keyboard::isKeyPressed(Keyboard::W)) player_aim_direction = 2; // Up
            else if (Keyboard::isKeyPressed(Keyboard::S)) player_aim_direction = 3; // Down
        }


        if (game_state == STATE_START_SCREEN) background_sprite.setTexture(startBgTex);
        else if (game_state == STATE_MENU_LOAD) background_sprite.setTexture(menuBgTex);
        else if (game_state == STATE_CHAR_SELECT) background_sprite.setTexture(charSelectBgTex); 
        else if (game_state == STATE_LEVEL_1) background_sprite.setTexture(lvl1BgTex);
        else if (game_state == STATE_LEVEL_2) background_sprite.setTexture(lvl2BgTex);
        else if (game_state == STATE_LEVEL_3) background_sprite.setTexture(lvl3BgTex);
        else if (game_state == STATE_GAME_WON) background_sprite.setTexture(wonBgTex);
        else if (game_state == STATE_GAME_LOST) background_sprite.setTexture(lostBgTex);

        int prevGameState = game_state;
        handle_input(window, game_state, is_new_game, player_character, level_won);
        
        // Check if we just started the level (Reset Game)
        if (game_state == STATE_LEVEL_1 && prevGameState != STATE_LEVEL_1) {
             // Reset Player
             player_vel_x = 0; player_vel_y = 0;
             player_on_ground = false;
             player_state = P_STATE_NORMAL;
             player_lives = 3;
             player_captured_count = 0;
             
             // Reset Score
             score = 0;
             comboStreak = 0;
             totalCapturedInVacuum = 0;
             enemiesInAir = 0;
             
             // Reset Enemies
             initialize_enemies(enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, MAX_ENEMIES);
             find_safe_spawn(level_grid, player_pos_x, player_pos_y, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, ROWS, COLS, TILE_SIZE, PLAYER_HEIGHT, MAX_ENEMIES, SCREEN_WIDTH, SCREEN_HEIGHT);
        } else if (game_state == STATE_LEVEL_2 && prevGameState != STATE_LEVEL_2) {
            // Reset Player
             player_vel_x = 0; player_vel_y = 0;
             player_on_ground = false;
             player_state = P_STATE_NORMAL;
             player_lives = 3;
             player_captured_count = 0;
             
             // Reset Score
             score = 0;
             comboStreak = 0;
             totalCapturedInVacuum = 0;
             enemiesInAir = 0;

            // Wave 1: 2 Ghosts, 4 Skeletons
            spawn_enemies_on_platforms(level2grid, 2, 4, 0, 0, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, enemy_attack_timer, MAX_ENEMIES, TILE_SIZE, PLAYER_HEIGHT, ROWS, COLS);
            find_safe_spawn(level2grid, player_pos_x, player_pos_y, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, ROWS, COLS, TILE_SIZE, PLAYER_HEIGHT, MAX_ENEMIES, SCREEN_WIDTH, SCREEN_HEIGHT);
            level2_wave = 1;
        } else if (game_state == STATE_LEVEL_3 && prevGameState != STATE_LEVEL_3) {
             // Reset Player
             player_vel_x = 0; player_vel_y = 0;
             player_on_ground = false;
             player_state = P_STATE_NORMAL;
             player_lives = 3;
             player_captured_count = 0;
             
             // Reset Score
             // score = 0; // Keep score from previous level
             comboStreak = 0;
             totalCapturedInVacuum = 0;
             enemiesInAir = 0;
             
             // Clear dynamic enemies
             if (dyn_active_count > 0) {
                delete[] dyn_pos_x; delete[] dyn_pos_y;
                delete[] dyn_vel_x; delete[] dyn_vel_y;
                delete[] dyn_type; delete[] dyn_state;
                delete[] dyn_anim_timer; delete[] dyn_facing_right;
                delete[] dyn_jump_timer; delete[] dyn_teleport_timer;
                delete[] dyn_attack_timer;
                dyn_pos_x = nullptr; dyn_pos_y = nullptr;
                dyn_vel_x = nullptr; dyn_vel_y = nullptr;
                dyn_type = nullptr; dyn_state = nullptr;
                dyn_anim_timer = nullptr; dyn_facing_right = nullptr;
                dyn_jump_timer = nullptr; dyn_teleport_timer = nullptr;
                dyn_attack_timer = nullptr;
                dyn_active_count = 0;
             }

             // Spawn initial Level 3 Enemies (e.g., 1 Producer)
             add_dynamic_enemy(500, 100, 0, 0, ENEMY_DYNAM, E_STATE_NORMAL, true, dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_vel_y, dyn_type, dyn_state, dyn_anim_timer, dyn_facing_right, dyn_jump_timer, dyn_teleport_timer, dyn_attack_timer, dyn_active_count);
             
             
             
             // Reset Cloud
             cloud_health = 5;
             cloud_active = true;
             cloud_y = 200.0f;
             cloud_direction = 1;

             // Reset Level 3 Grid d)
             // The cloud moves in the center gap 
             
             for(int r=5; r<27; r++) { // Rows between top platform and ground
                 for(int c=13; c<=22; c++) {
                     level3grid[r][c] = ' ';
                 }
             }
        }
        
        // Vacuum Input
        if (Keyboard::isKeyPressed(Keyboard::LShift) || Keyboard::isKeyPressed(Keyboard::RShift)) {
            if (player_state != P_STATE_DYING) player_state = P_STATE_VACUUM;
        } else {
            if (player_state == P_STATE_VACUUM) player_state = P_STATE_NORMAL;
            totalCapturedInVacuum = 0; // Reset burst counter
        }

        // Throw Input
        static bool spacePressed = false;
        if (Keyboard::isKeyPressed(Keyboard::Space)) {
             if (!spacePressed && player_captured_count > 0) {
                  if (game_state == STATE_LEVEL_3) {
                      // Dynamic Throwing Logic
                      float throwSpeed = 10.0f;
                      for (int i = 0; i < player_captured_count; i++) {
                          float vx, vy;
                          if (player_character == 1) { // Yellow (360)
                              vx = throwSpeed * cos(player_aim_angle);
                              vy = throwSpeed * sin(player_aim_angle);
                          } else { // Green (4-way)
                              vx = (player_aim_direction == 0) ? throwSpeed : (player_aim_direction == 1 ? -throwSpeed : 0);
                              vy = (player_aim_direction == 2) ? -throwSpeed : (player_aim_direction == 3 ? throwSpeed : 0);
                          }
                          // Add projectile to dynamic list
                          add_dynamic_enemy(player_pos_x, player_pos_y, vx, vy, player_captured_enemies[i], E_STATE_THROWN, player_facing_right, dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_vel_y, dyn_type, dyn_state, dyn_anim_timer, dyn_facing_right, dyn_jump_timer, dyn_teleport_timer, dyn_attack_timer, dyn_active_count);
                      }
                      
                      player_captured_count = 0;
                  } else {
                      // Static Throwing Logic 
                      throw_enemies(player_pos_x, player_pos_y, player_facing_right, player_aim_direction, player_aim_angle, player_captured_count, player_captured_enemies, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_state, enemy_type, enemy_anim_timer, score, enemy_vel_y_stored, enemiesInAir, POINTS_GHOST, POINTS_SKELETON, POINTS_MULTI_KILL_2, POINTS_MULTI_KILL_3, player_character, MAX_ENEMIES);
                  }
                  spacePressed = true;
             }
        } else {
            spacePressed = false;
        }

        // LIFO Throw Input
        static bool ePressed = false;
        if (Keyboard::isKeyPressed(Keyboard::E)) {
            if (!ePressed && player_captured_count > 0) {
                if (game_state == STATE_LEVEL_3) {
                     // Dynamic Throw Last Logic
                     player_captured_count--;
                     int typeToThrow = player_captured_enemies[player_captured_count];
                     
                     
                     
                     float throwSpeed = 15.0f;
                     float vx, vy;
                     if (player_character == 1) { // Yellow
                         vx = throwSpeed * cos(player_aim_angle);
                         vy = throwSpeed * sin(player_aim_angle);
                     } else { // Green
                         vx = (player_aim_direction == 0) ? throwSpeed : (player_aim_direction == 1 ? -throwSpeed : 0);
                         vy = (player_aim_direction == 2) ? -throwSpeed : (player_aim_direction == 3 ? throwSpeed : 0);
                     }
                     add_dynamic_enemy(player_pos_x, player_pos_y, vx, vy, typeToThrow, E_STATE_THROWN, player_facing_right, dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_vel_y, dyn_type, dyn_state, dyn_anim_timer, dyn_facing_right, dyn_jump_timer, dyn_teleport_timer, dyn_attack_timer, dyn_active_count);
                } else {
                    throw_last_enemy(player_captured_count, player_captured_enemies, player_aim_direction, player_aim_angle, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_state, enemy_type, player_pos_x, player_pos_y, player_character, MAX_ENEMIES);
                }
                ePressed = true;
            }
        } else {
            ePressed = false;
        }
        
        if (game_state == STATE_LEVEL_1) {
            tookDamageThisFrame = false;  // Reset damage flag each frame

            // Check Win/Loss Conditions
            if (player_lives <= 0) {
                game_state = STATE_GAME_LOST;
            } else {
                // Check if all enemies are defeated
                int activeEnemies = 0;
                for(int i=0; i<MAX_ENEMIES; i++) {
                    if (enemy_type[i] != ENEMY_NONE && enemy_state[i] != E_STATE_DEAD) {
                        activeEnemies++;
                    }
                }
                
                if (activeEnemies == 0) {
                    level_won = 1;
                    game_state = STATE_GAME_WON;
                }
                
            }

            if (player_state != P_STATE_DYING) {
                update_player(player_pos_x, player_pos_y, player_vel_x, player_vel_y, player_on_ground, player_anim_state, player_anim_timer, player_facing_right, level_grid, player_character, GRAVITY, JUMP_FORCE, MOVE_SPEED, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS, SPEED_GREEN, SPEED_YELLOW);
                int currentMaxCapture = 3; // Default for Level 1
                check_vacuum(player_pos_x, player_pos_y, player_state, player_facing_right, player_aim_direction, player_aim_angle, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, enemy_vel_x, player_captured_count, player_captured_enemies, player_character, score, totalCapturedInVacuum, MAX_ENEMIES, VACUUM_RANGE_YELLOW, VACUUM_RANGE_GREEN, VACUUM_POWER_YELLOW, VACUUM_POWER_GREEN);
            }
            update_enemies(enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, enemy_attack_timer, level_grid, fireball_pos_x, fireball_pos_y, fireball_vel_x, fireball_vel_y, fireball_active, player_pos_x, MAX_ENEMIES, GRAVITY, TILE_SIZE, ROWS, COLS, SCREEN_WIDTH, SCREEN_HEIGHT, MAX_PROJECTILES, PROJ_SPEED);
            check_collisions(player_pos_x, player_pos_y, player_state, player_lives, player_anim_timer, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, player_captured_count, score, comboStreak, tookDamageThisFrame, level_grid, game_state, MAX_ENEMIES, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS);
            check_enemy_collisions(enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, enemy_anim_timer, MAX_ENEMIES);
        } else if (game_state == STATE_LEVEL_2) {
            if (player_lives <= 0) {
                game_state = STATE_GAME_LOST;
            }

            if (player_state != P_STATE_DYING) {
                update_player(player_pos_x, player_pos_y, player_vel_x, player_vel_y, player_on_ground, player_anim_state, player_anim_timer, player_facing_right, level2grid, player_character, GRAVITY, JUMP_FORCE, MOVE_SPEED, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS, SPEED_GREEN, SPEED_YELLOW);
                int currentMaxCapture = 5; // Level 2 limit
                check_vacuum(player_pos_x, player_pos_y, player_state, player_facing_right, player_aim_direction, player_aim_angle, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, enemy_vel_x, player_captured_count, player_captured_enemies, player_character, score, totalCapturedInVacuum, MAX_ENEMIES, VACUUM_RANGE_YELLOW, VACUUM_RANGE_GREEN, VACUUM_POWER_YELLOW, VACUUM_POWER_GREEN);
            }
            update_enemies(enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, enemy_attack_timer, level2grid, fireball_pos_x, fireball_pos_y, fireball_vel_x, fireball_vel_y, fireball_active, player_pos_x, MAX_ENEMIES, GRAVITY, TILE_SIZE, ROWS, COLS, SCREEN_WIDTH, SCREEN_HEIGHT, MAX_PROJECTILES, PROJ_SPEED);
            update_projectiles(fireball_pos_x, fireball_pos_y, fireball_vel_x, fireball_vel_y, fireball_active, level2grid, player_pos_x, player_pos_y, player_state, player_lives, player_anim_timer, MAX_PROJECTILES, TILE_SIZE, ROWS, COLS, PLAYER_WIDTH, PLAYER_HEIGHT);
            check_collisions(player_pos_x, player_pos_y, player_state, player_lives, player_anim_timer, enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, player_captured_count, score, comboStreak, tookDamageThisFrame, level2grid, game_state, MAX_ENEMIES, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS);
            check_enemy_collisions(enemy_pos_x, enemy_pos_y, enemy_type, enemy_state, enemy_anim_timer, MAX_ENEMIES);

            
            // Wave Logic for Level 2
            int activeEnemies = 0;
            for(int i=0; i<MAX_ENEMIES; i++) {
                if (enemy_type[i] != ENEMY_NONE && enemy_state[i] != E_STATE_DEAD) {
                    activeEnemies++;
                }
            }
            
            if (activeEnemies == 0) {
                if (level2_wave < 4) {
                    level2_wave++;
                    if (level2_wave == 2) {
                        // Wave 2: 2 Ghosts, 2 Skeletons, 3 Invisible Men
                        spawn_enemies_on_platforms(level2grid, 2, 2, 3, 0, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, enemy_attack_timer, MAX_ENEMIES, TILE_SIZE, PLAYER_HEIGHT, ROWS, COLS);
                    } else if (level2_wave == 3) {
                         // Wave 3: 4 Chelnovs, 2 Skeletons, 2 Invisible Men
                        spawn_enemies_on_platforms(level2grid, 0, 2, 2, 4, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, enemy_attack_timer, MAX_ENEMIES, TILE_SIZE, PLAYER_HEIGHT, ROWS, COLS);
                    } else {
                        level_won = 2; // Set Level 2 Won flag
                        game_state = STATE_GAME_WON; // Go to Win Screen
                        level2_wave = 0; // Reset for next time if needed
                    }

                }
            }
        } else if (game_state == STATE_LEVEL_3) {
            if (player_lives <= 0) {
                game_state = STATE_GAME_LOST;
            }

            if (player_state != P_STATE_DYING) {
                update_player(player_pos_x, player_pos_y, player_vel_x, player_vel_y, player_on_ground, player_anim_state, player_anim_timer, player_facing_right, level3grid, player_character, GRAVITY, JUMP_FORCE, MOVE_SPEED, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS, SPEED_GREEN, SPEED_YELLOW);
                check_vacuum(player_pos_x, player_pos_y, player_state, player_facing_right, player_aim_direction, player_aim_angle, dyn_pos_x, dyn_pos_y, dyn_type, dyn_state, dyn_vel_x, player_captured_count, player_captured_enemies, player_character, score, totalCapturedInVacuum, dyn_active_count, VACUUM_RANGE_YELLOW, VACUUM_RANGE_GREEN, VACUUM_POWER_YELLOW, VACUUM_POWER_GREEN);
            }
            update_enemies(dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_vel_y, dyn_type, dyn_facing_right, dyn_anim_timer, dyn_state, dyn_jump_timer, dyn_teleport_timer, dyn_attack_timer, level3grid, fireball_pos_x, fireball_pos_y, fireball_vel_x, fireball_vel_y, fireball_active, player_pos_x, dyn_active_count, GRAVITY, TILE_SIZE, ROWS, COLS, SCREEN_WIDTH, SCREEN_HEIGHT, MAX_PROJECTILES, PROJ_SPEED);
            check_collisions(player_pos_x, player_pos_y, player_state, player_lives, player_anim_timer, dyn_pos_x, dyn_pos_y, dyn_type, dyn_state, player_captured_count, score, comboStreak, tookDamageThisFrame, level3grid, game_state, dyn_active_count, PLAYER_WIDTH, PLAYER_HEIGHT, TILE_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT, ROWS, COLS);
            check_enemy_collisions(dyn_pos_x, dyn_pos_y, dyn_type, dyn_state, dyn_anim_timer, dyn_active_count);
            
            // Cloud Logic
            if (cloud_active) {
                // Movement
                cloud_y += cloud_vy * cloud_direction;
                if (cloud_y < 250) cloud_direction = 1; // Limit upward movement to row 8
                if (cloud_y > 700) cloud_direction = -1;
                
                // Spawning Logic
                int cloud_row = (int)(cloud_y / TILE_SIZE);
                // Check alignment with platform rows (8, 13, 18, 23)
                if (cloud_row == 8 || cloud_row == 13 || cloud_row == 18 || cloud_row == 23) {
                     cloud_spawn_timer += 1.0f;
                     if (cloud_spawn_timer > 30.0f) { // Spawn every ~0.5 second when aligned
                         // Find inactive enemy slot
                        
                         
                         // Spawn on left or right platform randomly
                         bool left = rand() % 2 == 0;
                         float spawnX = left ? 12 * TILE_SIZE : 23 * TILE_SIZE; // Edge of platforms (approx)
                         float spawnY = cloud_row * TILE_SIZE - 40;
                         
                         int r = rand() % 2; 
                         int enemyToSpawn = 0;
                         if (r == 0) enemyToSpawn = ENEMY_GHOST; // Ghost
                         else enemyToSpawn = ENEMY_SKELETON; // Skeleton
                        

                         add_dynamic_enemy(spawnX, spawnY, left ? 2.0f : -2.0f, 0, enemyToSpawn, E_STATE_NORMAL, left, dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_vel_y, dyn_type, dyn_state, dyn_anim_timer, dyn_facing_right, dyn_jump_timer, dyn_teleport_timer, dyn_attack_timer, dyn_active_count);
                         cloud_spawn_timer = 0;
                     }
                }
                
                // Collision with Thrown Enemies
                for(int i=0; i<dyn_active_count; i++) {
                    if (dyn_state[i] == E_STATE_THROWN) {
                        // Simple collision
                        if (dyn_pos_x[i] < cloud_x + 100 && dyn_pos_x[i] + 40 > cloud_x &&
                            dyn_pos_y[i] < cloud_y + 60 && dyn_pos_y[i] + 40 > cloud_y) {
                                
                            cloud_health--;
                            dyn_state[i] = E_STATE_DEAD; // Mark as dead, will be removed by check_enemy_collisions or similar
                            
                            if (cloud_health <= 0) {
                                cloud_active = false;
                                // Turn into platform
                                int gridX = (int)(cloud_x / TILE_SIZE);
                                int gridY = (int)(cloud_y / TILE_SIZE);
                                // Create a 4-tile wide platform in the grid
                                for(int k=0; k<4; k++) {
                                    if (gridX + k < COLS && gridY < ROWS)
                                        level3grid[gridY][gridX + k] = '#';
                                }
                            }
                        }
                    }
                }
            }
            
            // Check Level 3 Win Condition (All enemies dead AND Cloud destroyed)
             int activeEnemies = 0;
            for(int i=0; i<dyn_active_count; i++) {
                if (dyn_type[i] != ENEMY_NONE && dyn_state[i] != E_STATE_DEAD) {
                    activeEnemies++;
                }
            }
            if (activeEnemies == 0 && !cloud_active) {
                 level_won = 3; // Set Level 3 Won flag
                 game_state = STATE_GAME_WON;
            }
        }



        window.clear();
        window.draw(background_sprite);
        
        if (game_state == STATE_LEVEL_1) {
             for(int i=0; i<ROWS; i++) {
                 for(int j=0; j<COLS; j++) {
                     if (level_grid[i][j] == '#') {
                         block_sprite.setPosition(j * TILE_SIZE, i * TILE_SIZE);
                         window.draw(block_sprite);
                     }
                 }
             }
             
             draw_player(window, player_sprite, player_pos_x, player_pos_y, player_character, player_anim_state, player_anim_timer, player_facing_right, player_state, player_aim_direction, PLAYER_WIDTH, PLAYER_HEIGHT);
             
             draw_enemies(window, enemy_sprite, ghostTex, skelTex, imanTex, chelnovTex, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, MAX_ENEMIES);
             
             // === HUD 
             int activeEnemies = 0;
             for(int i=0; i<MAX_ENEMIES; i++) {
                 if (enemy_type[i] != ENEMY_NONE && enemy_state[i] != E_STATE_DEAD) {
                     activeEnemies++;
                 }
             }
             draw_hud(window, gameFont, score, player_lives, activeEnemies, SCREEN_WIDTH);
        } else if (game_state == STATE_LEVEL_2) {
             display_level_2(window, level2grid, background_sprite, block_sprite, diagonal_sprite, TILE_SIZE);
             
             draw_player(window, player_sprite, player_pos_x, player_pos_y, player_character, player_anim_state, player_anim_timer, player_facing_right, player_state, player_aim_direction, PLAYER_WIDTH, PLAYER_HEIGHT);
             
             draw_enemies(window, enemy_sprite, ghostTex, skelTex, imanTex, chelnovTex, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, MAX_ENEMIES);
             draw_projectiles(window, enemy_sprite, chelnovTex, fireball_pos_x, fireball_pos_y, fireball_active, player_anim_timer, MAX_PROJECTILES);
        
             int activeEnemies = 0;
             for (int i = 0; i < MAX_ENEMIES; i++) {
                 if (enemy_type[i] != ENEMY_NONE && enemy_state[i] != E_STATE_DEAD) {
                     activeEnemies++;
                 }
             }
             draw_hud(window, gameFont, score, player_lives, activeEnemies, SCREEN_WIDTH);
        } else if (game_state == STATE_LEVEL_3) {
             display_level_3(window, level3grid, background_sprite, block_sprite, TILE_SIZE);
             draw_player(window, player_sprite, player_pos_x, player_pos_y, player_character, player_anim_state, player_anim_timer, player_facing_right, player_state, player_aim_direction, PLAYER_WIDTH, PLAYER_HEIGHT);
             draw_enemies(window, enemy_sprite, ghostTex, skelTex, imanTex, chelnovTex, dyn_pos_x, dyn_pos_y, dyn_vel_x, dyn_type, dyn_facing_right, dyn_anim_timer, dyn_state, dyn_active_count);
             
             if (cloud_active) {
                 cloud_sprite.setPosition(cloud_x, cloud_y);
                 window.draw(cloud_sprite);
             }
             
             int activeEnemies = 0;
             for (int i = 0; i < dyn_active_count; i++) {
                 if (dyn_type[i] != ENEMY_NONE && dyn_state[i] != E_STATE_DEAD) {
                     activeEnemies++;
                 }
             }
             draw_hud(window, gameFont, score, player_lives, activeEnemies, SCREEN_WIDTH);
        }

        window.display();
    }
    // Clean up dynamic memory before exiting
    if (dyn_active_count > 0) {
        delete[] dyn_pos_x; delete[] dyn_pos_y;
        delete[] dyn_vel_x; delete[] dyn_vel_y;
        delete[] dyn_type; delete[] dyn_state;
        delete[] dyn_anim_timer; delete[] dyn_facing_right;
        delete[] dyn_jump_timer; delete[] dyn_teleport_timer;
        delete[] dyn_attack_timer;
    }
    return 0;
}

// Enemy Functions 

void initialize_enemies(float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], int MAX_ENEMIES) {
    for(int i=0; i<MAX_ENEMIES; i++) {
        enemy_type[i] = 0; // ENEMY_NONE
        enemy_state[i] = 0;
        enemy_jump_timer[i] = 0.0f; // Default timer to 0
        enemy_teleport_timer[i] = 0.0f;
        enemy_pos_x[i] = 0.0f;
        enemy_pos_y[i] = 0.0f;
        enemy_vel_x[i] = 0.0f;
        enemy_vel_y[i] = 0.0f;
        enemy_facing_right[i] = true;
        enemy_anim_timer[i] = 0.0f;
    }

    // Level 1: 8 Ghosts, 4 Skeletons
    // Skeletons (Bottom and Middle)
    // TILE_SIZE is 32
    int TILE_SIZE = 32; 

    enemy_type[0] = 2; enemy_pos_x[0] = 200; enemy_pos_y[0] = 23 * TILE_SIZE - 40; enemy_vel_x[0] = 2.0f; enemy_facing_right[0] = true; 
    enemy_type[1] = 2; enemy_pos_x[1] = 350; enemy_pos_y[1] = 23 * TILE_SIZE - 40; enemy_vel_x[1] = -2.0f; enemy_facing_right[1] = false; 
    enemy_type[2] = 2; enemy_pos_x[2] = 500; enemy_pos_y[2] = 14 * TILE_SIZE - 40; enemy_vel_x[2] = 2.0f; enemy_facing_right[2] = true;
    enemy_type[3] = 2; enemy_pos_x[3] = 300; enemy_pos_y[3] = 14 * TILE_SIZE - 40; enemy_vel_x[3] = -2.0f; enemy_facing_right[3] = false;

    // Set random jump timers for skeletons so they don't all jump at once
    enemy_jump_timer[0] = (rand() % 500) / 100.0f;
    enemy_jump_timer[1] = (rand() % 500) / 100.0f;
    enemy_jump_timer[2] = (rand() % 500) / 100.0f;
    enemy_jump_timer[3] = (rand() % 500) / 100.0f;

    // Ghosts (Scattered)
    // Row 14 
    enemy_type[4] = 1; enemy_pos_x[4] = 100; enemy_pos_y[4] = 14 * TILE_SIZE - 35; enemy_vel_x[4] = 1.5f; enemy_facing_right[4] = true; // GHOST
    enemy_type[5] = 1; enemy_pos_x[5] = 900; enemy_pos_y[5] = 14 * TILE_SIZE - 35; enemy_vel_x[5] = -1.5f; enemy_facing_right[5] = false;
    // Row 9
    enemy_type[6] = 1; enemy_pos_x[6] = 300; enemy_pos_y[6] = 9 * TILE_SIZE - 35; enemy_vel_x[6] = 1.5f; enemy_facing_right[6] = true;
    enemy_type[7] = 1; enemy_pos_x[7] = 700; enemy_pos_y[7] = 9 * TILE_SIZE - 35; enemy_vel_x[7] = -1.5f; enemy_facing_right[7] = false;
    // Row 19
    enemy_type[8] = 1; enemy_pos_x[8] = 400; enemy_pos_y[8] = 19 * TILE_SIZE - 35; enemy_vel_x[8] = 1.5f; enemy_facing_right[8] = true;
    enemy_type[9] = 1; enemy_pos_x[9] = 600; enemy_pos_y[9] = 19 * TILE_SIZE - 35; enemy_vel_x[9] = -1.5f; enemy_facing_right[9] = false;
    // Row 23
    enemy_type[10] = 1; enemy_pos_x[10] = 100; enemy_pos_y[10] = 23 * TILE_SIZE - 35; enemy_vel_x[10] = 1.5f; enemy_facing_right[10] = true;
    enemy_type[11] = 1; enemy_pos_x[11] = 450; enemy_pos_y[11] = 23 * TILE_SIZE - 35; enemy_vel_x[11] = -1.5f; enemy_facing_right[11] = false; 
}

void spawn_enemy_batch(int count, int type, int& currentEnemyIndex, int num_valid_locations, int valid_rows[], int valid_cols[], 
                       float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], 
                       int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], 
                       float enemy_jump_timer[], float enemy_teleport_timer[], int MAX_ENEMIES, int TILE_SIZE) {
    for (int i = 0; i < count && currentEnemyIndex < MAX_ENEMIES; i++) {
        int rand_idx = rand() % num_valid_locations;
        int row = valid_rows[rand_idx];
        int col = valid_cols[rand_idx];

        enemy_pos_x[currentEnemyIndex] = col * TILE_SIZE;
        enemy_pos_y[currentEnemyIndex] = row * TILE_SIZE - 70; // Spawn just above the platform
        enemy_type[currentEnemyIndex] = type;
        
        if (type == 2 || type == 4) { // Skeleton OR Chelnov
                enemy_jump_timer[currentEnemyIndex] = (float)(rand() % 500) / 100.0f; 
        } else if (type == 3) { // Invisible Man
                enemy_teleport_timer[currentEnemyIndex] = 10.0f + (rand() % 6);
        }

        enemy_vel_x[currentEnemyIndex] = (rand() % 2 == 0) ? 1.5f : -1.5f;
        enemy_facing_right[currentEnemyIndex] = enemy_vel_x[currentEnemyIndex] > 0;
        enemy_state[currentEnemyIndex] = 0; // E_STATE_NORMAL
        enemy_anim_timer[currentEnemyIndex] = 0;
        
        currentEnemyIndex++;
    }
}

void spawn_enemies_on_platforms(char level_grid[28][36], int numGhosts, int numSkeletons, int numInvisibleMen, int numChelnovs, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], float enemy_attack_timer[], int MAX_ENEMIES, int TILE_SIZE, int PLAYER_HEIGHT, int ROWS, int COLS) {
    // Reset all enemies first
    for(int i=0; i<MAX_ENEMIES; i++) {
        enemy_type[i] = 0; // ENEMY_NONE
        enemy_state[i] = 0;
        enemy_jump_timer[i] = 0.0f;
        enemy_teleport_timer[i] = 0.0f;
        enemy_attack_timer[i] = 0.0f;
        enemy_pos_x[i] = 0.0f;
        enemy_pos_y[i] = 0.0f;
        enemy_vel_x[i] = 0.0f;
        enemy_vel_y[i] = 0.0f;
        enemy_facing_right[i] = true;
        enemy_anim_timer[i] = 0.0f;
    }

    // all valid platform segments
    int valid_rows[200];
    int valid_cols[200];
    int num_valid_locations = 0;

    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 2; j++) {
            // Check for a 2-tile wide platform segment with clear space above
            if (level_grid[i][j] == '#' && level_grid[i][j+1] == '#' && level_grid[i-1][j] == ' ' && level_grid[i-1][j+1] == ' ') { 
                if (num_valid_locations < 200) {
                    valid_rows[num_valid_locations] = i;
                    valid_cols[num_valid_locations] = j;
                    num_valid_locations++;
                }
                j += 1; // Skip the next tile to avoid spawning enemies too close
            }
        }
    }

    if (num_valid_locations == 0) {
        cout << "Warning: No valid spawn locations found in level 2 level_grid." << endl;
        return; 
    }

    // 2. Spawn enemies at random valid locations
    int currentEnemyIndex = 0;
    
   

    spawn_enemy_batch(numGhosts, 1, currentEnemyIndex, num_valid_locations, valid_rows, valid_cols, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, MAX_ENEMIES, TILE_SIZE);
    spawn_enemy_batch(numSkeletons, 2, currentEnemyIndex, num_valid_locations, valid_rows, valid_cols, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, MAX_ENEMIES, TILE_SIZE);
    spawn_enemy_batch(numInvisibleMen, 3, currentEnemyIndex, num_valid_locations, valid_rows, valid_cols, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, MAX_ENEMIES, TILE_SIZE);
    spawn_enemy_batch(numChelnovs, 4, currentEnemyIndex, num_valid_locations, valid_rows, valid_cols, enemy_pos_x, enemy_pos_y, enemy_vel_x, enemy_vel_y, enemy_type, enemy_facing_right, enemy_anim_timer, enemy_state, enemy_jump_timer, enemy_teleport_timer, MAX_ENEMIES, TILE_SIZE);
}


void update_enemies(float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], int enemy_type[], bool enemy_facing_right[], float enemy_anim_timer[], int enemy_state[], float enemy_jump_timer[], float enemy_teleport_timer[], float enemy_attack_timer[], char level_grid[28][36], float fireball_pos_x[], float fireball_pos_y[], float fireball_vel_x[], float fireball_vel_y[], bool fireball_active[], float player_pos_x, int MAX_ENEMIES, float GRAVITY, int TILE_SIZE, int ROWS, int COLS, int SCREEN_WIDTH, int SCREEN_HEIGHT, int MAX_PROJECTILES, float PROJ_SPEED) {
    for(int i=0; i<MAX_ENEMIES; i++) {
        if (enemy_type[i] == 0) continue; // ENEMY_NONE
        if (enemy_state[i] == 3 || enemy_state[i] == 2) continue; // IN_VACUUM, DEAD

        if (enemy_state[i] == 5) { // FADING
            enemy_vel_x[i] = 0; // Stop movement
            enemy_vel_y[i] = 0;
            enemy_anim_timer[i] += 0.2f;
            if (enemy_anim_timer[i] >= 4.0f) {
                enemy_state[i] = 2; // DEAD
            }
            continue; 
        }

        if (enemy_state[i] == 1) { // SUCKED
            enemy_vel_x[i] = 0;
            enemy_vel_y[i] = 0;
            enemy_anim_timer[i] += 0.2f; // Animate
            continue; 
        }


        int enemy_width = 30;
        int enemy_height = 40;
        if (enemy_type[i] == 1) { enemy_width = 35; enemy_height = 50; } // GHOST
        else if (enemy_type[i] == 2) { enemy_width = 30; enemy_height = 60; } // SKELETON
        else if (enemy_type[i] == 3) { enemy_width = 30; enemy_height = 60; } // INVISIBLE MAN
        else if (enemy_type[i] == 4) { enemy_width = 30; enemy_height = 60; } // CHELNOV
        else if (enemy_type[i] == 5) { enemy_width = 30; enemy_height = 60; } // DYNAM

        if (enemy_type[i] == 3 && enemy_state[i] == 0) { // INVISIBLE MAN, NORMAL
             enemy_teleport_timer[i] -= 1.0f / 60.0f; 
             if (enemy_teleport_timer[i] <= 0) {
                 // Find a random platform
                int attempts = 0;
                while(attempts < 50) {
                    attempts++;
                    int r = rand() % (ROWS - 2) + 1;
                    int c = rand() % (COLS - 2) + 1;
                    
                    if (level_grid[r][c] == '#' && level_grid[r][c+1] == '#') {
                        enemy_pos_x[i] = c * TILE_SIZE;
                        enemy_pos_y[i] = r * TILE_SIZE - 60;
                        enemy_teleport_timer[i] = 5.0f + (rand() % 5); // Reset timer
                        break;
                    }
                }
                if (attempts == 50) enemy_teleport_timer[i] = 2.0f; 
             }
        }

        // Chelnov Fireball Logic
        if (enemy_type[i] == 4 && enemy_state[i] == 0) { // CHELNOV, NORMAL
            enemy_attack_timer[i] += 1.0f / 60.0f;
            if (enemy_attack_timer[i] >= 4.0f) { // Every 4 seconds
                enemy_attack_timer[i] = 0;
                enemy_state[i] = 6; // ATTACKING
                enemy_anim_timer[i] = 0; // Reset animation timer for attack
            }
        } else if (enemy_type[i] == 4 && enemy_state[i] == 6) { // CHELNOV, ATTACKING
            enemy_anim_timer[i] += 0.1f;
            
            // Spawn fireball at a specific frame (e.g., frame 2, which is at animTimer ~ 0.2)
            if (enemy_anim_timer[i] >= 0.2f && enemy_anim_timer[i] < 0.3f) {
                for(int k=0; k<MAX_PROJECTILES; k++) {
                    if (!fireball_active[k]) {
                        fireball_active[k] = true;
                        fireball_pos_x[k] = enemy_pos_x[i] + (enemy_facing_right[i] ? 30 : 0);
                        fireball_pos_y[k] = enemy_pos_y[i] + 10;
                        fireball_vel_x[k] = (player_pos_x > enemy_pos_x[i]) ? PROJ_SPEED : -PROJ_SPEED;
                        fireball_vel_y[k] = 0;
                        break;
                    }
                }
            }

            // Attack duration (1 second)
            if (enemy_anim_timer[i] >= 1.0f) {
                enemy_state[i] = 0; // NORMAL
            }
            continue; 
        }
        
        // Thrown Logic
        if (enemy_state[i] == 4) { // THROWN
            enemy_vel_y[i] += GRAVITY; 
            enemy_pos_x[i] += enemy_vel_x[i];
            enemy_pos_y[i] += enemy_vel_y[i];
            enemy_anim_timer[i] += 0.2f; 
            
            // Grid 
            int player_left = enemy_pos_x[i] / TILE_SIZE;
            int player_right = (enemy_pos_x[i] + enemy_width - 1) / TILE_SIZE; 
            int player_top = enemy_pos_y[i] / TILE_SIZE;
            int player_bottom = (enemy_pos_y[i] + enemy_height - 1) / TILE_SIZE; 
            
            // Clamping
            if (player_left < 0) player_left = 0; if (player_left >= COLS) player_left = COLS - 1;
            if (player_right < 0) player_right = 0; if (player_right >= COLS) player_right = COLS - 1;
            if (player_top < 0) player_top = 0; if (player_top >= ROWS) player_top = ROWS - 1;
            if (player_bottom < 0) player_bottom = 0; if (player_bottom >= ROWS) player_bottom = ROWS - 1;

            // Vertical Collision 
            bool isAirborne = (enemy_vel_y[i] != 0);
            
            if (enemy_vel_y[i] > 0) { // Down
                int pCenter = (enemy_pos_x[i] + enemy_width/2) / TILE_SIZE;
                if (level_grid[player_bottom][player_left] == '#' || level_grid[player_bottom][pCenter] == '#' || level_grid[player_bottom][player_right] == '#') {
                    if (player_bottom == 27) enemy_state[i] = 2; // DEAD
                    else {
                        enemy_pos_y[i] = player_bottom * TILE_SIZE - enemy_height;
                        enemy_vel_y[i] = 0; // Landed
                        isAirborne = false;
                    }
                }
            } else if (enemy_vel_y[i] < 0) { // Up
                if (level_grid[player_top][player_left] == '#' || level_grid[player_top][player_right] == '#') {
                    enemy_pos_y[i] = (player_top + 1) * TILE_SIZE;
                    enemy_vel_y[i] = -enemy_vel_y[i]; // Bounce down
                }
            }
            
            // Horizontal Collision (Only if Airborne)
            if (isAirborne) {
                if (enemy_vel_x[i] > 0) { // Right
                    if (level_grid[player_top][player_right] == '#' || level_grid[player_bottom][player_right] == '#') {
                        if (player_bottom == 27) enemy_state[i] = 2; // DEAD
                        else {
                            enemy_pos_x[i] = player_right * TILE_SIZE - enemy_width - 1;
                            enemy_vel_x[i] = -enemy_vel_x[i];
                        }
                    }
                } else if (enemy_vel_x[i] < 0) { // Left
                    if (level_grid[player_top][player_left] == '#' || level_grid[player_bottom][player_left] == '#') {
                        if (player_bottom == 27) enemy_state[i] = 2; // DEAD
                        else {
                            enemy_pos_x[i] = (player_left + 1) * TILE_SIZE + 1;
                            enemy_vel_x[i] = -enemy_vel_x[i];
                        }
                    }
                }
            }
            
            // Screen Bounds
            if (enemy_pos_x[i] < 0 || enemy_pos_x[i] > SCREEN_WIDTH || enemy_pos_y[i] > SCREEN_HEIGHT) enemy_state[i] = 2; // DEAD
            
            continue; 
        }

       

        // 1. VERTICAL MOVEMENT and COLLISION
        enemy_vel_y[i] += GRAVITY;
        enemy_pos_y[i] += enemy_vel_y[i];

        int pLeft_v = enemy_pos_x[i] / TILE_SIZE;
        int pRight_v = (enemy_pos_x[i] + enemy_width) / TILE_SIZE;
        int pBottom_v = (enemy_pos_y[i] + enemy_height) / TILE_SIZE;
        
        if (pLeft_v < 0) pLeft_v = 0; if (pLeft_v >= COLS) pLeft_v = COLS - 1;
        if (pRight_v < 0) pRight_v = 0; if (pRight_v >= COLS) pRight_v = COLS - 1;
        if (pBottom_v < 0) pBottom_v = 0; if (pBottom_v >= ROWS) pBottom_v = ROWS - 1;

        bool onGround = false;
        if (enemy_vel_y[i] >= 0) { // Falling or on ground
             if (level_grid[pBottom_v][pLeft_v] == '#' || level_grid[pBottom_v][pRight_v] == '#') {
                enemy_pos_y[i] = pBottom_v * TILE_SIZE - enemy_height; 
                enemy_vel_y[i] = 0;
                onGround = true;
            }
        }

        // 2. HORIZONTAL MOVEMENT and COLLISION
        enemy_pos_x[i] += enemy_vel_x[i];
        
        int pLeft_h = enemy_pos_x[i] / TILE_SIZE;
        int pRight_h = (enemy_pos_x[i] + enemy_width) / TILE_SIZE;
        int pTop_h = enemy_pos_y[i] / TILE_SIZE;
        int pBottom_h = (enemy_pos_y[i] + enemy_height - 1) / TILE_SIZE;

        if (pLeft_h < 0) pLeft_h = 0; if (pLeft_h >= COLS) pLeft_h = COLS - 1;
        if (pRight_h < 0) pRight_h = 0; if (pRight_h >= COLS) pRight_h = COLS - 1;
        if (pTop_h < 0) pTop_h = 0; if (pTop_h >= ROWS) pTop_h = ROWS - 1;
        if (pBottom_h < 0) pBottom_h = 0; if (pBottom_h >= ROWS) pBottom_h = ROWS - 1;

        if (enemy_vel_x[i] < 0) { // Moving Left
             if (level_grid[pTop_h][pLeft_h] == '#' || level_grid[pBottom_h][pLeft_h] == '#') {
                 enemy_pos_x[i] = (pLeft_h + 1) * TILE_SIZE;
                 enemy_vel_x[i] = -enemy_vel_x[i]; // Bounce
                 if (onGround) {
                    enemy_facing_right[i] = !enemy_facing_right[i];
                 }
             }
        } else if (enemy_vel_x[i] > 0) { // Moving Right
             if (level_grid[pTop_h][pRight_h] == '#' || level_grid[pBottom_h][pRight_h] == '#') {
                 enemy_pos_x[i] = pRight_h * TILE_SIZE - enemy_width;
                 enemy_vel_x[i] = -enemy_vel_x[i]; // Bounce
                 if (onGround) {
                    enemy_facing_right[i] = !enemy_facing_right[i];
                 }
             }
        }

        // 3. Jumping and Patrolling
        if (onGround) {
            // Give enemies a starting velocity if they don't have one
            if (enemy_vel_x[i] == 0) {
                enemy_vel_x[i] = (rand() % 2 == 0) ? 1.5f : -1.5f;
                enemy_facing_right[i] = (enemy_vel_x[i] > 0);
            }

            // Timed Jump AI for Skeletons AND Chelnovs
            if (enemy_type[i] == 2 || enemy_type[i] == 4) { // SKELETON or CHELNOV
                enemy_jump_timer[i] += 1.0f / 60.0f; // Assuming 60 FPS
                if (enemy_jump_timer[i] > 5.0f) {
                    enemy_vel_y[i] = -20.0f; // Increased jump force
                    enemy_jump_timer[i] = 0.0f;
                }
            }

            // Ledge Detection AI
            int lookAheadX = (enemy_facing_right[i]) ? (enemy_pos_x[i] + enemy_width + 5)/TILE_SIZE : (enemy_pos_x[i] - 5)/TILE_SIZE;
            int lookBelowY = (enemy_pos_y[i] + enemy_height + 5)/TILE_SIZE;
            
            if (lookAheadX < 0) lookAheadX = 0; if (lookAheadX >= COLS) lookAheadX = COLS - 1;
            if (lookBelowY < 0) lookBelowY = 0; if (lookBelowY >= ROWS) lookBelowY = ROWS - 1;

            if (level_grid[lookBelowY][lookAheadX] != '#') {
                enemy_vel_x[i] = -enemy_vel_x[i];
                enemy_facing_right[i] = !enemy_facing_right[i];
            }
        }

        enemy_anim_timer[i] += 0.1f;
    }
}

void update_projectiles(float fireball_pos_x[], float fireball_pos_y[], float fireball_vel_x[], float fireball_vel_y[], bool fireball_active[], char level_grid[28][36], float player_pos_x, float player_pos_y, int& player_state, int& player_lives, float& player_anim_timer, int MAX_PROJECTILES, int TILE_SIZE, int ROWS, int COLS, int PLAYER_WIDTH, int PLAYER_HEIGHT) {
    for(int i=0; i<MAX_PROJECTILES; i++) {
        if (!fireball_active[i]) continue;

        fireball_pos_x[i] += fireball_vel_x[i];
        fireball_pos_y[i] += fireball_vel_y[i];

        // Wall Collision
        int pCol = fireball_pos_x[i] / TILE_SIZE;
        int pRow = fireball_pos_y[i] / TILE_SIZE;

        if (pCol < 0 || pCol >= COLS || pRow < 0 || pRow >= ROWS || level_grid[pRow][pCol] == '#') {
            fireball_active[i] = false;
            continue;
        }

        // Player Collision
        if (player_state != 2) { // Not Dying
            FloatRect pRect(player_pos_x, player_pos_y, PLAYER_WIDTH, PLAYER_HEIGHT);
            FloatRect fRect(fireball_pos_x[i], fireball_pos_y[i], 30, 30); // Fireball size 
            
            if (pRect.intersects(fRect)) {
                player_state = 2; // DYING
                player_anim_timer = 0;
                fireball_active[i] = false;
            }
        }
    }
}

void draw_projectiles(RenderWindow& window, Sprite& sprite, Texture& chelnovTex, float fireball_pos_x[], float fireball_pos_y[], bool fireball_active[], float animTimer, int MAX_PROJECTILES) {
    const IntRect CH_FIREBALL(215, 45, 65, 15);
    sprite.setTexture(chelnovTex);
    
    int frameCount = 4;
    int frame = (int)animTimer % frameCount;
    int w = CH_FIREBALL.width / frameCount;
    int h = CH_FIREBALL.height;
    
    sprite.setTextureRect(IntRect(CH_FIREBALL.left + frame * w, CH_FIREBALL.top, w, h));

    for(int i=0; i<MAX_PROJECTILES; i++) {
        if (fireball_active[i]) {
            sprite.setPosition(fireball_pos_x[i], fireball_pos_y[i]);
           
            sprite.setScale(2.0f, 2.0f); // Scaled 2x
            window.draw(sprite);
        }
    }
}



void teleport_invisible_man(int index_enemy, float enemy_pos_x[], float enemy_pos_y[], float enemy_vel_x[], float enemy_vel_y[], float enemy_teleport_timer[], char level_grid[28][36], int ROWS, int COLS, int TILE_SIZE) {
    // Find a random platform
    int attempts = 0;
    while(attempts < 50) {
        attempts++;
        int r = rand() % (ROWS - 2) + 1;
        int c = rand() % (COLS - 2) + 1;
        
        if (level_grid[r][c] == '#' && level_grid[r][c+1] == '#') {
             enemy_pos_x[index_enemy] = c * TILE_SIZE;
             enemy_pos_y[index_enemy] = r * TILE_SIZE - 60;
             enemy_teleport_timer[index_enemy] = 5.0f + (rand() % 5); // Reset timer
             return;
        }
    }
    enemy_teleport_timer[index_enemy] = 2.0f; 
}



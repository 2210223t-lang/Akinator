#include <assert.h>
#include <stdlib.h>

#include "../akin_config.h"
#include "raylib.h"

#define NUM_FRAMES  3       // Number of frames (rectangles) for the button sprite texture

static bool need_q = false;

static const float X_OFFSET = 200;
static const float Y_OFFSET = 110;

void
switch_quiz ( void )
{
    need_q = !need_q;
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
bool
print_quiz ( const char* question, const size_t size )
{
    //---------------Initialization--------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow( screenWidth, screenHeight, "Akinator" );

    InitAudioDevice();      // Initialize audio device

    Sound fxButton = LoadSound( "resources/buttonfx.wav" ); // Load button sound
    Texture2D texButton = LoadTexture( "resources/button.png" ); //FIXME add normal texture

    // Define frame rectangle for drawing
    float frameHeight = ( float ) texButton.height / NUM_FRAMES;
    Rectangle sourceRec = { 0, 0, ( float ) texButton.width, frameHeight };

    // Define button bounds on screen
    Rectangle yup_bounds = {  screenWidth / 2.0f - texButton.width / 2.0f - X_OFFSET,
                              screenHeight / 2.0f - ( float ) texButton.height / NUM_FRAMES / 2.0f - Y_OFFSET,
                             ( float ) texButton.width, frameHeight };

    Rectangle nope_bounds = { screenWidth / 2.0f - texButton.width / 2.0f + X_OFFSET,
                              screenHeight / 2.0f - ( float ) texButton.height / NUM_FRAMES / 2.0f + Y_OFFSET,
                             ( float ) texButton.width, frameHeight };

    int yup_state = 0;               // Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    int nope_state = 0;
    bool yup_action = false;         // Button action should be activated
    bool nope_action = false;

    Vector2 mousePoint = { 0.0f, 0.0f };

    SetTargetFPS( 30 );
    //--------------------------------------------------------------------------------------

    // Main game loop
    while ( !WindowShouldClose() )    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        mousePoint = GetMousePosition();
        yup_action = false;

        // Check button state
        if ( CheckCollisionPointRec( mousePoint, yup_bounds ) )
        {
            if ( IsMouseButtonDown( MOUSE_BUTTON_LEFT ) ) yup_state = 2;
            else yup_state = 1;

            if ( IsMouseButtonReleased( MOUSE_BUTTON_LEFT ) ) yup_action = true;
        }
        else yup_state = 0;

        if ( yup_action )
        {
            PlaySound( fxButton );
            return true;
        }

        if ( CheckCollisionPointRec( mousePoint, nope_bounds ) )
        {
            if ( IsMouseButtonDown( MOUSE_BUTTON_LEFT ) ) nope_state = 2;
            else nope_state = 1;

            if ( IsMouseButtonReleased( MOUSE_BUTTON_LEFT ) ) nope_action = true;
        }
        else nope_state = 0;

        if ( nope_action )
        {
            PlaySound( fxButton );
            return true;
        }

        // Calculate button frame rectangle to draw depending on button state
        sourceRec.y = nope_state * frameHeight;//FIXME
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground( RAYWHITE );

            DrawTextureRec(texButton, sourceRec, ( Vector2 ){ btnBounds.x, btnBounds.y }, WHITE ); // Draw button frame

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    UnloadTexture(texButton);  // Unload button texture
    UnloadSound(fxButton);  // Unload sound

    CloseAudioDevice();     // Close audio device

    CloseWindow();          // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

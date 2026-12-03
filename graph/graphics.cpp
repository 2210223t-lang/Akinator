#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "graphics.h"
#include "raylib.h"


#define NUM_FRAMES 3


static bool need_q = false;

static const float X_OFFSET = 200;
static const float Y_OFFSET = 110;



void
switch_quiz ( void )
{
    need_q = !need_q;
}


bool
quiz_enabled ( void )
{
    return need_q;
}


int
print_quiz ( const char* question, const size_t size )
{
    assert( question );

    char* text = ( char* ) calloc( size + 1, sizeof( char ) );
    if ( !text )
        return QUIZ_CLOSED;
    memcpy( text, question, size );

    //---------------Initialization--------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow( screenWidth, screenHeight, "Akinator" );
    if ( !IsWindowReady() )
    {
        free( text );
        return QUIZ_CLOSED;
    }

    Sound fxButton = {};

    Texture2D texButton = {};

    // Keep the sprite layout; use plain buttons until the sprite is available.
    bool hasTexture = texButton.id != 0 && texButton.width > 0 &&
                      texButton.height >= NUM_FRAMES;
    float buttonWidth = hasTexture ? ( float ) texButton.width : 240.0f;
    float frameHeight = hasTexture ? ( float ) texButton.height / NUM_FRAMES : 72.0f;

    Rectangle yup_source = { 0, 0, buttonWidth, frameHeight };
    Rectangle nope_source = yup_source;

    Rectangle yup_bounds = { screenWidth / 2.0f - buttonWidth / 2.0f - X_OFFSET,
                             screenHeight / 2.0f - frameHeight / 2.0f + Y_OFFSET,
                             buttonWidth, frameHeight };
    Rectangle nope_bounds = { screenWidth / 2.0f - buttonWidth / 2.0f + X_OFFSET,
                              screenHeight / 2.0f - frameHeight / 2.0f + Y_OFFSET,
                              buttonWidth, frameHeight };

    int yup_state = 0; // 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    int nope_state = 0;
    bool yup_action = false;
    bool nope_action = false;
    int answer = QUIZ_CLOSED;
    int pressed_button = QUIZ_CLOSED;

    Vector2 mousePoint = { 0.0f, 0.0f };
    SetTargetFPS( 30 );

    //-------------Main game loop---------------
    while ( !WindowShouldClose() )
    {
        mousePoint = GetMousePosition();
        yup_action = false;
        nope_action = false;

        bool over_yup = CheckCollisionPointRec( mousePoint, yup_bounds );
        bool over_nope = CheckCollisionPointRec( mousePoint, nope_bounds );

        if ( IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) )
            pressed_button = over_yup ? QUIZ_YUP : over_nope ? QUIZ_NOPE : QUIZ_CLOSED;

        yup_state = over_yup ? ( IsMouseButtonDown( MOUSE_BUTTON_LEFT ) ? 2 : 1 ) : 0;
        nope_state = over_nope ? ( IsMouseButtonDown( MOUSE_BUTTON_LEFT ) ? 2 : 1 ) : 0;

        if ( IsMouseButtonReleased( MOUSE_BUTTON_LEFT ) )
        {
            yup_action = over_yup && pressed_button == QUIZ_YUP;
            nope_action = over_nope && pressed_button == QUIZ_NOPE;
            pressed_button = QUIZ_CLOSED;
        }

        // Each button has its own frame in the sprite.
        yup_source.y = yup_state * frameHeight;
        nope_source.y = nope_state * frameHeight;

        // Draw
        BeginDrawing();
            ClearBackground( RAYWHITE );

            DrawText( "Akinator", 30, 25, 30, DARKGRAY );

            int fontSize = 14;

            DrawText( text, ( screenWidth - MeasureText( text, fontSize ) ) / 2,
                      150, fontSize, DARKGRAY );

            if ( hasTexture )
            {
                DrawTextureRec( texButton, yup_source,
                                ( Vector2 ){ yup_bounds.x, yup_bounds.y }, WHITE );
                DrawTextureRec( texButton, nope_source,
                                ( Vector2 ){ nope_bounds.x, nope_bounds.y }, WHITE );
            }
            else
            {
                DrawRectangleRec( yup_bounds, yup_state == 2 ? DARKGREEN :
                                              yup_state == 1 ? LIME : GREEN );
                DrawRectangleRec( nope_bounds, nope_state == 2 ? MAROON :
                                               nope_state == 1 ? ORANGE : RED );
            }

            DrawText( "yup", ( int )( yup_bounds.x + ( buttonWidth - MeasureText( "yup", 28 ) ) / 2 ),
                      ( int )( yup_bounds.y + ( frameHeight - 28 ) / 2 ), 28, BLACK );
            DrawText( "nope", ( int )( nope_bounds.x + ( buttonWidth - MeasureText( "nope", 28 ) ) / 2 ),
                      ( int )( nope_bounds.y + ( frameHeight - 28 ) / 2 ), 28, BLACK );
        EndDrawing();

        if ( answer == QUIZ_CLOSED && ( yup_action || nope_action ) )
        {
            if ( fxButton.frameCount > 0 )
                PlaySound( fxButton );
            answer = yup_action ? QUIZ_YUP : QUIZ_NOPE;
        }

        // Keep processing frames until the optional click sound finishes.
        if ( answer != QUIZ_CLOSED &&
             ( fxButton.frameCount == 0 || !IsSoundPlaying( fxButton ) ) )
            break;
    }

    //-------------De-Initialization------------
    if ( texButton.id != 0 )
        UnloadTexture( texButton );
    if ( fxButton.frameCount > 0 )
        UnloadSound( fxButton );
    if ( IsAudioDeviceReady() )
        CloseAudioDevice();

    CloseWindow();
    free( text );
    return answer;
}

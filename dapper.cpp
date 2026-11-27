#include "raylib.h"
#pragma region CUSTOM DATA TYPES

    class AnimData
    {
        Rectangle rec;
        Rectangle currentPaddedRec;
        Vector2 pos;
        int frame;
        float updateTime;
        float runningTime;
        int paddingValue;

        public :
        
        void SetTexturePaddingValue(int val)
        {
            paddingValue = val;
        }

        // Setters
        void SetUpdateTime(float val)
        {
            updateTime = val;
        }

        void SetRunningTime(float val)
        {
            runningTime = val;
        }

        void SetPositon(float x, float y)
        {
            pos.x = x;
            pos.y = y;
        }

        void SetFrame(int val)
        {
            frame = val;
        }

        void SetRectangle(float xpos, float ypos, float width, float height)
        {
            rec.x = xpos;
            rec.y = ypos;
            rec.width = width;
            rec.height = height;

            currentPaddedRec.width = rec.width - (2 * paddingValue);
            currentPaddedRec.height = rec.width - (2 * paddingValue);
        }

        void SetPos(float x, float y)
        {
            pos.x = x;
            pos.y = y;

            currentPaddedRec.x = pos.x + paddingValue;
            currentPaddedRec.y = pos.y + paddingValue;
        }

        void UpdateAnimationData(float deltaTime, int maxFrame)
        {
            runningTime += deltaTime;

            if(runningTime >= updateTime)
            {
                frame++;
                runningTime = 0.0;
            } 

            if(frame > maxFrame)
            {
                frame = 0;
            }
        }

        bool IsGrounded(int groundVal)
        {
            if (pos.y >= (groundVal - rec.height))
            {
                return true;
            }
            else
            {
                return false;
            }
        }

        void IncrementXPos(float incrementVal)
        {
            pos.x += incrementVal;
        }

        void IncrementYPos(float incrementVal)
        {
            pos.y += incrementVal;
        }

        void SetCurrentXFrame()
        {
            rec.x = frame * rec.width;
        }

        // Getters
        Rectangle GetRectangle()
        {
            return rec;
        }

        Rectangle GetPaddedRectangle()
        {
            return currentPaddedRec;
        }

        Vector2 GetPos()
        {
            return pos;
        }

    };

    class Button
    {
        public:

        Rectangle buttonRect;
        Rectangle paddedButtonRect;
        Vector2 buttonPos;

        Color buttonFillColor;
        Color buttonBorderColor;
        Color buttonTextColor;

        int buttonPaddingValue;

        public:

        void SetUpButton(float xpos, float ypos, float width, float height, int paddingValue, Color fillColor, Color borderColor)
        {
            buttonRect.x = xpos;
            buttonRect.y = ypos;
            buttonRect.width = width;
            buttonRect.height = height;

            this->buttonPaddingValue = paddingValue;
            
            paddedButtonRect.x = buttonRect.x;
            paddedButtonRect.y = buttonRect.y;

            paddedButtonRect.width = buttonRect.width + buttonPaddingValue;
            paddedButtonRect.height = buttonRect.height + buttonPaddingValue;

            buttonFillColor = fillColor;
            buttonBorderColor = borderColor;
        }

        void SetButtonColors(Color fillColor, Color borderColor, Color textColor)
        {
            buttonFillColor = fillColor;
            buttonBorderColor = borderColor;
            buttonTextColor = textColor;
        }
    };

#pragma endregion CUSTOM DATA TYPES

#pragma region CONST FIELDS

int windowDimensions[2] = {300,500};
int windowHeight = windowDimensions[0];
int windowWidth = windowDimensions[1];
const char windowName[] = "DapperDasher";
const char scarfySpritePath[] = "textures/scarfy.png";
const char nebulaSpritePath[] = "textures/12_nebula_spritesheet.png";
const char bgSpritePath[] = "textures/far-buildings.png";
const char mgSpritePath[] = "textures/back-buildings.png";
const char fgSpritePath[] = "textures/foreground.png";
const char gameOverText[] = "Game Over!";
const char gameWonText[] = "You Win!";

const int gravity = 1000;
const int bgScrollSpeed = 20;
const int mgScrollSpeed = 40;
const int fgScrollSpeed = 80;

/// Variables to balance the game

const int countOfNebulae = 10;
// need to figure out an ideal interval for this
const float nebulaeWidthSpacingMin = 3;
const float nebulaeWidthSpacingMax = 3;
const float nebulaeHightSpacingMin = 1;
const float nebulaeHightSpacingMax = 2;

const int nebulaTexturePadding = 50;
const int scarfyTexturePadding = 0;

#pragma endregion CONST FIELDS

#pragma region PRIVATE METHODS

void UpdateNebulaData(AnimData &nebulaData, float nebulaXVelocity, float deltaTime)
{
    nebulaData.IncrementXPos(nebulaXVelocity * deltaTime);
    nebulaData.SetCurrentXFrame();
    nebulaData.UpdateAnimationData(deltaTime, 7);
}

void UpdateScarfyData(AnimData &scarfyData, float velocityY, float deltaTime, bool isGrounded)
{
    // update scarfy pos
        scarfyData.IncrementYPos(velocityY * deltaTime);
        
        // update animation frame
        scarfyData.SetCurrentXFrame();

        //nebulaData.rec.y = nebulaData.rec.height;

        if(isGrounded)
        {
            // dont update animation frame if scarfy is not on the ground
            scarfyData.UpdateAnimationData(deltaTime, 5);
        }
}

void HandleScrollingTextures(float &x, int scrollSpeed, float dT, Texture2D &sprite)
{
        x -= scrollSpeed * dT;


        if(x < -(sprite.width * 2.0))
        {
            x = 0;
        }

        Vector2 texture1Vector {x, 0.0};

        Vector2 texture2Vector {x+(sprite.width*2.0), 0.0};

        DrawTextureEx(sprite, texture1Vector, 0.0, 2.0, WHITE);
        DrawTextureEx(sprite, texture2Vector, 0.0, 2.0, WHITE);
}

Vector2 GetWorldPosOfRectangleWithPadding(Rectangle rect, int padding)
{
    Vector2 result;
    result.x = rect.x + (padding*0.5f);
    result.y = rect.y + (padding*0.5f);
    return result;
}

Vector2 GetWorldPosOfRectangleCenter(Rectangle rect, Vector2 offset)
{
    Vector2 result;
    result.x = rect.x + (rect.width * 0.5f) + offset.x;
    result.y = rect.y + (rect.height * 0.5f) + offset.y;
    return result;
}

void ShowRetryButton(Button &retryButton)
{
    DrawRectangle(retryButton.paddedButtonRect.x, retryButton.paddedButtonRect.y,
                  retryButton.paddedButtonRect.width,
                  retryButton.paddedButtonRect.height,
                  retryButton.buttonBorderColor);
    DrawRectangle(retryButton.buttonRect.x, retryButton.buttonRect.y,
                  retryButton.buttonRect.width,
                  retryButton.buttonRect.height,
                  retryButton.buttonFillColor);
    Vector2 textOffset;
    textOffset.x = -25;
    textOffset.y = -10;
    Vector2 retryTextPos = GetWorldPosOfRectangleCenter(retryButton.paddedButtonRect, textOffset);
    DrawText("Retry", retryTextPos.x, retryTextPos.y, 20, retryButton.buttonTextColor);
}

bool CheckRetryButtonClick(Button &retryButton)
{
    Vector2 mousePosition = GetMousePosition();
    bool isHovering = CheckCollisionPointRec(mousePosition, retryButton.paddedButtonRect);

    if(isHovering)
    {
        retryButton.SetButtonColors(RED, DARKPURPLE, YELLOW);

        if(IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        {
            retryButton.SetButtonColors(DARKBLUE, DARKPURPLE, GOLD);
        }

        if(IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
        {
            retryButton.SetButtonColors(RED, DARKBROWN, YELLOW);
            ShowRetryButton(retryButton);
            return true;
        }
        else
        {
            ShowRetryButton(retryButton);
            return false;
        }

    }
    return false;
}

void InitializeScarfyData(AnimData &scarfyData, Texture2D &scarfySprite)
{
    scarfyData.SetTexturePaddingValue(scarfyTexturePadding);
    scarfyData.SetRectangle(0, 0, scarfySprite.width / 6.0, scarfySprite.height);
    scarfyData.SetPos(windowWidth / 2.0 - scarfyData.GetRectangle().width / 2.0, windowHeight - scarfyData.GetRectangle().height);
    scarfyData.SetFrame(0);
    scarfyData.SetUpdateTime(1.0 / 12.0);
    scarfyData.SetRunningTime(0.0);
}

void ShuffleNebulae(AnimData nebulae[10], Texture2D &nebulaSprite)
{
    for (int i = 0; i < countOfNebulae; i++)
    {
        nebulae[i].SetTexturePaddingValue(nebulaTexturePadding);
        nebulae[i].SetRectangle(0, 0, nebulaSprite.width / 8.0, nebulaSprite.height / 8.0);

        nebulae[i].SetPos(
            windowWidth + ((nebulaSprite.height / 8.0) * (i + 1) * GetRandomValue(nebulaeWidthSpacingMin, nebulaeWidthSpacingMax)),
            (windowHeight) - ((nebulaSprite.height / 8.0) * GetRandomValue(nebulaeHightSpacingMin, nebulaeHightSpacingMax)));
    }
}


#pragma endregion PRIVATE METHODS

#pragma region MAIN METHOD

void ShuffleNebulae(AnimData nebulae[10], Texture2D &nebulaSprite);

void InitializeScarfyData(AnimData &scarfyData, Texture2D &scarfySprite);

int main()
{
    #pragma region PRIVATE LOCAL FIELDS

    // int rectWidth = 30;
    // int rectHeight = 50;
    int groundVal = windowHeight;
    //int posY = windowHeight/2;
    int velocityY = 0;
    int jumpForce = 600;
    
    bool isGrounded;
    bool collision{};

    float bgX{};
    float mgX{};
    float fgX{};


    #pragma endregion PRIVATE LOCAL FIELDS

    

    #pragma region GAME START

    InitWindow(windowWidth, windowHeight, windowName);

    SetTargetFPS(60);

    // Initialize UI Placement 
    Vector2 endTextPlacement;
    endTextPlacement.x = windowWidth/4;
    endTextPlacement.y = windowHeight/2;

    Vector2 buttonPlacement;
    buttonPlacement.x = endTextPlacement.x;
    buttonPlacement.y = endTextPlacement.y + (windowHeight*0.2f);

    // Initialize Textures
    Texture2D nebulaSprite = LoadTexture(nebulaSpritePath);

    Texture2D bgSprite = LoadTexture(bgSpritePath);

    Texture2D mgSprite = LoadTexture(mgSpritePath);

    Texture2D fgSprite = LoadTexture(fgSpritePath);
    
    AnimData nebulae[countOfNebulae]{};

    // Initialize UI

    Button retryButton;
    retryButton.SetUpButton(buttonPlacement.x, buttonPlacement.y, windowWidth * 0.3f, windowHeight*0.1f, 10 ,SKYBLUE, BLUE);

    // Initialize Nebulae
    ShuffleNebulae(nebulae, nebulaSprite);

    float finishLine {nebulae[countOfNebulae-1].GetPos().x};

    // nebula x velocity in pixels/second.
    int nebulaXVelocity = -200;

    // scarfy variables
    Texture2D scarfySprite = LoadTexture(scarfySpritePath);

    AnimData scarfyData {};
    InitializeScarfyData(scarfyData, scarfySprite);

    bool isRetryButtonClicked = false;

    Vector2 buttonCentered = GetWorldPosOfRectangleWithPadding(retryButton.paddedButtonRect, retryButton.buttonPaddingValue);
            retryButton.buttonRect.x = buttonCentered.x;
            retryButton.buttonRect.y = buttonCentered.y;

#pragma endregion GAME START

    #pragma region GAME LOOP

    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        float deltaTime = GetFrameTime();

        #pragma region BG/MG/FG FUNCTIONALITY
        
        HandleScrollingTextures(bgX, bgScrollSpeed, deltaTime, bgSprite);
        HandleScrollingTextures(mgX, mgScrollSpeed, deltaTime, mgSprite);
        HandleScrollingTextures(fgX, fgScrollSpeed, deltaTime, fgSprite);

        #pragma endregion BG/MG/FG FUNCTIONALITY

        

        #pragma region SCARFY FUNCTIONALITY

        

        isGrounded = scarfyData.IsGrounded(groundVal);

        if(!isGrounded)
        {
            velocityY += gravity * deltaTime;
        }
        else
        {
            velocityY = 0;
        }

        if(IsKeyPressed(KEY_SPACE) && isGrounded)
        {
            velocityY -= jumpForce; 
        }

        
        UpdateScarfyData(scarfyData, velocityY, deltaTime, isGrounded);

        

        if(!collision)
        {
            DrawTextureRec(scarfySprite, scarfyData.GetRectangle(), scarfyData.GetPos(), WHITE);
        }

        
        #pragma endregion SCARFY FUNCTIONALITY

        #pragma region NEBULA FUNCTIONALITY

        //update nebulae pos
        for(int i=0; i<countOfNebulae; i++)
        {
            UpdateNebulaData(nebulae[i], nebulaXVelocity, deltaTime);
            if(!collision)
                DrawTextureRec(nebulaSprite, nebulae[i].GetRectangle(), nebulae[i].GetPos(), RED);
        }

        finishLine += nebulaXVelocity * deltaTime;

        #pragma endregion NEBULAE FUNCTIONALITY


        #pragma region WIN OR LOSE CONDITION

        for(AnimData nebula : nebulae)
        {
            Rectangle nebRect {
                nebula.GetPos().x + nebulaTexturePadding,
                nebula.GetPos().y + nebulaTexturePadding,
                nebula.GetPaddedRectangle().width,
                nebula.GetPaddedRectangle().height
            };

            Rectangle scarfyRect {
                scarfyData.GetPos().x,
                scarfyData.GetPos().y,
                scarfyData.GetPaddedRectangle().width,
                scarfyData.GetPaddedRectangle().height
            };

            if(CheckCollisionRecs(nebRect, scarfyRect))
            {
                collision = true;
            }

            if(collision)
                break;
        }

        #pragma endregion WIN OR LOSE CONDITION


        #pragma region UI RENDERING
        
        if(collision)
        {   
            DrawText(gameOverText, endTextPlacement.x, endTextPlacement.y, 40, RED);
            retryButton.SetButtonColors(RED, DARKBROWN, YELLOW);
            ShowRetryButton(retryButton);
            
            isRetryButtonClicked = CheckRetryButtonClick(retryButton);

            if(isRetryButtonClicked)
            {
                InitializeScarfyData(scarfyData, scarfySprite);
                ShuffleNebulae(nebulae, nebulaSprite);
                finishLine = nebulae[countOfNebulae-1].GetPos().x;
                collision = false;
                isRetryButtonClicked = false;
            }
            
        }


        if(scarfyData.GetPos().x >= finishLine && !collision)
        {
            DrawText(gameWonText, windowWidth/4, windowHeight/2, 40, GREEN);
            retryButton.SetButtonColors(RED, DARKBROWN, YELLOW);
            ShowRetryButton(retryButton);
            isRetryButtonClicked = CheckRetryButtonClick(retryButton);

            if(isRetryButtonClicked)
            {
                InitializeScarfyData(scarfyData, scarfySprite);
                ShuffleNebulae(nebulae, nebulaSprite);
                finishLine = nebulae[countOfNebulae-1].GetPos().x;
                isRetryButtonClicked = false;
            }
        }
        
        #pragma endregion UI RENDERING

        EndDrawing();
    }
    
    #pragma endregion GAME LOOP

    #pragma region GAME END 

    UnloadTexture(scarfySprite);
    UnloadTexture(nebulaSprite);
    UnloadTexture(bgSprite);
    UnloadTexture(mgSprite);
    UnloadTexture(fgSprite);

    CloseWindow();

    #pragma endregion GAME END
}


#pragma endregion MAIN METHOD



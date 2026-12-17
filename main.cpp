#include <raylib.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm> //  to get the copy fucntion
#include <iterator>

using namespace std;
float savestartReading = 0.0; // 0
int x = 0;
int y = 0;
vector<int> HistoryX = {1, 1};
vector<int> HistoryY = {1, 1};

// Making histryX , histroyY pairs;
std::vector<std::pair<int, int>> numberPairs;
int lastIndexPairs = 0;

int Count = 0;

int tail_size = 2;

int keycode = 0;
// int Count = 0;
int prevKeyCode = 0;
int appleX = 100;
int appleY = 50;
int score = 0;
bool outOfBounds = false;
float seconds = 0.2; // default 0.3
bool gameover = false;
float popupTimer = 0.0f;
const float popupDuration = 0.35f; // 0.35 seconds to slide/pop in
float currentClockRading;

bool gameoversound = false;
void DrawV()
{
    for (int i = 1; i <= 400; i += 25)
    {
        DrawLine(i, 1, i, 400, GREEN);
        if (i == 1)
        {
            i = 25;
            DrawLine(i, 1, i, 400, GREEN);
        }
        // cout << i << endl;
    }
}
void DrawH()
{
    for (int i = 1; i <= 400; i += 25)
    {
        DrawLine(1, i, 400, i, GREEN);
        if (i == 1)
        {
            i = 25;
            DrawLine(1, i, 400, i, GREEN);
        }

        // cout << i << endl;
    }
}
void DrawGrid()
{

    // ClearBackground(DARKBLUE);
    DrawV();
    DrawH();
}

bool appleEaten = false;
void DrawGame()
{
    if (gameover == false)
    {

        // DrawText("Score:", 250 , 400, 30, PURPLE);
        DrawText("[ESC] To Menu ", 0, 405, 20, PURPLE);
        DrawText(TextFormat("Score:%03i", score), 250, 400, 30, PURPLE);

        DrawCircle(appleX + 12, appleY + 12, 10, RED); //+12 because the circle strt from the center while the sqaure mad from top-left corner
         currentClockRading = GetTime();          // 2
        if (((currentClockRading - savestartReading) >= seconds))
        {

            // Count += 1;// for the tail loop
            //  DrawGrid();
            //  ClearBackground(DARKBLUE);

            savestartReading = savestartReading + seconds;
            if (keycode == 1 && prevKeyCode != 4) // s
            {
                y += 25;
                outOfBounds = false;
                if (y >= 400)
                {
                    outOfBounds = true;
                    y = 0;
                }
                // cout <<x << " " << y  << endl;

                prevKeyCode = 1;
            }

            else if (keycode == 2 && prevKeyCode != 3)
            { // D
                x += 25;
                outOfBounds = false;
                if (x >= 400)
                {
                    // cout << "out of bounds" << endl;

                    outOfBounds = true;
                    x = 0;
                }
                // cout <<x << " " << y  << endl;
                prevKeyCode = 2;
            }

            else if (keycode == 3 && prevKeyCode != 2)
            { // A
                x -= 25;
                outOfBounds = false;
                if (x < 0)
                {
                    // cout << "out of bounds" << endl;
                    outOfBounds = true;
                    x = 375;
                }
                // cout <<x << " " << y  << endl;
                prevKeyCode = 3;
            }

            else if (keycode == 4 && prevKeyCode != 1)
            { // w
                y -= 25;
                outOfBounds = false;
                if (y < 0)
                {
                    // cout << "out of bounds" << endl;
                    outOfBounds = true;
                    y = 375;
                }
                // cout <<x << " " << y  << endl;
                prevKeyCode = 4;
            }
            else
            {
                x += 25;
                outOfBounds = false;
                // cout <<x << " " << y  << endl;
                if (x >= 400)
                {
                    // cout << "out of bounds" << endl;
                    outOfBounds = true;
                    x = 0;
                }
            }

            HistoryX.push_back(x);
            HistoryY.push_back(y);
            if (HistoryX.size() > tail_size + 1)
            {
                HistoryX.erase(HistoryX.begin() + 0);
                HistoryY.erase(HistoryY.begin() + 0);

                lastIndexPairs = HistoryX.size() - 2;

                for (int i = 0; i <= lastIndexPairs; i++)
                {
                    numberPairs.push_back({HistoryX[lastIndexPairs - i], HistoryY[lastIndexPairs - i]});
                    if (numberPairs.size() > tail_size)
                    {
                        numberPairs.erase(numberPairs.begin() + 0);
                    }
                }

                // dispaly the pair values for debug purpose;
                cout << "[";
                for (size_t i = 0; i < numberPairs.size(); i++)
                {
                    cout << "(" << numberPairs[i].first << ", " << numberPairs[i].second << ")";
                    if (i + 1 < numberPairs.size())
                    {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            }

            // Count = 0;
            /*
             if(HistoryX.size() > (tail_size + 1)){
                    cout << "time to remove the data in array" << endl;
                    for(int i = 0; i < (tail_size - 1); i++){
                        HistoryX.erase(HistoryX.begin() + i);
                        HistoryY.erase(HistoryY.begin() + i);
                    }

            }
                    */
        }

        Vector2 headPos = {(float)x, (float)y};
        Rectangle appleRec = {(float)appleX, (float)appleY, 23.0f, 23.0f};
        Rectangle headRec = {(float)x, (float)y, 23.0f, 23.0f};
        // apple point collison
        if (CheckCollisionPointRec(headPos, appleRec))
        {
            appleEaten = true;

            std::vector<std::pair<int, int>> freeSpots;
            int gridSteps = 400 / 25; // 0, 25, 50, ..., 375

            for (int gx = 0; gx < gridSteps; gx++)
            {
                for (int gy = 0; gy < gridSteps; gy++)
                {
                    int candidateX = gx * 25;
                    int candidateY = gy * 25;

                    if ((candidateX == x && candidateY == y) ||
                        (candidateX == appleX && candidateY == appleY))
                    {
                        continue;
                    }

                    bool occupied = false;

                    for (size_t i = 0; i < HistoryX.size() && i < HistoryY.size(); i++)
                    {
                        if (HistoryX[i] == candidateX && HistoryY[i] == candidateY)
                        {
                            occupied = true;
                            break;
                        }
                    }

                    if (!occupied)
                    {
                        for (size_t i = 0; i < numberPairs.size(); i++)
                        {
                            if (numberPairs[i].first == candidateX && numberPairs[i].second == candidateY)
                            {
                                occupied = true;
                                break;
                            }
                        }
                    }

                    if (!occupied)
                    {
                        freeSpots.push_back({candidateX, candidateY});
                    }
                }
            }

            if (!freeSpots.empty())
            {
                int pick = rand() % freeSpots.size();
                appleX = freeSpots[pick].first;
                appleY = freeSpots[pick].second;
            }

            score = score + 1;
            tail_size = tail_size + 1;
            // PlaySound(eatSound);
        }
        for (size_t i = 0; i < numberPairs.size(); i++)
        {
            Rectangle segRec = {(float)numberPairs[i].first, (float)numberPairs[i].second, 23.0f, 23.0f};

            if (CheckCollisionRecs(headRec, segRec))
            {

                // collision detected
                cout << "Tails eatens" << endl;
                // ClearBackground(DARKBLUE);

                gameover = true;
            }
        }

        // get the last two digits
        // last item means head
        // second last item means tail , and so on
        //  0  1  2  3  4
        //[0,25,50,75,100]
        //[0,25]
        //  each 1 second count increseing by 1
        // first run
        /*
        [0,25]
        lastitemindex = 1

        */

        int lastItemIndex = HistoryX.size() - 1;

        // head
        // tail
        // -------------------------Drawing snake Part ---------------------------

        if (HistoryX.size() > tail_size)
        {
            // cout << "[";
            // copy(HistoryX.begin(), HistoryX.end(), ostream_iterator<int>(cout, ", "));
            // cout << "]" << endl;
            for (int i = 1; i <= tail_size; i++)
            {
                if (i == tail_size && (lastItemIndex - i) >= 0 && (lastItemIndex - i + 1) < (int)HistoryX.size())
                {
                    float s = 23.0f;
                    float tx = (float)HistoryX[lastItemIndex - i];
                    float ty = (float)HistoryY[lastItemIndex - i];

                    float px = (float)HistoryX[lastItemIndex - i + 1];
                    float py = (float)HistoryY[lastItemIndex - i + 1];

                    float dx = tx - px;
                    float dy = ty - py;

                    if (dx > 25.0f)
                        dx -= 400.0f;
                    if (dx < -25.0f)
                        dx += 400.0f;
                    if (dy > 25.0f)
                        dy -= 400.0f;
                    if (dy < -25.0f)
                        dy += 400.0f;

                    Vector2 v1, v2, v3;
                    // last tail rotation logic
                    if (dx > 0.0f)
                    {
                        //  trails right --> tip points right
                        v1 = {tx, ty};
                        v2 = {tx, ty + s};
                        v3 = {tx + s, ty + s * 0.5f};
                    }
                    else if (dx < 0.0f)
                    {
                        // trails left --> tip points left
                        v1 = {tx + s, ty + s};
                        v2 = {tx + s, ty};
                        v3 = {tx, ty + s * 0.5f};
                    }
                    else if (dy > 0.0f)
                    {
                        //  trails down --> tip points down
                        v1 = {tx + s, ty};
                        v2 = {tx, ty};
                        v3 = {tx + s * 0.5f, ty + s};
                    }
                    else
                    {
                        // trails up --> tip points up
                        v1 = {tx, ty + s};
                        v2 = {tx + s, ty + s};
                        v3 = {tx + s * 0.5f, ty};
                    }

                    DrawTriangle(v1, v2, v3, GREEN);
                }
                else
                {
                    DrawRectangle(HistoryX[lastItemIndex - i], HistoryY[lastItemIndex - i], 23, 23, GREEN);
                }
            }
        }

        DrawRectangle(HistoryX[lastItemIndex], HistoryY[lastItemIndex], 23, 23, ORANGE);

        // 0  1  2  3
        //[10,20,30,40]

        /*

        if (!HistoryX.empty() && !HistoryY.empty()) {
            int count = HistoryX.size();
            int maxStepsBack = count - 1;
            int stepsToDraw = tail_size;

            if (maxStepsBack < stepsToDraw) {
                stepsToDraw = maxStepsBack;
            }

            for (int i = 1; i <= stepsToDraw; i++) {
                int idxX = count - 1 - i;
                int idxY = count - 1 - i;
                DrawRectangle(HistoryX[idxX], HistoryY[idxY], 23, 23, GREEN);
            }

            DrawRectangle(HistoryX.back(), HistoryY.back(), 23, 23, RED);
        }
            */

        // ClearBackground(DARKBLUE);
    }
    else
    {
       
        savestartReading = currentClockRading;
        popupTimer += GetFrameTime();
        float t = popupTimer / popupDuration;
        if (t > 1.0f)
            t = 1.0f;

        // Ease-out cubic 
        float ease = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);

        float boxW = 320.0f;
        float boxH = 120.0f;
        float boxX = (400.0f - boxW) * 0.5f;
        float targetY = 140.0f;
        float startY = -boxH; 
        float boxY = startY + (targetY - startY) * ease;
       

        DrawRectangleRounded({boxX, boxY, boxW, boxH}, 0.15f, 8, Fade(BLACK, 0.88f));
        DrawRectangleRoundedLines({boxX, boxY, boxW, boxH}, 0.15f, 8, RED);

        // Fade text in slightly after the box starts moving
        float alpha = (t > 0.25f) ? ((t - 0.25f) / 0.75f) : 0.0f;
        if (alpha > 1.0f)
            alpha = 1.0f;

        DrawText("GAME OVER", (int)(boxX + 68), (int)(boxY + 24), 30, Fade(RED, alpha));
        DrawText("Press [R] to Restart", (int)(boxX + 52), (int)(boxY + 72), 20, Fade(RAYWHITE, alpha));
        if (IsKeyPressed(KEY_R) && gameover == true)
        {
            //savestartReading = 0.0; // 0
            
             //currentClockRading = 0;
            x = 0;
            y = 0;
            savestartReading = GetTime();
            currentClockRading = savestartReading;
            HistoryX.clear();
            HistoryY.clear();
            HistoryX = {1, 1};
            HistoryY = {1, 1};
            // Making histryX , histroyY pairs;
            

            numberPairs.erase(numberPairs.begin(), numberPairs.end());
            lastIndexPairs = 0;
            Count = 0;
            tail_size = 2;
            keycode = 0;
            // int Count = 0;
            prevKeyCode = 0;
            appleX = 100;
            appleY = 50;
            score = 0;
            outOfBounds = false;
            seconds = 0.2; // default 0.3
            gameover = false;
            gameoversound = false;
        }
    }
}

void CheckKeys()
{
    if (outOfBounds == false)
    {
        if (IsKeyPressed(KEY_S) && outOfBounds == false)
        {
            // y+=50;
            cout << "S pressed" << endl;
            if (prevKeyCode != 4)
            {
                keycode = 1;
            }

            // DrawGame();

            // return 1;
        }
        else if (IsKeyPressed(KEY_D) && outOfBounds == false)
        {
            cout << "D pressed " << endl;
            if (prevKeyCode != 3)
            {
                keycode = 2;
            }

            // DrawGame();
        }
        else if (IsKeyPressed(KEY_A) && outOfBounds == false)
        {
            cout << "A pressed " << endl;
            if (prevKeyCode != 2)
            {
                keycode = 3;
            }
            keycode = 3;
            // DrawGame();
        }
        else if (IsKeyPressed(KEY_W) && outOfBounds == false)
        {
            cout << "W pressed " << endl;
            if (prevKeyCode != 1)
            {
                keycode = 4;
            }
            // DrawGame();
        }
    }
}

int main()
{
    /*
vector<int> HistoryX;
vector<int> HistoryY;

HistoryX.push_back(1);//
HistoryY.push_back(2);

HistoryX.push_back(3);//
HistoryY.push_back(4);
for (int i = HistoryX.size() - 1; i >= 0; i--) {
        cout << HistoryX[i] << " ";
    }
*/

    const int width = 400;
    const int height = 425;

    srand(time(0)); // seed once before the game loop
    InitWindow(width, height, "Snake Game");
    InitAudioDevice();
    Sound eatSound = LoadSound("apple.wav");
    Sound gameOverSound = LoadSound("gameover.mp3");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {

        BeginDrawing();

        ClearBackground(DARKBLUE);
        if (appleEaten == true)
        {
            PlaySound(eatSound);
            appleEaten = false;
        }
        if(!gameoversound && gameover == true){
            PlaySound(gameOverSound);
            gameoversound = true;
        }

        DrawGrid();

        DrawGame();
        CheckKeys();
        EndDrawing();
    }

    UnloadSound(eatSound);
    UnloadSound(gameOverSound);
    CloseAudioDevice();

    return 0;
}

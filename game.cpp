
#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include<vector>
#include<iostream>
#include<filesystem>
#include<ctime>
#include<cstdlib>
#include<fstream>
using namespace std;
using namespace sf;


/*
sprite is used to import a PNG image and use it as our jet instead of a rectangular shaped thing.
*/

void Jet(Sprite& jet, float jetSpeed, bool movingUp, bool movingDown, bool movingRight, bool movingLeft){

    //the actual up-down movement depending the current state of two flags: if true (when keys are pressed), the up/down movement takes place. if false (when keys are released), the movement is finished

    if (movingUp) jet.move({0.f, -jetSpeed});
    if (movingDown) jet.move({0.f, jetSpeed});
    if (movingRight) jet.move({jetSpeed, 0.f});
    if (movingLeft) jet.move({-jetSpeed, 0.f});

    /*
    x-coordinate here is zero, but we don't want horizontal(left-right) movement,
    we put jetSpeed and -jetSpeed for up-down movement in y-axis
    */

    //to make the jet not exceed the upper and lower boundary of the window
    Vector2f currentPosition = jet.getPosition();

    if (currentPosition.y < 0.f) jet.setPosition({currentPosition.x, 0.f});    //stops at the top
    if (currentPosition.y > 570.f) jet.setPosition({currentPosition.x, 570.f});    //stops at the bottom
    if (currentPosition.x < 0.f) jet.setPosition({0.f, currentPosition.y});    //stops at top
    if (currentPosition.x > 770.f) jet.setPosition({770.f, currentPosition.y});    //stops at the bottom

}

void Bullets(vector<float>& bulletX, vector<float>& bulletY,vector<float> &bulletVelX,vector<float> &bulletVelY) {

    for (int i = 0; i < bulletX.size();){ 
        bulletX[i] += bulletVelX[i]; //moves the bullet to right by 10.f
        bulletY[i] += bulletVelY[i];
        //erases if the bullet goes off screen (crosses 800.f pixels)
        if (bulletX[i] > 800.f||bulletX[i] < -50.f || bulletY[i] < -50.f || bulletY[i] > 650.f) {
            bulletX.erase(bulletX.begin() + i);
            bulletY.erase(bulletY.begin() + i);
            bulletVelX.erase(bulletVelX.begin() + i); // Must erase velocity too
            bulletVelY.erase(bulletVelY.begin() + i);
            //i won't be incremented so the next bullet is safely shifted to the same index of the vector

        } else i++; //move to next bullet if we didn't erase this one
    }

}

void Enemies(vector<float>& enemyX, vector<float>& enemyY, float enemySpeed, Clock& spawnClock, float spawnInterval,int& hearts,bool bossActive) {
    
    //respawning enemies after time interval
    if (bossActive) {
        spawnClock.restart();
    }
    //respawning enemies after time interval
    else if (spawnClock.getElapsedTime().asSeconds() >= spawnInterval) {
        spawnClock.restart();

        //spawns an enemy on the right side at random Y height
        float randomSpawnPlaceOnRight = static_cast<float>(rand() % 550);

        /*
        rand() generates a large random integer, % 550 limits that random number so that the height always remains between
        0-549 ensuring enemy to spawn anywhere randomly on the right side of window, static_cast is for typecasting as
        rand() outputs an integer while enemyY vector expects a float
        */

        enemyX.push_back(800.f);
        enemyY.push_back(randomSpawnPlaceOnRight);
    }

    for (int i = 0; i < enemyX.size();) {
        enemyX[i] -= enemySpeed;    //moves the enemy to the left


        //if enemy touches the left side of the screen, to erase it:
        if (enemyX[i] < -50.f) {
            /*
            why -50.f rather than 0?
            because, by giving -50 ensures the enemy to completely slide off-screen and to get out of sight,
            0 just vanishes the enemy when it just touch the left side of the screen.
            */

            enemyX.erase(enemyX.begin() + i);
            enemyY.erase(enemyY.begin() + i);
            hearts--; // Penalty : The enemy got past you , you lose a heart for this !!!
        } else i++;

    }

}

//when a bullet hits an enemy plane, both are supposed to be erased
void Collision(vector<float>& bulletX, vector<float>& bulletY, vector<float>& enemyX, vector<float>& enemyY, int& score, int& killcount, int& coins, int& heartregencount, vector<float>& expX, vector<float>& expY, vector<float>& expTimer,
    int& hearts, vector<float> &bulletVelX, vector<float> &bulletVelY, bool&omniactive, int&omnitimer, float playerX, float playerY, float playerWidth, float playerHeight,int& totalRunKills,bool bossActive) {
    
    for (int k = 0; k < enemyX.size();) {
        float enemyWidth = 40.f, enemyHeight = 30.f;

        //shortly: if player jet hits with enemy jet, it will erase enemy and 1 heart loses
        if (playerX + playerWidth >= enemyX[k] && enemyX[k] + enemyWidth >= playerX &&
            playerY + playerHeight >= enemyY[k] && enemyY[k] + enemyHeight >= playerY) {

            hearts--;   //lose of heart on collision

            expX.push_back(enemyX[k]);
            expY.push_back(enemyY[k]);
            expTimer.push_back(10.f);

            enemyX.erase(enemyX.begin() + k);
            enemyY.erase(enemyY.begin() + k);
        } else k++;  //if no collision is detected, we safely increment k index in vector to check the next enemy in vector

    }

    for (int i = 0; i < bulletX.size(); i++) {
        float bulletWidth = 12.f, bulletHeight = 4.f;
        bool bulletHit = false;

        for (int j = 0; j < enemyX.size();) {
            float enemyWidth = 40.f, enemyHeight = 30.f;

            if (bulletX[i] + bulletWidth >= enemyX[j] && enemyX[j] + enemyWidth >= bulletX[i] &&
                bulletY[i] + bulletHeight >= enemyY[j] && enemyY[j] + enemyHeight >= bulletY[i]) {
                // Spawing the explosion exactly where the enemy died
                expX.push_back(enemyX[j]);
                expY.push_back(enemyY[j]);
                expTimer.push_back(10.f); // 10 frames (fps) which is 1/4 of 60 fps at which our game is running so the explosion will last about 0.25 second mathematically

                /*
                they will collide when:
                right edge of bullet > left edge of enemy (bulletX[i] + bulletWidth > enemyX[j]) and
                right edge of enemy > left edge of bullet (enemyX[j] + enemyWidth > bulletX[i])
                for both X and Y-axis, when the two overlap
                */
                enemyX.erase(enemyX.begin() + j);
                enemyY.erase(enemyY.begin() + j);
                // Reward : you killed an enemy!
                score += 1;
                killcount++;
                // for boss
                if (!bossActive) {
                    totalRunKills++;
                }
                // Heart Regeneration (Every 7 kills)
                if (hearts < 3) {
                    heartregencount++;
                    if (heartregencount >= 7) {
                        hearts++; // Regenerate a heart
                        heartregencount = 0; // reset counter after healing 
                    }
                }
                else heartregencount = 0; // Reset the counter regardless
                
                // Omni Shooter unlock Trigger 
                // check if we hit the 10-kill milestone for coins if we do so add 100 coins to our main menu through which we can buy skins 

                if (killcount >= 10) {
                    coins += 100;
                    omniactive = true;
                    omnitimer = 600; // 600 frames equal 10 seconds according to the setting of our game which is capped at 60 frames per second
                    killcount = 0; //Reset counter for the next 10 kills so it can add another 100 coins if we reach the 10 kills milestone

                }

                bulletHit = true;
                break;
            }
            else j++;
            //if the bullets doesn't hit enemy, we safely increment j index in vector to check the next enemy in vector
        }

        if (bulletHit) {
            bulletX.erase(bulletX.begin() + i);
            bulletY.erase(bulletY.begin() + i);
            bulletVelX.erase(bulletVelX.begin() + i); // Erase velocity
            bulletVelY.erase(bulletVelY.begin() + i);
            i--;
            //if the bullet hits, the index i erases from the vector
        }
    }
}
void UpdateExplosion(vector<float>& expX, vector<float>& expY, vector<float>& expTimer) {
    for (int i = 0;i < expTimer.size();) {
        expTimer[i] -= 1.f; // Decrease timer by 1 frame(picture)
        if (expTimer[i] <= 0.f) {
            //Time is up , erase the explosion from the screen
            expX.erase(expX.begin() + i);
            expY.erase(expY.begin() + i);
            expTimer.erase(expTimer.begin() + i);
        }
        else {
            i++;
        }
    }
}

//              HOVER POP UP HELPER FUNCTION
//         Every frame (60 times per second) if cursor is inside btn target scale pops it up 1.08 making it looking 8% bigger
void Updatehoverbutton(RectangleShape& btn, Text& label, Vector2f mousePos,Color baseFill, Color hoverFill, Color baseOutline, Color hoverOutline)
{
    bool hovered = btn.getGlobalBounds().contains(mousePos);
    float targetscale = hovered ? 1.08f : 1.0f;
    float currentscale = btn.getScale().x;
    float nextscale = currentscale + (targetscale - currentscale) * 0.25f;
    btn.setScale({ nextscale,nextscale });
    label.setScale({ nextscale,nextscale });
    btn.setFillColor(hovered ? hoverFill : baseFill);
    btn.setOutlineColor(hovered ? hoverOutline : baseOutline);
    btn.setOutlineThickness(hovered ? 3.f : 2.f);
}
void LoadGamedata(int& coins, bool skinunlocked[], int& equippedskin) {
    ifstream inFile("savegame.txt");
    if (inFile.is_open()) {
        inFile >> coins >> equippedskin;
        for (int i = 0;i < 5;i++) {
            inFile >> skinunlocked[i];
        }
        inFile.close();
    }
}
void SaveGamedata(int coins, const bool skinunlocked[], int equippedskin) {
    ofstream outFile("savegame.txt");
    if (outFile.is_open()) {
        outFile << coins << " " << equippedskin << endl;
        for (int i = 0;i < 5;i++) {
            outFile << skinunlocked[i] << " ";
    }
        outFile.close();
    }
}


int main() {

    srand(static_cast<unsigned int>(time(0)));

    //building our jet and window
    RenderWindow window(VideoMode({ 800, 600 }), "Fighter Jet");
    window.setFramerateLimit(60);           //60 frame limit ensures the game runs at a smooth and predictable speed on any computer, otherwise the game might crash on low-processing pcs

    /* ------- MAIN MENU ------- */

    int gameState = 0;
    /*
    game states:
    0 - main menu
    1 - how to play instructions
    2 - actual game
    */
    // font's path from Windows directory
    Font font;
    //sets up font style to 'Arial'
    int fontLoad = font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf");
    /*
    since there is a clash between OS of the contributors so we added this || sign, so we don't have to update the file path everytime
    */

    if (!fontLoad) cout << "Error loading text font!" << endl;

    // ------Gameplay Tracking Variables------
    int hearts = 3;
    int score = 0;
    int coins = 0;
    int killcount = 0; //track kills to award coins , every 10 kills gives the user coins in the menu
    int heartregencount = 0; // it will regenerate the heart if it is less than 3 after 7 kills 
    vector<float>expX;
    vector<float>expY;
    vector<float>expTimer; // Tracks how long the explosion stays on the screen

    int level = 1;
    int maxOnScreen = 2;
    if (level == 1) {
        maxOnScreen = 2;
    }
    if (level == 2) {
        maxOnScreen = 4;
    }
    if (level == 3) {
        maxOnScreen = 6;
    }

    //new obstacle tracking
    const int MAX_OBS = 15;
    float obsX[MAX_OBS];
    float obsY[MAX_OBS];
    float obsSpeed[MAX_OBS];
    bool obsActive[MAX_OBS];
    int spawnCooldown = 0;

    for (int i = 0; i < MAX_OBS; i++) {
        obsX[i] = 0.f;
        obsY[i] = 0.f;
        obsSpeed[i] = 0.f;
        obsActive[i] = false;
    }

    Texture obstacles;
    if (!obstacles.loadFromFile("assets/obstacle.png")) {
        cout << "error loading obstacle texture!" << endl;
    }

    //===============================================
    //     HUD (Head up Display) Text Setup
    //===============================================


    // Coins Icon and Numeric Balance (Top left of Main menu)
    Texture coinTexture;
    if (!coinTexture.loadFromFile("assets/coin.png")) {
        cout << "Error loading the coin.png!" << endl;
    }
    Sprite coinSprite(coinTexture);
    coinSprite.setScale({
        32.f / static_cast<float>(coinTexture.getSize().x),
    32.f / static_cast<float>(coinTexture.getSize().y)
        });
    coinSprite.setPosition({ 18.f,16.f });

    //MAIN MENU COINS TEXT 
    Text coinsText(font);
    coinsText.setCharacterSize(24);
    coinsText.setFillColor(Color(255, 215, 0));
    coinsText.setOutlineColor(Color::Black);
    coinsText.setOutlineThickness(2.f);
    coinsText.setPosition({ 58.f,17.f });
    coinsText.setString("0");

    // IN GAME SCORE TEXT
    Text scoreText(font);
    scoreText.setCharacterSize(22);
    scoreText.setFillColor(Color::White);
    scoreText.setOutlineColor(Color::Black);
    scoreText.setOutlineThickness(2.f);
    scoreText.setPosition({ 15.f,12.f });
    scoreText.setString("Score : 0");

    //main menu buttons setup
    RectangleShape playButton(Vector2f(200.f, 50.f));
    playButton.setPosition({ 290.f, 230.f });

    RectangleShape howToPlayButton(Vector2f(200.f, 50.f));
    howToPlayButton.setPosition({ 290.f, 305.f });

    RectangleShape closeButton(Vector2f(220.f, 50.f));
    closeButton.setPosition({ 290.f, 380.f });
    closeButton.setFillColor(Color(175, 35, 35));
    closeButton.setOutlineColor(Color::White);
    closeButton.setOutlineThickness(2.f);
    //menu text labels 
    Text closeText(font);
    closeText.setString("Exit");
    closeText.setCharacterSize(20);
    closeText.setFillColor(Color::White);
    closeText.setPosition({ 342.f, 392.f });

    //"How to play" screen instrunction text
    Text instructionTitle(font);
    instructionTitle.setString("GAME RULES & CONTROLS");
    instructionTitle.setCharacterSize(22);
    instructionTitle.setFillColor(Color::Yellow);
    instructionTitle.setPosition({ 270.f, 100.f });

    Text instructionBody(font);
    instructionBody.setString(
        "-> Use Up/Down arrows to move the jet. \n"
        "-> Press Space Bar to fire bullets \n"
        "-> Avoid enemy jets and obstacles \n"
        "-> Press P to pause game \n"
        "-> Start with 3 hearts and earn +1 point per kill \n"
        "-> Heart recovery bonus triggers every 7 kills \n"
        "-> Omnidirectional power-shooter unlocks after 10 kills \n"
    );
    instructionBody.setCharacterSize(15);
    instructionBody.setFillColor(Color::White);
    instructionBody.setPosition({ 180.f, 150.f });

    // defining 6-segment scrolling background
    Texture bgTexture;
    bool bgLoaded = bgTexture.loadFromFile("assets/background.jpg");
    if (!bgLoaded) bgLoaded = bgTexture.loadFromFile("assets/background.jpg");
    if (!bgLoaded) bgLoaded = bgTexture.loadFromFile("assets/background.jpg");
    if (!bgLoaded) {
        cout << "Error loading background image!" << endl;
        cin.get();
        return 1;
    }
    bgTexture.setRepeated(true); // Allows seamless wrap-around past the 6th segment

    Sprite bgSprite(bgTexture);
    int bgTotalSegments = 6;
    int bgSegmentWidth = static_cast<int>(bgTexture.getSize().x) / bgTotalSegments;
    int bgHeight = static_cast<int>(bgTexture.getSize().y);
    float bgScrollX = 0.f;
    float bgScrollSpeed = 2.5f;

    if (bgSegmentWidth > 0 && bgHeight > 0) {
        bgSprite.setTextureRect(IntRect({ 0, 0 }, { bgSegmentWidth, bgHeight }));
        bgSprite.setScale({
            800.f / static_cast<float>(bgSegmentWidth),
            600.f / static_cast<float>(bgHeight)
            });
    }

    //defining jet graphics
    Texture playerTexture;
    if (!playerTexture.loadFromFile("assets/player.png")) {
        cout << "Error loading player.png!" << endl;
        cin.get();
        return 1;
    }

    Sprite jet(playerTexture);
    int totalPlayerframes = 6;
    int playerFramewidth = static_cast<int>(playerTexture.getSize().x) / totalPlayerframes;
    int playerFrameHeight = static_cast<int>(playerTexture.getSize().y);
    int currentPLayerFrame = 0;
    int playeranimtimer = 0;
    if (playerFramewidth > 0 && playerFrameHeight > 0) {
        jet.setTextureRect(IntRect({ 0,0 }, { playerFramewidth,playerFrameHeight }));
    }
    jet.setPosition({ 100.f,285.f });
    float jetspeed = 6.f;
    // =============================================================
    //               Skin shop and difficulty level
    // =============================================================
    Texture shopBgTexture, diffBgTexture;
    if (!shopBgTexture.loadFromFile("assets/shop.jpg"))cout << "Error loading shop.jpg!" << endl;
    if (!diffBgTexture.loadFromFile("assets/difficulty.jpg"))cout << "Error loading difficulty" << endl;

    Sprite shopBgsprite(shopBgTexture);
    if (shopBgTexture.getSize().x > 0 && shopBgTexture.getSize().y > 0) {
        shopBgsprite.setScale({
            800.f / static_cast<float>(shopBgTexture.getSize().x),
            600.f / static_cast<float>(shopBgTexture.getSize().y)
            });
    }
    Sprite diffBgSprite(diffBgTexture);
    if (diffBgTexture.getSize().x > 0 && diffBgTexture.getSize().y > 0) {
        diffBgSprite.setScale({
            800.f / static_cast<float>(diffBgTexture.getSize().x),
            600.f / static_cast<float>(diffBgTexture.getSize().y)
            });
    }
    string skinfiles[5] = { "assets/player.png","assets/playerskin1.png","assets/playerskin2.png","assets/playerskin3.png","assets/playerskin4.png" };
    string skinfnames[5] = { "Standard","Crimson","Cobalt","Emerald","Phantom" };
    int skinPrices[5] = { 0,1000,10000,50000,100000 };
    bool skinunlocked[5] = { true,false,false,false,false };
    int equippedskin = 0;
    LoadGamedata(coins, skinunlocked, equippedskin);
    Texture skintexture[5];
    for (int i = 0;i < 5;i++) {
        if (!skintexture[i].loadFromFile(skinfiles[i])) {
            cout << "Warning : Could not load " << skinfiles[i] << endl;
        }
    }
    if (equippedskin >= 0 && equippedskin < 5 && skintexture[equippedskin].getSize().x > 0) {
        jet.setTexture(skintexture[equippedskin], true);
        playerFramewidth = static_cast<int>(skintexture[equippedskin].getSize().x) / totalPlayerframes;
        playerFrameHeight = static_cast<int>(skintexture[equippedskin].getSize().y);
        jet.setTextureRect(IntRect({ 0, 0 }, { playerFramewidth, playerFrameHeight }));
    }

    // 5 shop cards arranged in a 3-top and 2-bottom grid
    float cardX[5] = { 85.f,305.f,525.f,195.f,415.f };
    float cardY[5] = { 145.f,145.f,145.f,330.f,330.f };

    RectangleShape skinCards[5];
    for (int i = 0;i < 5;i++) {
        skinCards[i].setSize({ 190.f,165.f });
        skinCards[i].setPosition({ cardX[i],cardY[i] });
        skinCards[i].setFillColor(Color(10, 18, 35, 190));
        skinCards[i].setOutlineThickness(2.f);

    }
    // Main Menu "SHOP" button (Top-Right corner)
    RectangleShape shopMenuButton(Vector2f(130.f, 42.f));
    shopMenuButton.setPosition({ 650.f, 14.f });
    shopMenuButton.setFillColor(Color(15, 28, 55, 220));
    shopMenuButton.setOutlineColor(Color(255, 215, 0));
    shopMenuButton.setOutlineThickness(2.f);

    Text shopMenuText(font);
    shopMenuText.setString("SHOP");
    shopMenuText.setCharacterSize(20);
    shopMenuText.setFillColor(Color(255, 215, 0));
    shopMenuText.setPosition({ 685.f, 22.f });
    // Invisible click hitboxes matching difficulty.jpg & shop.jpg
    RectangleShape easyButton(Vector2f(260.f, 52.f));
    easyButton.setPosition({ 270.f, 205.f });

    RectangleShape mediumButton(Vector2f(260.f, 52.f));
    mediumButton.setPosition({ 270.f, 275.f });

    RectangleShape hardButton(Vector2f(260.f, 52.f));
    hardButton.setPosition({ 270.f, 345.f });

    RectangleShape backToMenuButton(Vector2f(230.f, 44.f));
    backToMenuButton.setPosition({ 285.f, 540.f });
    //defining bullet graphics
    Texture bulletTexture;
    if (!bulletTexture.loadFromFile("assets/bullet.png")) {
        cout << "Error loading bullet.png!" << endl;
        cin.get();
        return 1;
    }
    Sprite bulletSprite(bulletTexture);

    // defining heart graphics 
    Texture heartTexture;
    if (!heartTexture.loadFromFile("assets/heart.png")) {
        cout << "Error loading heart.png!" << endl;
    }
    Sprite heartSprite(heartTexture);

    // defining explosion graphics
    Texture expTexture;
    if (!expTexture.loadFromFile("assets/explosion.png")) {
        cout << "Error loading explosion.png!" << endl;
    }
    Sprite expSprite(expTexture);

    //==========================================
    //         Game over screen
    //==========================================
    Texture gameOverTexture;
    bool gameoverloaded = gameOverTexture.loadFromFile("assets/gameover.jpg");
    if (!gameoverloaded) gameoverloaded = gameOverTexture.loadFromFile("assets/gameover.jpg");
    if (!gameoverloaded)gameoverloaded = gameOverTexture.loadFromFile("assets/gameover.png");
    if (!gameoverloaded) {
        cout << "Error : Loading the gameover image!" << endl;
    }
    Sprite gameoversprite(gameOverTexture);
    if (gameoverloaded && gameOverTexture.getSize().x > 0 && gameOverTexture.getSize().y > 0) {
        gameoversprite.setScale({
            800.f / static_cast<float>(gameOverTexture.getSize().x),
            600.f / static_cast<float>(gameOverTexture.getSize().y)
            });
    }

    // Live Final Score readout (center of my end screen image file)
    Text gameovertext(font);
    gameovertext.setString("FINAL SCORE: 0");
    gameovertext.setCharacterSize(30);
    gameovertext.setFillColor(Color(255, 195, 75));
    gameovertext.setOutlineColor(Color::Black);
    gameovertext.setOutlineThickness(2.f);
    gameovertext.setPosition({ 275.f,162.f });

    // Invisible click hitboxes 
    RectangleShape playagainbutton(Vector2f(245.f, 44.f));
    playagainbutton.setPosition({ 278.f,400.f });

    RectangleShape mainmenubutton(Vector2f(230.f, 44.f));
    mainmenubutton.setPosition({ 278.f,463.f });

    RectangleShape endgamebutton(Vector2f(230.f, 44.f));
    endgamebutton.setPosition({ 278.f,526.f });

    /*
    if the image fails to load, a message is seen on terminal
    */

    //bullets being fired by the plane
    vector<float> bulletX;
    vector<float> bulletY;
    float bulletSpeed = 10.f;

    // Bullet Velocity Vectors 
    vector<float> bulletvelX;
    vector<float> bulletvelY;
    // Omni shooter Variables
    bool omniActive = false;
    int omniTimer = 0; // we will use 300 frames (5 seconds)
    /*
    a vector that stores X coordinates of active bullet being fired and Y coordinates of bullets in parallel vector
    bulletY stores the coordinates matching each that of bulletX
    */

    //defining enemy jets graphics
    Texture enemyTexture;
    if (!enemyTexture.loadFromFile("assets/enemy.png")) {
        cout << "Error loading enemy.png" << endl;
    }
    
    Sprite enemyJets(enemyTexture);
    // will create the enemy planes png as 6 frame motion image and will give the effect of a video rather than an image
    int enemyframe = 6;
    int enemyframewidth = static_cast<int>(enemyTexture.getSize().x) / enemyframe;
    int enemyframeheight = static_cast<int>(enemyTexture.getSize().y);
    int currentenemyframe = 0;
    int enemyanimtimer = 0;
    if (enemyframewidth > 0 && enemyframeheight > 0) {
        enemyJets.setTextureRect(IntRect({ 0,0 }, { enemyframewidth,enemyframeheight }));
    }

    //will write same logic as bullets, but difference is enemy will automatically spawn after continous interval and will come from right to left
    vector<float> enemyX;
    vector<float> enemyY;
    float enemySpeed = 6.f;

    Clock enemySpawnClock;
    float enemySpawnInterval = 1.5f;   // enemy spawn rate (spawns a new enemy after every 1.5 sec)
    // Boss Fighter variables
    bool bossActive = false;
    int bossTier = 0;
    int totalRunKills = 0;
    int bossHP = 0;
    int bossmaxhp = 25;
    float bossX = 820.f, bossY = 220.f;
    float bossVelY = 3.0f;
    int bossshoottimer = 0;
    int bossshootcooldown = 75;
    int bosscoinreward = 500;
    Color bossTint = Color(255, 110, 110);

    vector<float> bossBulletX;
    vector<float>bossBulletY;
    vector<float>bossBulletVelX;
    vector<float>bossBulletVelY;
   
    RectangleShape bossHpBack(Vector2f(320.f, 18.f));
    bossHpBack.setPosition({ 240.f, 14.f });
    bossHpBack.setFillColor(Color(35, 10, 10, 225));
    bossHpBack.setOutlineColor(Color(255, 215, 0));
    bossHpBack.setOutlineThickness(2.f);

    RectangleShape bossHpBar(Vector2f(320.f, 18.f));
    bossHpBar.setPosition({ 240.f, 14.f });
    bossHpBar.setFillColor(Color(225, 35, 35));

    Text bossLabel(font, "VANGUARD BOSS", 14);
    bossLabel.setFillColor(Color(255, 215, 0));
    bossLabel.setOutlineColor(Color::Black);
    bossLabel.setOutlineThickness(1.5f);
    bossLabel.setPosition({ 315.f, 35.f });



    bool movingUp = false, movingDown = false, movingRight = false, movingLeft = false;
    //movement flags, they will turn true if keys are pressed


    // ========================================================
    //                Main Menu SetUP
    // ========================================================
    Texture menuBgTexture;
    if (!menuBgTexture.loadFromFile("assets/menu_bg.jpg")) menuBgTexture.loadFromFile("assets/background.jpg");
    menuBgTexture.setRepeated(true);

    Sprite menuBgSprite(menuBgTexture);
    int menuBgSegWidth = static_cast<int>(menuBgTexture.getSize().x) / 6;
    int menuBgHeight = static_cast<int>(menuBgTexture.getSize().y);
    float menuBgScrollX = 0.f;
    if (menuBgSegWidth > 0 && menuBgHeight > 0) {
        menuBgSprite.setTextureRect(IntRect({ 0, 0 }, { menuBgSegWidth, menuBgHeight }));
        menuBgSprite.setScale({ 800.f / static_cast<float>(menuBgSegWidth), 600.f / static_cast<float>(menuBgHeight) });
    }

    Texture titleLogoTexture;
    bool titleLogoLoaded = titleLogoTexture.loadFromFile("assets/title_logo.png");
    Sprite titleLogoSprite(titleLogoTexture);
    if (titleLogoLoaded && titleLogoTexture.getSize().x > 0 && titleLogoTexture.getSize().y > 0) {
        titleLogoSprite.setScale({ 520.f / static_cast<float>(titleLogoTexture.getSize().x), 175.f / static_cast<float>(titleLogoTexture.getSize().y) });
        titleLogoSprite.setPosition({ 140.f, 45.f });
    }

    float menuJetX = -80.f, menuJetY = 265.f;

    // Main Menu interactive buttons (centered origins so scaling pops outward from center)
    playButton.setSize({ 240.f, 48.f });
    playButton.setOrigin({ 120.f, 24.f });
    playButton.setPosition({ 400.f, 385.f });

    Text playText(font, "PLAY", 22);
    FloatRect pb = playText.getLocalBounds();
    playText.setOrigin({ pb.position.x + pb.size.x / 2.f, pb.position.y + pb.size.y / 2.f });
    playText.setPosition({ 400.f, 385.f });

    howToPlayButton.setSize({ 240.f, 48.f });
    howToPlayButton.setOrigin({ 120.f, 24.f });
    howToPlayButton.setPosition({ 400.f, 450.f });

    Text howToPlayText(font, "HOW TO PLAY", 20);
    FloatRect hb = howToPlayText.getLocalBounds();
    howToPlayText.setOrigin({ hb.position.x + hb.size.x / 2.f, hb.position.y + hb.size.y / 2.f });
    howToPlayText.setPosition({ 400.f, 450.f });

    closeButton.setSize({ 240.f, 48.f });
    closeButton.setOrigin({ 120.f, 24.f });
    closeButton.setPosition({ 400.f, 515.f });
    closeText.setString("EXIT");
    FloatRect cb = closeText.getLocalBounds();
    closeText.setOrigin({ cb.position.x + cb.size.x / 2.f, cb.position.y + cb.size.y / 2.f });
    closeText.setPosition({ 400.f, 515.f });

    // Difficulty screen interactive buttons (centered origins for hover pop)
    Text diffTitle(font, "SELECT MISSION DIFFICULTY", 30);
    diffTitle.setFillColor(Color(0, 230, 255));
    FloatRect dtb = diffTitle.getLocalBounds();
    diffTitle.setOrigin({ dtb.position.x + dtb.size.x / 2.f, dtb.position.y + dtb.size.y / 2.f });
    diffTitle.setPosition({ 400.f, 110.f });

    easyButton.setOrigin({ 130.f, 27.f });   easyButton.setPosition({ 400.f, 220.f });
    mediumButton.setOrigin({ 130.f, 27.f }); mediumButton.setPosition({ 400.f, 300.f });
    hardButton.setOrigin({ 130.f, 27.f });   hardButton.setPosition({ 400.f, 380.f });

    Text easyText(font, "EASY (Cadet)", 22);
    FloatRect eb = easyText.getLocalBounds();
    easyText.setOrigin({ eb.position.x + eb.size.x / 2.f, eb.position.y + eb.size.y / 2.f });
    easyText.setPosition({ 400.f, 220.f });

    Text mediumText(font, "MEDIUM (Pilot)", 22);
    FloatRect mb = mediumText.getLocalBounds();
    mediumText.setOrigin({ mb.position.x + mb.size.x / 2.f, mb.position.y + mb.size.y / 2.f });
    mediumText.setPosition({ 400.f, 300.f });

    Text hardText(font, "HARD (Ace)", 22);
    FloatRect hdb = hardText.getLocalBounds();
    hardText.setOrigin({ hdb.position.x + hdb.size.x / 2.f, hdb.position.y + hdb.size.y / 2.f });
    hardText.setPosition({ 400.f, 380.f });


    //============================================
    //                Main Menu Background music
    //=============================================
    Music menumusic;
    if (!menumusic.openFromFile("assets/menu_music.ogg")) {
        cout << "Error loading menu_music.ogg!" << endl;
    }
    menumusic.setLooping(true); // (Loops continously means if the audio ends it restarts it giving it an effect that it never ended)
    menumusic.setVolume(50.f); // sets the volume of the main menu music
    menumusic.play(); // plays the music

    //============================================
    //            Game Over Background Music
    //============================================
    Music gameovermusic;
    if (!gameovermusic.openFromFile("assets/menu_music.ogg")) {
        cout << "Error loading menu_music.ogg!" << endl;
    }
    gameovermusic.setLooping(true);
    gameovermusic.setVolume(50.f);

    // Bosses Texture defination 
    Texture bossTextures[4];
    string bossFiles[4] = { "assets/boss1.png","assets/boss2.png","assets/boss3.png","assets/boss4.png" };
    for (int i = 0;i < 4;i++) {
        if (!bossTextures[i].loadFromFile(bossFiles[i])) {
            cout << "Warning : Could not load " << bossFiles[i] << endl;
        }
    }

    
    while (window.isOpen()) {

        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>())
                window.close();

            //mouse click handling for menu navigation
            if (const auto* cursorPressed = event->getIf<Event::MouseButtonPressed>()) {
                if (cursorPressed->button == Mouse::Button::Left) {    //when left click triggers
                    Vector2i mousePos = Mouse::getPosition(window);
                    Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

                    if (gameState == 0) {     //main menu state

                        //switch to "how to play" screen
                        if (howToPlayButton.getGlobalBounds().contains(mousePosF)) gameState = 1;
                        else if (playButton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 4;
                        } // Opens Difficulty Select
                        else if (shopMenuButton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 5; // Open Hangar Shop
                        }
                        // close the game window
                        else if (closeButton.getGlobalBounds().contains(mousePosF)) window.close();



                    }
                    else if (gameState == 1) {     //"how to play" state
                        //return to main menu
                        if (backToMenuButton.getGlobalBounds().contains(mousePosF)) gameState = 0;
                    }
                    else if (gameState == 3) {
                        if (playagainbutton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 2;  //takes back to game again

                            // Resest all stats for the next game
                            hearts = 3;
                            score = 0;
                            killcount = 0;
                            heartregencount = 0; // reset the new counter
                            omniActive = false; // turn off powerup on death
                            omniTimer = 0;
                            spawnCooldown = 0;

                            //Clear all active bullets and enemies from the screen
                            bulletX.clear();
                            bulletY.clear();
                            bulletvelX.clear();
                            bulletvelY.clear();
                            enemyX.clear();
                            enemyY.clear();
                            expX.clear(); // clear explosion of the screen
                            expY.clear();
                            expTimer.clear();

                            for (int i = 0; i < MAX_OBS; i++) {
                                obsActive[i] = false;
                                obsX[i] = 0.f;
                                obsY[i] = 0.f;
                                obsSpeed[i] = 0.f;
                            }
                            bossActive = false;
                            bossTier = 0;
                            totalRunKills = 0;
                            bossBulletX.clear();
                            bossBulletY.clear();
                            bossBulletVelX.clear();
                            bossBulletVelY.clear();

                        }
                        else if (mainmenubutton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 0;    // takes back to main menu
                            menumusic.play();// starts the music again when goes to main menu


                            // Resest all stats for the next game
                            hearts = 3;
                            score = 0;
                            killcount = 0;
                            heartregencount = 0; // reset the new counter
                            omniActive = false; // turn off powerup on death
                            omniTimer = 0;
                            spawnCooldown = 0;

                            //Clear all active bullets and enemies from the screen
                            bulletX.clear();
                            bulletY.clear();
                            bulletvelX.clear();
                            bulletvelY.clear();
                            enemyX.clear();
                            enemyY.clear();
                            expX.clear(); // clear explosion of the screen
                            expY.clear();
                            expTimer.clear();

                            for (int i = 0; i < MAX_OBS; i++) {
                                obsActive[i] = false;
                                obsX[i] = 0.f;
                                obsY[i] = 0.f;
                                obsSpeed[i] = 0.f;
                            }
                            bossActive = false;
                            bossTier = 0;
                            totalRunKills = 0;
                            bossBulletX.clear();
                            bossBulletY.clear();
                            bossBulletVelX.clear();
                            bossBulletVelY.clear();

                        }
                        else if (endgamebutton.getGlobalBounds().contains(mousePosF)) {
                            window.close();
                        }
                    }
                    else if (gameState == 4) { // Difficulty Select
                        if (easyButton.getGlobalBounds().contains(mousePosF)) {
                            enemySpeed = 4.0f;
                            enemySpawnInterval = 2.0f;
                            maxOnScreen = 2;
                            spawnCooldown = 0;
                            for (int i = 0; i < MAX_OBS; i++) {
                                obsActive[i] = false;
                            }

                            menumusic.stop();
                            jet.setPosition({ 100.f, 285.f });
                            gameState = 2;
                        }
                        else if (mediumButton.getGlobalBounds().contains(mousePosF)) {
                            enemySpeed = 6.5f;
                            enemySpawnInterval = 1.4f;
                            maxOnScreen = 4;
                            spawnCooldown = 0;
                            for (int i = 0; i < MAX_OBS; i++) {
                                obsActive[i] = false;
                            }

                            menumusic.stop();
                            jet.setPosition({ 100.f, 285.f });
                            gameState = 2;
                        }
                        else if (hardButton.getGlobalBounds().contains(mousePosF)) {
                            enemySpeed = 9.5f;
                            enemySpawnInterval = 0.85f;
                            maxOnScreen = 6;
                            spawnCooldown = 0;
                            for (int i = 0; i < MAX_OBS; i++) {
                                obsActive[i] = false;
                            }

                            menumusic.stop();
                            jet.setPosition({ 100.f, 285.f });
                            gameState = 2;
                        }
                        else if (backToMenuButton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 0;
                        }
                    }
                    else if (gameState == 5) { // 5-Skin Hangar Shop
                        for (int i = 0; i < 5; i++) {
                            if (skinCards[i].getGlobalBounds().contains(mousePosF)) {
                                if (skinunlocked[i]) {
                                    equippedskin = i;
                                    jet.setTexture(skintexture[i], true);
                                    playerFramewidth = static_cast<int>(skintexture[i].getSize().x) / totalPlayerframes;
                                    playerFrameHeight = static_cast<int>(skintexture[i].getSize().y);

                                    jet.setTextureRect(IntRect({ 0, 0 }, { playerFramewidth, playerFrameHeight }));
                                    if (playerFramewidth > 0 && playerFrameHeight > 0) {
                                        jet.setScale({ 64.f / static_cast<float>(playerFramewidth), 48.f / static_cast<float>(playerFrameHeight) });
                                    }
                                }
                                else if (coins >= skinPrices[i]) {
                                    coins -= skinPrices[i];
                                    skinunlocked[i] = true;
                                    equippedskin = i;
                                    jet.setTexture(skintexture[i], true);
                                    playerFramewidth = static_cast<int>(skintexture[i].getSize().x) / totalPlayerframes;
                                    playerFrameHeight = static_cast<int>(skintexture[i].getSize().y);
                                    jet.setTextureRect(IntRect({ 0, 0 }, { playerFramewidth, playerFrameHeight }));
                                    if (playerFramewidth > 0 && playerFrameHeight > 0) {
                                        jet.setScale({ 64.f / static_cast<float>(playerFramewidth), 48.f / static_cast<float>(playerFrameHeight) });
                                    }
                                }
                            }
                        }
                        if (backToMenuButton.getGlobalBounds().contains(mousePosF)) {
                            gameState = 0;
                        }
                    }
                }
            }

            //adding functionality to jet to move up and down

            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {

                //when the desired up-down keys are pressed they will turn the two flags true
                if (keyPressed->code == Keyboard::Key::Up) movingUp = true;
                if (keyPressed->code == Keyboard::Key::Down) movingDown = true;
                if (keyPressed->code == Keyboard::Key::Right) movingRight = true;
                if (keyPressed->code == Keyboard::Key::Left) movingLeft = true;


                //adding functionality to jet to fire bullets
                if (keyPressed->code == Keyboard::Key::Space) {
                    Vector2f pos = jet.getPosition();
                    if (omniActive == true) {
                        // Omni shooter fire 8 bullets in all directions 
                        // X speeds and Y speeds for 8 directions (up , down , left , right , diagonals)
                        float speedsX[] = { 10.f,-10.f,0.f,0.f,7.f,7.f,-7.f,-7.f };
                        float speedsY[] = { 0.f,0.f,10.f,-10.f,7.f,-7.f,7.f,-7.f };
                        for (int d = 0;d < 8;d++) {
                            bulletX.push_back(pos.x + 30.f); // spawns from the center of jet
                            bulletY.push_back(pos.y + 15.f);
                            bulletvelX.push_back(speedsX[d]);
                            bulletvelY.push_back(speedsY[d]);
                        }
                    }
                    else {
                        // Normal FIRE : 1 bullet to the right
                        bulletX.push_back(pos.x + 60.f);
                        bulletY.push_back(pos.y + 13.f);
                        bulletvelX.push_back(10.f); //10 speed to the right
                        bulletvelY.push_back(0.f);  // 0 speed  up/down
                    }

                }
                /*
                it basically grabs the position of jet in XY plane (from where the bullet is to be fired),
                (pos.x is how far across the screen it is, and pos.y is how far down it is), it will spawn the bullet at exact that point
                push_back function of the vector,
                shortly: where ever the jet is (either moving or static), the bullet will be fired from exact that point, as it has stored the current position of jet
                it pushes that position in your vector
                */

            }

            if (const auto* keyReleased = event->getIf<Event::KeyReleased>()) {

                //when the desired keys are released from pressed state, the two flags will turn flase again
                if (keyReleased->code == Keyboard::Key::Up) movingUp = false;
                if (keyReleased->code == Keyboard::Key::Down) movingDown = false;
                if (keyReleased->code == Keyboard::Key::Right) movingRight = false;
                if (keyReleased->code == Keyboard::Key::Left) movingLeft = false;

            }

        }

        //actual game state
        Vector2 liveMouse = window.mapPixelToCoords(Mouse::getPosition(window));
        if (gameState == 0) {
            menuBgScrollX += 1.5f;
            if (menuBgScrollX >= static_cast<float>(menuBgTexture.getSize().x)) menuBgScrollX -= static_cast<float>(menuBgTexture.getSize().x);
            if (menuBgSegWidth > 0 && menuBgHeight > 0) menuBgSprite.setTextureRect(IntRect({ static_cast<int>(menuBgScrollX), 0 }, { menuBgSegWidth, menuBgHeight }));
            playeranimtimer++;
            if (playeranimtimer >= 5) {
                playeranimtimer = 0;
                currentPLayerFrame = (currentPLayerFrame + 1) & totalPlayerframes;
                jet.setTextureRect(IntRect({ currentenemyframe * playerFramewidth,0 }, { playerFramewidth,playerFrameHeight }));
            }
            menuJetX += 3.0f;
            if (menuJetX > 850.f)menuJetX = -90.f;
            jet.setPosition({ menuJetX,menuJetY });

            Updatehoverbutton(playButton, playText, liveMouse, Color(15, 45, 85, 220), Color(25, 95, 165, 245), Color(0, 220, 255), Color(255, 215, 0));
            Updatehoverbutton(howToPlayButton, howToPlayText, liveMouse, Color(15, 45, 85, 220), Color(25, 95, 165, 245), Color(0, 220, 255), Color(255, 215, 0));
            Updatehoverbutton(closeButton, closeText, liveMouse, Color(130, 25, 35, 220), Color(200, 40, 50, 245), Color(255, 120, 120), Color(255, 215, 0));
        }
        else if (gameState == 4) {
            menuBgScrollX += 1.2f;
            if (menuBgScrollX >= static_cast<float>(menuBgTexture.getSize().x))menuBgScrollX -= static_cast<float>(menuBgTexture.getSize().x);
            if (menuBgSegWidth > 0 && menuBgHeight > 0)menuBgSprite.setTextureRect(IntRect({ static_cast<int>(menuBgScrollX),0 }, { menuBgSegWidth,menuBgHeight }));
            Updatehoverbutton(easyButton, easyText, liveMouse, Color(18, 115, 55, 225), Color(28, 175, 80, 250), Color(120, 255, 160), Color(255, 215, 0));
            Updatehoverbutton(mediumButton, mediumText, liveMouse, Color(175, 110, 15, 225), Color(230, 150, 25, 250), Color(255, 210, 90), Color(0, 240, 255));
            Updatehoverbutton(hardButton, hardText, liveMouse, Color(165, 28, 28, 225), Color(225, 42, 42, 250), Color(255, 130, 130), Color(255, 215, 0));
        }

        if (gameState == 2) {
            playeranimtimer++;
            if (playeranimtimer >= 5) {
                playeranimtimer = 0;
                currentPLayerFrame++;
                if (currentPLayerFrame >= totalPlayerframes) {
                    currentPLayerFrame = 0;
                }
                jet.setTextureRect(IntRect({ currentPLayerFrame * playerFramewidth,0 }, { playerFramewidth,playerFrameHeight }));
            }
            enemyanimtimer++;
            if (enemyanimtimer >= 5) {
                enemyanimtimer = 0;
                currentenemyframe++;
                if (currentenemyframe >= enemyframe) {
                    currentenemyframe = 0;
                }
                enemyJets.setTextureRect(IntRect({ currentenemyframe * enemyframewidth,0 }, { enemyframewidth,enemyframeheight }));
            }
            // Scroll smoothly through the 6 background segments
            bgScrollX += bgScrollSpeed;
            if (bgScrollX >= static_cast<float>(bgTexture.getSize().x)) {
                bgScrollX -= static_cast<float>(bgTexture.getSize().x);
            }
            bgSprite.setTextureRect(IntRect({ static_cast<int>(bgScrollX),0 }, { bgSegmentWidth,bgHeight }));

            Jet(jet, jetspeed, movingUp, movingDown, movingRight, movingLeft);
            Bullets(bulletX, bulletY, bulletvelX, bulletvelY);
            // Pass hearts here form the function (Pass by reference)
            if (!bossActive) {
                Enemies(enemyX, enemyY, enemySpeed, enemySpawnClock, enemySpawnInterval, hearts,bossActive);
            }
            // Pass the score , killcount and coins from the function (Pass by reference)
            Collision(bulletX, bulletY, enemyX, enemyY, score, killcount, coins, heartregencount, expX, expY, expTimer, hearts, bulletvelX, bulletvelY, omniActive, omniTimer, jet.getPosition().x, jet.getPosition().y, 40.f, 40.f, totalRunKills, bossActive);
            UpdateExplosion(expX, expY, expTimer);
            int targetTier = 0;
            if (totalRunKills >= 100 && bossTier < 4) targetTier = 4;
            else if (totalRunKills >= 75 && bossTier < 3) targetTier = 3;
            else if (totalRunKills >= 50 && bossTier < 2) targetTier = 2;
            else if (totalRunKills >= 25 && bossTier < 1) targetTier = 1;

            if (!bossActive && targetTier > 0) {
                bossActive = true;
                bossTier = targetTier;
                bossX = 820.f;
                bossY = 210.f;
                bossshoottimer = 0;
                if (bossTier == 1) {
                    bossmaxhp = 25; bossVelY = 2.8f; bossshootcooldown = 75; bosscoinreward = 500;
                    bossTint = Color(255, 120, 120);
                    bossLabel.setString("TIER 1: CRIMSON INTERCEPTOR");
                }
                else if (bossTier == 2) {
                    bossmaxhp = 45; bossVelY = 3.8f; bossshootcooldown = 60; bosscoinreward = 1200;
                    bossTint = Color(80, 220, 255);
                    bossLabel.setString("TIER 2: COBALT DREADNOUGHT");
                }
                else if (bossTier == 3) {
                    bossmaxhp = 70; bossVelY = 4.8f; bossshootcooldown = 40; bosscoinreward = 2500;
                    bossTint = Color(210, 90, 255);
                    bossLabel.setString("TIER 3: VOID LEVIATHAN");
                }
                else if (bossTier == 4) {
                    bossmaxhp = 110; bossVelY = 6.0f; bossshootcooldown = 36; bosscoinreward = 10000;
                    bossTint = Color(255, 200, 40);
                    bossLabel.setString("FINAL BOSS: OMEGA OVERLORD");
                }
                bossHP = bossmaxhp;
                enemyX.clear();
                enemyY.clear();
                for (int i = 0; i < MAX_OBS; i++) {
                    obsActive[i] = false;
                }

            }

            if (bossActive) {
                if (bossX > 620.f) {
                    bossX -= 2.5f;
                }
                else {
                    bossY += bossVelY;
                    if (bossY < 45.f || bossY > 430.f) bossVelY = -bossVelY;
                }

                bossshoottimer++;
                if (bossshoottimer >= bossshootcooldown) {
                    bossshoottimer = 0;
                    if (bossTier <= 2) {
                        float spreadY[] = { -2.5f, 0.f, 2.5f };
                        for (int s = 0; s < 3; s++) {
                            bossBulletX.push_back(bossX);
                            bossBulletY.push_back(bossY + 60.f);
                            bossBulletVelX.push_back(-7.5f - bossTier);
                            bossBulletVelY.push_back(spreadY[s]);
                        }
                    }
                    else {
                        float spreadY[] = { -4.2f, -2.1f, 0.f, 2.1f, 4.2f };
                        for (int s = 0; s < 5; s++) {
                            bossBulletX.push_back(bossX);
                            bossBulletY.push_back(bossY + 60.f);
                            bossBulletVelX.push_back(-8.5f - (bossTier == 4 ? 1.5f : 0.f));
                            bossBulletVelY.push_back(spreadY[s]);
                        }
                    }
                }

                float bWidth = (bossTier == 4) ? 145.f : 120.f;
                float bHeight = (bossTier == 4) ? 130.f : 110.f;

                for (int i = 0; i < bulletX.size(); ) {
                    if (bulletX[i] + 12.f >= bossX && bossX + bWidth >= bulletX[i] &&
                        bulletY[i] + 4.f >= bossY && bossY + bHeight >= bulletY[i]) {
                        bossHP--;
                        expX.push_back(bulletX[i]);
                        expY.push_back(bulletY[i]);
                        expTimer.push_back(8.f);

                        bulletX.erase(bulletX.begin() + i);
                        bulletY.erase(bulletY.begin() + i);
                        bulletvelX.erase(bulletvelX.begin() + i);
                        bulletvelY.erase(bulletvelY.begin() + i);

                        if (bossHP <= 0) {
                            bossActive = false;
                            score += 25 * bossTier;
                            coins += bosscoinreward;
                            SaveGamedata(coins, skinunlocked, equippedskin);
                            bossBulletX.clear();
                            bossBulletY.clear();
                            bossBulletVelX.clear();
                            bossBulletVelY.clear();
                            expX.push_back(bossX + 35.f);
                            expY.push_back(bossY + 35.f);
                            expTimer.push_back(35.f);

                            if (bossTier == 4) {
                                totalRunKills = 0;
                                bossTier = 0;
                            }
                            break;
                        }
                    }
                    else {
                        i++;
                    }
                }
            }

            FloatRect playerHitbox = jet.getGlobalBounds();
            for (int i = 0; i < bossBulletX.size(); ) {
                bossBulletX[i] += bossBulletVelX[i];
                bossBulletY[i] += bossBulletVelY[i];

                FloatRect bRect({ bossBulletX[i], bossBulletY[i] }, { 14.f, 8.f });
                if (playerHitbox.findIntersection(bRect).has_value()) {
                    hearts--;
                    expX.push_back(bossBulletX[i]);
                    expY.push_back(bossBulletY[i]);
                    expTimer.push_back(12.f);
                    bossBulletX.erase(bossBulletX.begin() + i);
                    bossBulletY.erase(bossBulletY.begin() + i);
                    bossBulletVelX.erase(bossBulletVelX.begin() + i);
                    bossBulletVelY.erase(bossBulletVelY.begin() + i);
                }
                else if (bossBulletX[i] < -30.f || bossBulletY[i] < -30.f || bossBulletY[i] > 630.f) {
                    bossBulletX.erase(bossBulletX.begin() + i);
                    bossBulletY.erase(bossBulletY.begin() + i);
                    bossBulletVelX.erase(bossBulletVelX.begin() + i);
                    bossBulletVelY.erase(bossBulletVelY.begin() + i);
                }
                else {
                    i++;
                }
            }

            //counting active obstacles on screen
            int activeCount = 0;
            for (int i = 0; i < MAX_OBS; i++) {
                if (obsActive[i]) activeCount++;
            }

            //spawn random obstacles from the right edge up to a level cap
            if (spawnCooldown > 0) {
                spawnCooldown--;
            }
            if (!bossActive && spawnCooldown == 0 && activeCount < maxOnScreen) {
                bool spawned = false;
                for (int i = 0; i < MAX_OBS; i++) {
                    if (!obsActive[i] && !spawned) {
                        obsActive[i] = true;
                        obsActive[i] = true;
                        obsX[i] = static_cast<float>(window.getSize().x);
                        obsY[i] = static_cast<float>(rand() % (window.getSize().y - 60));
                        obsSpeed[i] = 4.f + static_cast<float>(rand() % 4);
                        spawned = true;
                    }
                }
                spawnCooldown = 45 + (rand() % 45);
            }

            //move obstacles left, check jet collisions, lose 1 heart, and spawn 1-sec explosion

            FloatRect jetBounds = jet.getGlobalBounds();
            for (int i = 0; i < MAX_OBS; i++) {
                if (obsActive[i]) {
                    obsX[i] -= obsSpeed[i];

                    if (obsX[i] < -100.f) {
                        obsActive[i] = false;
                    }

                    if (obsActive[i]) {
                        Sprite tempObs(obstacles);
                        tempObs.setScale({ 45.f / static_cast<float>(obstacles.getSize().x),45.f / static_cast<float>(obstacles.getSize().y) });
                        tempObs.setPosition({ obsX[i], obsY[i] });

                        if (jetBounds.findIntersection(tempObs.getGlobalBounds()).has_value()) {
                            obsActive[i] = false;
                            hearts--;

                            expX.push_back(obsX[i]);
                            expY.push_back(obsY[i]);
                            expTimer.push_back(60.f); //60 frames=1 second at 60 FPS
                        }
                    }
                }
            }

            // Omni Timer Countdown
            if (omniActive == true) {
                omniTimer--; // Count down 1 frame
                if (omniTimer <= 0) {
                    omniActive = false; // Turn off after 5 seconds
                }
            }

            //Game Over Logic 
            if (hearts <= 0) {
                gameState = 3; // Send player back to Main Menu 
                // Capture the final score before resetting it to 0!
                gameovertext.setString("Final SCORE: " + to_string(score));

                // Resest all stats for the next game
                hearts = 3;
                score = 0;
                killcount = 0;
                heartregencount = 0; // reset the new counter
                omniActive = false; // turn off powerup on death
                omniTimer = 0;
                spawnCooldown = 0;

                //Clear all active bullets and enemies from the screen
                bulletX.clear();
                bulletY.clear();
                bulletvelX.clear();
                bulletvelY.clear();
                enemyX.clear();
                enemyY.clear();
                expX.clear(); // clear explosion of the screen
                expY.clear();
                expTimer.clear();

                for (int i = 0; i < MAX_OBS; i++) {
                    obsActive[i] = false;
                    obsX[i] = 0.f;
                    obsY[i] = 0.f;
                    obsSpeed[i] = 0.f;
                }
                bossActive = false;
                bossTier = 0;
                totalRunKills = 0;
                bossBulletX.clear();
                bossBulletY.clear();
                bossBulletVelX.clear();
                bossBulletVelY.clear();
            }

        }

        window.clear(Color::Black);


        /*------ rendering above states -----*/
        if (gameState == 0) {
            window.draw(menuBgSprite);
            window.draw(jet);
            if (titleLogoLoaded)window.draw(titleLogoSprite);
            window.draw(playButton); window.draw(playText);
            window.draw(howToPlayButton); window.draw(howToPlayText);
            window.draw(closeButton); window.draw(closeText);

            window.draw(coinSprite);
            coinsText.setString(to_string(coins));
            window.draw(coinsText);
            window.draw(shopMenuButton);
            window.draw(shopMenuText);

        }
        else if (gameState == 1) {
            //will draw "how to play instructions" and close button
            window.draw(instructionTitle);
            window.draw(instructionBody);
            window.draw(closeButton);
            window.draw(closeText);

        }
        else if (gameState == 2) {

            //all the actual gameplay

            //drawing background first
            window.draw(bgSprite);

            //drawing jet
            window.draw(jet);

            // Draw score during Gameplay
            scoreText.setString("Score: " + to_string(score));
            window.draw(scoreText);

            // Draw Hearts (Health bar)
            // Instead of creating three different sprites for hearts we will use one for loop to get all three of them in one go

            for (int i = 0;i < hearts;i++) {
                // Places hearts in the top right corner
                heartSprite.setPosition({ 750.f - (i * 40.f),10.f });
                //Each heart is shifted left by (i*40.f) pixels so they don't overlap
                window.draw(heartSprite);
            }

            //drawing enemies
            for (int i = 0; i < enemyX.size(); i++) {
                enemyJets.setPosition({ enemyX[i], enemyY[i] });    //will make the enemy move from right to left
                window.draw(enemyJets);
            }

            //drawing obstacles
            for (int i = 0; i < MAX_OBS; i++) {
                if (obsActive[i]) {
                    Sprite obsSprite(obstacles);
                    obsSprite.setScale({ 45.f / static_cast<float>(obstacles.getSize().x), 45.f / static_cast<float>(obstacles.getSize().y) });
                    obsSprite.setPosition({ obsX[i], obsY[i] });
                    window.draw(obsSprite);
                }
            }

            //drawing bullets
            for (int i = 0; i < bulletX.size(); i++) {
                bulletSprite.setPosition({ bulletX[i], bulletY[i] });   // after every iteration (x, y) changes making bullet go right
                window.draw(bulletSprite);
                // bullet goes right and vanishes at the end of screen, if it isn't collided with anything
            }
            // drawing active boss and boss projectiles
            if (bossActive && bossTier >= 1 && bossTier <= 4) {
                Sprite bossSprite(bossTextures[bossTier - 1]);
                float drawW = (bossTier == 4) ? 145.f : 120.f;
                float drawH = (bossTier == 4) ? 130.f : 110.f;

                int bossFrameW = static_cast<int>(bossTextures[bossTier - 1].getSize().x) / 6;
                int bossFrameH = static_cast<int>(bossTextures[bossTier - 1].getSize().y);

                if (bossFrameW > 0 && bossFrameH > 0) {
                    bossSprite.setTextureRect(IntRect({ currentenemyframe * bossFrameW, 0 }, { bossFrameW, bossFrameH }));
                    bossSprite.setScale({
                        drawW / static_cast<float>(bossFrameW),
                        drawH / static_cast<float>(bossFrameH)
                        });
                }
                bossSprite.setPosition({ bossX, bossY });
                window.draw(bossSprite);

                float hpRatio = static_cast<float>(bossHP) / static_cast<float>(bossmaxhp);
                bossHpBar.setSize({ 320.f * hpRatio, 18.f });
                bossHpBar.setFillColor(bossTint);
                window.draw(bossHpBack);
                window.draw(bossHpBar);
                window.draw(bossLabel);
            }

            for (int i = 0; i < bossBulletX.size(); i++) {
                CircleShape bOrb(6.f);
                bOrb.setFillColor(Color(255, 60, 60));
                bOrb.setOutlineColor(Color(255, 220, 100));
                bOrb.setOutlineThickness(1.5f);
                bOrb.setPosition({ bossBulletX[i], bossBulletY[i] });
                window.draw(bOrb);
            }
            // drawing explosions
            for (int i = 0;i < expX.size();i++) {
                expSprite.setPosition({ expX[i],expY[i] });
                window.draw(expSprite);
            }
        }


    
        else if (gameState == 3) {
            //drawing end screen
            window.draw(gameoversprite);
            window.draw(gameovertext);
        }
        else if (gameState == 4) {
            window.draw(menuBgSprite);
            window.draw(diffTitle);
            window.draw(easyButton); window.draw(easyText);
            window.draw(mediumButton); window.draw(mediumText);
            window.draw(hardButton); window.draw(hardText);
            window.draw(backToMenuButton);
        }
        else if (gameState == 5) {
            window.draw(shopBgsprite);
            // Top-left live coins balance
            window.draw(coinSprite);
            coinsText.setString(to_string(coins));
            window.draw(coinsText);
            //Animate shop jet previews smoothly using the existing frame timer
            static int shopAnimTimer = 0, shopframe = 0;
            shopAnimTimer++;
            if (shopAnimTimer >= 6) {
                shopAnimTimer = 0;
                shopframe = (shopframe + 1) % 6;
            }
            for (int i = 0;i < 5;i++) {
                //Gold glow for equipped , cyan for unlocked , dim for locked
                if (equippedskin == i)skinCards[i].setOutlineColor(Color(255, 215, 0));
                else if (skinunlocked[i])skinCards[i].setOutlineColor(Color(0, 230, 255));
                else skinCards[i].setOutlineColor(Color(110, 125, 150));
                window.draw(skinCards[i]);

                // Live animated jet preview inside each hangar card
                Sprite previewsprite(skintexture[i]);
                int fw = static_cast<int>(skintexture[i].getSize().x) / 6;
                int fh = static_cast<int>(skintexture[i].getSize().y);
                if (fw > 0 && fh > 0) {
                    previewsprite.setTextureRect(IntRect({ shopframe * fw,0 }, { fw,fh }));
                    previewsprite.setScale({ 90.f / static_cast<float>(fw),64.f / static_cast<float>(fh) });
                    previewsprite.setPosition({ cardX[i] + 50.f, cardY[i] + 22.f });
                    window.draw(previewsprite);

                }
                //skin names and status 
                Text cardtext(font);
                cardtext.setCharacterSize(15);
                cardtext.setOutlineColor(Color::Black);
                cardtext.setOutlineThickness(1.5f);
                cardtext.setPosition({ cardX[i] + 22.f,cardY[i] + 102.f });
                if (equippedskin == i) {
                    cardtext.setFillColor(Color(255, 215, 0));
                    cardtext.setString(skinfnames[i] + "\n[EQUIPPED]");
                }
                else if (skinunlocked[i]) {
                    cardtext.setFillColor(Color(0, 230, 255));
                    cardtext.setString(skinfnames[i] + "\n[CLICK TO EQUIP");
                }
                else {
                    cardtext.setFillColor(Color::White);
                    cardtext.setString(skinfnames[i] + "\n" + to_string(skinPrices[i]) + "COINS");
                }
                window.draw(cardtext);
            }
        }

        window.display();

    }
    SaveGamedata(coins, skinunlocked, equippedskin);
    menumusic.stop();
    return 0;
}

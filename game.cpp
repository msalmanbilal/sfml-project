
#include<SFML/Graphics.hpp>
#include<vector>
#include<iostream>

using namespace std;
using namespace sf;

/*
sprite is used to import a PNG image and use it as our jet instead of a rectangular shaped thing.
*/

void Jet(Sprite& jet, float jetSpeed, bool movingUp, bool movingDown){

    //the actual up-down movement depending the current state of two flags: if true (when keys are pressed), the up/down movement takes place. if false (when keys are released), the movement is finished

    if (movingUp) jet.move({0.f, -jetSpeed});
    if (movingDown) jet.move({0.f, jetSpeed});
    /*
    x-coordinate here is zero, but we don't want horizontal(left-right) movement,
    we put jetSpeed and -jetSpeed for up-down movement in y-axis
    */

    //to make the jet not exceed the upper and lower boundary of the window
    Vector2f currentPosition = jet.getPosition();

    if (currentPosition.y < 0.f) jet.setPosition({currentPosition.x, 0.f});    //stops at the top
    if (currentPosition.y > 570.f) jet.setPosition({currentPosition.x, 570.f});    //stops at the bottom

}

void Bullets(vector<float>& bulletX, vector<float>& bulletY, float bulletSpeed) {

    for (int i = 0; i < bulletX.size();){ 
        bulletX[i] += bulletSpeed; //moves the bullet to right by 10.f

        //erases if the bullet goes off screen (crosses 800.f pixels)
        if (bulletX[i] > 800.f) {
            bulletX.erase(bulletX.begin() + i);
            bulletY.erase(bulletY.begin() + i);
            //i won't be incremented so the next bullet is safely shifted to the same index of the vector

        } else i++; //move to next bullet if we didn't erase this one
    }

}

void Enemies(vector<float>& enemyX, vector<float>& enemyY, float enemySpeed, Clock& spawnClock, float spawnInterval) {
    
    //respawning enemies after time interval
    if (spawnClock.getElapsedTime().asSeconds() >= spawnInterval) {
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
        } else i++;

    }

}

//when a bullet hits an enemy plane, both are supposed to be erased
void Collision(vector<float>& bulletX, vector<float>& bulletY, vector<float>& enemyX, vector<float>& enemyY) {
    for (int i = 0; i < bulletX.size(); i++) {
        float bulletWidth = 12.f, bulletHeight = 4.f;
        bool bulletHit = false;

        for (int j = 0; j < enemyX.size();) {
            float enemyWidth = 40.f, enemyHeight = 30.f;

            if (bulletX[i] + bulletWidth >= enemyX[j] &&  enemyX[j] + enemyWidth >= bulletX[i] &&
            bulletY[i] + bulletHeight >= enemyY[j] && enemyY[j] + enemyHeight >= bulletY[i]) {
                /*
                they will collide when:
                right edge of bullet > left edge of enemy (bulletX[i] + bulletWidth > enemyX[j]) and
                right edge of enemy > left edge of bullet (enemyX[j] + enemyWidth > bulletX[i])
                for both X and Y-axis, when the two overlap
                */
                enemyX.erase(enemyX.begin() + j);
                enemyY.erase(enemyY.begin() + j);

                bulletHit = true;
                break;
            } else j++;
            //if the bullets doesn't hit enemy, we safely increment j index in vector to check the next enemy in vector
        }

        if (bulletHit) {
            bulletX.erase(bulletX.begin() + i);
            bulletY.erase(bulletY.begin() + i);
            i--;
            //if the bullet hits, the index i erases from the vector
        }
    }
}



int main() {

    //building our jet and window
    RenderWindow window(VideoMode({800, 600}), "Fighter Jet");
    window.setFramerateLimit(60);           //60 frame limit ensures the game runs at a smooth and predictable speed on any computer, otherwise the game might crash on low-processing pcs
    
    /* ------- MAIN MENU ------- */

    int gameState = 0;
    /*
    game states: 
    0 - main menu
    1 - how to play instructions
    2 - actual game
    */

    Font font;
    if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) cout << "Error loading background.png!" << endl;
    //sets up font style to 'Arial'

    //main menu buttons setup
    RectangleShape playButton(Vector2f(200.f, 50.f));
    playButton.setPosition({300.f, 250.f});
    playButton.setFillColor(Color::Green);

    RectangleShape howToPlayButton(Vector2f(200.f, 50.f));
    howToPlayButton.setPosition({300.f, 330.f});
    howToPlayButton.setFillColor(Color::Blue);

    RectangleShape closeButton(Vector2f(120.f, 40.f));
    closeButton.setPosition({340.f, 480.f});
    closeButton.setFillColor(Color::Red);

    //menu text labels 
    Text playText(font);
    playText.setString("PLAY");
    playText.setCharacterSize(24);
    playText.setFillColor(Color::White);
    playText.setPosition({370.f, 260.f});

    Text howToPlayText(font);
    howToPlayText.setString("HOW TO PLAY");
    howToPlayText.setCharacterSize(18);
    howToPlayText.setFillColor(Color::White);
    howToPlayText.setPosition({335.f, 342.f});

    Text closeText(font);
    closeText.setString("CLOSE");
    closeText.setCharacterSize(18);
    closeText.setFillColor(Color::White);
    closeText.setPosition({370.f, 488.f});

    //"How to play" screen instrunction text
    Text instructionTitle(font);
    instructionTitle.setString("GAME RULES & CONTROLS");
    instructionTitle.setCharacterSize(22);
    instructionTitle.setFillColor(Color::Yellow);
    instructionTitle.setPosition({270.f, 100.f});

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
    instructionBody.setPosition({180.f, 150.f});
    
    // defining background
    Texture bgTexture;    //Texture loads a raw png image into our project to RAM when we run our program
    if (!bgTexture.loadFromFile("background.png")) cout << "Error loading background.png!" << endl;
    //if image fails to load, it will cout an error message
    
    Sprite bgSprite(bgTexture);

    //defining jet graphics
    Texture playerTexture;
    if (!playerTexture.loadFromFile("player.png")) cout << "Error loading player.png!" << endl;
    
    Sprite jet(playerTexture);
    jet.setPosition({ 100.f,285.f });
    float jetSpeed = 6.f;

    //defining bullet graphics
    Texture bulletTexture;
    if (!bulletTexture.loadFromFile("bullet.png")) {
        cout << "Error loading bullet.png!" << endl;
    }
    Sprite bulletSprite(bulletTexture);

    /*
    if the image fails to load, a message is seen on terminal
    */

    //bullets being fired by the plane
    vector<float> bulletX;
    vector<float> bulletY;
    float bulletSpeed = 10.f;
    /*
    a vector that stores X coordinates of active bullet being fired and Y coordinates of bullets in parallel vector
    bulletY stores the coordinates matching each that of bulletX
    */

    //defining enemy jets graphics
    Texture enemyTexture;
    if (!enemyTexture.loadFromFile("enemy.png")) {
        cout << "Error loading enemy.png" << endl;
    }
    Sprite enemyJets(enemyTexture);

    //will write same logic as bullets, but difference is enemy will automatically spawn after continous interval and will come from right to left
    vector<float> enemyX;
    vector<float> enemyY;
    float enemySpeed = 6.f;

    Clock enemySpawnClock;
    float enemySpawnInterval = 1.5f;   // enemy spawn rate (spawns a new enemy after every 1.5 sec)


    bool movingUp = false, movingDown = false;    
    //movement flags, they will turn true if keys are pressed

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
                        //switch to actual gameplay
                        else if (playButton.getGlobalBounds().contains(mousePosF)) gameState = 2;

                        /*
                        .getGlobalBound doesn't actually make a button,
                        it creates an invisible region exactly on the boundaries of your button,
                        if you click somewhere in this region, the subsequent event triggers
                        */

                    }
                    else if (gameState == 1) {     //"how to play" state
                        //return to main menu
                        if (closeButton.getGlobalBounds().contains(mousePosF)) gameState = 0;
                    }
                }
            }

            //adding functionality to jet to move up and down
        
            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {

                //when the desired up-down keys are pressed they will turn the two flags true
                if (keyPressed->code == Keyboard::Key::Up) movingUp = true;
                if (keyPressed->code == Keyboard::Key::Down) movingDown = true;

                //adding functionality to jet to fire bullets
                if (keyPressed->code == Keyboard::Key::Space) {
                    Vector2f pos = jet.getPosition();
                    bulletX.push_back(pos.x + 60.f);
                    bulletY.push_back(pos.y + 13.f);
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

                //when the desired up-down keys are released from pressed state, the two flags will turn flase again
                if (keyReleased->code == Keyboard::Key::Up) movingUp = false;
                if (keyReleased->code == Keyboard::Key::Down) movingDown = false;
            
            }

        }

        //actual game state
        if (gameState == 2) {
            Jet(jet, jetSpeed, movingUp, movingDown);
            Bullets(bulletX, bulletY, bulletSpeed);
            Enemies(enemyX, enemyY, enemySpeed, enemySpawnClock, enemySpawnInterval);
            Collision(bulletX, bulletY, enemyX, enemyY);
        }

        // clear the window
        window.clear();

        /*------ rendering above states -----*/
        if (gameState == 0) {
            //will draw main menu buttons and text labels
            window.draw(playButton);
            window.draw(howToPlayButton);
            window.draw(playText);
            window.draw(howToPlayText);
        } else if (gameState == 1) {
            //will draw "how to play instructions" and close button
            window.draw(instructionTitle);
            window.draw(instructionBody);
            window.draw(closeButton);
            window.draw(closeText);
        } else if (gameState == 2) {
            //all the actual gameplay

            //drawing background first
            window.draw(bgSprite);

            //drawing jet
            window.draw(jet);

            //drawing enemies
            for (int i = 0; i < enemyX.size(); i++) {
                enemyJets.setPosition({enemyX[i], enemyY[i]});    //will make the enemy move from right to left
                window.draw(enemyJets);
            }

            //drawing bullets
            for (int i = 0; i < bulletX.size(); i++) {
                bulletSprite.setPosition({bulletX[i], bulletY[i]});   // after every iteration (x, y) changes making bullet go right
                window.draw(bulletSprite);
                // bullet goes right and vanishes at the end of screen, if it isn't collided with anything
            }

        }

        window.display();

    }

    return 0;
}
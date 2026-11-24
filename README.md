# Fighter Jet

A 2D arcade jet-shooter game built in **C++** using **SFML 3** and **CMake**.

## Progress & Features

* **Complete Game State Machine:**
  * `Main Menu` is made where `PLAY GAME` and `HOW TO PLAY` buttons are added
  * `HOW TO PLAY`: How to Play instructions screen
  * `THE ACTUAL GAME`: Active Gameplay loop
  * `GAME OVER SCREEN`: Game Over / End Screen (`Play Again`, `Main Menu`, `End Game` these buttons are added on final screen and will perform function accordingly)
  * `GAME LEVELS`: player can choose difficulty like easy, medium and hard
  * `SHOP`: player can purchase jet skins

* **Core Gameplay Mechanics:**
  * Player jet moves in all 4 directions and enemy jets move towards us
  * Our jet can fire bullets
  * Dynamic enemy jet spawning and movement
  * Collisions of enemy jet on the left screen (if we couldn't fire the enemy)
  * Real-time score tracking and 3-heart health system
  * enemy colliding with our jet loses a heart
  * obstacles are coming from right side of screen randomly (depending on the difficulty level)
  * screen can be paused while gameplay

## The Best Thing about the game

You'll have to kill the boss jet after every 25 kill
after first 25 kills, a boss summons
after 50, an even stronger boss summons
after 75,  a much stronger
and after 100 kills, the strongest boss summons

killing the more stronger boss will reward more number of coins
killing final boss rewards 10,000 coins


## Tools used

* **Language:** C++
* **Graphics & Windowing:** SFML 3
* **Build System:** CMake (to prevent MacOS and Windows execution issues)
* **Version Control:** Git & GitHub (Pull Request workflow)
* **Concepts used:** First semester PF concepts

## Progress according to proposal

Game according to the proposal is made 100%, yet we have added some additional things like shop, coins, difficulties, etc

## Team & Contributions

* **[Muhammad Salman Bilal ,26L-0688]** (macOS / VS Code)
  * Setted up all the components of the game (jet, enemies, bullets shooting)
  * Made our jet move in all directions on screen, and made it shoot bullets to enemy to kill them
  * Made different game states (main menu, actual game and game over screen)
  * Made shift between these states accordingly to functionality being performed (if user clicks PLAY GAME, start the game and when all heart losses, go to GAME OVER screen, etc)
  * Rendered loop structure and coordinate alignment
  * Made collisions to lose a heart
  * Made obstacles coming from right randomly

* **[Faizan Hashmi, 26L-0663]** (Windows / Visual Studio)
  * Added images (sprites and textures) to replace the sample blocks
  * Added hearts and loss of heart when we miss enemy
  * Added kill counter and omni-directional shooter
  * Made CMAKE file for smooth execution of program on both operating systems
  * Used file handling to save coins earned and skins purchased
  * Designed the look of every game state like main menu, end game etc
  * added slight animations

* **[Laiba Qamar, 26L-0679]** (windows / Visual studio)
  * made the window earlier
  * added the shop to purchase more skins
  * added different game states like you get a chance to choose difficulty level and then the gameplay accordingly
  * made different game difficulty levels (easy, medium and hard)

# Fighter Jet

A 2D arcade jet-shooter game built in **C++** using **SFML 3** and **CMake**.

## Current Progress & Features

* **Complete Game State Machine:**
  * `Main Menu` is made where `PLAY GAME` and `HOW TO PLAY` buttons are added
  * `HOW TO PLAY`: How to Play instructions screen
  * `THE ACTUAL GAME`: Active Gameplay loop
  * `GAME OVER SCREEN`: Game Over / End Screen (`Play Again`, `Main Menu`, `End Game` these buttons are added on final screen and will perform function accordingly)

* **Core Gameplay Mechanics:**
  * Player jet moves in all 4 directions and enemy jets move towards us
  * Our jet can fire bullets
  * Dynamic enemy jet spawning and movement
  * Collisions of enemy jet on the left screen (if we couldn't fire the enemy)
  * Real-time score tracking and 3-heart health system

  * a small note:
        enemy jet colliding with our jet to lose a heart is yet to be added. so currently when enemy touches our plane, it will go pass through it

## Tools used

* **Language:** C++
* **Graphics & Windowing:** SFML 3
* **Build System:** CMake (to prevent MacOS and Windows execution issues)
* **Version Control:** Git & GitHub (Pull Request workflow)
* **Concepts used:** First semester PF concepts

## Progress according to proposal

Added 90% of the functionalities mentioned in our proposal,
but we will add some more ideas we have

## Team & Contributions so far

* **[Muhammad Salman Bilal ,26L-0688]** (macOS / VS Code)
  * Setted up all the components of the game (jet, enemies, bullets shooting)
  * Made our jet move in all directions on screen, and made it shoot bullets to enemy to kill them
  * Made different game states (main menu, actual game and game over screen)
  * Made shift between these states accordingly to functionality being performed (if user clicks PLAY GAME, start the game and when all heart losses, go to GAME OVER screen, etc)
  * Rendered loop structure and coordinate alignment

* **[Faizan Hashmi, 26L-0663]** (Windows / Visual Studio)
  * Added images (sprites and textures) to replace the sample blocks
  * Added hearts and loss of heart when we miss enemy
  * Added kill counter and omni-directional shooter
  * Made CMAKE file for smooth execution of program on both operating systems
  * he also worked on coordinates alignment

* **[Laiba Qamar, 26L-0679]** (windows / Visual studio)
  * made the window earlier

## Future work before final eval

* our jet collision with enemy jet will lose on heart (it's according to proposal but yet to be added)
* we'll use some creative idea like making the game's main menu, end screen etc look attractive graphically.
* and save highest score

**this point is uncertain:**

* add different maps (background) and skins of jet

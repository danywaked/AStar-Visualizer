# A* Pathfinding Visualizer

A 2D visualization that demonstrates how A* explores nodes and finds the shortest path on a grid. This project simulates a "StarChaser" character navigating a grid to find a star and deliver it to a trading post, utilizing the A* algorithm fora pathfinding.

![Project Demo](assets/ProjectDemo.gif)

## Features

-   **Intelligent Pathfinding:** Uses the A* algorithm to find the most efficient route.
-   **Dynamic Obstacles:** Real-time grid manipulation (add/remove walls).
-   **State Visualization:** The StarChaser changes colors based on its behavior to indicate its state visually:
    -   **Blue:** Idle
    -   **Yellow:** Tired (needs to rest at the spaceship)
    -   **White:** Actively moving toward goal
-   **Entity Recovery:** Automatic repositioning if entities get trapped by walls.

---

## Tech Stack
-   **Language:** C++
-   **Library:** Raylib for graphics

---

## Simulation Controls

-   **`C` key:** Makes all path tiles unblocked.
-   **`V` key:** Randomizes blocked tiles across the grid.
-   **`Left` Mouse Button:** Click on a tile to make it **blocked** (a wall).
-   **`Right` Mouse Button:** Click on a tile to make it **unblocked**.

---

-   If an entity (Chaser, Star, or building) is on a blocked tile after a change, its position will be reset to a valid, unblocked tile.
-   The simulation is complete once the StarChaser delivers the star to the Trading Post.

---

## How the A* Algorithm Works

The A* algorithm is a pathfinding algorithm that finds the shortest path between two points on a grid. It works by evaluating each tile on the grid and calculating the cost of moving to that tile. The algorithm then chooses the tile with the lowest cost and repeats the process until it finds the shortest path.

---

## How to Install and Run

This project supports both Windows and macOS, using either Visual Studio or Visual Studio Code with CMake.

### Windows

#### Option 1: Visual Studio
1.  **Prerequisites:** Visual Studio with the "Desktop development with C++" workload installed.
2.  **Open Solution:** Open the `raylib_template.sln` file in Visual Studio.
3.  **Build:** Set the configuration to `Release` and platform to `x64`, then build the solution (F7).
4.  **Run:** Run the project from within Visual Studio (F5). The `raylib.dll` is included in the root directory.

#### Option 2: Visual Studio Code
1.  **Prerequisites:**
    *   VS Code with the `C/C++` and `CMake Tools` extensions.
    *   A C++ compiler (like MinGW-w64 or the one from Visual Studio).
    *   CMake installed and in your system's PATH.
2.  **Open Folder:** Open the `A* Visualizer` project folder in VS Code.
3.  **Configure & Build:**
    *   The CMake Tools extension will prompt you to configure. Choose your compiler.
    *   Build the project using the "CMake: Build" command in the Command Palette or the status bar button.
4.  **Run:** Run the application using the "CMake: Run" command. The build process automatically copies `raylib.dll` to the output directory.

---

### macOS

#### Visual Studio Code

1.  **Prerequisites:**
    *   VS Code with the `C/C++` and `CMake Tools` extensions.
    *   Install Raylib via Homebrew:
        ```bash
        brew install raylib
        ```
    
2.  **Running the Project:**
    *   **Via VS Code:** Use the "CMake: Run" command in the Command Palette (`Cmd+Shift+P`). This method ensures the correct working directory.
    *   **Via Terminal:** Open your terminal, navigate to the `build` directory within your project, and run the executable directly.
        ```bash
        cd "A* Visualizer/build"
        ./A_star
        ```
        *Note: Running the executable by directly clicking it in a file browser (e.g., Finder) may cause asset loading issues due to an incorrect current working directory. Always use VS Code's "CMake: Run" or the terminal method described above.*


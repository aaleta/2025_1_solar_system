# 2025 Computational Physics – 1 Solar System

This repository contains exercises and exams from the 2025 *Computational Physics* course of the Physics Degree at the University of Zaragoza. The problem statements are written in Spanish, but the code and comments are in English. For more details and examples, [click here](https://aaleta.github.io/teaching/).

---

## Contents
- 📄 **Problem statement** (in Spanish) 
- 💻 **Starter code** with automated tests  
- 🧪 **Short exams** that build upon the original problem (in Spanish)
- 📊 **Plot scripts** (Gnuplot) to visualize simulation results  

## Data

The position and velocity of the Solar System bodies included in the files `data/initial_conditions_X.txt` have been downloaded using NASA's Horizons system:

https://ssd.jpl.nasa.gov/horizons/app.html#/

In particular, the following options were used:
- Target Body: Sun, Mercury, Venus, Earth, Mars, Jupyter, Saturn, Uranus, Neptune, Pluto
- Coordinate Center: Solar System Barycenter (SSB)
- Date: 30-01-2025
- Reference plane: x-y axes of reference frame (equatorial or equatorial-aligned,
inertial)
- Output Units: au and days

Note that the units are AU (astronomical units) and days, so the gravitational constant must be appropriately adjusted to this unit system.

---

## How to Use
1. **Clone this repository**.

2. **Check the problem statement** (`docs/enunciado.pdf`) to understand the task.
The exercises are based on a simple simulation of the **brownian motion**.

3. **Open the starter code** and complete the missing functions.
The code is split across several files (algorithms.c, input_output.c, etc.), and tests are included to verify correctness.

4. **Run the tests** (instructions in the code template).
Make sure all tests pass before moving on.

5. **Optional**: try to do the short exams (`docs/examenA.pdf`,...), which require extending your code to new features.

6. **Visualize results**:
Use the Gnuplot scripts in the `plots/` folder to generate figures of the simulation.

## Compilation Notes

- ✅ **Windows**: ready to compile out of the box with Visual Studio Code using the provided .vscode configuration (you may need to update the compiler path).

- 🐧 **Linux / macOS**: you may need to make small changes in the .vscode configuration files besides updating the compiler path (e.g. change the executable name).

## Requirements

- A C compiler (e.g. gcc)

- Visual Studio Code (recommended)

- Gnuplot

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
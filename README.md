# 🌙 Lunar Ice Cave Explorer (LICE)

A two-part C project (built as a two-person team) from Dalhousie's Systems Analysis & Design course (Fall 2024). It simulates a rover searching multi-layer lunar ice caves for water.

1. **Task 6, Map Builder:** an interactive terminal editor for drawing cave maps cell by cell, across multiple layers, and saving them to a binary file.
2. **Task 7, LICER Explorer:** loads a saved map and lets an autonomous rover (the **LICER**) search for ice. It manages battery, radiation and its payload along the way.

Everything is drawn in the console with **VT100 escape sequences**, including cursor control, colors, line-drawing characters and an alternate screen.

```
 Task 6: Map Builder ──► saves map.dat ──► Task 7: LICER Explorer
 (draw caves, set cell      (binary file of       (load map, search
  properties, link layers)   fixed-size records)   for ice autonomously)
```

---

## 📋 Project Brief

The course framed this as a fictional **Canadian Space Agency** mission. Its requirements document asked a **two-person team** to write the control software (*LICES*) for a rover (*LICER*) that maps lunar south-pole caves and searches them for ice. The key rules were:

- **Caves** are divided into 10 m cells, each with an elevation, a **friction** factor (1–9, where 5 is ideal), a **radiation** level (Bq) and a floor type: **R**ock, **P**owder or ice (**W**). Caves can branch, loop, and have no ice at all.
- **Battery:** 150 kWh. Each cell costs a base 0.05 kWh. Powder adds 0.25 kWh, and friction adds `|friction − 5| / 5` kWh.
- **Radiation:** every becquerel absorbed drains 0.25 kWh, and the rover dies above **100 Bq** cumulative exposure.
- **Ritterbarium**, a fictional mineral, **recharges** the battery by 0.5, 2.5 or 5.0 kWh depending on its grade.
- **Bridge:** the rover can span one cell it can't enter. It first senses the cells beyond with its **Canadarm Jr.** arm, which costs 0.25 kWh, and opening the bridge costs 1 kWh.
- **Payloads:** two slots, for a **spare battery**, a second bridge or a decontamination unit.
- **Deliverable:** find a route to the ice, or report that none exists. Show a live bird's-eye view of the explored cave, record maps to a file, and test with your own maps, since no real maps exist.

The full brief also covers slopes and elevation costs, rescuing one rover with another, and decontamination. This implementation focuses on the map file, the rules about energy, radiation, ritterbarium, the bridge and the spare battery, and the ice search. It doesn't model elevation, rover rescue or decontamination.

---

## 🗺️ Task 6: Map Builder

Draw a cave map with the arrow keys. Every cell you visit is saved, with its own properties, to a binary file on disk.

- **Two modes:** *drawing mode* lays down cave passages with VT100 line-drawing characters, and *cursor mode* moves without drawing. A lookup table picks the right corner or junction character (`┌ ┐ └ ┘ ├ ┤ ┬ ┴ ┼`) from the previous and new directions.
- **Cell properties:** on any cell, open an alternate screen to set **friction** (1–9), **radiation** (becquerels), **ritterbarium** level, **ice percentage** and **soil type** (powdery, rocky or ice).
- **Multiple layers:** a map can have up to 100 layers. **Portals** link them, shown in red going up and green going down.
- **Scrolling:** the map is 100 × 100 cells per layer. Ctrl+arrow keys scroll the view when the map is larger than the window.
- **Editing:** delete cells. Deleted records go onto a free list and are reused.

### 💾 File format
The map is a **direct-access binary file** of fixed-size records, all built on one `union record` (a header or a cell):
- Record 0 is the file header and tracks the next available record and the **free list of deleted cells**.
- Records 1–100 are **per-layer headers**. Each points to the first cell of that layer.
- After that, the cells of each layer are chained together as a **linked list inside the file**, through `Next_record` indexes.

Because every record is the same size, any record can be reached with a single `fseek`, so the map never has to be loaded all at once.

---

## 🤖 Task 7: LICER Explorer

Loads a map file from Task 6 and runs the LICER on it until it finds ice, or until its battery or radiation exposure kills it.

- **Search:** a recursive depth-first search over neighboring cells. It marks the cells on the current path so it never loops, and backtracks out of dead ends.
- **Bridging gaps:** when there is no passable neighbor, the LICER uses its *Canadarm Jr.* to look two cells out, then lays its **bridge** across the gap. Both actions cost energy.
- **Battery:** every move costs energy. The cost goes up with the cell's friction, powdery soil and radiation, and **ritterbarium** deposits recharge the battery. Below the critical level, the LICER swaps in the **spare battery** from its payload, if it still has one.
- **Radiation:** exposure builds up from each cell. Above the limit, the mission fails.
- **Moving between layers:** the LICER takes portals to continue the search on other layers.
- **Live display:** the explored grid redraws as the rover moves. The speed per cell is set at startup (500 ms by default).
- **Outcome screen:** either *"Ice has been successfully found!"* with the latitude, longitude and layer, or a failure message for a dead battery or a radiation death.

### 🧪 Test maps
`Task7-LICER-Explorer/maps/` holds the maps used for testing, each built in Task 6:

| Map | What it tests |
|---|---|
| `Move_straight_and_find_water.dat` | Basic path to ice |
| `looptest.dat`, `testing_loop_no_water.dat` | Loops in the cave, and no ice reachable |
| `bridge.dat` | Crossing a gap with the bridge |
| `Bat_drain.dat` | Battery drain and the spare-battery swap |
| `Rad_test.dat` | Death from too much radiation |
| `explore_before_portal.dat`, `o_to_1_to0.dat` | Taking portals between layers and back |
| `Water_in_layer_1.dat`, `W_in1.dat`, `multilayer water in layer 2.dat` | Ice on a lower layer |

---

## 🔧 Build & Run

Both programs are **Windows console apps**. They use `windows.h` to turn on VT100 processing, plus `conio.h`.

1. Create an empty C project in Visual Studio for each folder and add that folder's `.c` and `.h` files
2. **Task 6:** run it, enter a new file name, then draw the map. Press **End** in cursor mode to save and exit.
3. **Task 7:** run it and drag a `.dat` map onto the window, or pass the map as an argument:
   ```
   LICER.exe "maps/bridge.dat"
   ```

---

## 🧠 What I Learned

- Designing a **binary file format** with fixed-size records, and implementing **linked lists and a free list on disk** instead of in memory
- **Recursive backtracking search** with resource limits (battery, radiation, a single-use bridge)
- Driving a terminal directly with **VT100 escape sequences**: cursor addressing, colors, line drawing and alternate screens
- Splitting a larger C program into modules (screen, map, layer, file, robot) with clear headers

---

*Kanav Tyagi · Computer Engineering, Dalhousie University*

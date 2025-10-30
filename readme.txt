==========================================
Traffic Collision Simulation on DTEK-V
==========================================

Authors:
---------
Sami El Essawi
Hamam Khalouf

Course:
--------
IS1500 – Computer Organization and Components
Royal Institute of Technology (KTH)

Project Description:
---------------------
This project implements a real-time traffic simulation on the DTEK-V RISC-V board.
The simulation visualizes a four-way junction with moving vehicles, traffic lights,
and collision detection. The goal is to demonstrate real-time embedded control,
timing synchronization, and performance optimization using the board’s hardware
modules (timer, GPIO, VGA, interrupts, and seven-segment display).

The program is modular and implemented in C, with a few assembly routines.
It runs entirely on the DTEK-V hardware without an operating system or standard libraries.


======================
Compilation & Execution
======================

Requirements:
-------------
- DTEK-V development environment (DE10-Lite board)
- RISC-V GCC toolchain (riscv32-unknown-elf-gcc)
- Make utility
- DTEK-V emulator or hardware board for execution

Steps:
------
1. Extract all files into a folder (e.g., `src/`).
2. Open a terminal in the project directory.
3. To compile the project, run:
      make
   This will produce the executable (`main.elf`) and binary (`main.bin`).

4. To clean build files, run:
      make clean

5. To run the program on the DTEK-V emulator:
      dtekv main.bin

6. To upload and run on the DTEK-V board:
   - Connect the DE10-Lite board via USB.
   - Use the DTEK-V uploader tool or Quartus JTAG programmer to load `main.bin`.

======================
Performance Measurement
======================

The performance measurement module (`perf.c`, `perf.h`) reads hardware counters via
RISC-V Control and Status Registers (CSRs).  
Each major function in the simulation is wrapped with:
   before_perf();
   ... code segment ...
   present_data(func_id);

The results are printed via UART and include:
- Cycles
- Instructions
- IPC (Instructions per Cycle)
- Cache stalls
- Data hazards
- ALU stalls

Two builds should be compared:
   - Unoptimized (-O0)
   - Optimized (-O3)

To switch optimization level:
   - Edit the `Makefile` and modify the compiler flags:
       CFLAGS = -O0
     or
       CFLAGS = -O3

======================
File Structure
======================
src/
 ├── main.c              (Main simulation logic)
 ├── world.c/h           (Map and light system)
 ├── vehicle.c/h         (Vehicle spawning and updates)
 ├── collision.c/h       (Collision detection)
 ├── vga.c/h             (Rendering)
 ├── overlay.c/h         (Grid and HUD overlay)
 ├── hud.c/h             (Heads-up display logic)
 ├── timer.c/h           (Timing and interrupt configuration)
 ├── gpio.c/h            (Input/output handling)
 ├── sevenseg.c/h        (7-segment display driver)
 ├── perf.c/h            (Performance counter interface)
 ├── platform.h          (Hardware addresses and macros)
 ├── Makefile            (Build instructions)
 └── COPYING             (License information)

======================
Authors' Notes
======================
- The simulation runs at approximately 25 ms per frame.
- Vehicles spawn from each direction and follow traffic-light logic.
- Collisions trigger a flashing overlay and update the 7-segment display.
- Performance data can be collected from UART output for analysis.

======================
Contact
======================
For questions or setup issues, contact:
  samiess@kth.se
  hamamk@kth.se

Game Arena Pro
Game Arena Pro is a C++ based interactive visualizer and educational tool designed to demonstrate core data structures and algorithms through graphical simulations. The project utilizes GLFW and OpenGL for rendering and follows a modular structure for easy expansion.

 **Features**
 Interactive Visualizer: Real-time graphical representation of various data structures and algorithmic processes.   
 
 **Data Structure Support:**
 Linked Lists: Visualization of node-based structures, including Doubly Linked Lists (DNode).   
Stacks & Queues: Demonstrations of basic operations like push, pop, and rear insertions.   
Deque: Practical examples of double-ended queue operations.

**Algorithmic Demonstrations:**

Merge Sort: Visual breakdown of the "split and merge" process for linked lists.   
Recursive Sorting: Simulations of sorting logic, such as recursive stack sorting.
 Custom GUI System: A built-in menu system for navigating between different educational modules (Parts 1 through 5).   
Lightweight Text Rendering: Uses the stb_easy_font library for efficient bitmap font display in a 3D API environment.
 
 **Technical Stack

 Language: C++   
 Graphics API: OpenGL / GLFW  
 Build System: Code::Blocks (Project files included: .cbp, .depend, .layout)   
 Utilities: * stb_image.h: For image loading and texture support.   stb_easy_font.h: For quad-based ASCII text rendering.   
 
 **Project Structure
 
 Main.cpp: Core application logic, GUI state management, and visualizer implementations.   
stb_easy_font.h / stb_image.h: Public domain header-only libraries for graphics utilities.   
GameArenaPro.exe: Compiled Windows executable for direct demonstration.   
heartandbrain.cbp: Project configuration for the Code::Blocks IDE

**How to Run**

Direct Execution: Run GameArenaPro.exe to launch the pre-compiled visualizer.   
From Source: * Open heartandbrain.cbp in Code::Blocks.   
Ensure you have the GLFW and OpenGL development libraries configured in your compiler settings.   
Build and run the project.

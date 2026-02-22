# Artifact Management System

A comprehensive system for managing archaeological artifacts and researchers with advanced data structures.

## Features

- **AVL Tree Implementation**: Fast artifact search by ID with balanced tree structure
- **Red-Black Tree Implementation**: Researcher management by name and capacity
- **Artifact Assignment**: Assign artifacts to researchers with capacity constraints
- **Dynamic Management**: Add, remove, query, and display statistics operations
- **Command-based Interface**: Process commands from input files

## Project Structure

```
├── main.cpp                 # Entry point, reads input file
├── Artifact.cpp/.h         # Artifact class (ID, rarity, value, etc.)
├── Researcher.cpp/.h       # Researcher class (name, capacity, assignments)
├── ArtifactManager.cpp/.h  # Command processor and system manager
├── AVLTree.cpp/.h          # AVL Tree implementation (artifact storage)
├── RedBlackTree.cpp/.h     # Red-Black Tree implementation (researcher storage)
├── README.md               # This file
└── sample_input.txt        # Sample input file
```

## Installation and Compilation

### Requirements
- G++ (MinGW) or compatible C++11 compiler

### Compilation

```bash
g++ -std=c++11 -Wall -Wextra -O2 -o main.exe *.cpp
```

## Usage

Run the program with an input file:

```bash
main.exe sample_input.txt
```

## Supported Commands

| Command | Description | Example |
|---------|-------------|---------|
| `ADD_ARTIFACT` | Add an artifact | `ADD_ARTIFACT 101 TabletA 7 300` |
| `REMOVE_ARTIFACT` | Remove an artifact | `REMOVE_ARTIFACT 101` |
| `HIRE_RESEARCHER` | Hire a researcher | `HIRE_RESEARCHER Alice 2` |
| `FIRE_RESEARCHER` | Fire a researcher | `FIRE_RESEARCHER Alice` |
| `REQUEST` | Assign artifact to researcher | `REQUEST Alice 101` |
| `RETURN` | Return artifact from researcher | `RETURN Alice 101` |
| `MATCH_RARITY` | Find artifacts by rarity level | `MATCH_RARITY 7` |
| `PRINT_UNASSIGNED` | List unassigned artifacts | `PRINT_UNASSIGNED` |
| `PRINT_STATS` | Display system statistics | `PRINT_STATS` |
| `CLEAR` | Reset the system | `CLEAR` |

## Sample Input File

```
# Add artifacts
ADD_ARTIFACT 101 TabletA 7 300
ADD_ARTIFACT 102 SteleB 4 120
ADD_ARTIFACT 103 ReliefC 9 500

# Hire researchers
HIRE_RESEARCHER Alice 2
HIRE_RESEARCHER Mehmet 1

# Requests
REQUEST Alice 101
REQUEST Mehmet 103

# Statistics
PRINT_STATS
```

## Implementation Details

### AVL Tree
- Maintains balance to prevent unbalanced BST issues
- Indexed by artifact ID
- Performs rotation operations for balance

### Red-Black Tree
- Relatively balanced binary search tree
- Indexed by researcher name
- Adheres to 5 red-black tree properties

### Artifact
- ID (unique key)
- Name
- Rarity Level (1-10)
- Research Value
- Assignment status

### Researcher
- Name
- Capacity (maximum assignable artifacts)
- Tracks current loaded artifacts

## License

This project is part of the BBM203 Data Structures course.

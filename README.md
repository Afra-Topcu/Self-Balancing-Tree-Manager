# Artifact Stewardship System - C++ Trees 🏛️🌳

A robust C++11 simulation developed for the H.U. Department of Artifact Management (H.U.D.A.M.). This system tracks historical artifacts, their rarities, and research values, while simultaneously managing the researchers assigned to study them. 

The core of this project is built entirely on custom **Self-Balancing Binary Search Trees**, explicitly avoiding C++ Standard Template Libraries (STL) to demonstrate a deep understanding of low-level data structure mechanics and dynamic memory allocation.

## 📝 Project Overview

This system coordinates two highly complex entities using two different advanced tree structures:
1.  **Artifacts (Managed by AVL Tree):** Each artifact has a unique ID, rarity level, and research value. The AVL Tree ensures strict $O(\log n)$ height balancing for rapid insertions, deletions, and ID-based lookups.
2.  **Researchers (Managed by Red-Black Tree):** Each researcher has a name, a maximum assignment capacity, and a dynamically resized array of assigned artifacts. The Red-Black Tree provides efficient $O(\log n)$ performance for managing researcher profiles, utilizing color-flipping and complex rotations to maintain balance.

### Core Mechanics:
- **Relational Assignment:** Researchers can `REQUEST` or `RETURN` artifacts. The system dynamically updates both the researcher's local array and the artifact's assignment status within the AVL tree.
- **Dynamic Valuation:** Artifacts automatically increase in research value based on their rarity each time they are requested.
- **Capacity Management:** Researchers have strict capacities. The system prevents over-assignment and handles `RETURN_ALL` cascades when a researcher is fired or cleared.

## 🚀 Technical Features

- **Custom AVL Tree:** Implements node height tracking, balance factor calculations, and Single/Double Left-Right Rotations.
- **Custom Red-Black Tree:** Implements Node Color management (Red/Black), parent/grandparent tracking, and complex Insert/Delete Fixup algorithms.
- **Strict Memory Safety:** Features deep copy constructors, overloaded assignment operators, and custom destructors to guarantee zero memory leaks during tree destruction and dynamic array resizing.
- **Command-Driven Engine:** Uses `ArtifactManager` to parse and execute text commands like `ADD_ARTIFACT`, `HIRE_RESEARCHER`, `MATCH_RARITY`, and `PRINT_STATS`.

## 🛠️ Installation & Usage

1. **Clone the repository:**

```bash
git clone [https://github.com/Afra-Topcu/Self-Balancing-Tree-Manager.git](https://github.com/Afra-Topcu/Self-Balancing-Tree-Manager.git)
```

2. **Compile the project:**
Navigate to the project directory and compile all `.cpp` files using a C++11 compatible compiler:

```bash
g++ -std=c++11 *.cpp -o artifact_manager
```

3. **Run the simulation:**
You can run the executable and feed it an input text file containing the commands:

```bash
./artifact_manager < input.txt > output.txt
```

## 📊 Example Output

A snippet demonstrating the `PRINT_STATS` command, utilizing Pre-Order traversal for the Red-Black Tree and Post-Order traversal for the AVL Tree:

```text
=== SYSTEM STATISTICS ===
Artifacts: 4
Researchers: 3
Average rarity: 6
Average load: 0
Researchers:
Mehmet 1 1
Alice 2 0
Zeynep 3 0
Artifacts:
101 TabletA 7 321 UNASSIGNED
104 MaskD 6 250 UNASSIGNED
103 ReliefC 9 509 Mehmet
102 SteleB 4 124 UNASSIGNED
```

---

*Developed as a Computer Engineering student at Hacettepe University.*
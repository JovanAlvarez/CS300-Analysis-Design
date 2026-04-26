# CS300-Analysis-Design
## Problem Statement
The goal of this project was to build a system capable of:
- Reading course data from a file
- Storing that data in an appropriate data structure
- Printing a full course list in **alphanumeric order**
- Searching for and displaying a specific course along with its prerequisites
This required balancing performance, data organization, and code maintainability.

## Approach and Data Structure Selection
Project One focused on evaluating three data structures:
- Vector
- Hash Table
- Binary Search Tree (BST)

Each structure was analyzed based on runtime complexity and practical usability.

- All approaches shared an **O(n²)** cost due to prerequisite validation
- The key difference came from **search efficiency** and **data ordering**

### Final Decision
The **Binary Search Tree** was selected for the final implementation because:
- It maintains sorted order naturally (in-order traversal)
- It supports efficient search operations
- It eliminates the need for repeated sorting

## Implementation Details (Project Two)

The final program is implemented in C++ and includes:

### Core Components
- `Course` struct for storing course data
- `Node` struct for BST implementation
- File parsing and validation system
- BST insertion and traversal logic

### Key Features
- Robust file parsing with error handling:
  - Blank line detection
  - Invalid format handling
  - Missing prerequisite validation
- Automatic uppercase normalization for consistency
- In-order traversal for sorted output
- Interactive menu-driven interface

### Program Flow
1. Load course data from file  
2. Store courses in BST  
3. Print full course list (sorted)  
4. Search for a specific course

## Reflection

### What was the problem you were solving in the projects for this course?
The primary problem was designing and implementing a system capable of efficiently storing, organizing, and retrieving course data. The system needed to read structured data from a file, maintain relationships between courses and their prerequisites, and allow users to both display a full course list in alphanumeric order and search for individual courses. This required not only building a working program, but also selecting an appropriate data structure that could handle both sorting and searching efficiently.

### How did you approach the problem? Consider why data structures are important to understand.
The approach began with analyzing multiple data structures like vector, hash table, and binary search tree, to determine how each would perform in terms of runtime and usability. Understanding data structures was critical because each one directly impacts how data is stored, accessed, and manipulated.

Vectors provided simplicity but required linear searches and manual sorting. Hash tables improved search performance but did not maintain order. The binary search tree offered a balance by supporting efficient searching while maintaining sorted order through in-order traversal. Based on this analysis, the binary search tree was selected as the most appropriate solution for the final implementation.

### How did you overcome any roadblocks you encountered while going through the activities or project?
One of the main roadblocks was handling file parsing and data validation. Ensuring that each line of input was properly formatted and that all prerequisites referenced valid courses required careful design. This was solved by implementing a two-step process: first loading all courses into memory, then validating prerequisites against the full dataset.

Another challenge was selecting the correct data structure. While multiple structures could solve the problem, not all met the requirements efficiently. Comparing runtime complexity and behavior helped guide the decision toward the binary search tree.

### How has your work on this project expanded your approach to designing software and developing programs?
This project shifted my approach from simply writing code that works to designing solutions with efficiency and scalability in mind. Instead of defaulting to the simplest implementation, I now consider how data structures influence performance and how design decisions affect future maintainability.

It also reinforced the importance of planning before implementation. Evaluating multiple approaches upfront led to a cleaner and more effective final solution.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
This project improved my ability to write structured and maintainable code by emphasizing modular design and separation of concerns. Functions were broken down into specific responsibilities, such as parsing input, managing data structures, and handling user interaction.

Implementing helper functions and validation checks made the code more robust and easier to debug. These practices contribute to code that is not only functional, but also easier to read, extend, and adapt for future use.

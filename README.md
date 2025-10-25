# 🧾 CS-300 Module Eight Journal  
**Author:** Allen Leonard  
**Date:** October 18, 2025  
**Course:** CS-300 – Data Structures and Algorithms  

---

## 🔍 Overview  

This portfolio submission highlights two key artifacts from my coursework that demonstrate my ability to design, analyze, and implement efficient data structures in C++. The projects focus on **file I/O**, **hash-based lookups**, **sorting**, and **algorithmic complexity analysis** applied to a real-world advising system.

---

## 🧩 Project One – Pseudocode & Runtime Analysis  

**Artifact:** `CS300_Project_One_Pseudocode_Runtime_Allen_Leonard_2025-10-18.docx`  

This document contains the final pseudocode, runtime chart, and comparative analysis for three data structures: **Vector**, **Hash Table**, and **Binary Search Tree**. It describes how each structure loads and retrieves course data and provides a Big-O breakdown for common operations like loading, sorting, and lookup.  

### Key Takeaways  
- **Vector:** Easy to implement and memory-efficient but slow for individual lookups (O(n)).  
- **Hash Table:** Offers O(1) average lookup—ideal for retrieving single courses and prerequisites.  
- **Binary Search Tree:** Provides natural ordering (A → Z) but degrades to O(n) if unbalanced.  
- **Recommendation:** Use a **Hash Table** for best average-case performance, sorting keys only when needed.  

This analysis improved my understanding of how **algorithmic complexity** directly affects performance and helped me reason about design trade-offs when implementing larger systems.

---

## 💻 Project Two – Advising Assistance Program  

**Artifact:** `ProjectTwo.cpp`  

This C++ console application implements an **advising system** that reads a CSV file of course information and supports:  

1. Loading course data into a **hash table**.  
2. Printing all courses in **alphanumeric (A→Z)** order.  
3. Printing a **specific course** and its **prerequisites**.  
4. Displaying clear prompts and handling invalid input.  

The program demonstrates modular design, good error handling, and correct data-structure usage.  

### Core Features  
- Uses **separate chaining** hash table for fast lookup.  
- Reads data from a CSV file into `Course` objects.  
- Validates that all prerequisite references exist.  
- Sorts output dynamically when printing courses.  
- Clean, commented, menu-driven interface.  

### Code Example (Excerpt)
```cpp
case 2:
    printAllCourses();
    break;
case 3:
    printCourseInfo();
    break;

---

## 💬 Reflection  

**What problem did you solve?**  
The main goal of this project was to make it easier for students or advisors to see what courses have prerequisites. Instead of having to check a list manually, my program loads everything from a CSV file and lets you search or print out all the courses instantly.  

**How did you approach it?**  
I started by laying out the pseudocode first to get the structure down, then I decided which data structure would work best. After comparing vectors, hash tables, and binary search trees, I went with a hash table because it gave the fastest lookups. I built and tested each part as I went, like loading the data, printing, and searching, to make sure everything worked cleanly.  

**What challenges did you face and how did you overcome them?**  
The biggest challenge was making sure all the course codes matched correctly and that missing prerequisites didn’t break anything. I fixed that by normalizing everything to uppercase and running a validation check after loading the file. I also had to handle bad inputs and file errors so the program didn’t crash.  

**How did this project change your approach to software design?**  
It made me realize how important it is to break a big problem down into smaller pieces. Using separate functions and a class structure made it way easier to stay organized and debug things later.  

**How has it shaped how you write code?**  
Now I focus more on writing clean, readable code that’s easy to update. I also think about efficiency a lot more — like how the structure I choose affects performance. This project really helped me balance speed and simplicity in how I build programs.  



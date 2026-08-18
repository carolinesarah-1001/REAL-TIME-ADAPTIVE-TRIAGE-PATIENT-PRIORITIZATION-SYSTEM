# REAL-TIME-ADAPTIVE-TRIAGE-PATIENT-PRIORITIZATION-SYSTEM
Project Overview

The Real-Time Adaptive Triage & Patient Prioritization System is a C-based mini project that simulates patient prioritization in an emergency department. It uses a Min-Heap Priority Queue to select patients based on triage urgency, age, and waiting time.

Features
Register new patients with unique IDs
Five triage categories:
Resuscitation
Emergency
Urgent
Less Urgent
Non-Urgent
Calculate dynamic patient priority scores
Give priority adjustment to pediatric and geriatric patients
Apply waiting-time ageing to reduce starvation
Treat the highest-priority patient
Display the current waiting list
Simulate time progression
Dynamically expand queue capacity
Automatic memory cleanup
Priority Calculation

The system calculates priority using:

Priority Score = Base Score − Age Bonus − Waiting-Time Penalty

Where:

Base Score = Triage Category × 10
Age Bonus = 2.5 for age below 5 or above 65
Waiting-Time Penalty = Waiting Time × 1.2
Lower score = Higher priority
Data Structure

The project implements a Priority Queue using a Min-Heap.

The Min-Heap ensures that the patient with the lowest priority score remains at the root and can be selected efficiently.

Complexity
Operation	Complexity
Insert Patient	O(log n)
Extract Patient	O(log n)
Find Next Patient	O(1)
Display Queue	O(n)
Update All Priorities	O(n)
Menu Options
1. Register New Patient
2. Treat Next Critical Patient
3. Display Triage Waiting List
4. Simulate Time Progression (Ageing Effect)
5. Exit System
Technologies Used
C Programming
Structures
Enumerations
Pointers
Dynamic Memory Allocation
Arrays
Priority Queue
Min-Heap
Standard C Library
Compilation

Using GCC:

gcc triage.c -o triage

Run the program:

./triage

On Windows:

triage.exe
Example

For an Emergency patient aged 70 who has waited for 5 ticks:

Base Score       = 2 × 10 = 20
Age Bonus        = 2.5
Waiting Penalty  = 5 × 1.2 = 6


Priority Score   = 20 - 2.5 - 6
                 = 11.50

A lower score indicates a higher treatment priority.

Project Modules

The project is divided into 15 modules covering:

System Initialization
Patient Registration
Triage Classification
Priority Calculation
Age-Based Priority Adjustment
Waiting-Time Ageing
Priority Queue Management
Heapify Up
Heapify Down
Patient Extraction
System Clock
Adaptive Priority Update
Waiting List Display
Dynamic Memory Management
Main Menu and Control Flow
Important Note

This project is intended for academic and educational purposes. The priority formula is a programming simulation and is not a medically validated triage protocol. It should not be used for real clinical decision-making.

Author

Student Name: CAROLINE SARAH I
Register Number: 21052526012
Department: INFORMATION TECHNOLOGY
Institution: DMI College of Engineering
Academic Year: 2026

License

This project is developed as an academic mini project and may be used for educational purposes.

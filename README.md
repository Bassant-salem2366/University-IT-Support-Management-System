
A C++ simulation of a centralized university IT support unit serving students and lecturers across departments, laboratories, offices, and other campus locations. Built for a **Data Structures and Algorithms** course using object-oriented design and suitable data structures.

## Overview
Users submit support tickets for IT issues including software installation and configuration, network settings, account access, hardware inspection, and laboratory equipment problems. The system centrally manages a limited pool of technicians with varying qualifications, assigning each ticket to an available, qualified technician according to deterministic priority rules and problem-specific service durations.

## Key Features
- **Deterministic Ticket Scheduling:** Prioritizes urgent incidents over lower-priority requests using consistent scheduling rules.
- **Skill-Based Assignment:** Matches tickets to available technicians qualified for the corresponding problem category.
- **Ticket Cancellation:** Supports cancelling tickets both while waiting in the queue and after assignment (before service completion).
- **Service Tracking & Duration:** Tracks technician availability and determines service duration from problem codes in the support-service configuration.
- **Statistics & File I/O:** Loads configuration/input data from files, tracks service metrics, and outputs statistics.
- **Execution Modes:** Runs in both **interactive** and **silent** modes.

## Tech Stack
- **Language:** C++
- **Design:** Object-Oriented Programming (OOP) & Data Structures

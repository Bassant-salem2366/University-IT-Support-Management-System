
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

## Build and Run

    g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o it_support
    ./it_support

Choose an input file and simulation mode:
- 1: Interactive Mode
- 2: Silent Mode

Both modes generate identical results in output.txt.

## Run Technician Management Tests

    g++ -std=c++17 -Wall -Wextra -Wpedantic -I. tests/test_phase2.cpp TechResourceManager.cpp ActiveTechQueue.cpp Locations.cpp ProblemConfig.cpp -o phase2_tests
    ./phase2_tests

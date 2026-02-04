---

# 🚂 Train Ticket Reservation System

A robust **Data Structures and Algorithms (DSA)** project designed to simulate a real-world ticketing environment. This system manages ticket bookings, cancellations, and history tracking using efficient node-based architectures.

---

## 🎨 Interface Preview

```text
            ╔════════════════════════════════════════════════════════════════════════════════════════╗
               ║                                                                                        ║
               ║                   TRAIN TICKET RESERVATION SYSTEM                                      ║
               ║                   -------------------------------                                      ║
               ║                      Advanced Ticket Management                                        ║
               ║                                                                                        ║
               ╚════════════════════════════════════════════════════════════════════════════════════════╝


                    ╔════════════════════════════════════════════════════════════════════╗
                    ║                                                                    ║░
                    ║                 WELCOME TO TRAIN TICKET SYSTEM                     ║░
                    ║                                                                    ║░
                    ║                                                                    ║░
                    ║                                                                    ║░
                    ║                   Secure & Efficient Ticket Booking                ║░
                    ║                                                                    ║░
                    ║              Book, Manage, and Cancel Train Tickets                ║░
                    ║                                                                    ║░
                    ║                  With Real-time Updates & History                  ║░
                    ║                                                                    ║░
                    ║                                                                    ║░
                    ║                                                                    ║░
                    ╚════════════════════════════════════════════════════════════════════╝░
                      ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░

```

---

## 🚀 Getting Started

### Prerequisites

To run this project, you need the **MinGW GNU Compiler Chain** (GCC/G++) installed on your Windows machine.

### Installation

1. **Clone the Repository:**
```bash
git clone https://github.com/SenjuroKanez/TrainTicketSystem.git

```


2. **Open in VS Code:**
* Launch VS Code.
* Go to `File > Open Folder...` and select the project directory.

    **OR**

```
cd TrainTicketSystem
.\main.exe
```


### Running the Project

* Ensure the `.vscode` folder (containing `tasks.json` and `launch.json`) is present in your root directory.
* Open `main.cpp` from the `test/` folder.
* Click the **Run** button (or press `F5`) to compile and launch the system.

---

## 🛠️ Project Architecture

This project utilizes several custom Data Structures to ensure speed and reliability:

* **Ticket Management:** Handled via `TicketManager` and `TicketNode`.
* **Queue System:** Manages waiting lists using `QueueNode`.
* **History Logs:** Tracks all past transactions via `HistoryNode`.
* **UI Helper:** `ConsoleHelper` manages the visual styling and terminal output.

### File Structure

```text
📂 Project Root
├── 📁 .vscode               # Build and Debug configurations
├── 📁 test                  # Source Code Directory
│   ├── main.cpp             # Entry point
│   ├── TicketManager.cpp/h  # Core Logic
│   ├── TrainTicketSystem.cpp/h
│   ├── ConsoleHelper.cpp/h  # UI Styling
│   └── ... (Nodes & Headers)
├── main.exe                 # Compiled Executable
└── Readme.md                # Project Documentation

```

---

## 📝 Features

* **Real-time Booking:** Instant ticket generation.
* **Advanced Management:** Easily cancel or modify existing tickets.
* **History Tracking:** A dedicated node-based system to view previous activity.
* **Responsive Console UI:** Clean boxes and formatted output for a better user experience.

---

### Developed by
@SenjuroKanez, @mhdMohsin
*Part of the DSA Project Series - 2026*

---
# Malware Simulation Engine (Malsim)

An educational Object-Oriented Programming (OOP) project built in C++ designed to safely simulate malware behaviors, infection campaigns, and forensic analysis. The project features a modular architecture, supporting both a command-line interface (CLI) and a web-based dashboard for monitoring simulated activities.

## Features

* **Modular Malware Core:** Simulates various threat types including Ransomware, Remote Access Trojans (RATs), Viruses, and Worms using OOP principles.
* **Campaign & Target Management:** Simulates attack campaigns against defined targets using configuration and CSV data files.
* **Forensic Analysis & Classification:** Includes engine components to analyze and classify simulated malware behavior.
* **Dual Interfaces:** Provides a standard console executable (`malsim.exe`) and a web-enabled executable (`malsim_web.exe`) with a dedicated frontend.

## Project Structure

The repository is organized into the following directory structure:

* `OOP_Project_Code/Makefile`: The compilation script for building the executables.
* `OOP_Project_Code/src/` & `OOP_Project_Code/include/`: Contains the C++ source (`.cpp`) and header (`.h`) files.
  * `core/`: Defines the simulated entities, including `Ransomware`, `RAT`, `Trojan`, `Virus`, `Worm`, `NetworkWorm`, `Payload`, and `EvasionModule`[cite: 3].
  * `engine/`: The logic controllers, including `CampaignManager`, `ForensicAnalyzer`, `MalwareClassifier`, and `ConfigParser`[cite: 3].
  * `cli/`: Contains the `DisplayManager` for handling console output[cite: 3].
  * `server/`: Contains `WebServerManager` and `httplib` to serve the local dashboard[cite: 3].
* `OOP_Project_Code/frontend/`: Web assets for the dashboard, including `index.html`, `css/styles.css`, and `js/app.js`[cite: 3].
* `OOP_Project_Code/data/`: Simulation configuration files, including `campaign_targets.csv`, `config.cfg`, and `victims.txt`[cite: 3].
* `OOP_Project_Code/build/`: The destination folder for compiled executables (`malsim.exe` and `malsim_web.exe`)[cite: 3].

## Installation & Compilation

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/yourusername/Malsim-OOP.git](https://github.com/yourusername/Malsim-OOP.git)
   cd Malsim-OOP/OOP_Project_Code

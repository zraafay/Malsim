# Malware Simulation Engine (Malsim)

An educational C++ OOP project that simulates malware behaviour, infection campaigns and forensic analysis, with a command-line interface and a web dashboard.

## Features

- **Malware hierarchy:** virus, worm, network worm, trojan, RAT and ransomware classes, with payload and evasion modules
- **Campaigns:** simulated targets loaded from CSV and configuration files
- **Analysis:** forensic analyser and malware classifier
- **Two interfaces:** console program and web dashboard

## Project structure

| Path | Contents |
|---|---|
| `src/`, `include/` | Source and headers: `core/`, `engine/`, `cli/`, `server/` |
| `frontend/` | Dashboard HTML, CSS and JavaScript |
| `data/` | Targets, victims and `config.cfg` |
| `build/` | Executables |

## Build and run

Requires `g++` with C++17 and `make`.

```bash
git clone https://github.com/zraafay/Malsim.git
cd Malsim

make run        # build and run the console version
make run-web    # build and run the web dashboard
```

The dashboard is at http://localhost:8080.

By default the server listens on `0.0.0.0`, so other devices on your network can reach it. To limit it to your own machine, set `server_host=127.0.0.1` in `data/config.cfg`.

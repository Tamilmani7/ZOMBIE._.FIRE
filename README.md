# 🧟 ZOMBIE FIRE

A native, high-performance C++ backend for a survivor-style FPS game. This project replaces traditional Node.js servers with a multi-threaded C++ engine using Winsock.

## 🚀 Key Features

- **Pure C++ Engine**: No Node.js or JavaScript runtime required on the server.
- **Multi-threaded Handling**: Concurrent request processing using `std::thread`.
- **Live Persistence**: Server-side data logging of level progress to `players_data.txt`.
- **Web Interface**: Modern, 3D survival game frontend using Three.js.

## 🛠️ How to Build & Run

### Prerequisites
- **MinGW-w64** (g++) or another C++ compiler.
- Windows OS (Uses Winsock2).

### Building
1. Open a terminal in the project directory.
2. Run the build script:
   ```bash
   build.bat
   ```

### Running
1. Execute the generated server:
   ```bash
   server.exe
   ```
2. Open your browser and navigate to `http://localhost:8080`.

## 📁 Project Structure
- `backend_cpp.cpp`: Main multi-threaded C++ server.
- `public/`: Frontend assets (HTML, CSS, Three.js logic).
- `build.bat`: Windows build automation script.
- `players_data.txt`: Generated log file for player progress.

## 🎮 Gameplay
- **WASD**: Move
- **SPACE**: Jump
- **LEFT CLICK**: Fire
- **RIGHT CLICK**: Scope (Selected weapons)
- **R**: Auto-reload after depletion

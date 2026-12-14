# 2D Game Engine / Silnik Gier 2D

## EN

### Overview

This repository contains a small 2D game engine and an interactive technical demo built with C++ and SFML. The demo presents the engine's drawing, shape, bitmap, transformation, filling, and sprite-animation capabilities. It was developed during the third year of studies at Kielce University of Technology. The application opens in a resizable window and provides six demo screens. Users can navigate between screens with the keyboard or the on-screen controls. The player demo supports WASD movement and sprite-sheet animation.

### Features

- Draw points, lines, rectangles, circles, ellipses, triangles, and other primitives.
- Compare SFML line drawing with a custom incremental DDA implementation.
- Draw and transform shape, point, and line-segment objects.
- Draw open and closed polylines, convex polygons, and filled concave polygons.
- Demonstrate flood fill and border fill algorithms.
- Create, save, load, copy, and display bitmaps.
- Control an animated sprite-sheet character with WASD.
- Navigate six demo screens using the left/right arrow keys, the navigation triangles, or the screen-selection circles.
- Resize the application window; the rendered content scales to fill it.

### Screenshots

![Demo screen 1](screenshots/demo_screen_1.png)<br/>
![Demo screen 2](screenshots/demo_screen_2.png)<br/>
![Demo screen 3](screenshots/demo_screen_3.png)<br/>
![Demo screen 4](screenshots/demo_screen_4.png)<br/>
![Demo screen 5](screenshots/demo_screen_5.png)<br/>
![Demo screen 6](screenshots/demo_screen_6.png)

### Technologies

- C++
- SFML 2.6.2
- CMake
- NSIS

### How to Run

1. Make sure CMake and a compatible MinGW/GCC toolchain are installed.
2. Configure the project with CMake.
3. Build the `2DGameEngine` target.
4. Run the executable from the build directory.

Example (Windows, PowerShell):
```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\2DGameEngineDemo.exe
```

### Project Structure
```
.
├── assets/                   # application icons and sprite sheets
├── build/                    # CMake build output
├── dlls/                     # runtime DLLs
├── docs/                     # documentation
├── external/                 # dependencies (SFML)
├── include/                  # class headers
├── screenshots/              # screenshots
├── src/                      # implementations
├── CMakeLists.txt            # CMake configuration
├── Installer.nsi             # NSIS installer script
├── README.md                 # this file
├── readme.txt                # readme bundled after install
└── resources.rc              # Windows resources
```

## PL

### Opis

Repozytorium zawiera prosty silnik gier 2D oraz interaktywne demo techniczne, przygotowane w C++ z wykorzystaniem biblioteki SFML. Demo prezentuje możliwości rysowania, obsługi kształtów i bitmap, transformacji geometrycznych, wypełniania obszarów oraz animacji sprite'ów. Projekt został zrealizowany na trzecim roku studiów na Politechnice Świętokrzyskiej. Aplikacja uruchamia się w oknie, którego rozmiar można zmieniać, i udostępnia sześć ekranów demonstracyjnych. Między ekranami można przełączać się klawiaturą lub przyciskami nawigacyjnymi. Na ekranie gracza postacią steruje się za pomocą klawiszy WASD; jej animacja korzysta z arkusza sprite'ów.

### Funkcjonalności

- Rysowanie punktów, linii, prostokątów, okręgów, elips, trójkątów i innych prymitywów.
- Porównanie rysowania linii przez SFML z własną implementacją przyrostowego algorytmu DDA.
- Rysowanie i transformowanie obiektów kształtów, punktów oraz odcinków.
- Rysowanie łamanych otwartych i zamkniętych, wielokątów wypukłych oraz wypełnianie wielokątów wklęsłych.
- Demonstracja algorytmów flood fill i border fill.
- Tworzenie, zapisywanie, wczytywanie, kopiowanie i wyświetlanie bitmap.
- Sterowanie animowaną postacią ze sprite sheetu za pomocą klawiszy WASD.
- Przełączanie sześciu ekranów dema strzałkami lewo/prawo, trójkątami nawigacyjnymi lub kółkami wyboru ekranu.
- Zmiana rozmiaru okna; renderowana zawartość skaluje się i wypełnia okno.

### Screeny

![Ekran 1 dema](screenshots/demo_screen_1.png)<br/>
![Ekran 2 dema](screenshots/demo_screen_2.png)<br/>
![Ekran 3 dema](screenshots/demo_screen_3.png)<br/>
![Ekran 4 dema](screenshots/demo_screen_4.png)<br/>
![Ekran 5 dema](screenshots/demo_screen_5.png)<br/>
![Ekran 6 dema](screenshots/demo_screen_6.png)

### Technologie

- C++
- SFML 2.6.2
- CMake
- NSIS

### Uruchomienie

1. Upewnij się, że masz zainstalowane CMake oraz kompatybilny kompilator MinGW/GCC.
2. Skonfiguruj projekt za pomocą CMake.
3. Zbuduj cel `2DGameEngine`.
4. Uruchom plik wykonywalny z katalogu `build`.

Przykład (Windows, PowerShell):
```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\2DGameEngineDemo.exe
```

### Struktura projektu
```
.
├── assets/                   # ikony aplikacji i arkusze sprite'ów
├── build/                    # katalog generowany przez CMake
├── dlls/                     # biblioteki DLL
├── docs/                     # dokumentacja
├── external/                 # zaleznosci (SFML)
├── include/                  # naglowki klas i struktur
├── screenshots/              # zrzuty ekranu
├── src/                      # implementacje
├── CMakeLists.txt            # konfiguracja CMake
├── Installer.nsi             # skrypt instalatora NSIS
├── README.md                 # ten plik
├── readme.txt                # readme dolaczane po instalacji
└── resources.rc              # zasoby Windows
```

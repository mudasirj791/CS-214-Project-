# CS-214-Project-
A console application in modern C++ (C++17) where every operational problem is solved with a
purpose-built, hand-written data structure - no `std::vector`, `std::map`, `std::queue` etc. in the core.

## Build & run
```bash
make            # builds ./routepulse
./routepulse    # uses ./data   (or: ./routepulse path/to/data)
make test       # 74 automated checks across all data structures + full workflow
make demo       # replays tests/demo_input.txt (full scripted session)
```
Without make: `g++ -std=c++17 -O2 -o routepulse src/main.cpp`

## Demo accounts (created on first run)
| Role | ID | Password |
|---|---|---|
| Admin | A001 | admin123 |
| Driver | D001 / D002 / D003 | driver123 |
| Passenger | P001 / P002 | pass123 |



# SMARTTRANSIT - Bus Tracking & Management (C++ console)

Depot application: office staff enter the day's plan (which bus runs which route, on which date, at what time).
The depot manager tracks buses and gets an alert when 2+ buses on the same route are very close.

## Run (Windows / Linux / Mac, needs g++)
    g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bin/smarttransit
    bin/smarttransit            (Windows: bin\smarttransit.exe)
Run from the project folder so `data/` is found.

## Demo (date 25-11-2026)
Manager -> 6 (set date 25-11-2026, time 08:40) -> 2 (live status) -> alert B101 & B105 on R05.
Manager -> 1 -> B101 -> route, driver, conductor, stop, position.

## Files
- Bus / Route / Schedule / Alert : data classes
- TransitSystem : all logic (validation, position calculation, proximity alerts)
- FileStore : save/load .txt files in data/
- ConsoleUI : menus (Staff / Manager)

## Core logic
position% = (now - departure) / 60 min * 100        (bus is Active only during its 60-min trip)
alert if: same route AND both Active AND |posA - posB| < 10%

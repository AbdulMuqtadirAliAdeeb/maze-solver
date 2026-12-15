# Maze-Solving Robot

This is a 2026 rebuild of an older project of mine. I haven't tested this version on hardware yet.

Arduino Uno, 3 IR sensors, L298N motor driver, 2 DC motors. The robot follows the left-hand wall, which works when the maze walls all connect to the outer edge. It doesn't detect the exit, so switch it off when it gets there.

Pin numbers are at the top of the sketch. Adjust `TURN_MS` until a turn is 90 degrees.

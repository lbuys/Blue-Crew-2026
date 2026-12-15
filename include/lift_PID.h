#pragma once

// Call once in initialize(). Starts the lift PID task and zeroes the encoder,
// so the lift must be resting at the bottom when the program starts.
void lift_init();

// Send the lift to a preset height. 0 = bottom, 1 = first preset, 2 = second...
// Non-blocking by default (the PID task does the work in the background).
// Pass wait = true to block until the lift arrives (or times out / faults).
void lift_height(int preset, bool wait = false);
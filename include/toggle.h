#pragma once

#include "auto.h" // Alliance enum (BLUE / RED) and SelectedAlliance

// Call once in initialize(). Starts the toggle task and turns the sensor LEDs on.
void toggle_task_init();

// Which color the toggle should show. Defaults to SelectedAlliance from your
// auton selector; call this to override it (e.g. toggle_set_target(RED)).
void toggle_set_target(Alliance alliance);
void toggle_use_selected_alliance();

// Pause or resume the task (it starts enabled). Disable it when you don't want
// the toggle moving, e.g. during driver control.
void toggle_enable(bool enabled);

// True once a sensor sees the target color on the toggle.
bool toggle_is_correct();
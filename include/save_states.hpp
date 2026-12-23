#ifndef __R2_SAVE_STATES_HPP__
#define __R2_SAVE_STATES_HPP__

namespace recomp::config { class Config; }

namespace r2::save_states {
    // Adds Save States, Save State Notifications and the three combo styles to the Graphics tab (Original: nothing).
    void add_graphics_options(recomp::config::Config& graphics);
    // Registers the runtime's safe point callback (the states are taken and loaded at its moments).
    void init();

    // The Save States option's value (src/game/config.cpp, Graphics). Off, the keys do nothing.
    void set_enabled(bool enabled);

    // How an action's controller combo (both of its binding slots) is pressed: 0 save, 1 load, 2 next slot; style 0 at
    // the same time, 1 the first button held and then the second pressed (the Graphics tab's combo options).
    void set_combo_style(int action, int style);

    // Reads the hotkeys' bindings (Controls tab) and the combo styles, once a frame from the main thread (src/main/main.cpp, update_gfx).
    void poll();

    // The next slot, 1 to 9 and round.
    void next_slot();

    // Waits (a few seconds at most) for the states being written, at exit.
    void wait_for_writes();
}

#endif

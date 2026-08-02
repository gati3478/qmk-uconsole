#pragma once

#include_next <config.h>

#define BACKLIGHT_LEVELS 2

// ── Keyboard-backlight idle step-down (Gati, 30-07-2026) ──────────────────
// Measured on this device, panel off, on battery:
//   level 2 (bright, 100% duty)  +0.480 W   <- 2nd largest power lever here
//   level 1 (dim,     25% duty)  +0.087 W
//   level 0 (off)                  —
// So stepping bright -> dim recovers 82% of the saving and still leaves keys
// readable in the dark, which is the entire point of a backlight. Going all
// the way to 0 buys only another 0.087 W and costs the feature.
//
// This has to live in firmware: the host has NO handle on this light (no sysfs
// node anywhere — it is on this MCU), and QMK's suspend_power_down_user() can
// never fire because the uConsole's kernel is built without CONFIG_SUSPEND.
// An idle timer on the keyboard's own MCU needs nothing from Linux.
#define BL_IDLE_MS 90000  // 1.5 min of no keypress -> step down to level 1

// ── One-shot Shift ───────────────────────────────────────────────────────
// The device is held in two hands, so chording Shift+letter is awkward; tap
// Shift, release, then the letter, and it comes out capitalised. OSM() still
// behaves as an ordinary modifier when HELD, so this is a strict superset of
// KC_LSFT — nothing is lost. Left Shift only; right Shift stays plain, so a
// conventional hold-to-shift is always available.
#define ONESHOT_TIMEOUT 3000  // ms before a lone tap lapses, so a stray tap
                              // never leaves Shift silently armed

// Halve QMK keyboard mousekey speed (default MOVE_DELTA is 8)
#define MOUSEKEY_MOVE_DELTA 8
#define MOUSEKEY_MAX_SPEED 2
#define MOUSEKEY_TIME_TO_MAX 40


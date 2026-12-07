// #define RELAY_ON  LOW
// #define RELAY_OFF HIGH

#define RELAY_ON  HIGH
#define RELAY_OFF LOW

// =========================
// Relay 1 - Nut nguon PC (momentary press)
// =========================
// Thoi gian giu mac dinh de BAT may (~500-800ms la du).
// Muon EP TAT may (hard shutdown) thuong phai giu 4-5 giay,
// co the tuy chinh qua tham so ?ms= khi goi /relay1/press.
#define RELAY1_DEFAULT_HOLD_MS 500

// =========================
// PC power-status thresholds
// =========================
// val > 1000        -> PC is ON
// 0 < val <= 1000    -> PC is OFF (but still has standby power / plugged in)
// val == 0           -> PC is unplugged (no power at all)
#define PC_STATUS_ON_THRESHOLD 1000
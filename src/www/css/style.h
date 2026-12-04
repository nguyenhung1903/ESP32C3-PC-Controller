#pragma once

const char STYLE_CSS[] PROGMEM = R"rawliteral(
:root {
    --bg:            #10131a;
    --bg-grid:       #161a23;
    --panel:         #1a1f29;
    --panel-border:  #262d3a;
    --panel-border-hi: #333c4d;

    --text:          #e7eaf0;
    --text-dim:      #8891a3;
    --text-faint:    #5b6478;

    --accent-cyan:   #4fd1e8;
    --accent-cyan-dim: #1d4a54;

    --good:          #34d399;
    --good-dim:      #123526;

    --bad:           #f76b6b;
    --bad-dim:       #3a1a1a;

    --warn:          #f5b041;
    --warn-dim:      #3a2c10;

    --neutral:       #7c8697;
    --neutral-dim:   #262b35;

    --radius:        14px;
    --font-display:  'Space Grotesk', 'Segoe UI', sans-serif;
    --font-mono:     'JetBrains Mono', 'Consolas', monospace;
}

* {
    box-sizing: border-box;
}

html, body {
    height: 100%;
}

body {
    margin: 0;
    padding: 36px 18px 60px;

    font-family: var(--font-display);

    background:
        radial-gradient(circle at 15% -10%, #1b2130 0%, transparent 45%),
        radial-gradient(circle at 100% 0%, #17202a 0%, transparent 40%),
        var(--bg);
    background-attachment: fixed;

    color: var(--text);
    -webkit-font-smoothing: antialiased;
}

.container {
    width: 100%;
    max-width: 460px;
    margin: auto;
}

/* =========================
    Header
    ========================= */

.masthead {
    display: flex;
    align-items: center;
    gap: 14px;
    margin-bottom: 28px;
    padding: 0 4px;
}

.masthead-mark {
    width: 44px;
    height: 44px;
    flex: none;
    border-radius: 10px;
    background: linear-gradient(160deg, #212938, #171b24);
    border: 1px solid var(--panel-border-hi);
    display: flex;
    align-items: center;
    justify-content: center;
}

.masthead-mark svg {
    width: 22px;
    height: 22px;
}

.masthead-text h1 {
    margin: 0;
    font-size: 19px;
    font-weight: 700;
    letter-spacing: 0.01em;
}

.masthead-text p {
    margin: 3px 0 0;
    font-family: var(--font-mono);
    font-size: 11.5px;
    letter-spacing: 0.06em;
    text-transform: uppercase;
    color: var(--text-faint);
}

/* =========================
    Panels (shared card shell)
    ========================= */

.panel {
    background: var(--panel);
    border: 1px solid var(--panel-border);
    border-radius: var(--radius);
    padding: 20px 20px 22px;
    margin-bottom: 16px;
    position: relative;
    box-shadow:
        0 1px 0 rgba(255,255,255,0.02) inset,
        0 12px 24px -14px rgba(0,0,0,0.6);
}

.panel-label {
    font-family: var(--font-mono);
    font-size: 11px;
    font-weight: 600;
    letter-spacing: 0.12em;
    text-transform: uppercase;
    color: var(--text-faint);
    margin: 0 0 16px;
    display: flex;
    align-items: center;
    gap: 8px;
}

.panel-label::after {
    content: "";
    flex: 1;
    height: 1px;
    background: var(--panel-border);
}

/* =========================
    Connection rows
    ========================= */

.row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 9px 0;
}

.row + .row {
    border-top: 1px solid var(--panel-border);
}

.row-label {
    font-size: 13.5px;
    color: var(--text-dim);
}

.row-value {
    font-family: var(--font-mono);
    font-size: 13.5px;
    font-weight: 500;
}

/* LED-style status pill, shared by connection + relay statuses */
.led {
    display: inline-flex;
    align-items: center;
    gap: 7px;
    font-family: var(--font-mono);
    font-weight: 600;
    font-size: 12.5px;
    letter-spacing: 0.02em;
    padding: 4px 10px 4px 8px;
    border-radius: 999px;
    border: 1px solid transparent;
}

.led::before {
    content: "";
    width: 7px;
    height: 7px;
    border-radius: 50%;
    background: currentColor;
    box-shadow: 0 0 0 3px currentColor;
    opacity: 0.9;
}

.status-on {
    color: var(--good);
    background: var(--good-dim);
    border-color: rgba(52, 211, 153, 0.25);
}
.status-on::before {
    box-shadow: 0 0 0 3px rgba(52, 211, 153, 0.18), 0 0 10px 1px rgba(52, 211, 153, 0.55);
    animation: pulse 1.8s ease-in-out infinite;
}

.status-off {
    color: var(--bad);
    background: var(--bad-dim);
    border-color: rgba(247, 107, 107, 0.22);
}
.status-off::before {
    box-shadow: 0 0 0 3px rgba(247, 107, 107, 0.16);
}

.status-unplugged {
    color: var(--neutral);
    background: var(--neutral-dim);
    border-color: rgba(124, 134, 151, 0.25);
}
.status-unplugged::before {
    box-shadow: 0 0 0 3px rgba(124, 134, 151, 0.18);
}

.status-pressing {
    color: var(--warn);
    background: var(--warn-dim);
    border-color: rgba(245, 176, 65, 0.28);
}
.status-pressing::before {
    animation: pulse 0.7s ease-in-out infinite;
    box-shadow: 0 0 0 3px rgba(245, 176, 65, 0.22), 0 0 10px 1px rgba(245, 176, 65, 0.6);
}

@keyframes pulse {
    0%, 100% { opacity: 0.9; }
    50%      { opacity: 0.35; }
}

/* =========================
    Relay panels
    ========================= */

.relay-head {
    display: flex;
    align-items: center;
    justify-content: space-between;
    margin-bottom: 4px;
}

.relay-name {
    font-size: 15.5px;
    font-weight: 600;
}

.relay-sub {
    margin: 3px 0 0;
    font-size: 12px;
    color: var(--text-faint);
}

/* =========================
    Buttons
    ========================= */

.toggle-button {
    border: 1px solid transparent;
    padding: 12px 18px;
    border-radius: 10px;
    font-family: var(--font-display);
    font-size: 13.5px;
    font-weight: 600;
    letter-spacing: 0.01em;
    cursor: pointer;
    transition: transform 0.12s ease, opacity 0.12s ease, filter 0.12s ease;
}

.toggle-button:active {
    transform: scale(0.97);
}

.toggle-button:hover {
    filter: brightness(1.08);
}

.toggle-button:disabled {
    opacity: 0.45;
    cursor: not-allowed;
    transform: none;
    filter: none;
}

.button-on {
    background: var(--bad-dim);
    color: var(--bad);
    border-color: rgba(247, 107, 107, 0.35);
}

.button-off {
    background: var(--good-dim);
    color: var(--good);
    border-color: rgba(52, 211, 153, 0.35);
}

.button-press {
    background: var(--accent-cyan-dim);
    color: var(--accent-cyan);
    border-color: rgba(79, 209, 232, 0.4);
}

.button-hold {
    background: transparent;
    color: var(--text-dim);
    border-color: var(--panel-border-hi);
}

.relay1-actions {
    display: flex;
    gap: 10px;
    width: 100%;
    margin-top: 16px;
}

.relay1-actions .toggle-button {
    flex: 1;
}

.relay2-row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 14px;
}

/* =========================
    Footer
    ========================= */

.footer-note {
    text-align: center;
    font-family: var(--font-mono);
    font-size: 10.5px;
    letter-spacing: 0.05em;
    color: var(--text-faint);
    margin-top: 22px;
}

@media (prefers-reduced-motion: reduce) {
    .status-on::before,
    .status-pressing::before {
        animation: none;
    }
}
)rawliteral";
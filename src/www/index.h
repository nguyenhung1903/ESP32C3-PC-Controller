#pragma once

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">


<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">


<meta name="theme-color" content="#0b1220">
<meta name="description" content="ESP32-C3 PC Power Control Panel">

<title>PC Power Panel</title>

<!-- Fonts -->
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>

<link
        href="https://fonts.googleapis.com/css2?family=JetBrains+Mono:wght@400;500;600;700&family=Space+Grotesk:wght@500;600;700&display=swap"
        rel="stylesheet"
    >

<!-- Stylesheet -->
<link rel="stylesheet" href="./css/style.css">

</head>


<body>


<div class="container">


<!-- Header -->
<header class="masthead">

<div class="masthead-mark">
<svg
                viewBox="0 0 24 24"
                fill="none"
                xmlns="http://www.w3.org/2000/svg"
            >
<path
                    d="M12 2v8"
                    stroke="#4fd1e8"
                    stroke-width="1.8"
                    stroke-linecap="round"
                />

<path
                    d="M6.5 6.5a7.5 7.5 0 1 0 11 0"
                    stroke="#4fd1e8"
                    stroke-width="1.8"
                    stroke-linecap="round"
                />
</svg>
</div>

<div class="masthead-text">
<h1>PC Power Panel</h1>
<p>ESP32-C3 · Remote Control</p>
</div>

</header>

<!-- Connection Information -->
<section class="panel">

<p class="panel-label">Connection</p>

<div class="row">
<span class="row-label">Wi-Fi</span>

<span id="wifi-status" class="led status-off">
Disconnected
</span>
</div>

<div class="row">
<span class="row-label">IP address</span>

<span id="ip-address" class="row-value">
--
</span>
</div>

<div class="row">
<span class="row-label">PC status</span>

<span id="pc-status" class="led status-off">
Unknown
</span>
</div>

</section>

<!-- Relay 1 - PC Power Button -->
<section class="panel">

<p class="panel-label">Power Button</p>

<div class="relay-head">

<div>
<div class="relay-name">
PC power button
</div>

<p class="relay-sub">
Momentary press · relay 1
</p>
</div>

<span id="relay1-status" class="led status-off">
Ready
</span>

</div>

<div class="relay1-actions">

<button
                id="relay1-press-button"
                class="toggle-button button-press"
                type="button"
            >
Turn on PC
</button>

<button
                id="relay1-hold-button"
                class="toggle-button button-hold"
                type="button"
            >
Force shutdown (5s)
</button>

</div>

</section>

<!-- Relay 2 - Fan LED -->
<section class="panel">

<p class="panel-label">Fan LED</p>

<div class="relay2-row">

<div>
<div class="relay-name">
Relay 2 (Fan LED)
</div>

<p class="relay-sub">
Status:

<span id="relay2-status" class="status-off">
OFF
</span>
</p>
</div>

<button
                id="relay2-button"
                class="toggle-button button-off"
                type="button"
            >
TURN ON
</button>

</div>

</section>

<!-- Footer -->
<footer class="footer-note">
ESP32-C3 · local network only
</footer>

</div>


<!-- JavaScript -->


<script src="./js/app.js" defer></script>


</body>
</html>
)rawliteral";
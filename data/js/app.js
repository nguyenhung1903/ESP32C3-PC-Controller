
// =========================
// PC status - realtime polling
// =========================
const PC_STATUS_POLL_MS = 2000; // 2 giay/lan

async function refreshPCStatus() {

    const status =
        document.getElementById("pc-status");

    if (!status) return;

    try {

        const response = await fetch("/pcstatus");

        if (!response.ok) {
            throw new Error("HTTP error");
        }

        const data = await response.json();

        status.textContent = data.status;

        if (data.status === "ON") {
            status.className = "led status-on";
        }
        else if (data.status === "Unplugged") {
            status.className = "led status-unplugged";
        }
        else {
            status.className = "led status-off";
        }

    }

    catch (error) {

        console.error(
            "Failed to fetch PC status:",
            error
        );

        status.textContent = "Unknown";
        status.className = "led status-off";
    }
}

// Poll ngay khi trang load, sau do lap lai dinh ky
refreshPCStatus();
setInterval(refreshPCStatus, PC_STATUS_POLL_MS);


// =========================
// Relay 1 - Momentary press (nut nguon PC)
// =========================
async function pressRelay1(forceShutdown) {

    const pressButton =
        document.getElementById("relay1-press-button");

    const holdButton =
        document.getElementById("relay1-hold-button");

    const status =
        document.getElementById("relay1-status");


    // Prevent double click while pressing
    pressButton.disabled = true;
    holdButton.disabled = true;


    try {

        const url = forceShutdown
            ? "/relay1/press?ms=5000"
            : "/relay1/press";

        const response = await fetch(url);

        if (!response.ok) {
            throw new Error("HTTP error");
        }

        const data = await response.json();

        status.textContent = "Pressing";
        status.className = "led status-pressing";

        // Tu dong tro ve "Ready" sau khi ESP32 tha nut
        setTimeout(() => {

            status.textContent = "Ready";
            status.className = "led status-off";

            pressButton.disabled = false;
            holdButton.disabled = false;

        }, data.hold_ms + 200);

    }

    catch (error) {

        console.error(
            "Failed to press relay1:",
            error
        );

        alert(
            "Failed to communicate with ESP32"
        );

        status.textContent = "Ready";
        status.className = "led status-off";

        pressButton.disabled = false;
        holdButton.disabled = false;
    }
}


// =========================
// Relay 2 - Toggle (quat)
// =========================
async function toggleRelay(relay) {

    const button =
        document.getElementById(
            "relay" + relay + "-button"
        );

    const status =
        document.getElementById(
            "relay" + relay + "-status"
        );


    // Prevent double click
    button.disabled = true;


    try {

        const response = await fetch(
            "/relay" + relay + "/toggle"
        );


        if (!response.ok) {
            throw new Error("HTTP error");
        }


        const data = await response.json();


        // =========================
        // Update status
        // =========================

        if (data.state === true) {

            status.textContent = "ON";

            status.className = "led status-on";

            button.textContent = "TURN OFF";

            button.className =
                "toggle-button button-on";

        }

        else {

            status.textContent = "OFF";

            status.className = "led status-off";

            button.textContent = "TURN ON";

            button.className =
                "toggle-button button-off";

        }

    }

    catch (error) {

        console.error(
            "Failed to toggle relay:",
            error
        );

        alert(
            "Failed to communicate with ESP32"
        );

    }


    button.disabled = false;
}
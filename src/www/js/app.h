#pragma once

const char APP_JS[] PROGMEM = R"rawliteral(

const API_BASE = "/api/v1";

const REFRESH_INTERVAL = 2000;

const elements = {
    wifiStatus: document.getElementById("wifi-status"),
    ipAddress: document.getElementById("ip-address"),

    pcStatus: document.getElementById("pc-status"),

    relay1Status: document.getElementById("relay1-status"),
    relay2Status: document.getElementById("relay2-status"),

    relay1PressButton: document.getElementById("relay1-press-button"),
    relay1HoldButton: document.getElementById("relay1-hold-button"),
    relay2Button: document.getElementById("relay2-button")
};

async function apiRequest(endpoint, options = {}) {
    const response = await fetch(`${API_BASE}${endpoint}`, {
        headers: {
            "Content-Type": "application/json",
            ...options.headers
        },
        ...options
    });

    const result = await response.json().catch(() => ({}));

    if (!response.ok || result.success === false) {
        throw new Error(result.message || `HTTP error: ${response.status}`);
    }

    return result;
}


function setStatus(element, text, className) {
    if (!element) return;

    element.textContent = text;
    element.className = `status ${className}`;
}

function setButtonLoading(button, loading, text) {
    if (!button) return;

    if (loading) {
        button.dataset.originalText = button.textContent;
        button.disabled = true;
        button.textContent = "Processing...";
    } else {
        button.disabled = false;

        if (text) {
            button.textContent = text;
        } else if (button.dataset.originalText) {
            button.textContent = button.dataset.originalText;
        }
    }
}

function renderWiFi(wifi) {
    if (!wifi) return;

    if (elements.wifiStatus) {
        elements.wifiStatus.textContent =
            wifi.connected ? "Connected" : "Disconnected";
    }

    if (elements.ipAddress) {
        elements.ipAddress.textContent =
            wifi.ip || "Unavailable";
    }
}

function renderPC(pc) {
    if (!pc) return;

    const status = String(pc.status || "UNKNOWN").toUpperCase();

    const statusClasses = {
        ON: "status-on",
        OFF: "status-off",
        UNPLUGGED: "status-unplugged"
    };

    
    if (status === "ON") {
        elements.relay1PressButton.disabled = true;
        elements.relay1PressButton.textContent = "PC is on";
    } else {
        elements.relay1PressButton.disabled = false;
        elements.relay1PressButton.textContent = "Turn on PC";
    }

    setStatus(
        elements.pcStatus,
        status,
        statusClasses[status] || "status-error"
    );

}

function renderRelay1(relay) {
    if (!relay) return;

    const pressed = Boolean(relay.held);

    setStatus(
        elements.relay1Status,
        pressed ? "PRESSED" : "IDLE",
        pressed ? "status-pressing" : "status-off"
    );
}

function renderRelay2(relay) {
    if (!relay) return;

    const isOn = Boolean(relay.state === true || relay.state === "ON");

    setStatus(
        elements.relay2Status,
        isOn ? "ON" : "OFF",
        isOn ? "status-on" : "status-off"
    );

    if (elements.relay2Button) {
        elements.relay2Button.textContent =
            isOn ? "TURN OFF" : "TURN ON";

        elements.relay2Button.classList.toggle("button-on", isOn);
        elements.relay2Button.classList.toggle("button-off", !isOn);
    }
}

function renderDashboard(data) {
    const relays = data.relays || {};

    renderWiFi(data.device?.wifi);
    renderPC(data.pc);

    renderRelay1(relays["1"]);
    renderRelay2(relays["2"]);
}

async function refreshStatus() {
    try {
        const result = await apiRequest("/status");

        renderDashboard(result.data);
    } catch (error) {
        console.error("Failed to fetch device status:", error);

        // setStatus(
        //     elements.pcStatus,
        //     "Unknown",
        //     "status-error"
        // );
    }
}

async function pressPCPower(duration = 500) {
    const button = duration >= 5000
        ? elements.relay1HoldButton
        : elements.relay1PressButton;

    try {
        setButtonLoading(button, true);

        await apiRequest("/relays/1/press", {
            method: "POST",
            body: JSON.stringify({
                duration: duration
            })
        });

        await refreshStatus();
    } catch (error) {
        console.error("Relay 1 error:", error);
        alert(`Failed to control PC power: ${error.message}`);
    } finally {
        setButtonLoading(button, false);
    }
}

async function setRelay2(state) {
    try {
        setButtonLoading(elements.relay2Button, true);

        await apiRequest("/relays/2", {
            method: "PUT",
            body: JSON.stringify({
                state: state
            })
        });

        await refreshStatus();
    } catch (error) {
        console.error("Relay 2 error:", error);
        alert(`Failed to control Relay 2: ${error.message}`);
    } finally {
        setButtonLoading(elements.relay2Button, false);
        await refreshStatus();
    }
}

elements.relay1PressButton?.addEventListener("click", () => {
    pressPCPower(500);
});

elements.relay1HoldButton?.addEventListener("click", () => {
    const confirmed = confirm(
        "Are you sure you want to force shutdown the PC?"
    );

    if (confirmed) {
        pressPCPower(5000);
    }
});

elements.relay2Button?.addEventListener("click", async () => {
    try {
        const result = await apiRequest("/relays/2");
        const currentState = result.data?.state;

        const isOn = currentState === true || currentState === "ON";

        await setRelay2(!isOn);
    } catch (error) {
        console.error("Failed to read Relay 2:", error);
        alert(`Failed to control Relay 2: ${error.message}`);
    }
});


refreshStatus();
setInterval(refreshStatus, REFRESH_INTERVAL);

)rawliteral";
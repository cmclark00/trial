/**
 * Main Application
 * Coordinates serial communication and Pokemon editing
 */

// Initialize modules
const serialComm = new SerialComm();
const pokemonEditor = new PokemonEditor();

// DOM elements
const connectBtn = document.getElementById('connectBtn');
const statusIndicator = document.getElementById('statusIndicator');
const statusText = document.getElementById('statusText');
const infoPanel = document.getElementById('infoPanel');
const pokemonEditorPanel = document.getElementById('pokemonEditor');
const updateBtn = document.getElementById('updateBtn');
const tradeBackBtn = document.getElementById('tradeBackBtn');
const resetBtn = document.getElementById('resetBtn');
const logOutput = document.getElementById('logOutput');

// State
let hasPokemon = false;

/**
 * Initialize application
 */
function init() {
    // Check Web Serial support
    if (!SerialComm.isSupported()) {
        log('Web Serial API not supported. Please use Chrome, Edge, or Opera.', 'error');
        connectBtn.disabled = true;
        return;
    }

    // Set up event listeners
    connectBtn.addEventListener('click', handleConnect);
    updateBtn.addEventListener('click', handleUpdate);
    tradeBackBtn.addEventListener('click', handleTradeBack);
    resetBtn.addEventListener('click', handleReset);

    // Set up serial communication callbacks
    serialComm.onStatusChange = handleStatusChange;
    serialComm.onPokemonReceived = handlePokemonReceived;
    serialComm.onError = handleError;

    log('Application initialized. Ready to connect.', 'info');
}

/**
 * Handle connect button click
 */
async function handleConnect() {
    try {
        if (serialComm.isConnected) {
            await serialComm.disconnect();
            updateConnectionUI(false);
            log('Disconnected from RP2040', 'info');
        } else {
            log('Requesting serial port...', 'info');
            await serialComm.connect();
            updateConnectionUI(true);
            log('Connected to RP2040!', 'success');
        }
    } catch (error) {
        log(`Connection failed: ${error.message}`, 'error');
    }
}

/**
 * Handle update button click
 */
async function handleUpdate() {
    const validation = pokemonEditor.validate();

    if (!validation.valid) {
        log(`Validation error: ${validation.error}`, 'error');
        alert(validation.error);
        return;
    }

    try {
        const pokemon = pokemonEditor.getPokemon();
        await serialComm.sendPokemon(pokemon);
        log('Pokemon data sent to RP2040', 'success');
    } catch (error) {
        log(`Failed to send Pokemon: ${error.message}`, 'error');
    }
}

/**
 * Handle trade back button click
 */
async function handleTradeBack() {
    if (!confirm('Trade Pokemon back to Game Boy? Make sure your game is ready to receive.')) {
        return;
    }

    try {
        await serialComm.requestTradeBack();
        log('Trade back requested. Initiate trade on Game Boy now.', 'warning');
    } catch (error) {
        log(`Failed to request trade back: ${error.message}`, 'error');
    }
}

/**
 * Handle reset button click
 */
function handleReset() {
    pokemonEditor.reset();
    log('Changes reset to original Pokemon data', 'info');
}

/**
 * Handle status change from RP2040
 */
function handleStatusChange(status) {
    log(`Status: ${status}`, 'info');

    // Update status indicator
    const statusDot = statusIndicator.querySelector('.status-dot');

    if (status.includes('ready') || status.includes('Ready')) {
        statusDot.className = 'status-dot connected';
    } else if (status.includes('waiting') || status.includes('Waiting')) {
        statusDot.className = 'status-dot waiting';
    }

    statusText.textContent = status;
}

/**
 * Handle Pokemon received from RP2040
 */
function handlePokemonReceived(pokemon) {
    log(`Pokemon received! Species: ${pokemon.species}, Level: ${pokemon.level}`, 'success');

    // Load Pokemon into editor
    pokemonEditor.loadPokemon(pokemon);

    // Show editor, hide info panel
    infoPanel.style.display = 'none';
    pokemonEditorPanel.style.display = 'block';

    hasPokemon = true;
}

/**
 * Handle errors
 */
function handleError(error) {
    log(`Error: ${error}`, 'error');
}

/**
 * Update connection UI
 */
function updateConnectionUI(connected) {
    const statusDot = statusIndicator.querySelector('.status-dot');

    if (connected) {
        connectBtn.textContent = 'Disconnect';
        connectBtn.classList.remove('btn-primary');
        connectBtn.classList.add('btn-secondary');
        statusDot.className = 'status-dot connected';
        statusText.textContent = 'Connected';
    } else {
        connectBtn.textContent = 'Connect to RP2040';
        connectBtn.classList.remove('btn-secondary');
        connectBtn.classList.add('btn-primary');
        statusDot.className = 'status-dot disconnected';
        statusText.textContent = 'Not Connected';

        // Reset UI
        infoPanel.style.display = 'block';
        pokemonEditorPanel.style.display = 'none';
        hasPokemon = false;
    }
}

/**
 * Log message to output panel
 */
function log(message, type = 'info') {
    const timestamp = new Date().toLocaleTimeString();
    const entry = document.createElement('div');
    entry.className = `log-entry ${type}`;
    entry.innerHTML = `<span class="log-timestamp">[${timestamp}]</span>${message}`;

    logOutput.appendChild(entry);
    logOutput.scrollTop = logOutput.scrollHeight;

    // Also log to console
    console.log(`[${type.toUpperCase()}] ${message}`);
}

// Initialize on page load
window.addEventListener('DOMContentLoaded', init);

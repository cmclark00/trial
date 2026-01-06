/**
 * USB Communication Implementation
 *
 * Handles communication between RP2040 and web browser
 * Uses USB CDC (serial) for simplicity and broad compatibility
 */

#include "usb_comm.h"
#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Message buffer
#define USB_BUFFER_SIZE 2048
static char usb_rx_buffer[USB_BUFFER_SIZE];
static uint16_t usb_rx_len = 0;

// State
static bool usb_connected = false;
static bool pokemon_update_ready = false;
static pokemon_t updated_pokemon;
static bool trade_back_requested = false;

// Forward declaration
static void usb_process_message(const char* message);

void usb_comm_init(void) {
    // USB stdio is initialized in main via stdio_init_all()
    usb_rx_len = 0;
    usb_connected = false;
    pokemon_update_ready = false;
    trade_back_requested = false;

    printf("USB Communication initialized\n");
}

void usb_comm_task(void) {
    // Check USB connection status
    // In practice, this would check if USB CDC is enumerated
    // For simplicity, we'll assume connected after stdio init
    usb_connected = true;

    // Read incoming data
    int c;
    while ((c = getchar_timeout_us(0)) != PICO_ERROR_TIMEOUT) {
        if (c == '\n' || c == '\r') {
            if (usb_rx_len > 0) {
                // Null-terminate
                usb_rx_buffer[usb_rx_len] = '\0';

                // Process message
                usb_process_message(usb_rx_buffer);

                // Reset buffer
                usb_rx_len = 0;
            }
        } else if (usb_rx_len < USB_BUFFER_SIZE - 1) {
            usb_rx_buffer[usb_rx_len++] = (char)c;
        }
    }
}

/**
 * Process incoming USB message
 * Messages are simple JSON-like format for easy web parsing
 */
static void usb_process_message(const char* message) {
    // Simple command parsing
    if (strncmp(message, "PING", 4) == 0) {
        printf("PONG\n");
    }
    else if (strncmp(message, "STATUS", 6) == 0) {
        // Request status
        usb_send_status("Ready");
    }
    else if (strncmp(message, "TRADE_BACK", 10) == 0) {
        trade_back_requested = true;
        printf("ACK\n");
    }
    else if (strncmp(message, "POKEMON:", 8) == 0) {
        // Received updated Pokemon data in JSON format
        const char* json = message + 8;
        if (pokemon_from_json(json, &updated_pokemon)) {
            pokemon_update_ready = true;
            printf("ACK\n");
        } else {
            usb_send_error("Failed to parse Pokemon JSON");
        }
    }
}

bool usb_comm_is_connected(void) {
    return usb_connected;
}

void usb_send_status(const char* status) {
    printf("STATUS:%s\n", status);
}

void usb_send_pokemon(const pokemon_t* pokemon) {
    char json_buffer[USB_BUFFER_SIZE];
    uint16_t len = pokemon_to_json(pokemon, json_buffer, sizeof(json_buffer));

    if (len > 0) {
        printf("POKEMON:%s\n", json_buffer);
    } else {
        usb_send_error("Failed to serialize Pokemon");
    }
}

void usb_send_error(const char* error) {
    printf("ERROR:%s\n", error);
}

bool usb_has_pokemon_update(void) {
    return pokemon_update_ready;
}

bool usb_get_pokemon_update(pokemon_t* pokemon) {
    if (!pokemon_update_ready) {
        return false;
    }

    memcpy(pokemon, &updated_pokemon, sizeof(pokemon_t));
    pokemon_update_ready = false;

    return true;
}

bool usb_should_trade_back(void) {
    bool result = trade_back_requested;
    trade_back_requested = false;
    return result;
}

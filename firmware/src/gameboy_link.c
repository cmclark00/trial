/**
 * Game Boy Link Cable Protocol Implementation
 *
 * Implements the serial protocol used by Game Boy for link cable communication.
 * The Game Boy uses a custom SPI-like protocol at approximately 8KHz.
 *
 * Protocol: External clock, MSB first, data latched on rising edge
 */

#include "gameboy_link.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/pio.h"
#include <string.h>
#include <stdio.h>

// Trade protocol state
static trade_state_t current_state = TRADE_STATE_IDLE;
static uint8_t pokemon_buffer[256];
static uint16_t pokemon_buffer_len = 0;
static bool pokemon_ready = false;

// Protocol timing (Game Boy uses ~8KHz clock)
#define BIT_DELAY_US 120

/**
 * Initialize GPIO pins for Game Boy Link Cable
 */
void gameboy_link_init(void) {
    // Initialize clock pin (input with pull-up)
    gpio_init(GB_PIN_CLOCK);
    gpio_set_dir(GB_PIN_CLOCK, GPIO_IN);
    gpio_pull_up(GB_PIN_CLOCK);

    // Initialize data out pin (output)
    gpio_init(GB_PIN_DATA);
    gpio_set_dir(GB_PIN_DATA, GPIO_OUT);
    gpio_put(GB_PIN_DATA, 1);  // Idle high

    // Initialize data in pin (input with pull-up)
    gpio_init(GB_PIN_MISO);
    gpio_set_dir(GB_PIN_MISO, GPIO_IN);
    gpio_pull_up(GB_PIN_MISO);

    // Optional: connection detect pin
    gpio_init(GB_PIN_SD);
    gpio_set_dir(GB_PIN_SD, GPIO_IN);
    gpio_pull_up(GB_PIN_SD);

    current_state = TRADE_STATE_IDLE;
    printf("Game Boy Link initialized\n");
}

/**
 * Transfer a byte using bit-banging
 * Game Boy protocol: external clock, MSB first
 */
uint8_t gameboy_link_transfer(uint8_t data) {
    uint8_t received = 0;

    for (int bit = 7; bit >= 0; bit--) {
        // Wait for clock to go low
        uint32_t timeout = 100000;  // Prevent infinite loop
        while (gpio_get(GB_PIN_CLOCK) && timeout--) {
            tight_loop_contents();
        }
        if (timeout == 0) return 0xFF;  // Timeout error

        // Set data bit
        gpio_put(GB_PIN_DATA, (data >> bit) & 1);

        // Wait for clock to go high
        timeout = 100000;
        while (!gpio_get(GB_PIN_CLOCK) && timeout--) {
            tight_loop_contents();
        }
        if (timeout == 0) return 0xFF;  // Timeout error

        // Read incoming bit
        if (gpio_get(GB_PIN_MISO)) {
            received |= (1 << bit);
        }
    }

    return received;
}

trade_state_t gameboy_link_get_state(void) {
    return current_state;
}

void gameboy_link_start_trade(void) {
    current_state = TRADE_STATE_IDLE;
    pokemon_buffer_len = 0;
    pokemon_ready = false;
    printf("Link: Ready for trade\n");
}

bool gameboy_link_has_pokemon(void) {
    return pokemon_ready;
}

uint16_t gameboy_link_get_pokemon(uint8_t* buffer, uint16_t max_len) {
    if (!pokemon_ready || pokemon_buffer_len == 0) {
        return 0;
    }

    uint16_t copy_len = (pokemon_buffer_len < max_len) ? pokemon_buffer_len : max_len;
    memcpy(buffer, pokemon_buffer, copy_len);

    return copy_len;
}

bool gameboy_link_send_pokemon(const uint8_t* buffer, uint16_t len) {
    if (len > sizeof(pokemon_buffer)) {
        return false;
    }

    current_state = TRADE_STATE_SENDING_POKEMON;

    // Game Boy trade protocol for sending Pokemon
    // This is a simplified version - actual protocol is more complex

    // Preamble
    gameboy_link_transfer(GB_TRADE_CONNECTED);
    sleep_ms(50);

    // Send Pokemon data
    for (uint16_t i = 0; i < len; i++) {
        gameboy_link_transfer(buffer[i]);
        sleep_us(500);
    }

    // Confirmation
    uint8_t response = gameboy_link_transfer(GB_TRADE_CONFIRM);

    current_state = TRADE_STATE_COMPLETE;
    printf("Link: Pokemon sent, response: 0x%02X\n", response);

    return true;
}

/**
 * Process incoming Game Boy communication
 * This implements a simplified version of the Pokemon trade protocol
 */
void gameboy_link_task(void) {
    static uint32_t last_activity = 0;
    uint32_t now = to_ms_since_boot(get_absolute_time());

    switch (current_state) {
        case TRADE_STATE_IDLE:
            // Check for connection attempt (cable connected)
            if (!gpio_get(GB_PIN_SD)) {
                current_state = TRADE_STATE_CONNECTED;
                printf("Link: Cable connected\n");
            }
            break;

        case TRADE_STATE_CONNECTED:
            // Wait for trade initiation
            // This would involve the full Game Boy trade handshake
            // For now, we'll use a simplified version

            // Send ready signal
            gameboy_link_transfer(GB_TRADE_READY);

            current_state = TRADE_STATE_WAITING_POKEMON;
            printf("Link: Waiting for Pokemon\n");
            break;

        case TRADE_STATE_WAITING_POKEMON:
            // In real implementation, this would follow the full trade protocol
            // Including random number exchange, trainer data, etc.

            // For now, detect incoming data
            if (!gpio_get(GB_PIN_CLOCK)) {
                current_state = TRADE_STATE_RECEIVING_POKEMON;
                pokemon_buffer_len = 0;
                last_activity = now;
                printf("Link: Receiving Pokemon data\n");
            }

            // Timeout check
            if (now - last_activity > 10000) {  // 10 second timeout
                current_state = TRADE_STATE_IDLE;
            }
            break;

        case TRADE_STATE_RECEIVING_POKEMON:
            // Receive Pokemon data
            // Actual Gen 1/2 trade sends various blocks of data

            // Simplified: receive bytes until complete
            {
                uint8_t byte = gameboy_link_transfer(0x00);
                if (byte != 0xFF) {  // Not a timeout
                    pokemon_buffer[pokemon_buffer_len++] = byte;
                    last_activity = now;

                    // Check if we've received a complete Pokemon
                    // Gen 1 party Pokemon: 44 bytes
                    // Gen 2 party Pokemon: 48 bytes
                    if (pokemon_buffer_len >= POKEMON_GEN1_SIZE) {
                        pokemon_ready = true;
                        current_state = TRADE_STATE_POKEMON_RECEIVED;
                        printf("Link: Pokemon received (%d bytes)\n", pokemon_buffer_len);
                    }
                }
            }

            // Timeout or buffer overflow protection
            if (now - last_activity > 5000 || pokemon_buffer_len >= sizeof(pokemon_buffer)) {
                if (pokemon_buffer_len > 0) {
                    // Assume we got something useful
                    pokemon_ready = true;
                    current_state = TRADE_STATE_POKEMON_RECEIVED;
                } else {
                    current_state = TRADE_STATE_ERROR;
                }
            }
            break;

        case TRADE_STATE_POKEMON_RECEIVED:
            // Waiting for application to read the Pokemon
            break;

        case TRADE_STATE_SENDING_POKEMON:
            // Handled by gameboy_link_send_pokemon()
            break;

        case TRADE_STATE_COMPLETE:
            // Trade complete, waiting for reset
            break;

        case TRADE_STATE_ERROR:
            printf("Link: Error state\n");
            sleep_ms(1000);
            current_state = TRADE_STATE_IDLE;
            break;

        default:
            break;
    }
}

void gameboy_link_reset(void) {
    current_state = TRADE_STATE_IDLE;
    pokemon_buffer_len = 0;
    pokemon_ready = false;
    printf("Link: Reset\n");
}

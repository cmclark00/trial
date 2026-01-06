#ifndef GAMEBOY_LINK_H
#define GAMEBOY_LINK_H

#include <stdint.h>
#include <stdbool.h>

// Game Boy Link Cable Pin Definitions
#define GB_PIN_CLOCK  2  // GPIO2 - Serial Clock
#define GB_PIN_DATA   3  // GPIO3 - Serial Data Out
#define GB_PIN_MISO   4  // GPIO4 - Serial Data In
#define GB_PIN_SD     5  // GPIO5 - Connection detect (optional)

// Trade states
typedef enum {
    TRADE_STATE_IDLE,
    TRADE_STATE_CONNECTED,
    TRADE_STATE_WAITING_POKEMON,
    TRADE_STATE_RECEIVING_POKEMON,
    TRADE_STATE_POKEMON_RECEIVED,
    TRADE_STATE_SENDING_POKEMON,
    TRADE_STATE_COMPLETE,
    TRADE_STATE_ERROR
} trade_state_t;

// Game Boy trade protocol bytes
#define GB_TRADE_READY      0x00
#define GB_TRADE_CONNECTED  0x01
#define GB_TRADE_MASTER     0x02
#define GB_TRADE_SLAVE      0x02
#define GB_TRADE_WAITING    0x60
#define GB_TRADE_CONFIRM    0x62

/**
 * Initialize the Game Boy Link interface
 * Sets up GPIO pins and PIO state machine for link cable communication
 */
void gameboy_link_init(void);

/**
 * Send a byte over the link cable
 * @param data Byte to send
 * @return Byte received during transmission
 */
uint8_t gameboy_link_transfer(uint8_t data);

/**
 * Get current trade state
 * @return Current trade state
 */
trade_state_t gameboy_link_get_state(void);

/**
 * Start listening for incoming trade
 */
void gameboy_link_start_trade(void);

/**
 * Check if Pokemon data has been received
 * @return true if Pokemon data is ready
 */
bool gameboy_link_has_pokemon(void);

/**
 * Get received Pokemon data
 * @param buffer Buffer to store Pokemon data
 * @param max_len Maximum buffer length
 * @return Number of bytes copied, or 0 if no data
 */
uint16_t gameboy_link_get_pokemon(uint8_t* buffer, uint16_t max_len);

/**
 * Send Pokemon data back to Game Boy
 * @param buffer Pokemon data to send
 * @param len Length of Pokemon data
 * @return true if successful
 */
bool gameboy_link_send_pokemon(const uint8_t* buffer, uint16_t len);

/**
 * Process Game Boy link protocol state machine
 * Call this frequently in main loop
 */
void gameboy_link_task(void);

/**
 * Reset link state
 */
void gameboy_link_reset(void);

#endif // GAMEBOY_LINK_H

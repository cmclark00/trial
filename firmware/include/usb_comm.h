#ifndef USB_COMM_H
#define USB_COMM_H

#include <stdint.h>
#include <stdbool.h>
#include "pokemon_data.h"

// USB message types
typedef enum {
    USB_MSG_PING = 0x01,
    USB_MSG_PONG = 0x02,
    USB_MSG_STATUS = 0x10,
    USB_MSG_START_TRADE = 0x20,
    USB_MSG_POKEMON_DATA = 0x30,
    USB_MSG_POKEMON_UPDATED = 0x31,
    USB_MSG_SEND_BACK = 0x40,
    USB_MSG_TRADE_COMPLETE = 0x50,
    USB_MSG_ERROR = 0xFF
} usb_msg_type_t;

/**
 * Initialize USB communication
 */
void usb_comm_init(void);

/**
 * Process USB communication tasks
 * Call frequently in main loop
 */
void usb_comm_task(void);

/**
 * Check if USB is connected
 * @return true if USB host is connected
 */
bool usb_comm_is_connected(void);

/**
 * Send status update to host
 * @param status Status string
 */
void usb_send_status(const char* status);

/**
 * Send Pokemon data to host
 * @param pokemon Pokemon structure
 */
void usb_send_pokemon(const pokemon_t* pokemon);

/**
 * Send error message to host
 * @param error Error string
 */
void usb_send_error(const char* error);

/**
 * Check if Pokemon update has been received from host
 * @return true if updated Pokemon is ready
 */
bool usb_has_pokemon_update(void);

/**
 * Get updated Pokemon from host
 * @param pokemon Output Pokemon structure
 * @return true if successful
 */
bool usb_get_pokemon_update(pokemon_t* pokemon);

/**
 * Check if trade-back has been requested
 * @return true if host wants to send Pokemon back to Game Boy
 */
bool usb_should_trade_back(void);

#endif // USB_COMM_H

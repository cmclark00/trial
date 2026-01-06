/**
 * Pokemon RP2040 Editor - Main Firmware
 *
 * This firmware allows an RP2040-Zero to act as a trade partner for
 * Game Boy Pokemon games (Gen 1 and 2), receive Pokemon data, and
 * communicate with a web application for editing.
 */

#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/unique_id.h"
#include "hardware/gpio.h"
#include "hardware/pio.h"

#include "gameboy_link.h"
#include "pokemon_data.h"
#include "usb_comm.h"

// Application states
typedef enum {
    APP_STATE_INIT,
    APP_STATE_WAITING_USB,
    APP_STATE_READY,
    APP_STATE_TRADING_IN,
    APP_STATE_EDITING,
    APP_STATE_TRADING_OUT,
    APP_STATE_COMPLETE,
    APP_STATE_ERROR
} app_state_t;

static app_state_t app_state = APP_STATE_INIT;
static pokemon_t current_pokemon;
static bool has_pokemon = false;

// LED pin for status indication (RP2040-Zero has LED on GPIO16)
#define LED_PIN 16

void led_init(void) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
}

void led_set(bool on) {
    gpio_put(LED_PIN, on);
}

void led_blink(uint32_t duration_ms) {
    led_set(true);
    sleep_ms(duration_ms);
    led_set(false);
}

void set_app_state(app_state_t new_state) {
    app_state = new_state;

    // Visual feedback for state changes
    switch (new_state) {
        case APP_STATE_READY:
            led_blink(100);
            break;
        case APP_STATE_TRADING_IN:
            led_set(true);
            break;
        case APP_STATE_EDITING:
            led_set(false);
            break;
        case APP_STATE_TRADING_OUT:
            led_set(true);
            break;
        case APP_STATE_COMPLETE:
            led_blink(500);
            break;
        case APP_STATE_ERROR:
            // Fast blink for error
            for (int i = 0; i < 5; i++) {
                led_blink(100);
                sleep_ms(100);
            }
            break;
        default:
            break;
    }
}

int main() {
    // Initialize stdlib (USB stdio)
    stdio_init_all();

    // Small delay for USB to enumerate
    sleep_ms(1000);

    printf("Pokemon RP2040 Editor Starting...\n");

    // Initialize subsystems
    led_init();
    gameboy_link_init();
    usb_comm_init();

    set_app_state(APP_STATE_WAITING_USB);
    printf("Waiting for USB connection...\n");

    // Main loop
    while (true) {
        // Process USB communication
        usb_comm_task();

        // Process Game Boy link cable
        gameboy_link_task();

        // State machine
        switch (app_state) {
            case APP_STATE_WAITING_USB:
                if (usb_comm_is_connected()) {
                    printf("USB connected!\n");
                    usb_send_status("Ready for Pokemon trade");
                    set_app_state(APP_STATE_READY);
                    gameboy_link_start_trade();
                }
                break;

            case APP_STATE_READY:
                // Check if Pokemon has been received from Game Boy
                if (gameboy_link_has_pokemon()) {
                    uint8_t raw_data[POKEMON_GEN2_SIZE];
                    uint16_t len = gameboy_link_get_pokemon(raw_data, sizeof(raw_data));

                    if (len > 0 && pokemon_parse(raw_data, len, &current_pokemon)) {
                        printf("Pokemon received! Species: %d\n", current_pokemon.species);
                        has_pokemon = true;

                        // Send to USB host
                        usb_send_pokemon(&current_pokemon);
                        usb_send_status("Pokemon received - ready for editing");

                        set_app_state(APP_STATE_EDITING);
                    } else {
                        printf("Failed to parse Pokemon data\n");
                        usb_send_error("Failed to parse Pokemon data");
                        set_app_state(APP_STATE_ERROR);
                    }
                }

                // Check for USB connection loss
                if (!usb_comm_is_connected()) {
                    set_app_state(APP_STATE_WAITING_USB);
                }
                break;

            case APP_STATE_EDITING:
                // Check if updated Pokemon has been received from USB
                if (usb_has_pokemon_update()) {
                    pokemon_t updated_pokemon;
                    if (usb_get_pokemon_update(&updated_pokemon)) {
                        printf("Received updated Pokemon from USB\n");
                        memcpy(&current_pokemon, &updated_pokemon, sizeof(pokemon_t));
                        usb_send_status("Pokemon updated - ready to trade back");
                    }
                }

                // Check if user wants to trade back
                if (usb_should_trade_back()) {
                    printf("Starting trade back to Game Boy\n");
                    usb_send_status("Trading Pokemon back to Game Boy...");
                    set_app_state(APP_STATE_TRADING_OUT);
                }

                // Check for USB disconnection
                if (!usb_comm_is_connected()) {
                    set_app_state(APP_STATE_WAITING_USB);
                }
                break;

            case APP_STATE_TRADING_OUT:
                // Serialize Pokemon and send back
                {
                    uint8_t raw_data[POKEMON_GEN2_SIZE];
                    uint16_t len = pokemon_serialize(&current_pokemon, raw_data, sizeof(raw_data));

                    if (len > 0) {
                        if (gameboy_link_send_pokemon(raw_data, len)) {
                            printf("Pokemon traded back successfully!\n");
                            usb_send_status("Trade complete!");
                            set_app_state(APP_STATE_COMPLETE);
                            has_pokemon = false;
                        } else {
                            printf("Failed to send Pokemon\n");
                            usb_send_error("Failed to send Pokemon to Game Boy");
                            set_app_state(APP_STATE_ERROR);
                        }
                    } else {
                        usb_send_error("Failed to serialize Pokemon data");
                        set_app_state(APP_STATE_ERROR);
                    }
                }
                break;

            case APP_STATE_COMPLETE:
                // Wait a bit, then return to ready state
                sleep_ms(2000);
                gameboy_link_reset();
                gameboy_link_start_trade();
                usb_send_status("Ready for next Pokemon");
                set_app_state(APP_STATE_READY);
                break;

            case APP_STATE_ERROR:
                // Wait for user intervention
                sleep_ms(5000);
                gameboy_link_reset();
                if (usb_comm_is_connected()) {
                    gameboy_link_start_trade();
                    usb_send_status("Error recovered - ready");
                    set_app_state(APP_STATE_READY);
                } else {
                    set_app_state(APP_STATE_WAITING_USB);
                }
                break;

            default:
                break;
        }

        // Small delay to prevent busy-waiting
        sleep_ms(10);
    }

    return 0;
}

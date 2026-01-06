#ifndef POKEMON_DATA_H
#define POKEMON_DATA_H

#include <stdint.h>
#include <stdbool.h>

// Pokemon data sizes
#define POKEMON_GEN1_SIZE 44  // Gen 1 party Pokemon structure
#define POKEMON_GEN2_SIZE 48  // Gen 2 party Pokemon structure
#define POKEMON_BOX_GEN1_SIZE 33
#define POKEMON_BOX_GEN2_SIZE 32

// Maximum nickname and OT name lengths
#define POKEMON_NAME_LENGTH 11
#define POKEMON_OT_LENGTH 11

// Generation identifiers
typedef enum {
    GEN_UNKNOWN = 0,
    GEN_1 = 1,
    GEN_2 = 2
} pokemon_gen_t;

// Pokemon data structure (unified for Gen 1 and Gen 2)
typedef struct {
    pokemon_gen_t generation;

    // Basic info
    uint8_t species;
    uint16_t current_hp;
    uint8_t level;
    uint8_t status;

    // Stats
    uint16_t max_hp;
    uint16_t attack;
    uint16_t defense;
    uint16_t speed;
    uint16_t special;        // Gen 1
    uint16_t special_attack;  // Gen 2
    uint16_t special_defense; // Gen 2

    // Moves
    uint8_t moves[4];
    uint8_t move_pp[4];

    // IVs/DVs (stored as Gen 2 format internally)
    uint16_t iv_data;  // Packed IVs

    // Experience and EVs
    uint32_t experience;
    uint16_t hp_ev;
    uint16_t attack_ev;
    uint16_t defense_ev;
    uint16_t speed_ev;
    uint16_t special_ev;

    // Trainer info
    uint16_t original_trainer_id;
    char nickname[POKEMON_NAME_LENGTH];
    char ot_name[POKEMON_OT_LENGTH];

    // Gen 2 specific
    uint8_t happiness;  // Gen 2 only
    uint8_t pokerus;    // Gen 2 only
    uint16_t caught_data; // Gen 2: location, level, etc.

    // Held item (Gen 2)
    uint8_t held_item;

    // Raw data for preservation
    uint8_t raw_data[POKEMON_GEN2_SIZE];
    uint16_t raw_data_len;

} pokemon_t;

/**
 * Parse Pokemon data from raw bytes
 * @param raw Raw Pokemon data from Game Boy
 * @param len Length of raw data
 * @param pokemon Output Pokemon structure
 * @return true if parsing successful
 */
bool pokemon_parse(const uint8_t* raw, uint16_t len, pokemon_t* pokemon);

/**
 * Serialize Pokemon data to raw bytes
 * @param pokemon Pokemon structure
 * @param raw Output buffer for raw data
 * @param max_len Maximum output buffer length
 * @return Number of bytes written, or 0 on error
 */
uint16_t pokemon_serialize(const pokemon_t* pokemon, uint8_t* raw, uint16_t max_len);

/**
 * Recalculate Pokemon checksum (Gen 2)
 * @param pokemon Pokemon structure
 */
void pokemon_update_checksum(pokemon_t* pokemon);

/**
 * Get Pokemon species name
 * @param species Species ID
 * @param gen Generation
 * @return Species name string
 */
const char* pokemon_get_species_name(uint8_t species, pokemon_gen_t gen);

/**
 * Validate Pokemon data
 * @param pokemon Pokemon structure to validate
 * @return true if Pokemon data appears valid
 */
bool pokemon_validate(const pokemon_t* pokemon);

/**
 * Convert Pokemon to JSON string for USB transmission
 * @param pokemon Pokemon structure
 * @param json_out Output buffer
 * @param max_len Maximum output length
 * @return Number of bytes written
 */
uint16_t pokemon_to_json(const pokemon_t* pokemon, char* json_out, uint16_t max_len);

/**
 * Parse Pokemon from JSON string received via USB
 * @param json_in JSON string
 * @param pokemon Output Pokemon structure
 * @return true if parsing successful
 */
bool pokemon_from_json(const char* json_in, pokemon_t* pokemon);

#endif // POKEMON_DATA_H

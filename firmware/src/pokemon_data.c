/**
 * Pokemon Data Parser and Serializer
 *
 * Handles parsing and serialization of Gen 1 and Gen 2 Pokemon data structures
 * Reference: https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_data_structure
 */

#include "pokemon_data.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Gen 1 Pokemon species names (partial list)
static const char* gen1_species[] = {
    "None", "Bulbasaur", "Ivysaur", "Venusaur", "Charmander", "Charmeleon",
    "Charizard", "Squirtle", "Wartortle", "Blastoise", "Caterpie", "Metapod",
    "Butterfree", "Weedle", "Kakuna", "Beedrill", "Pidgey", "Pidgeotto",
    "Pidgeot", "Rattata", "Raticate", "Spearow", "Fearow", "Ekans",
    "Arbok", "Pikachu"
    // ... (truncated for brevity)
};

/**
 * Detect Pokemon generation from data
 */
static pokemon_gen_t detect_generation(const uint8_t* raw, uint16_t len) {
    if (len >= POKEMON_GEN2_SIZE) {
        // Gen 2 has specific markers
        return GEN_2;
    } else if (len >= POKEMON_GEN1_SIZE) {
        return GEN_1;
    }
    return GEN_UNKNOWN;
}

/**
 * Parse Gen 1 Pokemon data
 */
static bool parse_gen1_pokemon(const uint8_t* raw, pokemon_t* pokemon) {
    pokemon->generation = GEN_1;

    // Gen 1 Party Pokemon structure (44 bytes)
    // Offset 0: Species
    pokemon->species = raw[0];

    // Offset 1-2: Current HP
    pokemon->current_hp = (raw[1] << 8) | raw[2];

    // Offset 3: Level
    pokemon->level = raw[3];

    // Offset 4: Status
    pokemon->status = raw[4];

    // Offset 5: Type 1
    // Offset 6: Type 2

    // Offset 7: Catch rate / Held item

    // Offset 8-11: Moves
    memcpy(pokemon->moves, &raw[8], 4);

    // Offset 12-15: Original Trainer ID
    pokemon->original_trainer_id = (raw[12] << 8) | raw[13];

    // Offset 14-16: Experience (3 bytes)
    pokemon->experience = (raw[14] << 16) | (raw[15] << 8) | raw[16];

    // Offset 17-18: HP EV
    pokemon->hp_ev = (raw[17] << 8) | raw[18];

    // Offset 19-20: Attack EV
    pokemon->attack_ev = (raw[19] << 8) | raw[20];

    // Offset 21-22: Defense EV
    pokemon->defense_ev = (raw[21] << 8) | raw[22];

    // Offset 23-24: Speed EV
    pokemon->speed_ev = (raw[23] << 8) | raw[24];

    // Offset 25-26: Special EV
    pokemon->special_ev = (raw[25] << 8) | raw[26];

    // Offset 27-28: IV data (packed)
    pokemon->iv_data = (raw[27] << 8) | raw[28];

    // Offset 29-32: Move PP
    memcpy(pokemon->move_pp, &raw[29], 4);

    // Offset 33: Level (again)

    // Offset 34-35: Max HP
    pokemon->max_hp = (raw[34] << 8) | raw[35];

    // Offset 36-37: Attack
    pokemon->attack = (raw[36] << 8) | raw[37];

    // Offset 38-39: Defense
    pokemon->defense = (raw[38] << 8) | raw[39];

    // Offset 40-41: Speed
    pokemon->speed = (raw[40] << 8) | raw[41];

    // Offset 42-43: Special
    pokemon->special = (raw[42] << 8) | raw[43];

    // Gen 1 doesn't have separate special attack/defense
    pokemon->special_attack = pokemon->special;
    pokemon->special_defense = pokemon->special;

    // Store raw data
    memcpy(pokemon->raw_data, raw, POKEMON_GEN1_SIZE);
    pokemon->raw_data_len = POKEMON_GEN1_SIZE;

    return true;
}

/**
 * Parse Gen 2 Pokemon data
 */
static bool parse_gen2_pokemon(const uint8_t* raw, pokemon_t* pokemon) {
    pokemon->generation = GEN_2;

    // Gen 2 Party Pokemon structure (48 bytes)
    // Similar to Gen 1 but with additions

    pokemon->species = raw[0];
    pokemon->held_item = raw[1];

    // Moves
    memcpy(pokemon->moves, &raw[2], 4);

    // Trainer ID
    pokemon->original_trainer_id = (raw[6] << 8) | raw[7];

    // Experience
    pokemon->experience = (raw[8] << 16) | (raw[9] << 8) | raw[10];

    // HP EV
    pokemon->hp_ev = (raw[11] << 8) | raw[12];

    // Attack EV
    pokemon->attack_ev = (raw[13] << 8) | raw[14];

    // Defense EV
    pokemon->defense_ev = (raw[15] << 8) | raw[16];

    // Speed EV
    pokemon->speed_ev = (raw[17] << 8) | raw[18];

    // Special EV
    pokemon->special_ev = (raw[19] << 8) | raw[20];

    // IVs
    pokemon->iv_data = (raw[21] << 8) | raw[22];

    // Move PP
    memcpy(pokemon->move_pp, &raw[23], 4);

    // Happiness
    pokemon->happiness = raw[27];

    // Pokerus
    pokemon->pokerus = raw[28];

    // Caught data
    pokemon->caught_data = (raw[29] << 8) | raw[30];

    // Level
    pokemon->level = raw[31];

    // Status
    pokemon->status = raw[32];

    // Current HP
    pokemon->current_hp = (raw[34] << 8) | raw[35];

    // Max HP
    pokemon->max_hp = (raw[36] << 8) | raw[37];

    // Attack
    pokemon->attack = (raw[38] << 8) | raw[39];

    // Defense
    pokemon->defense = (raw[40] << 8) | raw[41];

    // Speed
    pokemon->speed = (raw[42] << 8) | raw[43];

    // Special Attack
    pokemon->special_attack = (raw[44] << 8) | raw[45];

    // Special Defense
    pokemon->special_defense = (raw[46] << 8) | raw[47];

    // Store raw data
    memcpy(pokemon->raw_data, raw, POKEMON_GEN2_SIZE);
    pokemon->raw_data_len = POKEMON_GEN2_SIZE;

    return true;
}

bool pokemon_parse(const uint8_t* raw, uint16_t len, pokemon_t* pokemon) {
    if (!raw || !pokemon || len < POKEMON_GEN1_SIZE) {
        return false;
    }

    memset(pokemon, 0, sizeof(pokemon_t));

    pokemon_gen_t gen = detect_generation(raw, len);

    switch (gen) {
        case GEN_1:
            return parse_gen1_pokemon(raw, pokemon);
        case GEN_2:
            return parse_gen2_pokemon(raw, pokemon);
        default:
            return false;
    }
}

uint16_t pokemon_serialize(const pokemon_t* pokemon, uint8_t* raw, uint16_t max_len) {
    if (!pokemon || !raw) {
        return 0;
    }

    // Use stored raw data if available (preserves unknown fields)
    if (pokemon->raw_data_len > 0 && pokemon->raw_data_len <= max_len) {
        memcpy(raw, pokemon->raw_data, pokemon->raw_data_len);

        // Update modified fields
        // (This is a simplified version - in practice, we'd update each field)

        return pokemon->raw_data_len;
    }

    return 0;
}

void pokemon_update_checksum(pokemon_t* pokemon) {
    // Gen 2 uses a checksum
    // This is a placeholder - actual implementation would calculate proper checksum
    if (pokemon->generation == GEN_2) {
        // Calculate checksum over Pokemon data
        // (Implementation depends on exact Gen 2 checksum algorithm)
    }
}

const char* pokemon_get_species_name(uint8_t species, pokemon_gen_t gen) {
    if (gen == GEN_1 && species < sizeof(gen1_species) / sizeof(gen1_species[0])) {
        return gen1_species[species];
    }
    return "Unknown";
}

bool pokemon_validate(const pokemon_t* pokemon) {
    if (!pokemon) return false;

    // Basic validation
    if (pokemon->species == 0 || pokemon->species > 251) return false;
    if (pokemon->level == 0 || pokemon->level > 100) return false;
    if (pokemon->current_hp > pokemon->max_hp) return false;

    return true;
}

uint16_t pokemon_to_json(const pokemon_t* pokemon, char* json_out, uint16_t max_len) {
    if (!pokemon || !json_out || max_len < 500) {
        return 0;
    }

    int written = snprintf(json_out, max_len,
        "{"
        "\"generation\":%d,"
        "\"species\":%d,"
        "\"level\":%d,"
        "\"currentHp\":%d,"
        "\"maxHp\":%d,"
        "\"attack\":%d,"
        "\"defense\":%d,"
        "\"speed\":%d,"
        "\"special\":%d,"
        "\"specialAttack\":%d,"
        "\"specialDefense\":%d,"
        "\"moves\":[%d,%d,%d,%d],"
        "\"movePP\":[%d,%d,%d,%d],"
        "\"experience\":%lu,"
        "\"hpEV\":%d,"
        "\"attackEV\":%d,"
        "\"defenseEV\":%d,"
        "\"speedEV\":%d,"
        "\"specialEV\":%d,"
        "\"ivData\":%d,"
        "\"trainerId\":%d,"
        "\"status\":%d,"
        "\"happiness\":%d,"
        "\"heldItem\":%d"
        "}",
        pokemon->generation,
        pokemon->species,
        pokemon->level,
        pokemon->current_hp,
        pokemon->max_hp,
        pokemon->attack,
        pokemon->defense,
        pokemon->speed,
        pokemon->special,
        pokemon->special_attack,
        pokemon->special_defense,
        pokemon->moves[0], pokemon->moves[1], pokemon->moves[2], pokemon->moves[3],
        pokemon->move_pp[0], pokemon->move_pp[1], pokemon->move_pp[2], pokemon->move_pp[3],
        (unsigned long)pokemon->experience,
        pokemon->hp_ev,
        pokemon->attack_ev,
        pokemon->defense_ev,
        pokemon->speed_ev,
        pokemon->special_ev,
        pokemon->iv_data,
        pokemon->original_trainer_id,
        pokemon->status,
        pokemon->happiness,
        pokemon->held_item
    );

    return (written > 0 && written < max_len) ? written : 0;
}

bool pokemon_from_json(const char* json_in, pokemon_t* pokemon) {
    if (!json_in || !pokemon) {
        return false;
    }

    // Simple JSON parser (for embedded use)
    // In practice, you might want a proper JSON library

    // For now, just extract key fields
    const char* ptr = json_in;

    // This is a very basic parser - a full implementation would be more robust
    if (sscanf(ptr, "{\"generation\":%d", (int*)&pokemon->generation) != 1) {
        return false;
    }

    // Extract other fields...
    // (Simplified - a full parser would extract all fields)

    return true;
}

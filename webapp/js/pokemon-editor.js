/**
 * Pokemon Editor Module
 * Handles Pokemon data editing and UI updates
 */

class PokemonEditor {
    constructor() {
        this.currentPokemon = null;
        this.originalPokemon = null;
        this.initializeElements();
    }

    /**
     * Initialize DOM elements
     */
    initializeElements() {
        // Basic info
        this.elements = {
            generation: document.getElementById('generation'),
            species: document.getElementById('species'),
            speciesName: document.getElementById('speciesName'),
            level: document.getElementById('level'),

            // HP & Stats
            currentHp: document.getElementById('currentHp'),
            maxHp: document.getElementById('maxHp'),
            attack: document.getElementById('attack'),
            defense: document.getElementById('defense'),
            speed: document.getElementById('speed'),
            special: document.getElementById('special'),

            // Moves
            move1: document.getElementById('move1'),
            move2: document.getElementById('move2'),
            move3: document.getElementById('move3'),
            move4: document.getElementById('move4'),
            pp1: document.getElementById('pp1'),
            pp2: document.getElementById('pp2'),
            pp3: document.getElementById('pp3'),
            pp4: document.getElementById('pp4'),

            // Experience & EVs
            experience: document.getElementById('experience'),
            hpEV: document.getElementById('hpEV'),
            attackEV: document.getElementById('attackEV'),
            defenseEV: document.getElementById('defenseEV'),
            speedEV: document.getElementById('speedEV'),
            specialEV: document.getElementById('specialEV'),

            // Gen 2 specific
            happiness: document.getElementById('happiness'),
            heldItem: document.getElementById('heldItem'),
            gen2Section: document.getElementById('gen2Section')
        };

        // Add event listeners
        this.addEventListeners();
    }

    /**
     * Add event listeners to form elements
     */
    addEventListeners() {
        // Update species name when species changes
        this.elements.species.addEventListener('input', () => {
            this.updateSpeciesName();
        });

        // Validate HP doesn't exceed max HP
        this.elements.currentHp.addEventListener('input', () => {
            const current = parseInt(this.elements.currentHp.value) || 0;
            const max = parseInt(this.elements.maxHp.value) || 0;
            if (current > max) {
                this.elements.currentHp.value = max;
            }
        });
    }

    /**
     * Load Pokemon data into editor
     */
    loadPokemon(pokemon) {
        this.currentPokemon = pokemon;
        this.originalPokemon = JSON.parse(JSON.stringify(pokemon)); // Deep copy

        // Basic info
        this.elements.generation.value = pokemon.generation;
        this.elements.species.value = pokemon.species;
        this.elements.level.value = pokemon.level;

        // HP & Stats
        this.elements.currentHp.value = pokemon.currentHp;
        this.elements.maxHp.value = pokemon.maxHp;
        this.elements.attack.value = pokemon.attack;
        this.elements.defense.value = pokemon.defense;
        this.elements.speed.value = pokemon.speed;
        this.elements.special.value = pokemon.special;

        // Moves
        this.elements.move1.value = pokemon.moves[0];
        this.elements.move2.value = pokemon.moves[1];
        this.elements.move3.value = pokemon.moves[2];
        this.elements.move4.value = pokemon.moves[3];
        this.elements.pp1.value = pokemon.movePP[0];
        this.elements.pp2.value = pokemon.movePP[1];
        this.elements.pp3.value = pokemon.movePP[2];
        this.elements.pp4.value = pokemon.movePP[3];

        // Experience & EVs
        this.elements.experience.value = pokemon.experience;
        this.elements.hpEV.value = pokemon.hpEV;
        this.elements.attackEV.value = pokemon.attackEV;
        this.elements.defenseEV.value = pokemon.defenseEV;
        this.elements.speedEV.value = pokemon.speedEV;
        this.elements.specialEV.value = pokemon.specialEV;

        // Gen 2 specific
        if (pokemon.generation === 2) {
            this.elements.gen2Section.style.display = 'block';
            this.elements.happiness.value = pokemon.happiness;
            this.elements.heldItem.value = pokemon.heldItem;
        } else {
            this.elements.gen2Section.style.display = 'none';
        }

        this.updateSpeciesName();
    }

    /**
     * Get current Pokemon data from form
     */
    getPokemon() {
        return {
            generation: parseInt(this.elements.generation.value),
            species: parseInt(this.elements.species.value),
            level: parseInt(this.elements.level.value),

            currentHp: parseInt(this.elements.currentHp.value),
            maxHp: parseInt(this.elements.maxHp.value),
            attack: parseInt(this.elements.attack.value),
            defense: parseInt(this.elements.defense.value),
            speed: parseInt(this.elements.speed.value),
            special: parseInt(this.elements.special.value),
            specialAttack: parseInt(this.elements.special.value),
            specialDefense: parseInt(this.elements.special.value),

            moves: [
                parseInt(this.elements.move1.value),
                parseInt(this.elements.move2.value),
                parseInt(this.elements.move3.value),
                parseInt(this.elements.move4.value)
            ],
            movePP: [
                parseInt(this.elements.pp1.value),
                parseInt(this.elements.pp2.value),
                parseInt(this.elements.pp3.value),
                parseInt(this.elements.pp4.value)
            ],

            experience: parseInt(this.elements.experience.value),
            hpEV: parseInt(this.elements.hpEV.value),
            attackEV: parseInt(this.elements.attackEV.value),
            defenseEV: parseInt(this.elements.defenseEV.value),
            speedEV: parseInt(this.elements.speedEV.value),
            specialEV: parseInt(this.elements.specialEV.value),

            happiness: parseInt(this.elements.happiness.value) || 0,
            heldItem: parseInt(this.elements.heldItem.value) || 0,

            // Preserve other fields
            ivData: this.currentPokemon?.ivData || 0,
            trainerId: this.currentPokemon?.trainerId || 0,
            status: this.currentPokemon?.status || 0
        };
    }

    /**
     * Reset form to original Pokemon data
     */
    reset() {
        if (this.originalPokemon) {
            this.loadPokemon(this.originalPokemon);
        }
    }

    /**
     * Update species name display
     */
    updateSpeciesName() {
        const speciesId = parseInt(this.elements.species.value);
        const gen = parseInt(this.elements.generation.value);
        const name = this.getSpeciesName(speciesId, gen);
        this.elements.speciesName.textContent = name ? `(${name})` : '';
    }

    /**
     * Get species name from ID
     * This is a subset - full implementation would have all 251 Pokemon
     */
    getSpeciesName(id, gen) {
        const gen1Species = {
            1: 'Bulbasaur', 2: 'Ivysaur', 3: 'Venusaur',
            4: 'Charmander', 5: 'Charmeleon', 6: 'Charizard',
            7: 'Squirtle', 8: 'Wartortle', 9: 'Blastoise',
            25: 'Pikachu', 26: 'Raichu',
            94: 'Gengar',
            130: 'Gyarados',
            131: 'Lapras',
            143: 'Snorlax',
            150: 'Mewtwo',
            151: 'Mew'
        };

        const gen2Species = {
            152: 'Chikorita', 153: 'Bayleef', 154: 'Meganium',
            155: 'Cyndaquil', 156: 'Quilava', 157: 'Typhlosion',
            158: 'Totodile', 159: 'Croconaw', 160: 'Feraligatr',
            172: 'Pichu',
            175: 'Togepi',
            249: 'Lugia',
            250: 'Ho-Oh',
            251: 'Celebi'
        };

        // Combine both gens
        const allSpecies = { ...gen1Species, ...gen2Species };

        return allSpecies[id] || null;
    }

    /**
     * Validate Pokemon data
     */
    validate() {
        const pokemon = this.getPokemon();

        if (pokemon.species < 1 || pokemon.species > 251) {
            return { valid: false, error: 'Invalid species ID' };
        }

        if (pokemon.level < 1 || pokemon.level > 100) {
            return { valid: false, error: 'Level must be between 1 and 100' };
        }

        if (pokemon.currentHp > pokemon.maxHp) {
            return { valid: false, error: 'Current HP cannot exceed Max HP' };
        }

        return { valid: true };
    }
}

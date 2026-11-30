#pragma once

#include <array>
#include <string>
#include <vector>

struct Vec2 {
    int x{};
    int y{};
};

enum class EntityType {
    Hero,
    Monster, // generic catch-all for bx_data monsters
    Goblin,
    Kobold,
    GiantRat,
    Skeleton,
    Orc,
    GiantSpider,
    Zombie
};

// Character class for PCs (monsters can ignore this for now)
enum class CharacterClass {
    None,
    Fighter,
    MagicUser,
    Thief,
    Cleric,
    Dwarf,
    Elf,
    Halfling
};

// Monster weapon immunity tiers (B/X): the monster can be harmed only by the
// listed weapon materials. Normal weapons have no effect on any tier.
enum class WeaponImmunity {
    None,          // any weapon wounds this monster
    SilverOrMagic, // silver or magical weapons
    MagicOnly,     // magical weapons only
    FireOnly       // no weapon wounds it; only fire or spells (green slime)
};

enum class DamageType {
    Fire,
    Lightning
};

enum class DeathCause {
    None,
    PhysicalDamage,
    Poison,
    Trap,
    Other
};

struct Abilities {
    int str{};
    int dex{};
    int con{};
    int intelligence{};
    int wis{};
    int cha{};
};

struct Entity {
    static constexpr int MaxSpellLevel = 9;

    std::string name;
    EntityType type{};
    Vec2 pos{};
    int max_hp{};
    int hp{};
    int attack_bonus{};    // +to-hit (melee: includes STR)
    int damage_die{};      // e.g. 6 for 1d6
    int damage_bonus{};    // STR damage modifier (melee)
    int ac{};              // ascending base AC including DEX, excluding shield/buffs
    int morale{};          // 2–12 for monsters; 0 = no morale checks
    bool fleeing{false};   // if true, tries to escape instead of fight
    bool alive{true};
    DeathCause death_cause{DeathCause::None};
    int attacks_per_turn{1}; // number of attacks per turn

    // New: character generation bits
    Abilities abilities{};
    CharacterClass char_class{CharacterClass::None};

    // Treasure carried (monsters)
    int gold_pieces{};

    // Charmed (Charm Person)
    bool charmed{false};

    // Stealth (Thief: Hide in Shadows)
    bool hidden{false};

    // Thief skill percentages (B/X level 1 base values)
    int skill_hide{0};         // Hide in Shadows  10%
    int skill_pick_locks{0};   // Open Locks       15%
    int skill_find_traps{0};   // Remove Traps     10%
    int skill_climb{0};        // Climb Walls      85%
    int skill_move_silent{0};  // Move Silently    20%
    int skill_hear_noise{0};   // Hear Noise      33% (1-2 on 1d6)

    // Duration counters for buff spells
    int shield_turns{0};
    int protection_turns{0};
    int courage_turns{0};      // Remove Fear — +1 atk
    int resist_cold_turns{0};  // Resist Cold — +1 AC

    // Paralysis: 0 = normal; >0 = number of turns the hero cannot act.
    int paralyzed_turns{0};
    int blister_turns{0};
    bool sprays_oil{false};

    // Unconscious (giant vampire bat bite): 0 = awake; >0 = the hero is
    // knocked out for N rounds and a vampire bat may drain blood.
    int unconscious_turns{0};

    // Green slime stuck to the hero: >0 while the hero must scrape it off
    // (a Scrape action) or suffer 1d8 damage each round.
    int green_slime_turns{0};

    // Light / torch
    int torch_turns{60};
    int lantern_turns{0};
    int light_spell_turns{0};

    // Ranged ammunition
    int knives{};
    int darts{};

    // Spell slots by spell level. Index 0 is unused; valid spell levels are 1..9.
    std::array<int, MaxSpellLevel + 1> spell_slots{};
    std::array<int, MaxSpellLevel + 1> max_spell_slots{};

    // Known spell names (for Magic-Users / Clerics)
    std::vector<std::string> spells;

    // Data-driven monster fields (used with EntityType::Monster)
    char glyph{'?'};
    int xp_value{};
    bool undead{false};
    bool has_poison{false};
    bool has_disease{false};
    bool has_paralysis{false};
    bool is_vampire_bat{false};  // giant bat variant: bite causes unconsciousness + blood drain
    bool drains_level{false};    // touch drains one hero level (wight, wraith)
    bool drains_strength{false}; // touch drains 1 STR (shadow)
    bool corrodes_metal{false};  // touch rusts normal metal equipment (rust monster)
    bool green_slime{false};     // contact eats gear + clings (green slime)
    bool splits_on_fire_or_lightning{false}; // fire/lightning slaying hits split it (jellies/puddings)
    WeaponImmunity weapon_immunity{WeaponImmunity::None};
    int count{1};  // number of creatures this entity represents (bat swarms)

    // Equipment (weapon + armor IDs from bx_data.hpp)
    std::array<int, 16> weapon_counts{};
    std::array<int, 4> armor_counts{};
    std::string weapon_id;
    std::string armor_id;
    bool has_shield{false};

    // Supplies
    std::array<int, 20> gear_counts{};
    int rations{};
    int turns_without_food{};
    int oil_flasks{};
    int holy_water{};

    // Monster AI state
    int ai_patrol_x{}, ai_patrol_y{};
    int ai_wander_timer{};
    bool surprise_checked{false};
    bool surprised{false};

    // Lair leader: goblin king / kobold chieftain / orc leader / hobgoblin king.
    // While alive, allied lair humanoids fight with boosted morale; when it
    // dies, their morale breaks.
    bool is_leader{false};
};

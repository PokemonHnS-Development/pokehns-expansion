#ifndef GUARD_CONFIG_HOENN_PLAYTEST_H
#define GUARD_CONFIG_HOENN_PLAYTEST_H

// Hoenn & Seek playtest switches (2.1.2). Turn every one off before a public
// release: hoenn-docs/2.2-plan.md (2.2-36) and tools/hoenn/build_patch.sh,
// which warns while any is on.

// Every challenge setting can be changed mid-game from the PC's challenge
// viewer, both ways. Heart & Soul only lets most of them be loosened (and the
// Nuzlocke RARE CANDY not at all) once the game has started.
#define HOENN_PLAYTEST_UNLOCK_SETTINGS FALSE

#endif // GUARD_CONFIG_HOENN_PLAYTEST_H

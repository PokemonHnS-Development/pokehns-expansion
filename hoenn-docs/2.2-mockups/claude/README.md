# Claude's sprite and Celebi's arrival (2.2-06 mockups)

Drawn by `tools/hoenn/draw_claude_mockups.py hoenn-docs/2.2-mockups/claude --edge <lane B's edge.png>` (its header explains each option). Nothing in the game changed. **Bryan picked C, the Spark** (Nov 29, 5:23 PM CT). 2.2-30 builds Claude from `claude_c.png`; 2.2-11 builds the shrine scene from the storyboard.

## Claude's overworld sprite: `claude_options.png`
Three options, each a full 10-frame HnS sheet (`claude_a/b/c.png`), shown beside GOLD and CELEBI for scale:

| Option | What it is |
|---|---|
| **A, the Gardener** | A repaint of HnS's SCIENTIST (M): cream coat, clay-orange shirt, warm brown hair. A friendly researcher waiting in the garden. |
| **B, the Wanderer** | A repaint of HnS's SCIENTIST (F): long dark-brown hair, a clay-orange coat. |
| **C, the Spark** | Not a person: a small warm light that hovers and pulses over a soft glow on the grass. |

**Claude's default pick is C:** Claude isn't a person, and a light that hovers in THE HEART fits Pangea's mood better than another NPC. It needs no walking frames (Claude doesn't move in 2.2-30), and its colours stay clear of every Pokémon's in the garden. Claude gets its own palette (the next tag after 0x119F), so any option keeps these exact colours.

## Celebi's arrival: `shrine_storyboard.png`
Four panels on the real Ilex Forest map with the real sprites:
1. With every unlock check done, the shrine glows. You check it.
2. CELEBI comes out of the shrine on (32,37), where HnS's own second Celebi appears, and looks at you.
3. It circles you, and the forest fades to white (`fadescreenswapbuffers`, so the night tint survives: CLAUDE.md, full playtest note).
4. You land in THE EDGE's glade (lane B's 2.2-12 map: the path's end at (27,47)), with CELEBI beside you. It stays there; talking to it takes you home.

Lines are drafts until the dialogue pass (2.2-33).

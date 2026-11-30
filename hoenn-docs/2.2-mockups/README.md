# Pangea mockups (2.2-05)

One image per biome, painted by `tools/hoenn/gen_pangea_mockups.py` from the terrain sketch in
`data/hoenn/pangea/mockups/<biome>.json` (its header explains the painter). Every block is a real
block of an existing layout, picked by its 3x3 neighbourhood, so what you see is what the map part
(2.2-12..23) builds; the `.bin` next to each sketch is that block array.

**For Bryan:** say what to change in words ("pond bigger and rounder", "no plateau") and the sketch
gets redrawn. Names are working names; give each biome its real name here.

| Biome | Size | Built from | Notes |
|---|---|---|---|
| THE EDGE (`edge.png`) | 64 x 56 | Route 43, Route 42, Lake of Rage | Meadow where Celebi lands (the glade at the bottom middle, where the path ends). North gap to OLD FOREST, east gap to RIVERLANDS. Pond in the west, a plateau in the north-east, tall-grass bands for the night groups. Built in 2.2-12 (pond reshaped from a cross to an uneven outline). |
| OLD FOREST (`forest.png`) | 66 x 60 | Ilex Forest | Dense trees with winding clearings, two forest ponds, flower patches. South gap to THE EDGE, east gap to CAVERNS. Built in 2.2-13 (pond corners fixed by hand, a rock in each pond). |
| DUNE SEA (`dunes.png`) | 64 x 60 | Route 111 (both layouts) | Open sand ringed by desert cliffs, scattered boulders, darker sand drifts. West gap to HIGHLANDS. |
| HIGHLANDS (`highlands.png`) | 64 x 58 | Route 114, Route 115 | Grass terraces between mountain rock, a tarn, tall grass. Gaps to FROSTREACH (north), EMBER PEAKS (west), DUNE SEA (east), CAVERNS (south). Draft: the rock still reads flat. 2.2-14 cut the passes and north valley down to the meadow so the gaps are reachable. |
| EMBER PEAKS (`ember.png`) | 64 x 56 | Mt. Chimney | A lava crater at the top, rock terraces and outcrops, ash trees on the lower slopes (a big grove in the south-west thinning to the east). East gap to HIGHLANDS. Draft: the crater's south shore has no rim yet. |
| FROSTREACH (`frost.png`) | 64 x 56 | Route 50 | Snow-laden pines all round, a frozen lake in the north-west, a packed-snow path winding south to HIGHLANDS, snowy tall grass. Pines are stacked in columns that start on any row, so the painter takes their phase from the nearest pine (`phase_tiles`). |
| RIVERLANDS (`riverlands.png`) | 64 x 56 | Route 119 | A waterfall off a northern bluff, the river widening south through jungle trees and wide tall-grass meadows, a sand path down the west bank. West gap to THE EDGE, east gap to THE SHORE (rows 24-27). |
| THE SHORE (`shore.png`) | 64 x 56 | Routes 105-107, Dewford | A long beach curving round a bay, trees inland, a rocky headland in the north-east, a sandbar island, rocks in the open sea (where you Dive to THE DEEP). West gap to RIVERLANDS (rows 24-27), north gap to SUNKEN RUINS. |
| THE DEEP (`deep.png`) | 64 x 56 | Underwater Routes 124, 126, 127 | Trenches winding through the rock, seaweed beds in the hollows. You surface at the four trench ends; the north-west one comes up in THE SHORE. |
| CAVERNS (`caverns.png`) | 64 x 56 | Dark Cave (both sides), Union Cave 1F | Chambers between rock pillars, an underground lake and a smaller pool in the south-west. East gap to SUNKEN RUINS, south gap toward OLD FOREST, the HIGHLANDS ladder in the north. Draft: walls are one tier high. |
| SUNKEN RUINS (`ruins.png`) | 64 x 56 | Ruins of Alph (outside) | The old ruin floor flooded into one wide pool around rock mesas; the ruin chambers and statues go on the mesas in the map part. West gap to CAVERNS, south gap to THE SHORE, east gate to THE HEART (rows 26-29). |
| THE HEART (`heart.png`) | 56 x 42 | Faraway Island (inside), Route 119 | The garden at the centre: a horseshoe pool round an island of flowers, ringed by flowers, tall grass and jungle trees. The west gate from SUNKEN RUINS (rows 22-25) walks straight onto the island, where CLAUDE waits (2.2-30). Closed until every biome is visited. |

`overview.png` (`tools/hoenn/draw_pangea_overview.py`) puts the twelve on the ring with the ways between them; biomes without a mockup yet are coloured boxes.

**Known limits of the painter:** it matches each block's 3x3 neighbourhood by class, so it can't tell a cliff face from a cliff top: mountains and plateaus read flat, and ponds come out blocky. The map parts fix those by hand where they matter.

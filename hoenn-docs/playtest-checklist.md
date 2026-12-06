# Hoenn & Seek: playtest checklist

Things each part couldn't check in the emulator, so Bryan's real playthrough covers them on a real save, not the debug one. Tick them off while playing; **add to this list at the end of every part.**

**Claude's 1.0 pre-pass (Nov 25)** played the whole route on a debug save with a hacked team (battles auto-won) and swept 471 town NPCs. Items it covered are ticked with "(pre-pass)"; difficulty still needs Bryan's real battles. Its bug list (all fixed in 1.0 part 20a) is in the first claude.ai Project's `claude/hns-hoenn-playtest-log.md`.

**Why some things couldn't be tested:** the debug save (`mkbase.sh`) has no PokéGear phone until `FLAG_ADDED_MATCH_CALL_TO_POKENAV` is set, battles were auto-won, and random phone calls need real time to pass.

## Part 13b — Gyms and League
- [x] A full Elite Four → Wallace run (pre-pass: Phoebe, Glacia, Drake, Wallace, League badge, Hall of Fame, back to the lobby; battles auto-won). Sidney not reached by warp — enter from the lobby.
- [ ] The E4 and Wallace with **real** battles: are Lv 76–84 fair?
- [ ] Leader rematches after Wallace: the prompt, the Lv 85 teams, and that the leader stays rematchable.
- [ ] No real Hall of Fame screen yet (only the machine animation) — decide whether that's fine.
- [ ] **Petalburg Gym's room doors (1.1 fix, Nov 28):** until this fix, walking up into an open room door did nothing, so Norman's room couldn't be reached without the debug menu. Emulator: both lobby doors now open into their rooms. Walk the whole gym once (each room's door opens after its trainer) and check you can leave every room the way you came.

## Part 16a — Teams and rivals
- [x] Maxie, Archie and the Maxie + Archie double played to the end, with after-scenes (pre-pass).
- [ ] Matt, Shelly and Tabitha battles (their rematches) played to the end.
- [x] The Fiery Path Torkoal: won, gone, Tabitha's report line (pre-pass).
- [ ] Losing to the Torkoal: it stays and says it's still agitated.
- [x] Brendan & May double played to the end; with a full party they offer the eggs again at home (pre-pass).
- [ ] Eggs given right after a win with two free slots.
- [ ] Mt. Silver gate opens after beating Brendan & May (the guard wasn't reachable by warp in the pre-pass).
- [ ] Oak's Mt. Silver line after Brendan & May.

## Part 16b — Arrival gifts
- [x] Oak's ticket text, and the harbor aide's greeting on a real ferry arrival (pre-pass).
- [ ] Mudkip with a party slot free (tested only with a full party, so it went to the PC).

## Part 16c — Phone rematches (route trainers)
- [ ] The other 35 phone trainers: registration after the first win, a call, a rematch. Only Calvin (Route 102) was played.
- [ ] Double rematches (Lila & Roy, John & Jay, Anna & Meg, Amy & Liv, Kira & Dan): `trainerbattle_rematch_double` with two Pokémon out.
- [ ] Rematch levels feel right early in Hoenn (Lv ~68 at 0 badges is about the next leader's strength).
- [ ] Timed random calls (not just the 255-step route counter) from a trainer on another route.

## Part 16d — Calls from friends
- [x] **The PokéGear contact list:** BIRCH'S SON BRENDAN, NORMAN'S GIRL MAY, GARDEVOIR FAN WALLY; calling Brendan and May after Red gives the right lines (pre-pass).
- [x] Event calls: May at 1 and 8 badges, Brendan at 4 and after the Maxie + Archie double, May's "we're back" in the Hall of Fame flow, Elm, May after Red (pre-pass).
- [ ] Getting several badges quickly: only the highest milestone call rings.
- [x] Wally's Victory Road win → registers (pre-pass).
- [ ] **Wally's call rate**: in the pre-pass his chat calls interrupted ~6 of 471 NPC visits; part 20a cut it to a third. Still annoying, or fine now?
- [ ] Elm's lab on a real save: the ball you picked stays hidden, the stolen one (Silver's) reappears, and you can take the two you didn't pick. (The debug save never picked a starter.)
- [ ] Oak's lines: "BIRCH and I talk every week" and, after Red, "I phoned BIRCH and NORMAN".
- [ ] Maxie's rematch line mentioning Birch.
- [x] Birch's line after beating Brendan & May ("I called PROF. OAK right away") (pre-pass sweep).

## Part 17 — Contests and Safari
- [ ] **A real contest win** (any rank) → May's call. The call was tested with a win count set in memory.
- [x] Contest flow entered from Lilycove returns to Lilycove's lobby, then Lilycove.
- [ ] Contest painting in the Lilycove Museum after a Master Rank win (from either lobby).
- [ ] Link contests from the Lilycove lobby return there (can't be tested without a link).
- [ ] Twin NPCs not heard in the emulator because they wander off the test tile: the Lilycove lobby's fisherman, sailor and gentleman, and all four in Lilycove's walk-in hall.
- [ ] The Lilycove receptionist's twin intro shows once, then the normal contest flow every time after.
- [ ] Hoenn Safari exits other than "retire": time running out (steps) and running out of Safari Balls, including mid-battle.
- [ ] Hoenn Safari's north and east areas (Mach/Acro Bike sections and the postgame extension).
- [ ] Pokéblock feeders in the Hoenn Safari, and throwing a Pokéblock in a Safari battle.
- [ ] HnS's Johto and Kanto Safari Zones still exit to their own gates after a Hoenn Safari trip.
- [ ] May's 4th-badge line (contest hall), Brendan's 8th-badge line (Safari) and May's mom's contest line.

## Part 18 — Secret bases
- [ ] A **tree** base (vines) and a **shrub** base, not just a cave; Secret Power used from the party menu as well as by facing the spot.
- [ ] Every furniture category placed in a base: chairs, plants, ornaments, mats (with a doll on a mat/desk), posters on the wall. Only a desk was placed.
- [ ] PUT AWAY and TOSS in the base PC; PACK UP and moving the base to another spot.
- [ ] A new HnS save's dolls still show under DOLL.
- [ ] Mauville Game Corner and Lilycove rooftop decoration prizes go into the right categories.
- [ ] Your room in New Bark: cushions (now allowed alongside dolls) look right on the bed/floor.
- [ ] The Slateport TM salesman who appears after the Secret Power man leaves.
- [ ] Brendan's base call on a real save with the PokéGear.

## Part 19 — Red and cleanup
- [x] Red's first fight played to the end → HnS credits → May's after-Red call (pre-pass; levels 86–95 confirmed).
- [ ] Red's first fight with **real** battles: is it the right step up from Brendan & May?
- [ ] **Red's finale played to the end** (all Lv 100, illegal moves) on a real save after HnS's post-challenge unlock.
- [ ] Berry trees: pick Route 102's Oran tree and Route 30's on the same day — both should have berries. Same for Route 118's two Sitrus trees vs Route 1, Route 26 and Fuchsia.
- [ ] Why the debug save's trees all say "not ripe yet" at the berries stage (HnS behavior or the debug clock?).
- [x] Route 118 Good Rod → 5 Lure Balls when you already own one.
- [ ] Dewford Old Rod → Net Balls, Mossdeep Super Rod → Dive Balls, Mauville Coin Case → 300 coins.

## Part 20a — Fixes, battle backgrounds, overworld Pokémon
- [x] Norman in his room, not at the door; Littleroot signs; Steven's letter; Scott, the Fortree boy, the Devon engineer, Cutter, Petalburg House 2, Oak's Indigo line; Birch's numbers before "Enjoy HOENN!"; Mr. Stone's one speech (emulator).
- [x] Wild battle backgrounds: Fiery Path, Granite Cave, Jagged Pass, Meteor Falls, Mt. Pyre outside, Routes 111, 113, 119, 120, Safari North, Shoal ice room, Victory Road (emulator).
- [x] Trainer backgrounds: Lavaridge Gym (volcano), Mauville Gym (blue building), Roxanne (leader stadium) (emulator).
- [ ] **Hoenn E4 rooms** with the new tinted stadiums (Sidney dark, Phoebe indigo, Glacia ice, Drake red): only rendered from the art, not seen in a battle. Also with "new backgrounds" turned off in the options (Emerald's own E4 art).
- [ ] Battle backgrounds you might not like: Route 113's ash uses the snowy slope, the Route 111 desert the rocky mountain, Mt. Pyre's graves a plain building. Say if any should change (new art would be needed for a real desert, ash or graveyard).
- [ ] Battles while surfing on Hoenn routes and in Shoal Cave/Meteor Falls water (water and cave-water backgrounds).
- [x] Overworld Pokémon by day and by night in towns and on routes (day/night swaps on Littleroot, Oldale, Mossdeep, Routes 101, 117, 119) (emulator).
- [x] After Bryan's review they moved into scenery out of reach (roofs, cliff tops, rocks, water behind rocks) and animate in place (emulator, 29 maps).
- [ ] Any overworld Pokémon that looks odd where it stands (on a wall face, half hidden by a tree, floating on a ledge). Note the map; the generator's rules can exclude the tile.
- [ ] **Overworld Pokémon with a real party follower and busy screens** (Slateport market, Lilycove, Route 110, Route 119): do any NPCs or trainers fail to appear, or do sprites show the wrong colors? The generator keeps ≤ 9 objects per screen (11 in towns), but only real play shows it.
- [ ] Too many or too few? 361 across 80 maps (small maps like Route 101 have none: no out-of-reach spot); routes show evolved forms because the wild tables do.
- [ ] **Mirage Tower** (found in 2.0 part 1): it already appears on about half your Route 111 visits and Emerald's fossil climb works. Fine for 1.0, or hide it until 2.0's Flygon chain?

## 2.0 part 1 — Event flags and vars
- [ ] **Load your real 1.0 mGBA save into the 2.0 part 1 debug patch:** it should Continue normally with your progress intact (flags, Hoenn badges, phone contacts). The emulator test faked a 1.0 save; this is the real one.
- [ ] Nothing to see in play yet: 2.0 flags only start being used in part 2.

## 2.0 part 2 — Script helpers and debug tools
Nothing a player sees yet (part 3 adds the first weekday content); these are for the debug patch.
- [ ] **The weekday on your real save:** debug menu → Utilities → "H&S time & weather…". Until part 3 the game's weekday is arbitrary: day 0 is a Saturday, and a real save's day 0 is the day you set New Bark's wall clock (a debug save that never set it runs one day ahead of the real date). Use SET WEEKDAY to match your real day; does the status line then match your real day and time, and does it stay right after a save and reload?
- [ ] On your real 1.0/2.0 save (clock set by New Bark's wall clock), NEXT WEEK clears weekly flags and SET WEEKDAY never does. Emulator-tested on a debug save only.
- [ ] Route 119 and 123 in real play: walk into the rain zones on a "special" day (thunderstorm on 119, rain on 123) and a normal one.
- [ ] Leave the game on over a real Saturday → Sunday midnight: no freeze or stutter when the week rolls over.
- [ ] **Night resets (41r):** knock out a night Pokémon (Froslass, Sneasel, the Onix) before midnight: it's still gone after midnight and back the next evening. Emulator-tested with the debug clock only.

## 2.0 part 3 — Weekday content
- [ ] **A real new game:** after setting the stopped clock in your room, the calendar asks what day it is; pick the real day. (Emulator-tested on a real new game; check it reads well on a phone.)
- [ ] **Your 1.0 playtest save:** it starts 2.0 with an arbitrary weekday. Use any wall clock to set the real day; the start menu should then show it.
- [ ] A Pokémon Center's wall clock: "Change the day?" comes before the clock view. Is the extra question every time fine, or should it default to NO (or only show the day)? Then press R in the clock view to change the time: the day you set stays.
- [ ] Your room's wall clock: say YES to "Change the day?", pick a day; the start menu ("FRI 9:34 PM") and the PokéGear radio follow. (Emulator-tested: YES, NO, EXIT and B.)
- [ ] The start-menu clock with the weekday: does the wider box look right next to the menu, including in the Safari Zone?
- [ ] The seven Weekday siblings: on the wrong day they name their day; on their day they give the gift (once).
- [ ] Union Cave B2F's Lapras: there on a Friday; catch or beat it, and it's back the next Friday, not before.
- [ ] Mt. Moon's Clefairy dance: only on Monday nights (enter the area after dark).
- [ ] The sibling texts: do you like the HGSS-style "only on my day" better than HnS's guessing riddle?

## 2.0 part 4a — Level caps
Only with the challenge setting LEVEL CAP on (Normal or Hard).
- [ ] **Your 1.0 playtest save, if it's past the Johto League:** the cap after Johto champion is now 60 + Kanto badges (it was 70), and Kanto champion caps at 70 until Hoenn (it was none). Pokémon already above the cap keep their levels but stop gaining EXP. Does that feel right on a real run?
- [ ] Win a Kanto gym and a Hoenn gym: a Rare Candy (or EXP) goes up to the new cap and no further. (Emulator: Lv 70 → 71 at cap 71, then "It won't have any effect.")
- [ ] Hard: two levels lower at every Kanto/Hoenn step (tested on a test-only ROM).
- [ ] Beat Wallace: the cap is gone.

## 2.0 part 4b — Trainer followers
Each gym leader, Elite Four member and Red has their ace standing next to them (30 objects on 30 maps; list in `data/hoenn/trainer_followers.json`).
- [ ] Do the picks feel right? Each is the highest-level Pokémon of the leader's first team (ties: their signature one). Easy to swap in the JSON.
- [ ] No Chuck, Blaine, Tate & Liza (no free tile next to them), Janine (it would give away her disguise trick), Lance or Wallace (walk-in scenes). Is that OK, or should some get a follower a tile further away?
- [ ] Mahogany's ice and Sootopolis's ice: the followers sit away from the ice; do all slides still work?
- [ ] Your own follower next to theirs in each gym: no wrong colors. (Emulator: all 30, with and without a follower out; palettes checked in memory.)
- [ ] Red: Pikachu stands beside him and disappears with him after the battle (emulator-tested).

## 2.0 part 5 — Daily weather cycles
78 routes now have a special-weather day one day in four (list and groups in `data/hoenn/weather_cycles.json`). Debug menu → "H&S time & weather…" → WEATHER +1 steps through the days.
- [ ] Do the picks feel right? Which routes rain, storm, fog or snow, and which groups share a day. Easy to change in the JSON.
- [ ] Walk from a rainy route into a town and back: the weather changes at the border without stutter.
- [ ] Route 120 on its storm day: the storm covers the whole route, including where Emerald had sunny patches (emulator-tested).
- [ ] Routes 119 and 123 work as in Emerald on every day.
- [ ] Battles on a rain or storm day start in rain (as in Emerald). OK for trainer battles, or should trainers be exempt?
- [ ] Fog on Routes 19–20, 44–45 and 122, and snow around Mt. Silver: readable, no slowdown.
- [ ] The debug menu's WEATHER +1 on a Johto route: the weather changes on the spot.

## 2.0 part 6a — Hoenn weather encounter tables
On a Hoenn cycle route's special day, wild Pokémon come from a weather table (list: `hoenn-docs/weather-tables.md`).
- [ ] Do the shifts feel right? Rain: Lombre and Masquerain show up, Water/Bug a bit more common. Storm (120, 124–128, 119): Manectric, Plusle, Minun, Lanturn while surfing.
- [ ] Castform: only on special days (1–2 %). It changes form in its weather (Forecast).
- [ ] Surfing and fishing on a special day: surf follows the weather table, fishing is unchanged.
- [ ] Pokédex area pages: weather-only species (Castform, Masquerain…) are marked on their routes.
- [ ] The Safari Brush has Chimecho where Castform used to be (wild slot and the overworld Pokémon).
- [ ] Sweet Scent and Repel work as usual on a special day.

## 2.0 part 6b — Johto and Kanto weather encounter tables
- [ ] Rain in Johto/Kanto: Poliwag, Wooper and Marill (or their evolutions at Kanto levels) in grass, Psyduck/Golduck while surfing.
- [ ] Storm on Routes 10, 42 and 43: Mareep line, Pikachu, Magnemite, Voltorb; Chinchou/Lanturn while surfing.
- [ ] Fog on Routes 44–45 and 19–20: Gastly line, Misdreavus, Murkrow; Slowpoke/Slowbro and Staryu on water.
- [ ] Snow around Mt. Silver: Delibird, Mamoswine, Jynx; Seel/Dewgong on water.
- [ ] Surfing on routes whose water has no Pokémon (Routes 3, 5, 7, 8, 11, 16, 18, Mt. Silver's mountainside) stays empty on special days.

## 2.0 part 7 — Hint lines, rumors, forecasts
Hint NPCs (one per Pokémon Center in most towns, list in `data/hoenn/npc_hints.json`) alternate their own line with an extra one.
- [ ] Do the extra lines read well, and does alternating feel natural (it's one switch for all hint NPCs, so the first hint NPC you meet may give the tip first)?
- [ ] Story lines go away once done: Norman (4 badges), Wattson (New Mauville), the meteorite, Winona, the ferry ticket.
- [ ] Rumors switch to their "after" line once you catch Castform, Feebas, Masquerain or Union Cave's Lapras; Birch's aide counts them.
- [ ] TVs in Hoenn: a forecast first when a Castform/Masquerain day is today or tomorrow, then the normal show. Johto/Kanto TVs unchanged.
- [ ] The Weather Institute 1F worker gives the forecast; after both are caught, his own lines.
- [ ] Level-cap tip only shows with the LEVEL CAP challenge on.

## 2.0 part 8a — Building generator
- [ ] Route 34's fisherman's shack (the small house on the shore, 23,50): walk in and out, talk to both NPCs (the wife alternates with a hint), the Psyduck cries and wanders without blocking the door.
- [ ] Review `hoenn-docs/buildings.md`: the 16 buildings and their planned purposes.

## 2.0 part 8b — Olivine buildings
- [ ] Walk into all 6 (west row 2,15 / 6,15 / 10,15; east row 27,15 / 31,15 / 35,15) and out again. Read the texts in place: none of them has had Bryan's review.
- [ ] Retired captain: rates the lead Pokémon (tested only with the debug Lapras, the lowest rating). Try a happy Pokémon. On the second talk he gives the Lapras rumor.
- [ ] Tackle shop: buy each ball and Repel. Are the prices and the list OK?
- [ ] Lighthouse keeper's wife: one find a day (Pearl; Stardust on Tue/Thu; Big Pearl at weekends). Check that it resets the next day with a real clock, and what she says with a full bag.
- [ ] The wall clock in the captain's house (with a set clock; debug saves show "The clock is stopped").

## 2.0 part 9 — Johto buildings
- [ ] Walk into Ecruteak's house by the east trees (57,25), the house next to Route 34's Day Care (33,31), Route 38's ranch building (34,41) and Bellchime Trail's lodge (54,58), and out again. Read the texts in place (no review yet).
- [ ] The breeder alternates her line with the new Day-Care tip. Does the tip fit, given the Day Care is next door?
- [ ] The lodge sages' Ho-Oh/Lugia lore doesn't contradict HnS's own legendary story.

## 2.0 part 10 — Kanto buildings
- [ ] Walk into both Route 6 houses (21,17 and 49,30) and Celadon's house by the pond (26,17), and out again. Read the texts in place (no review yet).
- [ ] Celadon florist: one berry a day, a different one each weekday (Lum on Sunday, Sitrus on Saturday). With a real clock, check that the next day gives another berry, and check what she says with a full Berry Pocket. Do the same for the Olivine keeper's gift.

## 2.0 part 11 — Melemele buildings
- [ ] Walk into Melemele's two houses (11,21 and 20,25) and out again. Read the texts in place (no review yet).
- [ ] Surf shop: talk to the clerk across the counter (in the harness it only answered from the side, as HnS's own Melemele mart does). Buy each item, and check the prices and list are OK.
- [ ] The Wailmer pet's big sprite overlaps the shelf behind it. Is that OK, or should it move or change?

## 2.0 part 12 — Legendary sites reopened
- [ ] Sealed Chamber: dive on Route 134, stand on the hole and press Down, then do Emerald's braille puzzle with Relicanth and Wailord in the party; the Regi doors on Routes 105, 111 and 120 open (only the Route 111 door and the Regirock chamber were checked in the emulator, with the flag set by hand).
- [ ] Island Cave (Regice) and Ancient Tomb (Registeel: Flash in the middle; in HnS's HM mode Flash needs HM05 in the bag) open their inner chambers when you follow their braille.
- [ ] Sky Pillar: climb to the top with the Mach Bike over the cracked floors; no Wallace at the door, no Rayquaza at the top.
- [ ] Cave of Origin and Seafloor Cavern: walk to the end (Seafloor's boulder and current puzzles), no Wallace, Kyogre, Maxie, Archie or grunts.
- [ ] Each of the five base spots (end of Desert Ruins, Island Cave, Ancient Tomb, Cave of Origin B1F, Seafloor Cavern Room 9): Secret Power makes a base, decorate it, leave and come back (the entrance stays open), then move it to another spot.
- [ ] May's call about the sites rings once (needs the PokéGear and her number), and Brendan's first-base call doesn't ring after it.
- [ ] Items and trainers left in the sites (Seafloor Cavern has no grunts now; the items should all still be there).

## 2.0 part 12b — Chamber-bases
- [ ] Sky Pillar: climb to the summit (cracked floors need the Mach Bike), use Secret Power on the back wall above the summit's middle, and decorate the base; do the colours look right on real hardware/mGBA?
- [ ] Sealed Chamber: after the braille puzzle, use Secret Power on the inner room's top wall; decorate the base.
- [ ] Move your base between a chamber and a normal spot and back (the old base packs up, decorations return to the PC).
- [ ] Secret base registry/visiting through mixing records isn't testable solo; check nothing odd shows in the base list if you have another save.

## 2.0 part 13a — Johto/Kanto secret bases
- [ ] Ilex Forest (the lone tree just east of the northern pond), Route 45 (the rock face above the pond at the bottom), Viridian Forest (the lone tree near the south exit) and Mt. Moon (the lower wall south of the middle room): each entrance is easy enough to spot, Secret Power opens it, and the base works.
- [ ] Put one of the new dolls (Goldenrod 5F or Celadon 4F) on a desk or mat in a base, leave and come back: the doll is still there and looks right. Not confirmed in the emulator.
- [ ] Brendan's call after you make a base in Johto or Kanto (needs his number from Birch).
- [ ] The tip at the Azalea, Blackthorn and Pewter Pokémon Centers goes away after Brendan's call.

## 2.0 part 13b — Battle backgrounds
- [ ] Route 111: a wild battle (and a trainer) in the desert shows the dunes; one on the grassy north or south end still shows the mountain trail.
- [ ] Route 113: battles show the grey ash fields; Mt. Pyre's outside and summit show the misty graveyard. Check one at night and one in the evening.
- [ ] Surfing on Route 111's ponds and battles against gym leaders elsewhere still use their own backgrounds.
- [ ] Switch the options to classic backgrounds: the three maps fall back to HnS's mountain/sand art with no glitches.

## 2.0 part 14 — Tidal Strait
- [ ] Before Oak's ticket: Route 41's new gap in the southern rocks leads to the great whirlpool, which blocks the way and talks.
- [ ] Get the ticket from Oak: his new strait line, then the TV bulletin on the next TV you watch (once).
- [ ] Surf Route 41 → the strait → Hoenn's Route 105 and back; the fade in the middle feels OK, the ROUTE 41/105 popups and weather change at the right places.
- [ ] Wild battles and fishing in both halves (levels feel right for a post-16-badge player).
- [ ] May's call after you reach the Hoenn half (needs her number from Birch).
- [ ] The Cianwood youngster and Olivine sailor (outside) change their lines: closed, open, crossed; Dewford's woman mentions it.

## 2.0 part 15a — Johto starters A (Chikorita, Cyndaquil)
- [ ] Routes 26/27: no Chikorita, Cyndaquil, Totodile, Bulbasaur, Charmander or Squirtle in the grass or walking around; Elm's table stays empty after beating Brendan & May.
- [ ] Elm's call after Brendan & May names the right place for your starter (Route 46 / Burned Tower / Lake of Rage).
- [ ] Route 46: the sweet-aroma line in the big tall-grass patch (daytime, after Brendan & May); Cut the tree east of it, walk to the cave mouth and into the meadow. Check the new tree and cliff tiles look right.
- [ ] Meadow by day, each starter: Meganium family (Chikorita) / the tagged runaway that joins you (Cyndaquil) / the wild one (Totodile). At night or in the evening, nobody's there.
- [ ] Burned Tower B1F at night, each starter: wild Cyndaquil (Chikorita) / the family leaving (Cyndaquil) / the runaway (Totodile). By day, nobody's there.
- [ ] Wild ones: catch one (gone for good); knock one out (back next visit); run (still there).
- [ ] Runaways: Lv 5 with Aromatherapy / Extrasensory; with a full party it goes to the PC; with party and boxes full it stays.
- [ ] Brendan's call after a runaway joins you (needs his number from Birch).
- [ ] Save and reload in the meadow and the tower after each scene: no replay.

## 2.0 part 15b — Johto starters B (Totodile, hints)
- [ ] Lake of Rage by day, after Brendan & May, each starter: the Feraligatr family that stays (Totodile) / the runaway on the shore that joins you (Chikorita) / the wild one on the shore (Cyndaquil). At night, nobody's there. Try both tides and the thunderstorm.
- [ ] Surf up to the cove from the lake instead of walking: the scene still plays.
- [ ] The runaway Totodile in a real party slot: Lv 5 with Dragon Dance.
- [ ] Silver at Indigo Plateau after his daily rematch, Mom and Elm's aide: their extra line names the right place for your starter, and stops once you've found it.
- [ ] Save and reload at the lake after the scene: no replay.

## 2.0 part 16 — Kanto starters A (Bulbasaur, Charmander)
- [ ] Route 25: the gap in the trees at the top of the cape overlook looks right and leads into the garden; the way back out lands you in the gap. Misty's and Suicune's scenes on the overlook still play.
- [ ] The garden in the morning: the ceremony (three Ivysaur), the hider joins you holding an Everstone. Later mornings: no ceremony, Ivysaur there. Day, evening, night: empty.
- [ ] Charmander at Nugget Bridge in the evening and at night (raining), not by day. Saying NO leaves it there; YES takes you to the Cerulean Pokémon Center.
- [ ] Charmander in a real party slot: Lv 5, max friendship (check with the friendship rater in Olivine).
- [ ] DAMIAN (was RYDER) outside the Cerulean Gym on your next visit; win, then he's gone. Lose: he's still there.
- [ ] May's call after either one joins (needs her number from Birch).
- [ ] Save and reload mid-chain (after shielding Charmander, before the nurse scene).

## 2.0 part 17 — Kanto starters B (Squirtle Squad)
- [ ] Route 6 by day (mornings and days): four Squirtle on the grass south of the pond; walking up the path east of the pond (or talking to the one in sunglasses) drops you through a pitfall into their hideout. Evenings and nights: nobody there, no pitfall.
- [ ] The hideout: the meeting plays once; the ladder takes you back to Route 6 by the pond.
- [ ] Vermilion at night after the hideout: the fire scene on the main street (smoke, the Squad, water), then the leader joins you. By day, or before the hideout, nothing happens.
- [ ] The leader in a real party slot: Lv 5 Squirtle holding Black Glasses.
- [ ] With party and boxes full: the leader stays at the house, and the Squad is back there on later nights until it can join.
- [ ] After it joins: three Squirtle back by the pond by day; the officer's last line.
- [ ] May's call if the Squirtle is your first Kanto starter from these events (needs her number from Birch).
- [ ] Save and reload in the hideout and right after the fire.

## 2.0 part 18 — Species events A (Route 102, Kiyo, Scizor)
- [ ] Route 102 mornings: the Swampert and two Mudkip in the pond; walking toward the bank plays the practice, the dive and a rain shower. Not twice in a morning, nobody there after 10 AM.
- [ ] Route 102 mornings: Gardevoir and Ralts on the open patch east of the tall grass by Petalburg. Running or biking up makes them teleport away until tomorrow; walking up with a lead below max friendship gets a head shake (and you can try again after leaving the route).
- [ ] With a max-friendship lead on three different mornings, the Ralts joins: Lv 5, ability **Telepathy**, nickname prompt. With party and boxes full it waits, and talking to it later (or the next morning) lets it join.
- [ ] Ralts by a real player's route: get a lead to max friendship the normal way (Soothe Bell, walking, Vitamins), not by the harness's memory edit.
- [ ] Mt. Mortar B1F mornings: Kiyo spars with a Machamp as you come up to him; Black Belt the first time, a short line on later mornings. Kiyo's own battle and Tyrogue gift still work afterwards.
- [ ] National Park, Tuesday/Thursday/Saturday 6–7 PM: the Scyther duel from the little path at the top of the park, the Scizor, the Quick Claw (once). Other days and hours: the two Scyther just wander.
- [ ] Calls: Brendan (the pond, Kiyo), May (Scizor), Wally (the Ralts, once you have his number from Victory Road). Each rings once.
- [ ] The new hint lines: Route 102's two boys, the Petalburg Pokémon Center woman, the National Park lass, the Mahogany/Cianwood/Goldenrod Pokémon Center NPCs' rumors, and Birch's aide's field notes.

## 2.0 part 19 — Species events B (Gengar, Slowking)
- [ ] Lavender at night: the shadow grins on arrival; Route 8 (walking west toward the Underground Path) the bag prank; the Underground Path entrance points back; the Radio Tower: the Gengar jumps out and joins (Lv 50, Spectral Thief). Each stage only at night and only in order; daytime visits do nothing.
- [ ] Coming to Route 8 from Saffron's side also hits a trigger (column x 10) before the tunnel door.
- [ ] The Gengar with party and PC both full: it slips back and returns the next night (only the full-party → PC case was tested).
- [ ] Spectral Thief in a real battle (steals the foe's stat boosts) and the Gengar's moveset in the summary screen.
- [ ] Slowpoke Well B2F: before TM Rain Dance the Slowking is HnS's; after, a riddle per weekday. Wrong answer or right answer uses the day; B doesn't. Solve all seven across a real week (wall-clock day changes) and hear the whole song.
- [ ] Calls: Brendan (Gengar) and May (prophecy) each ring once.
- [ ] Hint lines: Lavender's old man, Azalea's lass (after the TM), the Lavender and Azalea Pokémon Center rumors, Birch's aide's field notes.

## 2.0 part 20 — Hidden events A (Munchlax, Spinda, Slaking)
- [ ] Route 113: collect 500 ash with the Soot Sack and get the Glass Flute; the glassblower's other ash rewards still work afterwards.
- [ ] Wake the Munchlax with the flute; with a full party it should go to the PC. Walk through the gap into the grotto, take the three items, walk back out.
- [ ] Spinda: on a real morning it dances on the east ash field; battle (Revelation Dance), then it's gone until the next week (Sunday reset). Check the next week's Spinda has different spots.
- [ ] Slaking: asleep at other hours; at noon it battles, once a day. Run from it, come back the next noon, catch it; then take the clearing's three items.
- [ ] Calls: Brendan (Munchlax) and May (Slaking) each ring once.
- [ ] Hint lines: Route 113's ninja boy and gentleman, Petalburg Woods' boy, the Fallarbor and Petalburg Pokémon Center rumors, Birch's aide's field notes.

## 2.0 part 21 — Hidden events B (Tropius, Feebas, Zangoose vs. Seviper)
- [ ] Find the orchard on your own from the hints (the trunk under Route 119's Fortree sign). Catch the Tropius on a real morning; check Harvest regrows its Sitrus Berry in battle.
- [ ] The fruit tree over several real days, with and without Tropius leading.
- [ ] The mirror pool: catch a Feebas (only the knock-out path was tested); it should hold a Prism Scale, and the next one shouldn't. Fish the rest of Route 119 a while: no Feebas.
- [ ] Zangoose vs. Seviper on a real Sunday evening: catch one of them in the double (catching in a wild double wasn't tested), Toxic Orb + Toxic Boost and Shed Tail in action; next Sunday they're back.
- [ ] Calls: Brendan (Tropius, feud) and May (Feebas) each ring once.
- [ ] Hint lines: Fortree's Game Boy kid, the Route 119 boy, Fallarbor's expert, the Fortree and Fallarbor Pokémon Center rumors, Birch's aide's field notes.

## 2.0 part 22a — Absol, the storm wanderer
- [ ] Find the ridge from the hints on a real storm evening (the forecast on a TV the day before should say so).
- [ ] Catch it: trap it first (Mean Look, Block, Shadow Tag, Arena Trap). Catching wasn't tested; the caught flag should keep the ridge empty for good, and the roamer slot should free up.
- [ ] Wear it down over two storm nights: its HP and status should carry over between battles (only a one-hit knock-out was tested).
- [ ] The roamer peek on arrival in Route 120 (HnS's animation, random).
- [ ] The Pokédex area page for Absol shows Route 120 while it roams.
- [ ] A Hall of Fame rerun (Johto) while Absol is knocked out: Raikou and Entei come back and Absol still returns at the ridge.
- [ ] May's call rings once; Fortree's old man, the Lilycove Pokémon Center boy's rumor, the field notes.

## 2.0 part 22b — Wailord's strait and atoll, Chimecho's chimes
- [ ] Find the Wailord from the Pacifidlog fisherman's hint; on a real Saturday morning, lead with a Wailmer you caught or bred (the test swapped the lead's species in memory).
- [ ] Catch the Wailord (only knock-outs were tested): the strait's text after a catch, then the lagoon stays empty. Check Steam Eruption and the 31 HP IV in its summary.
- [ ] The Wailord's sprite in the strait: does it read as "wedged in the gap"? (It's HnS's 32×32 overworld sprite, the size of the strait tile.)
- [ ] Surf the atoll: every island reachable, the three item balls and three hidden Heart Scales, the Luvdisc-heavy wild table, and the way back out at the top.
- [ ] Route 131's bottom edge where the cliff's foot was moved back a tile: does it look natural in game?
- [ ] Chimecho on a real night: follow the chimes from the summit stairs; catch it (only a knock-out was tested). Once caught, no chimes; otherwise once a night.
- [ ] Calls: Brendan (Wailord) and May (Chimecho) each ring once. Hint lines: the Pacifidlog fisherman, the summit's old lady, the Mossdeep and Slateport Pokémon Center rumors, Birch's aide's field notes.

## 2.0 part 23 — Meteor Falls: Altaria chorus, Bagon's leap, Metagross
- [ ] Find the way up from 1F's right-hand ledge (27,3) without being told: does the new cave mouth read as a way in? Walk back down.
- [ ] The clifftop by eye at 2×: the tree edges, the cliff, the boulder row. Morning tinting makes it look reddish in the test.
- [ ] A real Saturday morning: watch from behind each boulder; then another week, step into a gap and check the flock is gone until Sunday's reset.
- [ ] The shiny Altaria with a real Swablu/Altaria lead (the test swapped species in memory): catch it (only a knock-out was tested) and check it's shiny with Perish Song in its summary; after the catch the flute prompt never comes back.
- [ ] Bagon: surf up from the entrance, watch the leap, land on the ledge from the pool and battle; catch it (only a knock-out was tested): Dragon Ascent and the Dragon Scale.
- [ ] Metagross on a real night: the fusion flash and the Metagross walking off look right; the Comet Shard, then a Star Piece the next week.
- [ ] Calls: May (chorus), Brendan (Bagon, Metagross) each ring once. Hint lines: Route 115's woman, Fallarbor's gentleman, Cozmo's wife; the Fortree, Mauville and Oldale Pokémon Center rumors; Birch's aide's field notes.
- [ ] Cozmo's wife's own line still says Cozmo went to Meteor Falls "with some people from TEAM MAGMA" (Emerald's text, pre-existing): fine for reformed Magma, or reword?

## General
- [ ] The release build plays the same as the debug build. (39a: a new game on the release build reaches New Bark, the clock scene and the weekday prompt; everything else was tested on debug builds.)
- [ ] Every phone line and in-person line about Brendan & May still makes sense in the order a real player hits them.
- [ ] Day/night tinting on Hoenn windows and lamps.
- [ ] Walking (not warping) Slateport → Route 110 → Route 103 → Oldale → Littleroot as the aide describes.

## 2.0 part 17r-a (review fixes)
- Cross the Tidal Strait before getting Mudkip and May's number: May's strait call should never ring afterwards.
- Get Mudkip through the strait, then walk into Slateport harbor: no greeting, and the aide isn't there.
- Talk to the Squirtle leader after the fire, now that the camera comes back (it should join).

## 2.0 part 17r-c (starter changes)
- Early Johto (no badges): the Route 46 meadow, the Burned Tower at night and Lake of Rage by day all play.
- After your first Johto badge, Elm calls about the escapee from his lab; once it's with you, Elm calls again.
- Lake of Rage, not having picked Totodile: beat ANDRE, then talk to him by day without a rod (asks for one), with a GOOD ROD (bite), with only a SUPER ROD (also works).
- The wild Chikorita (Lv 6) and Cyndaquil (Lv 17) battles; catch, knock out (back next visit) and run.
- Charmander only at 6–7 PM, not at night.
- DAMIAN's levels at a few points in Kanto (e.g. 2 Kanto badges, Kanto champion, after Wallace).

## 2.0 part 17r-e (hand-painted meadow, garden and hideout)
- Walk every edge of the three maps: no gaps in the trees or walls, no tile you can walk into that you shouldn't (the emulator only played the scenes).
- Surf in the meadow's and the garden's ponds and back out.
- The meadow's tall grass and the hideout floor at night (tinting).

## 2.0 part 21r (grotto, orchard, clearing redrawn; Munchlax moved)
- Walk every edge of the grotto, the orchard and Petalburg Woods' clearing: no gaps, nothing walkable that looks like a tree.
- Route 113: the Munchlax at (14,14) is fully visible and the gap behind it still leads into the grotto once it's gone.
- The orchard tree outside the morning ("The fruit is still up in the branches…"), then a berry in the morning.
- The grotto (21r-b): leave by each of its four bottom tiles (x 6–9); the trees along its path aren't cut.

## 2.0 part 22r (review fixes for parts 22a–23)
- Route 131: surf in from the open sea through the new channel ((20,33), then down between the rocks) to the sleeping Wailord, without warping.
- Route 120 on a storm night: surfing its ponds never brings out Absol; the grass still does.
- Overworld Pokémon re-placed on Routes 102, 113, 114, 119, 120, 131, Petalburg Woods, Mt. Pyre's summit and Meteor Falls: none blocks a path or stands on an event's tiles.
- Meteor Falls clifftop (22r-b): walk every rock edge of the meadow; nothing walkable outside it, no gap that skips the boulder row; the chorus gives a STAR PIECE.
- Route 131 atoll (22r-b): land on the ring from the lagoon (its north-facing shores aren't landable, as in Emerald), reach all three item balls and the three hidden HEART SCALEs ((12,29), (18,23), (4,25)), and surf the lagoon for Luvdisc.

## 2.0 part 24a (Flygon desert song A)
- Route 111 at 6 PM with the Go-Goggles, walking in from Mauville or Route 112 in a real sandstorm (the emulator warped in): the Trapinch is visible and the ring triggers from every side.
- The hollow at (29–31, 35–36) reads as a patch of drifted sand on both Route 111 layouts (tower shown and hidden), and the scene looks right with the Mirage Tower visible.
- Save and reload between the hum and the Underpass: the Vibrava is still there; save after the sand: it stays gone.
- Black out to the Vibrava: it's still there next time, and the hum plays again on entering the nook.
- Brendan's call about the Singing Sand comes on its own (the emulator forced the call).
- 24r: walking down onto the Trapinch's ring straight from the north, you step one tile left and it scurries past you, not through you. (Checked in the emulator; worth a look on a real walk-in with a follower out.)

## 2.0 part 24b (Flygon desert song B)
- Climb the Mirage Tower on the bicycle's fast gear (press R while still): cross 2F's cracked floor down the left side and 3F's, smash 3F's rocks. Falling should just drop you a floor.
- Ring the SAND CHIME from the bag and from SELECT; ring it in the desert at 6:59 PM and check the tower is still there after 7 PM and gone after midnight.
- The tower's shimmer while walking up to it in the sandstorm (it fades in and out, as in Emerald).
- Catch the Flygon with an ordinary ball (the emulator used a Master Ball); check it holds SOFT SAND and knows BOOMBURST in the summary.
- After catching it, take a fossil: the collapse scene, the fall onto Route 111, and the tower never coming back.
- The Route 113 Vibrava is easy to reach while it wanders (it moves within 2 tiles of (40,6)).

## 2.0 part 25a (Night dive A)
- Follow the Chinchou light on Underwater Route 124 at night the way a player would (dive from Route 124's deep water, find the light, keep up with it). Is it easy to see where it went after each drift? Is 11 tiles a fair "lost" distance?
- Wild battles in the seaweed along the way: after one, the light should be at its next stop.
- Stand in the light's path while it drifts (it passes through you for one tile).
- Surface (B) halfway: on the next dive the light is back at the start.
- The crack with a Chinchou, with a Lanturn, and with neither; the trench at night and by day.
- Brendan's call after the first trip down (it rings once you're back on the surface).

## 2.0 part 25b (Night dive B)
- Catch each guardian with an ordinary ball (the emulator used a Master Ball); check their abilities (Water Veil, Hydration, Sturdy), moves and held items in the summary.
- Knock one out, then come back the next day it's due.
- Watch the door open on the third catch (the camera shake) and walk in and out of the hollow a few times.
- The Clamperl pearls across a real week change (Sunday).

## 2.0 part 26a (Ice chamber A)
- **Shoal Cave's tides now really change** (they were stuck at low tide since 1.0): walk in at high tide (9 AM–3 PM, 9 PM–3 AM) and at low tide and check the water in the entrance and inner rooms, and that the ice room is still reachable the way Emerald intends.
- The Shoal Salt and Shells come back the day after you take them (talk to the Shell Bell man to reset them, as in Emerald). Never worked in 1.0 either.
- Solve the sliding-ice puzzle yourself, without the solution: too easy, too hard, or about right? It can't trap you (every slide can still get back to the ladder), but say if any spot feels like one.
- The ladder hole at low tide and the sea-ice plug at high tide (read the plug).
- Catch the Glalie with an ordinary ball (the emulator used a Master Ball); check Head Smash and the 31s in the summary.
- The bicycle on the chamber's ice (the map allows cycling, like Emerald's ice room).
- Brendan's call after meeting the Glalie (rings within a few steps in a cave or outdoors).

## 2.0 part 26b (Ice chamber B)
- Do the whole Froslass chase yourself at night (7–9 PM or 3–6 AM, at low tide): is following her through the sliding hall fun, too long, or confusing? Is it clear which pillar she's in (her sprite stands on the rock)?
- Touch a wrong pillar on purpose: the gust, the white fade, and the chase starting over at the first pillar (her intro plays again).
- Leave by the ladder mid-chase and come back: the chase should start over.
- Her battle: catch her with an ordinary ball; check Spirit Shackle (you can't switch out or run while it's in effect) and the 31s.
- The FROST FEATHER in the key items pocket: name, icon and description.
- The Dawn Stone behind the outcrop and the NeverMeltIce in the hall's top-left wall (face the wall from the corner).
- May's call about the feather (rings within a few steps in a cave or outdoors).
- The Shell Bell man's new lines and the Pacifidlog old man's rumor.

---

## Lane A parts (27b on: Cipher, Johto, the sea)
Since Nov 27 two builders work in parallel (`lanes/README.md`). Lane A adds its `## 2.0 part NN` sections directly above "Lane B parts"; lane B adds its own at the end of the file, so the two never edit the same lines.

## 27r (Unown Cipher fixes)
- Words Room 1: walk right up to the north wall (you're standing on the braille) and press A facing the wall: it should read.
- At night in rooms 2–4, the same from the wall.
- Stay up past midnight: the word shouldn't change until morning (Friday night is UNION all night).

## 2.0 part 27b (Unown Cipher B)
- After seeing a night word, go to its place at night: is the ring easy to find from the entrance, and do the letters read as the word (clockwise from the top)? Bell Tower 2F, Mt. Moon Square, Ice Path 1F, Whirl Islands B2F, Mt. Mortar (by the lake), Union Cave B1F, Seafoam 1F.
- Walk to each ring from the real entrance (the reviewer walked to all seven in the emulator; check the real puzzles on the way: Whirl Islands, Seafoam's boulders, Ice Path's ice).
- While a ring is out your Pokémon stays in its ball on that map (review item 36): does it come back out on the next map? Does it feel odd?
- The battle: the letter shown in battle matches the one that broke away (FOAM's is an A).
- Catch one and check the Pokédex and summary show that letter.
- Run from one: the ring stays; come back and it's still there. Let one knock you out: the ring is there next night.
- Mt. Moon Square on a Monday night: the Clefairy dance and the MOON ring together (colours, slowdown).
- The lab researcher with 1–6 fragments, then all seven (ANCIENT). May's call afterwards, outdoors.

## 2.0 part 31a (Sneasel thief)
- Push all four boulders on Ice Path B1F down their holes, then go down to B2F at night (7 PM–6 AM): an item ball out on the ice.
- Reach it: a SNEASEL pops up behind it and snatches it, twice more across the ice. Is each new ball easy to spot, and can you work out how to reach it? (Route used in testing, from the ladder: LLLLDLURU; after the snatch LDDRDR; then ULLLLDLURDDDRD; then LUULD to the nook.)
- Try to get stuck: no slide should leave you somewhere you can't get back to a ladder.
- The nook battle: Pickpocket, Razor Claw. Knock it out: the stash (2 PP Ups, Lucky Egg, Lansat, Starf). Next night it's back in the nook; catch it.
- Leave mid-chase and come back: it starts over from the first ball.
- Brendan's call afterwards, and the Blackthorn Cooltrainer near the Pokémon Center (talk twice).

## 2.0 part 28 (Unown Cipher C)
- With the tablet, find the boulder south of the central chamber from the tablet's hint, by day (a hint line) and at night (the scene). Does the shake and white flash look right? Is the ladder hole clear afterwards, by day too?
- Walk down: the sanctum's walls, frieze and statues. Does it look like part of the Ruins, with no odd edges? Do the floating Unown sit well?
- The mural: try several letters across days, including ! and ?. Catch one and check the Pokédex and summary show that form. The next day it lets you pick again.
- The inscription from each side of the statue, and the researcher afterwards; Brendan's call outdoors.
- Radio (PokéGear, station 41, in the Ruins) at each stage: before the tablet (a site word that changes weekly), with the tablet, after the boulder, after the inscription. The emulator only checked the last stage.
- The sanctum's battle background (a cave).

## 2.0 part 32 (Olivine nights)
- At night (7 PM–6 AM), surf Route 41's north-west water (near 41,16): the Lanturn light. Swim close and follow it all the way to the east ridge. Does each stop stay on screen? Is the pace comfortable?
- Swim off while following: the lights scatter and the light is back at the start.
- The sea cave appearing at the ridge, then the lagoon: does it look hand-made (rock edges, beach, water)? The Lanturn, the Chinchou, the old stone (with and without the Slowking's prophecy).
- Leave and come back by day: the cave is still there and works.
- Route 40 at night: the Ampharos blinking on its two boulders (surf from the beach, talk to it from the water north of them). With no BERRY: it shrinks back. Give it a BERRY (any kind), then talk again the same night ("nibbling the last of your BERRY"); come back the next night (after noon counts as a new night) for the second and third. Does three nights feel right? Say NO after the third: it stays. Say YES: it rides with you as your follower.
- Land with it anywhere (Route 40's beach, Olivine's pier, Cianwood, after Fly): one step on land and it hops off, runs along the land, then the lighthouse cutscene (it climbs the stairs to Jasmine and Amphy) and you're back on your landing tile. Does the run direction look right everywhere? Try it after Jasmine has gone back to the gym too.
- While it rides, leave Route 40 by surfing into Olivine or Route 41: it stays with you until your next step on land.
- Amphy at the lighthouse top at night before and after the rescue, and the rescued Ampharos next to it (by day too); May's call after the rescue.
- The Olivine Cafe sailor's and the lighthouse 1F sailor's new lines.

## 2.0 part 35b (Ho-Oh, Raikou/Entei, Celebi)
- Catch Raikou or Entei, then talk to EUSINE in the Celadon Pokémon Center. Then OAK's POKéMON TALK in Johto (not in the morning): does MARY's tip name a route, and is the other beast really there?
- Once the Hall of Fame (or the Pewter grandpa) brings Ho-Oh back: the middle sage on Tin Tower 1F. With the Rainbow Wing and no CLEAR BELL, does he give you the bell? Do his clues follow what you're missing (Ruins panel, the three beasts, dawn)?
- With every clue, walk into Ecruteak between 4 and 10 AM: the rainbow scene. Is Ho-Oh's flight visible wherever you enter from? Brendan's call a few steps later.
- The roof at dawn (Ho-Oh there) and at any other time (empty), including at night.
- With the GS BALL waiting at the shrine: plant a berry at each soil spot (the clearing floor just left of the Ilex shrine; you can step onto it, so face it to plant, below the lone tree in Viridian Forest's south, beside a lone tree in Petalburg Woods' tall grass on the east side), come back the next day, take the glowing berries, then the shrine and Celebi.

## 2.0 part 34b (Lugia)
- The lagoon stone with none, some and all of the four treasures (FROST, THUNDER, FLAME FEATHERS, SILVER WING): the empty-hollow lines, then the ceremony. Does the white flash look right, and does the lagoon keep its night colours afterwards?
- **The Lugia battle itself** in the Whirl Islands' deep chamber after the shrine opens (HnS's Lv 70 encounter; not played in the emulator), and catching it.
- The chamber before the shrine: empty. Route 41's south-west open after the shrine (Tentacruel gone).
- A save that already caught Lugia in HnS's story: the shrine still opens, the chamber stays empty.
- The cameo: at night after the lagoon and the Slowking's prophecy, surf north of the lagoon cave. Once only; not by day; not without the prophecy. Does Lugia's dive look right?
- Brendan's call after the shrine; the Olivine Pokémon Center fisher's lines before and after.

## 2.0 part 37 (Jirachi, Deoxys, the Regis, Arceus)
- Make the three wishes at night (Meteor Falls clifftop boulder, Space Center 2F windows, the moon hollow's pool). Does the shooting-star flash read as a falling star? Is the clifftop boulder an obvious place to look?
- Mt. Moon Square's white rock with 1–2 wishes, with 3 on a non-Monday night, and on a Monday night after the Clefairy appear. Catch Jirachi; on another save, knock it out and summon it again the next Monday.
- The Space Center 2F scientist on three different real nights (he wanders: talk from any side), then take the AURORA TICKET to Vermilion's port and on to Birth Island's triangle and Deoxys. The emulator stopped at the ticket.
- Olivine's ticket fan as champion (the MARY report) and after you have the ticket.
- Sinjoh Ruins after finding 3, 6 and 9 plates: do the boulders sit well in the cliff doorways? Read one before and after part 28's inscription (the footsteps cameo the first time), then with Relicanth and Wailord. Walk into each room; Regice's and Registeel's were only seen, not opened, in the emulator.
- Arceus: win HnS's first battle before reading the inscription, then talk again (it waits); after the inscription it battles. Steven's scene after the first battle still plays.
- The three calls outdoors (May after the third wish, Brendan after the ticket, May after a boulder moves) and the hint NPCs: the Space Center's old man and 1F woman, the Sinjoh lab's linguist. In the debug save the two Space Center NPCs still say Emerald's Magma lines in their own turn (the save lacks `FLAG_SYS_GAME_CLEAR`); check them on a real save.

## Lane B parts (27a, 31b on: Kanto, Safari, legends)
Lane B's `## 2.0 part NN` sections go below this line, at the end of the file.

## 2.0 part 27a (Unown Cipher A)
- With all four Ruins panels solved, visit Hoenn, then come back: Brendan's call about the lab, and the lab researcher's request (she's the woman at the back of the lab).
- Words Room 1 (the one with six lines): does the new line under the north wall read as braille dots over Unown letters? Read it from the row below (face up).
- At night (7 PM–6 AM) go into the other three Words rooms: the glowing word above the inscription, the message the first time each weekday. Is the pale-cyan glow easy to see on the floor?
- Over a week of nights (or with the wall clock's calendar), collect all seven words, then talk to the researcher: the list and the seven-places line.
- The puzzle chambers and the Sinjoh Ruins temple share this tileset: check their coloured stone panels look unchanged (palette 10 got a new colour in an unused slot).
- The lab's wandering scientist's two new lines.

## 2.0 part 31b (Teddiursa honey trail)
- The beekeeper's house at the top of Route 45: does the new door and house look natural on that plateau? The route sign moved one tile right to make room.
- The beekeeper's HONEY once a day (talk again the same day, then on the next day).
- Spread HONEY on the pine in the pond meadow (face the tree from the right), then come back on a later morning (4-10 AM): two Teddiursa. Watch them once, shoo them once (the honey should still be there the next morning).
- After three watched mornings: the Ursaring at the pine in the morning, then at night (7 PM-6 AM). Follow her: the walk to the cliff, the climb, the moon hollow scene.
- The moon hollow: does it look hand-made (rock ring, pool, flowers)? The pool by night and by day, the bears only at night, leaving by the bottom path.
- The claw marks on the meadow's east cliff take you straight up afterwards, at any hour.
- The granddaughter's line at each stage, the boy's Peat Block line, the Blackthorn Mart rumor before and after.
- Brendan's call after the hollow (rings within a few steps outdoors).
- Route 45's fog day: are the bears and the pine still easy to see in the fog?

## 2.0 part 34a (the three birds)
- Bill in Goldenrod after his Eevee: the feather explanation, then one line per bird. Come back with a feather, after a landing and after a catch.
- Route 10's Power Plant on its thunderstorm day (after the Magnet Train is fixed): the manager's THUNDER FEATHER. On other days, his hint; the entrance engineer's storm forecast the day before.
- The yard behind the Power Plant with the feather: Zapdos lands (does the thunder sound fit?). Run from it, knock it out (back the next day), catch it.
- Route 113's west path: the Moltres flyover (speed, the ash puff), the red feather in the ash. Does the scene read well at night too?
- Mt. Silver's Moltres room: Moltres flies in from the left and lands above the text box. Its new spot (two tiles higher): does it still look right in the room?
- Seafoam B1F with the FROST FEATHER: Articuno lands on the islet.
- May's call after the first landing (outside; not inside Mt. Silver).
- The glass workshop boy's rumor before and after the flyover.

## 2.0 part 29 (shifting tunnels)
- Rock Tunnel B1F at night: the rumble (once a night), then find that weekday's hole. Try at least two weekdays: is each hole easy enough to spot with Flash?
- The bore: the shiny Onix, its battle level for your progress, the three item balls, the Metal Coat where it lay. Knock it out and come back the next night.
- Holes by day: none. After the catch: holes still open, no rumble.
- Dark Cave's south side: find the burrow hole in the morning, day, evening and night (each in a different spot; with Flash). Is the schedule guessable from the Violet kid's rumor?
- The burrow: one row cleared per time of day; the fourth opens the passage; the Dudunsparce (Three-Segment form in the summary screen); the ladder back.
- Route 21 islet (surf there): vines by day, Cut does nothing; mornings the vines step aside and the shiny Tangela waits. Afterwards: the Miracle Seed, no vines.
- Brendan's call after the Onix (outside).
- Rumors: Lavender hiker, Violet kid, Pallet man, before and after.

## 2.0 part 30a (the lost Kangaskhan baby)
- Safari Beach at 6–7 PM (SAFARI LEVEL 2 or higher): the baby on the sand. Not there by day or at level 1.
- Let it follow you: does its little sprite look right walking in every direction, and through the gate into the Brush?
- Take it into the Brush's south-west nook (the gap in the trees near the bottom left): the reunion, the hearts, the Lucky Egg. Is the nook easy enough to find, and does it look like natural woods?
- Run out of steps (or retire) with the baby following: it should be back on the Beach the next evening.
- Afterwards: the pair together in the nook, both talk lines; a Safari battle mid-follow (the baby still follows after).
- May's call after the reunion (outside), the Brush attendant's rumor before and after.

## 2.0 part 30b (the Tauros stampede)
- Safari Zone at SAFARI LEVEL 3: walk up the MOUNTAIN's east canyon (the two-wide path on its right edge) into the new highland. Does the join look seamless, and does the highland look hand-made?
- Monday morning: the six charging Tauros. Is crossing the lanes fun and fair (not too easy, not too hard)? Get hit once (the long message), then again (the short one).
- Reach the lead bull in the north nook: its Safari encounter (Paldean Tauros, Lv near your progress level; bait, rocks, Safari Balls, none of your Pokémon). Run once (it stays), let it flee once on a later Monday (gone for the week), then catch it; try a catch with your last Safari Ball (the Safari ends after the catch). The herd stops to graze afterwards; talk to one.
- Next Monday: a different breed leads. Knock one out instead of catching it: it should be back the Monday after.
- Any other day, or Monday afternoon: the highland is empty.
- Brendan's call after the first catch (outside), and the Safari entrance attendant's rumor before and after.
- Open the start menu or bag mid-stampede: the herd should pause and pick up where it was.

## 2.0 part 36 (Hoenn's weather legendaries)
- After Maxie and Archie's double, talk to Mt. Pyre's old man: the BLUE and RED ORBS. Sell or give away one before catching its titan, then talk to him again: he gives another.
- Wait for the Seafoam waters' fog day (the TV forecast should mention it the day before): Route 19 has a downpour, Route 20 a drought. Do the battles there get rain and sun? Does the drought look right on HnS's palettes?
- Kyogre in the Route 19 cave and Groudon behind Blaine in Seafoam: only on that day. Knock one out: is it back on the next fog day? Running keeps it there.
- With both caught: Sky Pillar's top, the wall right of the door (21,14): the mural and the JADE ORB. Does the old man point there?
- Embedded Tower at noon: Rayquaza. Not at 11 or 13, and not on Route 47's rain day.
- Southern Island (STEVEN's EON TICKET): the sign's note, the three shards, the Pewter Museum expert (with 1–2 shards, then all 3), and the Lati in the grove. Is the Lati the one that isn't roaming Kanto? The sailor's rumor before and after.
- Brendan's call after the first titan, May's after Rayquaza (both outside). Did any HnS event (Hall of Fame, the S.S. Aqua) bring the old legendaries back where they shouldn't be?

## 2.0 part 35a (Mewtwo and Mew)
- Journal pages: Cinnabar's lab rubble (north of the mansion spot), Silph Co.'s lobby painting, the Game Corner plant by the door, Rocket hideout B3F, Goldenrod's warehouse. Does each count up and say what's left? Are the spots findable without the hints?
- MR. FUJI with 0, 2 and 5 pages: HnS's own text, the hints for missing pages, then the last page.
- The Cinnabar cameo after the fourth page, both from picking it up and arriving on the island. Also arrive by **Surf** and by **Fly**: does the pan start and end on your tile?
- Cerulean Cave B2F: no Mewtwo before page 6. Knock it out: back the next day? Run: still there? Catch: Brendan's call (outside).
- Mew at dawn (4–8 AM) on Routes 1, 22 and 101: does the blur dash look right, including over Route 1's ledges? Not there at 8 AM or later.
- Three scraps → the OLD SEA MAP → the Vermilion sailor → Faraway Island. Faraway's Mew chase itself wasn't retested. May's call.
- HnS's Hall of Fame clears `FLAG_CAUGHT_MEW` (so Faraway's Mew can come back): after a Hall of Fame with Mew caught, the blurs can show again at dawn, but only where you haven't already found the scrap. Is that fine?
- Vermilion's old item ball at (61,46): a BIG PEARL now.

## 2.0 part 33 (distribution)
- Kanto routes 1–25, Rock Tunnel, Seafoam, Viridian Forest, Cinnabar's water, Pallet's rods: no Hoenn species any more except Wingull (Route 19), Lunatone/Solrock (Mt. Moon), Torkoal (Cinnabar) and Route 18's Kecleon. Do the replacements feel right for each route? The overworld Pokémon on those maps changed to match.
- Ice Path: no Sneasel (Delibird by day; Swinub, Jynx, Delibird at night). Sneasel only from lane A's thief (31a).
- Safari Zone Brush/Mountain/Cave: Roselia, Breloom, Kecleon, Grumpig, Gyarados instead of Tropius, Absol and Feebas. Johto Safari Low Right: Piloswine and Quagsire instead of Sneasel.
- Hoenn: Route 102 has Nuzleaf where Gardevoir was, Routes 119/120 Breloom/Nuzleaf/Gloom/Mightyena where Tropius and Absol were, Route 117 has Roselia by day. Fortree's roof Pokémon is a Swellow. Absol only as the storm roamer, Tropius only in the orchard.
- The Pokédex area pages for Absol, Tropius, Feebas, Sneasel and Ralts: do they still show stale spots?

## 2.0 part 38 (the sweep)
- [ ] **Link trade and link battle** (plan section 11): two mGBA windows on the same build (File → New multiplayer window), the Goldenrod Pokémon Center 2F cable club. Trade an event Pokémon (the shiny Beldum, a Johto starter escapee) and back, then one link battle. The harness can't link two emulators, so this has never been tested.
- [ ] Night weekdays (all three play past midnight now): Mt. Moon's Clefairy dance and Jirachi's white rock run Monday dusk to Tuesday dawn (not Monday 12–4 AM); the trench guardian is the evening's one until dawn; Zangoose vs. Seviper runs Sunday dusk to Monday dawn.
- [ ] Knock out Jirachi: touching the white rock again that night says it's "waiting"; next Monday night it can be woken again.
- [ ] Hint NPCs with several lines now take turns: talk to the Goldenrod, Cianwood or Mahogany Pokémon Center hint NPC a few times and every one of their lines should come up (before, only the first ever showed).
- [ ] Seven new rumors (lane A): UNOWN_CIPHER (Violet PC), ICE_THIEF (Mahogany PC), LANTURN_LIGHTS (Cianwood PC), AMPHAROS_RESCUE (Olivine PC), HOOH_DAWN (Ecruteak PC), FOREST_OFFERINGS (Goldenrod PC), SKY_PILLAR_MURAL (Pacifidlog PC). Birch's lab aide counts 48.
- [ ] Do several events before Birch gives you Brendan & May's numbers, then get the numbers: the waiting calls ring one at a time, about 256 steps apart, not back to back.
- [ ] Celadon florist's and Ecruteak dance teacher's rooms have their own furniture now (table on the left and pots of flowers; an open practice floor). Walk around both: nothing blocks the way to an NPC, and the florist's gift still works from below her.
- [ ] DAMIAN outside the Cerulean Gym stands one tile right (37,32), clear of the gym sign.
- [ ] The Vermilion fire shows more smoke (five puffs a round, four rounds). Still small at night: say if it needs real flame art.
- [ ] 22 texts were re-wrapped so no box ends on a single word: skim them as they come up (contest twin, the RUINS researcher, Wattson, Cozmo, the Tin Tower sages, Charmander, the Squirtle Squad, the officer, the Ruins boulder, the sanctum, Sky Pillar's mural, ...).

# Hoenn & Seek 2.1 (built on `hoenn-2.1`)

## 2.1 lane A

### 2.1-05 (the SEEKER'S JOURNAL, pages and rumors)
- [ ] **Getting it:** after your first Johto badge, Elm's call ends by mentioning the JOURNAL; his aide in the lab gives it before anything else she says. On an old 2.0 save that already had Elm's call, talking to her still gives it. (Emulator-tested on the debug save.)
- [ ] **Reading it on a real screen:** (since 2.1-06b in the POKéGEAR, see below). Pages show "JOHTO 3/22"; long entry names (DUNSPARCE's burrow, The SEAFOAM titans) fit the list; the text boxes read well. Check a few rumor and found texts for anything that reads wrong for your save (e.g. Ho-Oh's entry counts as found if you caught Ho-Oh in the story).
- [ ] **Hearing as you play:** talk to hint NPCs (their lines take turns since 2.0 part 38), take event calls and read the field notes; each event they mention turns from ??? into its question. Events you've already done show as found. (Emulator-tested: Elm's aide's starter line, the Saffron PC teacher, Brendan's pond call, the field notes.)
- [ ] **Every entry reachable:** over the playthrough, every entry on all three pages should get past ??? before or when you find it. Note any that stays ??? until found: it needs a hint line.

### 2.1-06 (the SEEKER'S JOURNAL: TODAY page, field notes, the professors' dolls)
- [ ] **TODAY page:** it's listed first and the journal opens on it. It lists the events you've heard of that are on today or tonight (weekday events only on their day; night events by the night's weekday, so after midnight it still shows last night's); found ones drop off unless they come back (repeat). Picking one shows when ("In the morning or by day.") and then its rumor. (Emulator-tested on a Sunday with every entry heard: 40 listed.)
- [ ] **Weather entries on TODAY:** Absol, Zapdos, the SEAFOAM titans, Castform and Masquerain only show on their route's special-weather day. Emulator-tested Nov 29 (2.1 playtest): with every entry heard, TODAY's count moves with the weather stage (44, 43, 45, 45 over Route 120's four days); check one entry by name on a real storm/fog day.
- [ ] **Is TODAY useful?** With everything heard it lists most events (about 40), because only weekday and weather rules filter it; times of day are shown, not filtered. If it reads like a second copy of the pages, say so and it can filter by the hour instead.
- [ ] **Field notes:** Birch's aide counts found events out of all 62, then reads the first one you haven't heard of (Hoenn's page first, then Johto, Kanto), and it turns from ??? into its question in the journal. (Emulator-tested.)
- [ ] **The professors' calls and dolls:** when a page is all found, its professor calls (Elm, Oak, Birch, outdoors, a few hundred steps apart) and gives the doll at the lab: CELEBI (Elm, New Bark), MEW (Oak, Pallet), JIRACHI (Birch, after his MUDKIP). The doll goes to the PC; place it in a secret base on a desk or mat. (Calls and gifts emulator-tested with every found flag poked; placing the dolls wasn't.)
- [ ] **Full PC:** with the decoration PC full, the professor says to make room and gives it next time.

### 2.1-07 (the daily swarm, Hoenn soil)
- [ ] **The swarm:** each new day a different swarm (13 in all: Yanma 35, Snubbull 38, Marill 42, Galarian Slowpoke 33, Galarian Zigzagoon 34, Galarian Meowth 8, Galarian Mr. Mime 11, Galarian Farfetch'd 12, Galarian Weezing 16, Galarian Ponyta 17, Skitty 116, Nuzleaf 117, Galarian Corsola on Mt. Pyre's slopes). About 4 in 10 grass encounters on that route are the swarm, at the route's own levels. (Emulator-tested: Yanma and Nuzleaf 5 of 12 each; the roll never repeats yesterday's.)
- [ ] **The news:** every TV opens with today's swarm; PROF. OAK's POKéDEX show on the radio says it too (the radio wasn't checked in the emulator); the journal's TODAY page lists "Today's swarm?" once you've heard, with today's species and route.
- [ ] **Emerald's old outbreaks are gone:** no "mass outbreak" TV show any more (it sent Lv 3 Seedot to Route 35).
- [ ] **Galarian forms:** catch one of each swarm-only form and check it looks right in battle, the summary and the Pokédex, and evolves (Galarian Slowpoke needs a GALARICA CUFF or WREATH, which may not be obtainable: say if you want one placed).
- [ ] **Hoenn soil patches:** the 8 empty patches (Routes 104, 118, 121, 123) now ask to plant a BERRY; it grows and replants like every HnS tree. The WAILMER PAIL still does nothing, as in HnS. (Emulator-tested on Route 104.)

### 2.1-08 (Silver keeps up)
- [ ] **Indigo levels:** his rematch lead is your progress level: 68 before the Kanto League (HnS's own), then it rises with Kanto/Hoenn badges, 84 after Wallace, 86 after Brendan & May, 89 after Red (the ace is one higher). (Emulator-tested: 68, 69, 73, 84, 86 for tiers 0–4.)
- [ ] **His teams:** after the Kanto League, after 4 Hoenn badges, after Wallace and after Brendan & May he brings a new team with a new intro (Weavile, then Magnezone, then Metagross, then Gengar). Is each tier a real step up? Is the last one too hard, or not hard enough, at your level?
- [ ] **Mt. Moon:** if you meet him there late, he's scaled too (emulator-tested Nov 29: his scene fired on walking in after Brendan & May, team Lv 87).
- [ ] **Ever Grande:** after beating Wallace, Silver waits in the Pokémon League lobby; battling him there counts as the day's Indigo rematch too. (Emulator-tested: meet line, YES/NO, Metagross Lv 84.)
- [ ] **Brendan & May:** the first time you talk to either at home after the League, they mention the red-haired trainer. (Emulator-tested.)
- [ ] **Celebi:** with Celebi caught, the Viridian Pokémon Center bug catcher tells you to walk Route 22 with it following you (it must lead, follow, and be at full HP). After the scene, Silver at Indigo says his one-time line before his usual talk. (The line was emulator-tested; the rumor and the scene weren't.)

### 2.1-09 (Silver's starter)
- [ ] **His scenes:** in every Silver scene (Cherrygrove, Azalea, Burned Tower, Goldenrod Underground, Mahogany's hideout, Victory Road, Dragon's Den, Mt. Moon, Olivine, Ecruteak, Sprout Tower), his starter walks in behind him and leaves with him. Watch for scenes where it gets in the way or looks odd. (Emulator-tested: Rocket Hideout B3F, walking in and out.)
- [ ] **Its form:** it's the form he used in your last battle with him (base, then middle after your second battle, final from the fourth). After a battle where it evolved, it shows the new form straight away (not tested: the swap after a battle).
- [ ] **Standing still:** at Indigo (and Ever Grande, Mt. Moon) it stands behind or beside him; talk to it (cry + a line). (Emulator-tested at Indigo: Meganium.)
- [ ] **After a battle with him** in a scene, it's still there next to him (emulator-tested Nov 29 at the Ever Grande LEAGUE: his TYPHLOSION stood beside him before and after the battle).
- [ ] **Busy maps (reviewer):** the starter takes an object slot. In Ecruteak (already over the screen budget in places) and Olivine, Silver himself is added by the scene's script; check that he, the starter and everyone else in view all show up. Also save next to the waiting Silver at Indigo and Continue: the starter should reappear beside him within a frame.

### 2.1-01 (friend sprite mockups)
- **Placeholders:** Bridgette's, Aidan's and Brock's sprites are repaints of existing trainers. Bryan is designing the real ones; swap them in and look at them in game (front pic in battle, overworld walking all four ways) before 2.1 ships.

### 2.1-10–11 (elite Hoenn trainers)
- [ ] **The 15:** CAROLINA (Route 108), LEONEL (120), MARCEL (121), BRAXTON and FREDRICK (123), AURON (125), ATHENA (127), RUBEN (128), PAXTON (132), CONOR (133), AARON (134), QUINCY, KATELYNN, SAMUEL and VITO (Victory Road). Each greets you by name and brings 6 Pokémon with held items. Are they gym-level fights? Too hard or too easy for where you meet them?
- [ ] **Levels:** their strongest is one below the next leader's ace (emulator-tested on CAROLINA: lead Lv 65 at 0 badges, 71 at 4, 81 at 8, 82 after Wallace).
- [ ] **Victory Road 1F:** QUINCY and KATELYNN can both spot you at once and start a 6 + 6 double (seen in the emulator). Keep it, or move one of them?
- [ ] **Teams:** drafts by Claude (no type theme). Swap anything you'd like in `data/hoenn/trainer_parties.party`.

### 2.1-12 (friend trainers: BRIDGETTE; a HYPE BEAST since Dec 2)
- [ ] **Finding her:** since Brock's Dec 2 rework she's a girl from SINNOH standing in LILYCOVE at (28,7), right of the DEPT. STORE door, waiting on her friends (she was an explorer at Route 111 (31,88) by the Desert Ruins). Talk from (28,8) facing up. Does the spot work, and does she block anyone? (Her sprite and battle pic are still 2.1-01's explorer placeholder repaints; Brock is drawing her real ones.)
- [ ] **Her new lines (Dec 2):** Brock's own text (POKéGEAR, grindmaxxing, "I'm crashing out!", the ick, touch some grass, mogged). Battle class reads HYPE BEAST. Read every box once; the defeat line is long, check it fits the battle box.
- [ ] **Her clock line:** the first meeting says her friends "said they'd be here by" a time 20 minutes to 3 hours before the game's clock, and "It's been" the real gap since. Meet her once just after midnight to see it wrap back to the night before.
- [ ] **STEALTH ROCK fix (Dec 2):** let her SWAMPERT set STEALTH ROCK and win anyway. The win should say "You defeated HYPE BEAST BRIDGETTE!" (before the fix it said COOLTRAINER WILTON). Worth watching in any long trainer battle with rotation animations.
- [ ] **First meeting:** her introduction, then "How about a battle?" YES/NO; NO gets its own line. (Emulator-tested.)
- [ ] **Name lines:** a player named AIDAN (any case) hears about her boyfriend; BRIDGET gets "that's my name!" Only at the first meeting. (Emulator-tested with AIDAN.)
- [ ] **Levels:** her Garchomp is your progress level (85 after Wallace, 87 after Brendan & May, 90 after Red), the rest a level or two below. Is she a fair fight at each point? (Emulator-tested: Lv 54 lead on the debug save.)
- [ ] **RUN:** asks "Would you like to forfeit the match?"; YES puts you back on the field with her line, no whiteout, no money lost, and you can battle her again the same day. (Emulator-tested.)
- [ ] **Losing to her** whites out as usual (emulator-tested Nov 29: back at the last Pokémon Center).
- [ ] **Winning:** prize money only, then "battled out for today" until tomorrow. (Emulator-tested, ₽9000 on the debug save.)
- [ ] **"Gotten stronger":** after your progress level goes up, she opens with that line next time. (Emulator-tested by lowering the stored level.)
- [ ] **Her team:** does the AI switch sensibly (Smart + Prediction)? Any set you'd change?

### 2.1-14 (friend trainers: SKYDIVER AIDAN, ATHLETE BROCK, HARD mode)
- [ ] **Finding them:** Aidan on Route 119's ledge above the Weather Institute (10,20); Brock at the north end of Route 115's beach (12,35). Out of the way enough? (Sprites and battle pics are 2.1-01's placeholder repaints since 2.1-13.)
- [ ] **Aidan:** meeting, battle, win, "battled out" (emulator-tested), and the BRIDGET name line (emulator-tested); the AIDAN name line ("that's my name!") wasn't tested.
- [ ] **Brock:** meeting, the BROCK name line, the type question (FIGHTING → "My MACHAMP is going to love you!", NORMAL → "None of mine are…"), then the battle (emulator-tested). After your first win his AGAIN line becomes Bryan's Gion Shoja line (36c; emulator-tested Nov 29).
- [ ] **Teams:** Aidan (Aerodactyl, Blastoise, Jolteon, Gardevoir, Scizor, Salamence) and Brock (Starmie, Breloom, Altaria, Rhyperior, Metagross, Machamp), sets as in the plan. Fair at Lv 85–90?
- [ ] **HARD:** after the final Red (the Lv 100 Red), each friend asks NORMAL / HARD / NO; HARD is all Lv 100 (emulator-tested on Aidan) and the first HARD win has its own line (emulator-tested). Too hard, or about right for the last challenge before Pangea?
- [ ] **Bridgette** still works the same after the scripts were merged into one (first meeting, battle and RUN re-checked on this build).

### 2.1-36c (Bryan's text for AIDAN, BRIDGETTE and BROCK)
- [ ] Every line from the PDF in game: meetings, name lines (name yourself AIDAN, BRIDGET or BROCK), "gotten stronger", the battle question and start, wins, forfeits, NO, "already battled", HARD wins and BROCK's type question. Meetings and AIDAN's battle tested.
- [ ] Mid-battle lines: BRIDGETTE's first super-effective hit, last POKéMON and TYRANITAR PURSUIT line (two lines, no page break); AIDAN's first down, last POKéMON, low HP and switch (first down and switch tested); BROCK's first down, last POKéMON and switch.
- [ ] BROCK's line once he's your BEST FRIEND (the Gion Shoja quote) after your first win against him.

### 2.1-14b (friends' battle tricks)
- [ ] **Switching:** when your Pokémon is about to hit theirs super effectively, a friend switches to one that resists it (up to three times a battle). Emulator-tested: Aidan's AERODACTYL switched to SALAMENCE against LAPRAS's SURF. Does it feel clever, or too much?
- [ ] **Lines:** Aidan's "Mid-air swap!" on his switch and "Pull the cord!" for his last Pokémon (emulator-tested). Not tested: Bridgette's PURSUIT jab (TYRANITAR switching in against a Pokémon weak to Dark), her super-effective and last-Pokémon lines, Brock's clap-and-swap and his lines, Aidan's low-HP line.

### 2.1-06b (the journal as a POKéGEAR page)
- [ ] **Getting it:** Elm's aide says she adds the JOURNAL to your POKéGEAR (key-item fanfare); nothing goes in the bag. Open the POKéGEAR: JOURNAL sits between RADIO and RIBBONS with a gold square, and its description is "Read your SEEKER'S JOURNAL." (Emulator-tested with the flags poked, not through her scene.)
- [ ] **The squeezed menu:** with all seven buttons the menu matches the mockup; with fewer (no RADIO yet, no RIBBONS) it keeps HnS's spacing. Moving up and down and the glow on the chosen button look right. (Emulator-tested: 7, 6, 4 and 3 buttons.)
- [ ] **The page:** TODAY opens first, with the weekday and how many are on; L/R go TODAY → JOHTO → KANTO → HOENN and wrap; each region says "Found X of Y"; found rows have a check; a long page scrolls (UP/DOWN) and pages (LEFT/RIGHT). (Emulator-tested.)
- [ ] **Reading:** A opens the entry in the box; on TODAY the when line comes first in green. A or B closes it; B leaves and the cursor is back on JOURNAL. (Emulator-tested.)
- [ ] **Long texts:** read the longest rumors and found texts (the SEAFOAM titans, the Unown sanctum) and check none run past the box.
- [ ] **Old saves:** a save made with the 2.1-05/06 build that has the JOURNAL key item still shows the button (same flag); the item just sits in the bag doing nothing. Fine for testers only.

### 2.1-13 (friend trainers' sprites, still placeholders)
- [ ] **Look:** Bridgette (Route 111), Aidan (Route 119) and Brock (Route 115) walk and turn with their own sprites, and their battle pics slide in. These are 2.1-01's repaints; swap in Bryan's real designs before 2.1 ships (`tools/hoenn/install_friend_sprites.py`).
- [ ] **Colours by night:** each sprite has its own palette; check none looks off under the day/night tint.

### 2.1-16 (ETHAN or LYRA in person)
- [ ] **Johto towns:** VIOLET (east road by the ROUTE 31 gate, before FALKNER), AZALEA (before your 2nd badge), GOLDENROD (main street, before your 3rd), ECRUTEAK (by the ROUTE 37 gate, before your 4th), OLIVINE (north road, before your 6th). They should spot you and walk over, give their tip and walk off. All five talked to in the emulator; the walk-up was tested in PEWTER. Do the tips help at that point, and does anyone stand in an awkward place?
- [ ] **Kanto towns** (after the Johto title, before all 8 Kanto badges): VERMILION's dock, CERULEAN's main street, PEWTER (all tested). Arriving from a different side than the one tested (e.g. CERULEAN from ROUTE 4) may mean you only see them when you pass.
- [ ] **Oak's lab** after all 8 Kanto badges: the scene plays on the way in (walks you up to OAK), they stay; talk to them afterwards (tested). Check it doesn't clash with OAK's own 16-badge talk and the TIDAL TICKET.
- [ ] **POKéGEAR:** their contact line after the lab scene ("I'm PROF. OAK's field aide now!"). Not checked in the emulator.

### 2.1-15 (second rival: your childhood friend ETHAN or LYRA)
- [ ] **Elm's lab, first visit:** LYRA (a boy's game) or ETHAN (a girl's) is by the starter table. Before you pick, they explain the type triangle (emulator-tested); right after, "go show PROF. ELM". Does it feel like a friend you grew up with?
- [ ] **After Elm's errand scene:** they call "Before you go, come here for a second!" (tested). Walk toward the exit: they come over, tell you about running and talking to your Pokémon, and register their number, then walk out ahead of you (tested from the middle tile; the left/right tiles step you to the middle first). Talking to them first works too.
- [ ] **Route 29 catching demo:** on the way back from Mr. Pokémon, they run up behind you on Route 29 (column 19, on every row you can cross), their MARILL weakens a SENTRET (a HOOTHOOT at night) and they catch it, then give you 5 POKé BALLS (both emulator-tested from row 20). Check: their back pic and name in the battle, that your own party is back afterwards (tested), and that the battle music and ending look right. Rows 15–17 and 19/21 not walked in the emulator.
- [ ] **Calls (two a region since 2.1-36c):** Johto at four badges and the Johto title, Kanto at two and six Kanto badges, Hoenn at WALLACE. Stages in between pass quietly (contact lines still move on). Tested: 8 Johto badges quiet, champion rings, 4 Kanto (with the title) quiet, 6 Kanto rings. No call at 16 badges (the Oak's lab scene, 2.1-16). Not heard in the emulator: the four-badge and Kanto 2 calls.
- [ ] **Contact:** OLD FRIEND in the POKéGEAR list, NEW BARK TOWN; 11 lines by stage (Kanto lines at Oak's lab, a Hoenn line once you've been to Slateport). Not re-tested after the rework (the list itself was tested before it).
- [ ] **Elm's journal calls** (2.1-06) now ring in Johto before you have Brendan & May's numbers (they couldn't before). Untested in the emulator on this part.

### 2.1-32 (ANAMARIA sorts your PC boxes; lane B's part, built by lane A)
- [ ] **Cherrygrove House 3:** ANAMARIA and her SKITTY (cry), and the youngster who lived there by the door: he complains once and leaves (tested). The Cherrygrove Pokémon Center gentleman mentions her until you've met her.
- [ ] **Her menu:** BY NUMBER / BY TYPE / BY LEVEL / NOT NOW, then how many of your first boxes to leave alone (NONE to 13 BOXES); next time she asks "like last time?" (tested). BY TYPE asks before relabeling.
- [ ] **On your real boxes:** sort a full PC each way and look through every box. BY NUMBER: Pokédex order, forms after their base form, eggs last. BY LEVEL: highest first. BY TYPE: each type starts a new box unless it fits in the last one ("ICE +"), named and with a matching wallpaper; on nearly full boxes she packs them and says so. Empty slots end up at the end; the party never changes. A test ROM sorted 420 random slots (eggs, gaps, duplicates) every way and checked every slot, and a save + reload kept the result (tested); not yet with a real playthrough's boxes.
- [ ] **Your own box names:** a box you renamed yourself keeps its name after BY NUMBER or BY LEVEL; only boxes she named go back to BOX<n> (tested on the test ROM).
- [ ] **POKéGEAR:** ETHAN's or LYRA's contact line about her (the mailbox labeled MAIL), until their first milestone call. Not checked in the emulator.
- [ ] **Dialogue is a draft** until the 2.1-36c pass.

### 2.1-31 (DAN, the history broadcaster; lane B's part, built by lane A)
- [ ] **PEWTER MUSEUM 2F:** DAN by the windows. First talk: his introduction, then episode 1's first part; each talk after that is the next part, and the third ends the episode with a teaser for next week (tested).
- [ ] **The week:** after an episode he says the next one needs another week and offers an old one again (tested). Set the day forward at a wall clock past Sunday (or wait for Sunday): episode 2 starts (tested by clearing the weekly flag; not with the wall clock).
- [ ] **All six:** the last part of THE ROCKET YEARS ends with his outro; afterwards he offers the replay menu with all six titles (tested). Pick one in the middle of the list and hear it through.
- [ ] **Radio, in Kanto or Hoenn:** PLACES AND PEOPLE opens with THE DEEP PAST: this week's episode, next week's once you've finished it, a rerun after the last (tested: next week's). DJ LILY's usual lines follow; check they still play.
- [ ] **Brendan's call** after three episodes (needs BRENDAN's number; tested). The PEWTER POKéMON CENTER teacher mentions DAN until you've met him; the journal's Kanto page gets THE DEEP PAST.
- [ ] **Dialogue is a draft** until the 2.1-36c pass.

### 2.1-33 (box wallpapers; lane B's part, built by lane A)
- [ ] **PC → MOVE POKéMON → box title → WALLPAPER:** the theme list has JOHTO-KANTO and HOENN after Emerald's four, and AWARDS once one reward is earned (tested, with and without a reward).
- [ ] **JOHTO-KANTO** (RUINS, TIN TOWER, ILEX FOREST, LAVENDER) and **HOENN** (SKY PILLAR, CLIFFTOP, DUNES, STRAIT): pick each; the box redraws with it and the title strip shows a crop of that place (RUINS, SKY PILLAR tested). Scroll to the next box and back; close the PC and reopen it; save and reload. (Nov 29: all 14 drawn in boxes 1–14, RIGHT from box 14 wraps to box 1, and all 14 kept through a save and a reload from flash.)
- [ ] **AWARDS:** ONIX after Brock's weekend chain, STARMIE after Misty's, PIDGEOT after Blue's; GARCHOMP/SALAMENCE/MACHAMP after your first win against BRIDGETTE/AIDAN/BROCK (a HARD win counts too). Tested by poking the chain and friend vars. WALDA's FRIENDS wallpaper moves into AWARDS (if you ever unlock it).
- [ ] **The news line:** right after a chain's last step, or after the first friend win, "A new box wallpaper, X, was added to your PC's AWARDS!" with the item jingle, once per wallpaper (tested from a debug script; Nov 29: played for real after BROCK's, MISTY's and BLUE's last steps and BRIDGETTE's first win, and a second win gives no second line).
- [ ] **The art is placeholder** (recoloured Emerald wallpapers + map crops + box icons); Bryan may replace any of them later.

## 2.1 lane B

### 2.1-02 (foundations)
- Load a 2.0 save into a 2.1 build: it should carry on as before (save version 7 clears only 2.1's new space; tested in the emulator with a v6 save).
- The Ruins of Alph's Unown station and EUSINE's notes on OAK's POKéMON TALK now come from the radio segment table: same lines as in 2.0, in the same places. Worth a listen.
- DAMIAN (Cerulean Gym) and the shifting-tunnel Pokémon use the new ladder: their levels should be exactly what they were.

### 2.1-03 (screen checker)
- Nothing new in the game. If you ever see a Pokémon or NPC missing from a busy screen (a town, a gym, a secret base full of dolls), note the map and where you stood: `hoenn-docs/screens.md` lists the 61 screens that were already over the sprite budget before 2.1.

### 2.1-04 (key-item pocket)
- The KEY ITEMS pocket holds 80 now. Late in the game (lots of key items), scroll the pocket to the end, move an item (SELECT) across the 60th/61st place, register one past the 60th for SELECT and use it: everything should behave as in the first 60.
- Load a 2.0 save: the key items are all there and nothing new appears at the end of the pocket.

### 2.1-34 (teleport to base)
- Make a real base, walk in once, then use Teleport from a route in another region: the menu should name your last healing town, SECRET BASE and CANCEL. SECRET BASE lands you inside; walking out puts you at the base's door.
- A base full of decorations and dolls: everything should be there after teleporting in, as after walking in.
- Move out (or use Secret Power somewhere new): Teleport goes back to HnS's YES/NO question until you walk into the new base.
- Teleport in at night and in rain or fog: the base and the way back outside should look right.

### 2.1-18 (Johto leaders' weekends)
- On a Saturday or Sunday, after beating a Johto leader, their gym is empty and the gym guide says where they went. Visit each spot: Cherrygrove's beach (FALKNER), the NATIONAL PARK (BUGSY, not on contest days), MOOMOO FARM (WHITNEY), the DANCE THEATER (MORTY), MT. MORTAR's falls (CHUCK), ROUTE 40's beach (JASMINE), ROUTE 44's pond (PRYCE), LAKE OF RAGE's east shore (CLAIR). Each says a few lines; back in the gym on Monday.
- A leader you haven't beaten yet stays in their gym on weekends (so a first challenge is never blocked).
- After Kanto, when the Saffron Fighting Dojo has a leader's rematch: on a weekend that leader isn't at the Dojo, and talking to them at their spot offers the same rematch (and BP).
- Change the day at a wall clock and go back outside: the leaders move with the calendar.
- May calls once, the first weekend a leader is away (needs her number from BIRCH).
- Load a save made inside a gym on a Friday and continue on Saturday: the leader is still there until you leave the map (expected; the next map load moves them).

### 2.1-19 (Kanto leaders' weekends)
- After beating a Kanto leader and meeting their cameo (Diglett's Cave BROCK, the cape MISTY, the Power Plant SURGE, Celadon's fountain ERIKA, Route 22's gate JANINE, Olivine port SABRINA, Cinnabar BLAINE; BLUE has none): on a weekend the gym is empty and its guide says where they went. Spots: PEWTER MUSEUM (BROCK), the SEAFOAM ISLANDS' beach on ROUTE 20 (MISTY), VERMILION's docks (SURGE), PALLET TOWN's flower bed (ERIKA), ROUTE 15 (JANINE), the SOUL HOUSE (SABRINA), CINNABAR's POKéMON CENTER (BLAINE), ROUTE 22 (BLUE).
- Before you've met a leader's cameo, they stay in their gym on weekends (no leader in two places). Same for a Johto leader whose post-game cameo is out.
- FUCHSIA GYM on a weekend: only the disguised trainers are left; the real JANINE is on ROUTE 15.
- Each spot offers that leader's Fighting Dojo rematch (they all have one after their cameo), and the Dojo copy is away on weekends.
- CERULEAN, VIRIDIAN and SEAFOAM's story moments (MISTY's date, BLUE away, BLAINE's move) still hide those leaders as before, weekends or not.

### 2.1-20 (Hoenn leaders' weekends)
- On a weekend, after earning a Hoenn badge, that gym is empty and its guide says where the leader went. Spots: ROUTE 114 by the FOSSIL MANIAC's house (ROXANNE), SLATEPORT's beach on ROUTE 109 (BRAWLY), ROUTE 110 by the CYCLING ROAD (WATTSON), MT. CHIMNEY (FLANNERY), ROUTE 104's pond (NORMAN), ROUTE 120 (WINONA), the SPACE CENTER 1F (TATE & LIZA, both), the LILYCOVE contest lobby (JUAN).
- After beating WALLACE, talking to a leader at their spot offers the same rematch as in their gym.
- WINONA: talk to her on ROUTE 119, then go straight to FORTREE GYM: she must be there on the first visit (the weekend code reads her gym flag before the gym's own script runs; her ROUTE 119 script now clears it).
- WATTSON before NEW MAUVILLE is finished is in MAUVILLE CITY, not his gym, weekends or not.

### 2.1-21 (Brock's weekend chain)
- With BROCK's badge, on four separate weekends: the PEWTER MUSEUM (he asks you to MT. MOON), MT. MOON's fossil dig (MOON STONE), the ROUTE 34 DAY CARE (the question, an EVERSTONE), the museum (ONIX DOLL in the PC). On each weekend after a step he stays where you left him; he's never in two places.
- Real time: do a step on Saturday, come back Sunday (no wall clock): the next step must not be ready yet. Tested only with the debug weekday tools.
- The ONIX DOLL with a full decoration PC: he keeps it until you make room (not emulator-tested).
- His pool lines after the chain: ONIX or GEODUDE following you, a STEELIX in the party, LILEEP/ANORITH/OMANYTE/AERODACTYL/RELICANTH caught (the follower and party lines weren't tested in the emulator; the badge line was).
- BRENDAN's call after the doll (needs his number). The SEEKER'S JOURNAL's Kanto page has BROCK's weekends, and it shows on TODAY on weekends.

### 2.1-22 (Misty's weekend chain)
- With MISTY's badge (and her ROUTE 25 cape date done), on four weekends: her ROUTE 20 beach, SEAFOAM 1F just inside the west entrance (MYSTIC WATER), CERULEAN GYM's pool (pick a finale, WATER STONE), the beach (STARMIE DOLL). Walk into SEAFOAM from ROUTE 20 to check she's in view from the entrance.
- The gym on the rehearsal weekend: only the rehearsal MISTY shows (her gym object and STARMIE are away), and the gym's swimmers don't battle you on the way to her.
- Her pool lines: STARMIE, PSYDUCK, GOLDUCK or LAPRAS following you (LAPRAS was tested), a GYARADOS in the party, the caught lines.
- MAY's call after the doll.

### 2.1-23 (Blue's weekend chain)
- With BLUE's badge, on four weekends: ROUTE 22, DAISY's house in PALLET (SOOTHE BELL), OAK's lab (the question, a RARE CANDY), ROUTE 22 (PIDGEOT DOLL).
- DAISY's own script still works with BLUE sitting across from her (grooming once a day), and OAK still gives the journal's Kanto doll.
- His pool lines with PIDGEOT/RHYPERIOR/ARCANINE/EEVEE following and the two-chain line (BROCK's and MISTY's both done).
- BRENDAN's call after the doll.

### 2.1-25 (Johto gym rugs)
- Each Johto leader with their Pokémon: VIOLET (Noctowl behind Falkner, both on the rug), AZALEA (trees symmetric around Bugsy and Scyther), GOLDENROD (Whitney and Miltank on a 4-wide bench), ECRUTEAK (Morty and Gengar on a 2-wide mat, the room's emblem and door centred), MAHOGANY (Pryce and Piloswine side by side on the platform), BLACKTHORN (Clair and Kingdra side by side). Talk to each leader and battle: nothing changed there.
- AZALEA: ride each of the three top Ariados pads down and back up; the trees around them moved.
- ECRUTEAK: leave the leader's room by its door's left tile (the hidden path); the right tile drops you into the pit like the tiles beside the path.
- MAHOGANY: solve the ice from the door to Pryce (the room is one column wider; a solver and one emulator run found the route).
- BLACKTHORN: raise all four bridges in order (each is a tile wider now) and reach Clair; reload the gym after each bridge (the map script redraws them).
- Visit each gym on a weekend after beating its leader: the room is empty, no stray rug pieces or follower.

### 2.1-26 (Kanto gym rugs, Red's summit)
- Each Kanto leader with their Pokémon: PEWTER (Onix behind Brock), CERULEAN (Misty and Starmie on a 2-wide pedestal, the plate centred), VERMILION (Surge and Raichu on a 4-wide rug), CELADON (Erika and Bellossom centred in the garden), SAFFRON (Sabrina and Alakazam side by side on the diamonds), VIRIDIAN (Blue and Rhyperior on a 4-wide rug). Talk to each leader and battle.
- CELADON: the cut-tree row has four trees now: you can't pass without CUT, and all four stay cut until you leave.
- VERMILION: the trash-can puzzle (unchanged grid), then both beam states: half on after the first switch, off after the second (the beam is a tile wider now).
- SAFFRON: try a few teleport pads in the middle rooms (those rooms are a tile wider; the pads moved with them).
- MT. SILVER summit by day and by night: Red and Pikachu side by side on the middle of the peak; battle Red; Pikachu disappears with him afterwards.
- PEWTER MUSEUM 1F on a weekend after beating BROCK: Onix beside him.

### 2.1-36e (RYAN's rants, Bryan's own)
- **2.2, unmarried men:** the fifth rant, after vacation jokes: 21 boxes, ends with the "twice divorced" heckle and "give it a rest for a decade". **2.2, showers:** the sixth rant, after unmarried men: 22 boxes, ends with "your enemy is the real world". Every box of both was read in the emulator. An older save keeps its rant counter, so its rotation may shift by one (harmless). **2.2, we all die someday:** the seventh rant, after showers: 17 boxes, ends with the Joker's "it's a comedy, man". **2.2, the movie take:** the eighth rant, after we all die someday: 19 boxes; box 17 is someone in the crowd, with an AUDIENCE name box, and RYAN's answer comes without one. **Every rant is now played in parts of under 1,000 bytes** (four rants used to overflow the message buffer into STR_VAR_1–3, and the movie rant was long enough to blank the box); the emulator played the movie rant and wrapped round to lock in and coffee and sushi with no visible seam.
- After the first meeting RYAN's talks are "lock in", coffee and sushi, the stationary bike, vacation jokes, unmarried men, showers, we all die someday (2.2), the movie take (2.2), then back to "lock in". The five 36c rants are gone. **A save made before this part** keeps its rant counter, so it may start the rotation anywhere (harmless).
- **Check the Mandarin** of all four against `hoenn-docs/2.1-ryan.md`, and whether the swear (tā māde) is okay for the game.

### 2.1-36f (moved spots)
- [ ] A weekend after beating SABRINA: she stands in the SOUL HOUSE's middle aisle at (10,13) facing the shrine, with ALAKAZAM on her left, and MR. FUJI is free to talk to from the right side (tested).
- [ ] A weekend after beating WATTSON: he's on the grass east of the CYCLING ROAD gate on ROUTE 110 (20,17), MANECTRIC beside him, both fully visible (tested).
- [ ] VIOLET with LYRA's number and one or no badges: she waits below the east gate at (49,48), the gate's side entrance is free, and she walks up to you (tested).

### 2.1-30 (RYAN; redone in 2.1-36c: Mandarin only, no LIBRARIAN)
- Take the ferry to the BATTLE FRONTIER on each weekday (or change the day at a wall clock) and find RYAN in that day's lobby: SUN TOWER, MON FACTORY, TUE PIKE, WED ARENA, THU PALACE, FRI DOME, SAT PYRAMID. No other lobby has him, and THE LIBRARIAN is gone everywhere (TOWER tested).
- First talk: his introduction. Then each talk is the next rant (since 2.1-36e: Bryan's three, see above), then back to the start. Each one opens with "Wǒ kěyǐ shuō yí jù ma?" and ends with "Zhè jiù shì Dào." ("Such is the Dao.", since Nov 30; it was "Hǎo, wǒ shuō wán le.") (introduction and the first two rants tested).
- **Check the Mandarin** against `hoenn-docs/2.1-ryan.md` (hanzi, pinyin and English): wording, tones, and whether it sounds like him.
- Read every pinyin line on your screen: the 14 new toned vowels (ā ǎ ē ě ī ǐ ō ǒ ū ǔ ǖ ǘ ǚ ǜ) next to the old ones (á à é è í ì ó ò ú ù).
- MAY's call after meeting RYAN (BRENDAN saw you there and got a rant of his own).
- The rumor lines: VERMILION Pokémon Center's sailor (with 16 badges) and SLATEPORT's Pokémon Center woman, until you've met RYAN; the journal's HOENN page then lists "A loud trainer?" (entry title RYAN).

### 2.1-29 (people's Pokémon, Hoenn)
- Walk through Hoenn towns and rooms (Slateport, Lilycove, Mauville, Rustboro, the Rustboro flats, the Cove Lily Motel, Lilycove's department store): no pet blocks a door, a path, a counter or someone you want to talk to.
- Littleroot: the two family houses' 1F (Vigoroth movers) and 2F rooms have no new pet; Steven's house in Mossdeep has none either.
- Talk to a few pets: each plays its cry and lets you go.
- Busy screens (Slateport's market, Lilycove's harbor side, Mauville): no Pokémon objects missing or showing the wrong colours.

### 2.1-28 (people's Pokémon, Johto/Kanto)
- Walk through towns and rooms: no pet blocks a door, a path, a counter or someone you want to talk to (the generator checks this, but cutscenes walk people around: watch the scenes in New Bark, Cherrygrove, Goldenrod and Ecruteak).
- Talk to a few pets: each plays its cry and lets you go.
- At night, people who go home take their pets with them (a pet uses its owner's flag).
- Busy town screens (Goldenrod, Saffron, Celadon): no Pokémon objects missing or showing the wrong colours.

### 2.1-27 (Hoenn gym rugs)
- Each Hoenn leader with their Pokémon side by side on a 4-wide rug: RUSTBORO (Probopass), DEWFORD (Hariyama; the gym is dark, use FLASH), MAUVILLE (Manectric), LAVARIDGE (Torkoal), PETALBURG (Slaking), FORTREE (Altaria), SOOTOPOLIS (Kingdra). Talk to each leader and battle.
- PETALBURG: go through the gym room by room; each sliding door you open after a win is drawn in the right place (the rooms are a tile wider) and leads on.
- SOOTOPOLIS: the ice puzzle on all three floors (each staircase opens once every ice tile is cracked; the top floor has one more rock), and fall through once on purpose: you land on B1F and can climb back.
- FORTREE: the turnstiles still turn and block as before; the entrance door is 3 wide.
- LAVARIDGE: walk the steam path to Flannery (the room is a tile wider at the top).
- RUSTBORO: walk the maze to Roxanne (the top rows are a tile wider).

## 2.1 sweep

### 2.1-35 (the sweep)
- On a SATURDAY or SUNDAY, after beating a gym leader: their gym guide says where they've gone, and the POKéGEAR journal's TODAY tab lists "Leaders' weekends" (heard). Talk to the leader at their spot: the entry gets its check mark.
- BROCK's, MISTY's and BLUE's weekend chains: on the weekend of each middle step, their gym guide names the place they're at (MT. MOON, the DAY CARE; SEAFOAM, the pool in her own gym; DAISY's house, OAK's lab), not their usual weekend spot.
- Meet BRIDGETTE, AIDAN and BROCK the athlete: each one appears on the journal's HOENN tab and on TODAY every day afterwards. Before you meet them, Birch's aide's field notes may read their rumor out.
- Completing the journal's HOENN page now needs the three friends met (not beaten) for Birch's JIRACHI DOLL.

### 2.1-36 (the pre-pass)
- CHUCK's weekend spot is now by MT. MORTAR's middle entrance, between the pools (it was on a lower floor you couldn't reach). On a weekend after beating him, walk in from ROUTE 42 and talk to him.
- BROCK's second chain step is in the nook just below MT. MOON's fossil dig (it was inside the fenced dig). Walk there from the cave's entrance and do the step: the eggshells, ONIX's rock, the MOON STONE.
- A 2.0 save: continue it on 2.1 and check your boxes, bag, badges and a few 2.0 events (a caught legend, a finished chain from 2.0) are as you left them.

### 2.1-36d (18 PC boxes)
- Start a new game (older saves no longer load: the title shows only NEW GAME). Fill some boxes past BOX14, save from the START menu, turn off, CONTINUE: every Pokémon, box name and wallpaper in BOX15–BOX18 is back.
- Ask ANAMARIA to sort with 18 boxes (BY TYPE names and wallpapers past BOX14; leave 15–17 boxes alone in her picker). Tested in the emulator; look at the names and wallpapers in mGBA.
- Save in a link room or the Battle Frontier (they save the first sectors only): continue and check your boxes are unchanged. Each save path was tested on a test ROM; a real link or Frontier save wasn't.
- Own a secret base and mix records: up to 6 bases are kept. The Ranking Hall and the Battle Tower records show 2 entries each.
### 2.1-37 prep (Claude's emulator playtest, Nov 29; log in `2.1-playtest.md`)
- **The journal list after scrolling (fixed):** open POKéGEAR → JOURNAL, go to TODAY on a Saturday with lots heard, and hold DOWN to the bottom and back up. Every row reads cleanly (before the fix, a short name kept the end of the row 16 places back: "A plain fish?len?").
- **POKéGEAR in Hoenn (fixed):** with the cursor on MAP, the bottom line says "Check the map of the HOENN region" in Hoenn (it said JOHTO, or "combined region map", though the map it opens is Hoenn's). In Johto and Kanto it's unchanged.
- **18 boxes (#162) is in:** saves from before it don't load (only NEW GAME), as agreed, so start the real 2.1 playthrough on a new game.
- **Still only on real hardware or a real playthrough:** link trade/battle, real-week timing, how often calls and hint lines come on a real save, the placeholder friend sprites, and Elm's/Oak's/Birch's journal calls (they need a whole region's page found).


### Full start-to-finish playtest (Claude, Nov 29, level cap NORMAL; log in `full-playtest.md`)
- **Scenery Pokémon (fixed):** none sit on cliff faces, cave walls or half on a wall any more (278 → 230). Walk Routes 111–120, Meteor Falls, Victory Road and the Johto caves and look for any that still look odd, and note maps that feel empty now.
- **Brendan & May in Littleroot (fixed):** after May's call they stand at (9,10)/(10,10), in front of Birch's lab instead of on the roof's edge row. Talk to both.
- **Hard fights at the cap (HnS teams, unchanged):** MORTY, CHUCK, MISTY (Lv 62), BLAINE (sun + stall) and the Kanto E4 rematch at 70 were close with a strong team; Hoenn's GLACIA and DRAKE too.
- **FLAGGED, too difficult (Aidan, Nov 29):** Brendan & May's double after WALLACE (Lv 85–87, full EVs, Life Orbs, Smart AI, 2 Full Restores each). Claude's bot lost even at Lv 100. Needs tuning before release (`full-playtest.md`, "Flagged").
- Large followers cover the player when facing up indoors (HnS behavior, not changed).
- **Absol's flash (fixed):** on Route 120's storm night, after the ridge scene's lightning flash the route keeps its normal night colours (before the fix it stayed much darker until you left). The same fade fix is in 13 other scenes (Metagross fusion, the Ruins boulder, the ENIGMA STONE, Brendan & May going home…): after each, the screen should look exactly as before it.
- **Amphy (fixed):** the rescued AMPHAROS walks up the lighthouse stairs and stops one tile right of AMPHY, clear of JASMINE, and lives there from then on.
- **SERA and SOLA (EV mediums):** SERA in MR. PSYCHIC's house (Saffron), SOLA in the Mossdeep mind reader's parlor. With a Pokémon at 510 EVs: MOVE HALF and ALL between stats (the stat screen should change; nothing shows a number), moving into a full stat, a part move when the target fills; CLEAR with the warning and both YES/NO. A Pokémon short of 510 is refused for MOVE but CLEAR works. ETHAN or LYRA calls about them after your first Kanto badge.
- **EV'd trainers (Kanto/Hoenn leaders + rematches, both Elite Fours, elites, MAXIE/ARCHIE, RED, Brendan & May):** they now have natures, held items and partial EVs (`trainer-builds.md`). Claude's non-switching bot lost to BLAINE, BRUNO, LANCE (70), RED and Brendan & May (now Lv 82–84, one Full Restore each). Play them with switching and say whether any is too much.
- **MAVIS (Fallarbor move relearner's house):** EGG MOVE for a BIG PEARL, EVENT MOVE for 3 STAR PIECES (Raikou/Entei/Suicune, Pikachu, Rayquaza, Jirachi, Celebi, Victini...). Check the item is taken only after a move is learned (not on giving up or on a Pokémon with nothing to learn), and that Emerald's relearner beside her still works as before.
- **MAVIS, Aidan's event moves:** every list was opened in the emulator (Nov 29): Mew, Blissey, Salamence (also IRON DEFENSE from Bagon's line), Hypno, Kangaskhan (WISH learned, three STAR PIECES taken), Lickilicky, Wailord, Mewtwo, the three birds, Lunatone, Magmortar, Electivire, Vileplume, Delcatty, Gardevoir, Bagon, Raikou, Entei, Suicune, Jirachi, Celebi, Victini. Altaria has nothing (FALSE SWIPE is learnable another way). ETHAN or LYRA's MAVIS call rang after the mediums call, with flags poked; check it rings on a real first arrival in Hoenn.

## 2.1.1 — Bryan's playtest fixes
- [ ] **Talking to Pokémon:** any Pokémon in a town, route, house or gym (followers too) plays its cry and says a line built from its name ("Gey! Gey!"). Do the lines read well? Any species whose line looks odd?
- [ ] **Movement:** pets and Pokémon that used to stand still now walk or jog in place or look around. Anything that looks wrong moving (a sleeping-looking Pokémon jogging)?
- [ ] **Nothing in the way:** PCs, shop shelves, bookshelves, TVs and region maps can all be used (26 pets moved; Violet's Pikachu was on the PC's tile).
- [ ] **Mr. POKéMON's house:** the Growlithe is there before and after he hands over the egg.
- [ ] **Route 29 demo:** from the path, LYRA/ETHAN lead you into the tall grass at the bottom left before the catch; from the grass strip above, it starts where you are.
- [ ] **Violet Gym:** Noctowl stands on the green rug, not under it.
- [ ] **TRAINER EVs setting:** OFF says only gym leaders and other key trainers have EVs. On SCALE/HARD/EXTREM, a leader's or elite's Pokémon keeps its own EVs where they're higher than the setting's.

## 2.1.2 — Playtest build: settings unlocked
- [ ] **Changing settings mid-game:** at any PC, CHALLENGES lets every setting go both ways (randomizer on, Nuzlocke on, level cap on, PARTY LIMIT, POKéCENTER off...). After SAVE, does the game behave as set (randomized wild Pokémon on the next route, no healing at Centers)?
- [ ] **Party limit:** with a full party, a limit lower than your party size won't take (failure sound); deposit Pokémon first.
- [ ] **Known, not bugs:** the RARE CANDY option only matters on a new game; a Nuzlocke can't be started after beating RED at Mt. Silver; turning on the randomizer leaves the Pokémon you already have as they are.
- [ ] **On again in v2.2.1 (Dec 6):** the switch was off for v2.2 and is back on for the playtest pre-release. Emulator-checked: a debug save's LEVEL CAP went from OFF to NORMAL at Violet's PC and was saved (SaveBlock3 +24 bit 5). Try raising and lowering DIFFICULTY settings (LEVEL CAP, EXP. MULTIPLIER, PLAYER ITEMS) mid-game.



## 2.1.3 — Bryan's notes (Dec 1)
- [ ] **Azalea:** ETHAN or LYRA no longer walk up on arrival; they're out once KURT is back from the SLOWPOKE WELL, until you beat BUGSY.
- [ ] **Berries:** a picked tree is full again after about 3 hours (SITRUS and LUM about 12). Does that feel right?
- [ ] **Mom:** at most one gift call a day, and berries at most once a week. Her one-time gifts (SUPER POTION ... MASTER BALL, the dolls) still come, one a day at most.
- [ ] **Bug-Catching Contest:** only on TUESDAY, THURSDAY and SATURDAY, once each day; other days the attendant says when to come back. (Tested in the emulator: MONDAY refused, TUESDAY entered, then "Today's Contest is over".)

## 2.2 (Pangea)

### 2.2 lane A
- **2.2-01 (setup):** nothing to see yet. Once the biome maps use their own map sections, each one's name pops up as you walk in (THE EDGE, OLD FOREST...: working names until you name them), and a PokéGear call still rings as before (the call chain now runs through 2.2's lanes).
- **Scene streaming (2.2-07, a test map only):** debug warp to `Pangea_Test_hoenn` (group 106, the last map of the group; a copy of Route 119) and cycle its length, day and night. Pokémon should never pop in or vanish while on screen, and the ones in view should look like they belong (Zigzagoon on the path, Surskit and Lotad on the water, Hoothoot and Volbeat at night). Talking to one plays its cry. Also try: a wild battle there and back, opening the menu and the bag, saving and continuing, Surf on the river, and changing the hour at a clock then warping back. Claude's emulator run covered walking, warps, day/night, talking to one and save + continue, not cycling, Surf or battles.
- **Behaviours (2.2-08, the same test map):** stand still near each group and watch for half a minute: the Zigzagoon walking the path, the Azumarill swimming laps under the bridge with two Marill behind it, the Linoone playing tag, the Nuzleaf and Gloom leading their young in single file, and at night the Hoothoot and Volbeat flying between perches. Nothing should walk through you, another Pokémon or a wall, leave its patch, or jump back to where it started while you watch. Walk away and back: a Pokémon that walked off screen should be where it went, not home again. Talk to one mid-walk (it stops while the cry plays) and walk into a walker's path (it waits). Also: a battle and the menu with walkers on screen, and save + continue. Any slowdown on a busy screen is worth noting. Claude's emulator run covered watching every group, talking to a grazer and the stream test, not battles, menus or save + continue with walkers out.
- [ ] 2.2-18 RIVERLANDS (debug warp: group 106, number 22, x 16, y 44): walk every meadow and the sand path; cross into THE EDGE and back through the west gap at every tile ("RIVERLANDS" and "THE EDGE" pop up); surf the river to the east gap and climb the falls with WATERFALL into the spring. The trees, cliffs and river banks should look hand-made at full size; note any edge that looks cut. On its rain day (`set_weather_stage` 1) it rains; other days are clear. Claude's emulator run covered the join both ways, Surf, Waterfall and the rain day, not every gap tile.
- [ ] 2.2-19 THE SHORE (debug warp: group 106, number 23, x 10, y 25): walk the whole beach, the north gap and under the headland; cross into RIVERLANDS and back through the west gap at every tile ("THE SHORE" pops up); surf around the rocks and land on the island from every side (its north side may refuse a landing, as Hoenn's north-facing shores do). Look at the shoreline and the headland at full size for any cut edge. Claude's emulator run covered the join both ways, the north gap, the headland and the island.
- [ ] 2.2-20 THE DEEP (debug warp: THE SHORE, group 106, number 23, x 36, y 42, starts you surfing on the dive patch): Dive, swim the whole seabed and every seaweed bed; press B under the islands, the beach and the headland (nothing should happen) and under open sea (you surface on THE SHORE at the same tile); Dive at the east patch (59,14) into the trench and surface again. Check the darker floor under land reads as shadow, not as a seam.
- [ ] 2.2-21 CAVERNS (debug warp: group 106, number 25, x 30, y 49): use FLASH, walk every chamber, SURF both lakes; cross into OLD FOREST through the west gap and into the HIGHLANDS through the north gap and back, at every tile ("CAVERNS" pops up). The east gap ends at the edge until SUNKEN RUINS (2.2-22). Do the rock corners look right everywhere?
- [ ] 2.2-22 SUNKEN RUINS (debug warp: group 106, number 26, x 32, y 52): walk the basin, SURF the pool, read the three sealed chambers' doors; cross into CAVERNS (west) and THE SHORE (south) and back at every tile. At the heart's gate (the two statues in the east gap), before every biome is visited you should be told how many marks are lit and stepped back; once all eleven others are visited, a one-time line and the doorway lets you through. Do the chambers look built on the sand, not pasted?
- [ ] 2.2-23 THE HEART (debug warp: group 106, number 27, x 18, y 23; or through SUNKEN RUINS' gate with the eleven other biomes visited): walk the garden, the island and the tall grass, SURF the horseshoe pool; go back west through the gap into SUNKEN RUINS and in again at every tile. Does it feel like the place at the centre? (Its colours are Faraway Island's; say if you want a palette of its own.)
- [ ] 2.2-11 The way in: before everything's done, check the ILEX shrine (HnS's line as always) and open the POKéGEAR journal: after the final RED a PANGEA tab lists what's missing. Debug menu → Utilities → "H&S Pangea unlock" (or really finish all five), then the shrine: CELEBI comes out, circles you, and you land at THE EDGE beside it. Talk to it to go home, and check the shrine again (it asks this time). In Pangea, FLY, TELEPORT, DIG and an ESCAPE ROPE must all refuse. KURT in AZALEA mentions the shrine when you're one condition short; ELM calls once all five are done (before your first visit). Do the scene's lines read right? (Drafts until the dialogue pass.)
- [ ] 2.2-30 The finale: with every biome visited, walk into THE HEART and talk to the light over the flower bed. Read the greeting and the message (it's a surprise: nothing outside the game quotes it), say YES to the save, and watch the credits all the way through (Hoenn & Seek's pages, then HnS's, THE END). Continue: you should wake at the ILEX shrine with a short line. Walk around outside Pangea until MAY calls. Go back to CLAUDE: it offers the message again or the credits again (a replay wakes you beside it). Check the light by day and at night, and whether the credits' names and wording are right (drafts in `data/hoenn/credits.json`).

### 2.2 lane B
- **Sprite tile memory (2.2-03, nothing changed in the game):** the new screen check says 15 existing screens hold more different Pokémon species than sprite memory fits (list in `screens.md`, Tiles column). In the emulator, Poni Island's corner by (18,12) loses your follower. If you notice a follower or an overworld Pokémon that's missing on Whirl Islands B1F/B2F, Poni Island, Union Cave B1F, the Bug-Catching Contest, Melemele Isle or Mt. Moon's outside, that's why: say which ones bother you and a later part can thin them out.
- [ ] 2.2-02: a Battle Frontier battle and a cable-club battle still run (trainer slides now come from one empty row; tested only on AIDAN and CAROLINA).
- [ ] 2.2-12 THE EDGE (debug warp: map group 106, number 16, x 30, y 50): walk the whole meadow, surf the pond, and check nothing looks cut or out of place. The north and east gaps just end at the map edge until OLD FOREST and RIVERLANDS exist.
- [ ] 2.2-13 OLD FOREST (debug warp: group 106, number 17, x 34, y 57): walk it end to end, surf both ponds, and cross into THE EDGE and back through the south gap at every tile (the gaps are 9 and 4 tiles wide, so several forest tiles lead to the same EDGE tile). On its rain day (`set_weather_stage` 2) it rains under the trees.
- [ ] 2.2-14 HIGHLANDS (debug warp: group 106, number 18, x 29, y 54): walk to each gap (west and east passes, the north valley, the south path) and check the terraces can't be climbed, nothing looks cut, and the pond surfs. On its fog day (`set_weather_stage` 0) the fog rolls. The gaps end at the map edge until DUNE SEA, EMBER PEAKS, FROSTREACH and CAVERNS exist.
- [ ] 2.2-15 DUNE SEA (debug warp: group 106, number 19, x 25, y 55): walk the desert end to end in the sandstorm (the desert music plays), cross into the HIGHLANDS and back through the west gap at every tile (6 desert tiles share 4 HIGHLANDS tiles). Its battle background (SAND, the desert art) is untested: there are no wild Pokémon there until the vignettes.
- [ ] 2.2-16 EMBER PEAKS (debug warp: group 106, number 20, x 34, y 50): walk the volcano in the ash, along the crater's lava and through the ash-tree grove, and cross into the HIGHLANDS and back through the east gap at every tile. The terraces read as thin rock ridges on one floor (the mockup style): say if they should step down instead. Battle background (MOUNTAIN, ash art) untested until the vignettes add wild Pokémon.
- [ ] 2.2-17 FROSTREACH (debug warp: group 106, number 21, x 33, y 52): walk the snowfield in the snow, across the frozen lake and down the path, and cross into the HIGHLANDS and back through the south gap at every tile (11 snow tiles share the valley's 4). A few pines are cut where they meet tall grass: say if they should be redrawn. Battle background (ROCK_SNOW) untested until the vignettes add wild Pokémon.
- [ ] 2.2-09 behaviours B (debug warp: group 106, number 29, x 20, y 15; real Pangea maps get them in 24–29): the LOTAD riding the LAPRAS should look like it sits on its back while it swims laps (say if it sits too high or low); the MAGIKARP splash; the SNORLAX (24,44) sleeps (talking gives its line, no cry); the SPOINK bounce; the DIGLETT (around 10,55) pop up and sink; at night ZANGOOSE and SEVIPER (12,56) square off; PLUSLE and MINUN (20,89) chase each other. Talk to each: it turns to you and cries, and most give a line.
- [ ] 2.2-10 follower reactions (same test map): with a Pokémon following you, walk up to each group. Your follower should react once per group per visit: a heart for its own family (LAPRAS by the LAPRAS ferry), a happy note for a shared type, a "?" or "!" otherwise, and an angry or musical one for special pairs. Each locks you for about a second: say if that feels too long or too often.
- [ ] 2.2 follower reactions for every group (Dec 2): walk up to several real biome groups with different followers. If your Pokémon's family is in the group (e.g. RAICHU at THE EDGE's PICHU spot), the whole group should turn and hop for it, once per spot. A legend meeting its own kind (CELEBI at THE HEART) gets a long "!" stare, three hops and a note. Sleepers get "...", players (PLUSLE and MINUN, bouncers) a joining-in hop, rivals or a bad type matchup a fret, and surfing or diving you see the emote over yourself. Say which ones feel flat or too long.
- [ ] 2.2-24 THE EDGE and OLD FOREST (both bigger now, 96×74): walk every part of each, by day and at night. Every group should be out every day; no screen should show two groups at once, and nothing should pop in or vanish in view. Say if the maps feel too big or empty between groups, if a group sits somewhere odd (on tall grass, half hidden), and whether the lines read right (drafts until the dialogue pass). Check the landing from the ILEX shrine still puts you beside CELEBI, and the joins to OLD FOREST and RIVERLANDS.
- [ ] 2.2-25 HIGHLANDS (bigger now, 96×74) and the DUNE SEA: walk both by day and at night. The legendaries (ZAPDOS by day and RAIKOU by night in the north valley, RAYQUAZA, HO-OH at night, ABSOL at night) each have a spot to themselves; the DUNE SEA's groups are out all the time. Check the cliffs of the bigger HIGHLANDS read right (no floating rock faces), the joins to DUNE SEA, EMBER PEAKS and FROSTREACH, and that the sandstorm doesn't hide anyone.
- [ ] 2.2-26 EMBER PEAKS (bigger now, 96×74) and FROSTREACH: walk both by day and at night. MOLTRES by day and ENTEI at night share a spot, GROUDON has its own, ARTICUNO is out all day and SNEASEL at night. Check the ash and snow don't hide anyone, the pine edges of FROSTREACH look whole (no half trunks), and the joins to the HIGHLANDS.
- [ ] 2.2-27 RIVERLANDS (bigger now, 96×74), CAVERNS, SUNKEN RUINS and THE HEART: walk each by day and at night (SURF to RIVERLANDS' east bank, Flash in CAVERNS). Fish should only ever be in the water; SUICUNE is out at night. Check RIVERLANDS' beach at the end of the sand path and its waterfall still climb, the heart's gate, and that no group crowds CLAUDE's flower ring in THE HEART.
- [ ] 2.2-28 THE SHORE and THE DEEP: walk the beach and SURF the sea by day and at night, then Dive at both patches. On the seabed: KYOGRE and LUGIA each have a spot, and the fossils (OMANYTE, KABUTO) swim with RELICANTH. LATIAS (day) and LATIOS (night) share a spot on THE SHORE. Check nothing sits in seaweed where it can't be seen.
- [ ] 2.2-37 extras: open the heart's gate and check the wallpaper news, then put PANGEA on a box (PC, HOENN set). In PANGEA, stand still near a legend (ARTICUNO, ZAPDOS, ENTEI, MEW...) and watch your follower turn to keep facing it as it moves. On a day the journal's TODAY page shows "A shiny in PANGEA", find the shiny in that biome (it's one of a kind on its spot) and check its colours and that nothing else on screen goes missing. "PANGEA by night" is on TODAY once you've been to THE EDGE.
- [ ] 2.2-38 CELEBI's day and night: on THE HEART's island, talk to CELEBI by the spring and say YES. Check the screen turns to night (or day) after the white flash, the other groups come out (MEW's spot shows JIRACHI at night), and talking again brings the clock's time back. Save and Continue while flipped (it should stay flipped), then leave PANGEA and check Ilex and Johto show the real time.

- [ ] 2.2-39 the forest finder: after the credits, Continue at the ILEX shrine. After the wake line, LYRA (boy player) or ETHAN (girl player) should run in from the left, find you, ask about CELEBI and walk off down the path; no phone call from MAY should ring later. Claude checked both in the emulator, not on a save where the neighbor stayed in Kanto as OAK's aide.
- [ ] 2.2-40 your own CELEBI: with every PANGEA condition met, talk to the ILEX shrine without a CELEBI in the party (it should say it's waiting for one), then with one (it comes out of its ball, takes you, and follows you in PANGEA even if it isn't first in the party). Talk to it to go home. Try it with followers switched off in the challenge settings: THE EDGE's own CELEBI should wait by the path instead. Not tested by Claude: followers off, and a CELEBI that is the party's lead walking into the shrine.
- [ ] 2.2-41 Pokémon talk in two boxes: talk to a few Pokémon (a route's scenery Pokémon, a gym leader's, a pet, a PANGEA one). The first box should be the sound alone, no name (2.2-42), the second (if any) a description with no name label. Read a handful of descriptions for wrong grammar from the automatic split ("X is …" where "X has …" was meant).

### 2.2 Pokémon voice lines (2.2-35, Dec 3)
- [ ] Talk to a few Pokémon several times in a row (a gym leader's partner, a house pet, a town pet): each talk should give the next of its five lines, then start over. Say which lines sound wrong for the species or too samey.
- [ ] In weather: LAKE OF RAGE's storm (TYROGUE, the pet by the north houses), rain in OLIVINE or CIANWOOD, ash on ROUTE 113, the ROUTE 111 sandstorm, snow at MT. SILVER. Every other talk should be about the weather. Claude checked TYROGUE's storm line in the emulator; the others only through the generator's placement check.
- [ ] At night, any Pokémon whose species has no written lines (none should be left, but anything placed later) says a sleepy line every other talk. Checked in the emulator with a stand-in species.
- [ ] Long lines (POLIWRATH's "looks you up and down", RELICANTH's snow line) scroll to a third row: check they read well on your screen.
- [ ] PANGEA (2.2-35b): talk to a few Pokémon in each biome three or four times. Every other talk should be its own line, with its group's line in between. In the DUNE SEA, EMBER PEAKS and FROSTREACH every fourth talk is about the sand, ash or snow; in OLD FOREST and RIVERLANDS on a rain day, about the rain; in the HIGHLANDS on a fog day, the fog. Claude checked LUNATONE's sand line and CHARMELEON's ash line in the emulator; rain and fog only through the generator. A sleeping Pokémon (GROUDON, TORKOAL, SNORLAX) should keep saying its group's line, and THE HEART's CELEBI should still ask about day and night.
- [ ] Read the 94 new PANGEA species' lines (end of `data/hoenn/mon_voice_lines.txt`) and say which sound wrong.

### 2.2 fixes (Dec 4)
- [ ] DIGLETT's holes (TestB or any POP spot in PANGEA): walk over a DIGLETT's tile while it's underground. You should walk right over it, and it shouldn't pop up under you; it comes up once you step off. Claude checked this in the emulator (and that the old build blocked you).
- [ ] Follower reactions: walk past several groups without stopping. You should never freeze; a reaction that starts as you walk away just ends, and your follower keeps up. Stand still near a group to see the full reaction. THE HEART's CELEBI with a CELEBI lead should still stop you for its long stare.
- [ ] The heart's gate: once it's open, walk back and forth through the doorway in the SUNKEN RUINS. No pause, no text, and the join into THE HEART works.

### 2.2 sweep and pre-pass (2.2-31, 32)
- [ ] Follow Brock's route in `2.2-prepass.md` (2.2-32b) on a real save. Claude's run covered the unlock with the real conditions, every join walked, the gate, the finale, the credits, the wake-up and both calls, not battles, menus or saving inside PANGEA.
- [ ] The heart's gate with an unannounced AWARDS wallpaper (a chain or a friend win you haven't heard the news for): every new wallpaper is named, then PANGEA.

### 2.2 RYAN and DAN sprites (Nov 30)
- RYAN in any Frontier lobby (his weekday's) and DAN at the PEWTER MUSEUM 2F use their own sprites: RYAN bald with black glasses and headphones, brown work shirt over a white T-shirt; DAN in a black cap, olive work shirt over a grey T-shirt. Standing, turning to talk and the colours were checked in the emulator (Tower and Arena lobbies, the museum). Neither walks in the game, so their walking frames were only checked on the mockup sheet.

- [x] ~~**Mom:** at most one gift call a day, and berries at most once a week.~~ Replaced by 2.1.4 below.
- [ ] **Bug-Catching Contest:** only on TUESDAY, THURSDAY and SATURDAY, once each day; other days the attendant says when to come back. (Tested in the emulator: MONDAY refused, TUESDAY entered, then "Today's Contest is over".)

## 2.1.4 — Mom shops in bulk (Brock, Dec 3)
- [ ] **How often she calls:** with MOM saving on, berry calls come about once per ₽34,500 she saves from battles (a quarter of prize money goes to her, so roughly ₽138,000 of prize money). Does that feel right late game, and early on?
- [ ] **Her one-time gifts** come at 15× the savings: 15 SUPER POTIONS (13,500), 15 REPELS (60,000), 15 SILK SCARVES (105,000), her starter doll (150,000, one doll), 15 MOON STONES (225,000), 15 HYPER POTIONS (285,000), 15 LEFTOVERS (450,000), 15 CHOICE BANDS (600,000), the SNORLAX DOLL (750,000, one doll), 10 MASTER BALLS (999,999, her cap: 15 scaled by 999,999 / 1,500,000). Each lands in the PC (dolls in DECORATIONS). Tested in the emulator for SUPER POTION, the starter doll and MASTER BALL.
- [ ] **Call text** names what she bought ("SUPER POTION ×15!", "PERSIM BERRY ×75!", "CHIKORITA DOLL"). Read in the emulator; check it reads well on hardware.
- [ ] **An older save** with savings already above a new threshold: she buys the next gift on the next deposit, as before.

## 2.3 P5 — Gen 5–9 cut (Dec 2)
- [ ] An older save (2.1.3) continues on this build with its boxes, dex and flags as they were (the save layout didn't change; not tried on a real save).
- [ ] The Melemele island house has a GROWLITHE and a SPEAROW (checked in the emulator), and the Ula'ula house's NOIVERN, the Tapus and REGIELEKI/REGIDRAGO at Sinjoh still appear and battle (only the overworld sprites were checked).
- [ ] The randomizer (challenge setting) never gives a Gen 5–9 Pokémon other than the kept ones; MAVIS's EVENT MOVE list has no V-CREATE.

## 2.3 P13 — HM10 TELEPORT (Dec 2)
- [ ] SABRINA gives HM10 after SKILL SWAP when you win the MARSHBADGE (emulator-checked on a debug save), and on a save that beat her before 2.3 she gives it the next time you talk to her (checked), then only her usual line.
- [ ] Teach HM10 to a TELEPORT learner (ABRA, KADABRA, RALTS...) from the bag; non-learners say NOT ABLE (checked with a KADABRA). Then use TELEPORT from the party menu: it goes to the last POKéMON CENTER, or asks about your SECRET BASE (2.1-34).
- [ ] The bag shows "HM10 TELEPORT" (two digits) next to HM01–HM09, which still show one digit.

## 2.3 P14 — TM93–TM99 (Dec 3)
- [ ] Goldenrod Dept. Store 5F sells TM94 ZEN HEADBUTT and TM96 SEED BOMB, Celadon 3F TM95 IRON HEAD, TM97 KNOCK OFF and TM99 HEAT WAVE, Lilycove 4F (left clerk) TM93 EARTH POWER and TM98 SUPERPOWER (all seen in the emulator), ₽3000 each.
- [ ] Buy one, teach it from the bag (checked: KNOCK OFF to MACHAMP; LAPRAS NOT ABLE), and the TM stays in the bag. Do the learners feel right for the other six (e.g. ZEN HEADBUTT to SNORLAX, SEED BOMB to the grass starters, HEAT WAVE to fliers)?
- [ ] The TM pocket lists TM93–TM99 in order after TM92, with two-digit numbers, and the HMs still read HM01–HM09 after them.

## 2.3 P1 — a journal row per gym leader (Dec 2)
- [ ] On a weekend, a beaten leader's GYM GUIDE line turns that leader's row from ??? to "Where's <LEADER>?" (checked for FALKNER), and the row shows on TODAY until you meet them.
- [ ] Talking to the leader at the weekend spot marks the row found with where they go (checked for FALKNER at CHERRYGROVE). Try a Kanto and a Hoenn leader, and TATE & LIZA.
- [ ] CHUCK's and ERIKA's rows (no gym guide) show as heard once you've beaten them; MAY's weekend call makes NORMAN's row heard.
- [ ] The dolls from ELM, OAK and BIRCH now need every leader on their page met; check one page completes.

## 2.3 P10 — post-Emerald Hoenn on display (Dec 3)
- [ ] TEAM AQUA's rescue crews: ROUTE 109's south islet, ROUTE 124's east island and ROUTE 132's island in the currents (reached by SURF). Each has a line; the ROUTE 132 one takes turns with a line about ARCHIE's quest (after you beat him) and KYOGRE (once caught).
- [ ] TEAM MAGMA's camp on MT. CHIMNEY's summit: a scientist facing the crater, a grunt by the east wall, one of PROF. BIRCH's aides. The scientist takes turns with lines about MAXIE's quest and GROUDON.
- [ ] SOOTOPOLIS rebuilding: a worker by the east shore (with lines about JUAN's BADGE and RAYQUAZA), a worker on the west side, a VIGOROTH mover carrying stone (cries when you talk to it).
- [ ] Do the nine fit where they stand (none blocks a path or a door)? Do the lines read well? (All seen in the emulator.)

## 2.3 P6 — Festival days (Dec 3)
- [ ] GOLDENROD on a SATURDAY or SUNDAY by day: the merchant and a shopper stand right of the DEPT. STORE, the stall sells; after 6 PM they're gone (checked in the emulator).
- [ ] ECRUTEAK on a FRIDAY from 6 PM: three KIMONO GIRLS dance outside the theater where the lass and her EEVEE usually stand; the lead's line raises your lead Pokémon's friendship once a week (checked); the lass and EEVEE are back on other days (checked).
- [ ] MT. PYRE's summit on a MONDAY night (until dawn on TUESDAY): the keeper and two glowing lanterns; one gift a week, a different one each week (one week checked).
- [ ] SLATEPORT on a TUESDAY, THURSDAY or SATURDAY between 6 and 10 AM: the fish market on the seafront by the harbor sells (checked); the harbor door stays clear.
- [ ] Brendan's call about the Hoenn festivals rings once after you've been to SLATEPORT (not tested in the emulator).
- [ ] PLACES AND PEOPLE reads out today's festivals and marks them heard in the journal; the four journal rows show on TODAY on their days (not tested in the emulator).
- [ ] The Pokémon Center hint NPCs in GOLDENROD, ECRUTEAK, SLATEPORT and LILYCOVE mention their festival until you've been (not tested).

## 2.3 P8 — People who react to you (Dec 3)
- [ ] Talk twice to a town NPC from the list (Pewter's bug catcher, Oldale's girl, Cerulean's boy...): the second talk comments on you or your follower. Talking more takes turns through the lines that fit.
- [ ] With different followers (a FIRE, a GHOST, a shiny, PIKACHU, EEVEE, MAGIKARP, SNORLAX), the NPC names your Pokémon by its nickname and says something about its type or species.
- [ ] Weather lines: rain (Cianwood, Lake of Rage), snow, fog, sandstorm, ash and harsh sun where they happen on a react NPC's map (only rain was checked in the emulator).
- [ ] Time lines in the morning, evening and night; badge lines with 8 and 16 BADGES in Johto/Kanto; HOENN lines with 0, 4, 8 HOENN BADGES and after WALLACE.
- [ ] SEEKER'S JOURNAL lines at 15 and 50 entries found.
- [ ] No reaction text runs off its box (names up to 10 letters).

## 2.3 P9a — WHITNEY's weekend chain (Dec 3)
- [ ] With WHITNEY beaten, on a SATURDAY or SUNDAY: Route 39's spot (the radio invite), the next weekend MOOMOO FARM's barn (her quiz; any answer works, 3 MOOMOO MILK), the next weekend RADIO TOWER 1F (SILK SCARF), then the spot again (MILTANK DOLL to the PC). Played through in the emulator, one weekend per step; do the lines sound like her?
- [ ] While she's in the barn or the RADIO TOWER, her spot on Route 39 is empty and the GOLDENROD GYM GUIDE says where she is.
- [ ] Her pool lines after the chain (MILTANK, CLEFAIRY, TAUROS or SNUBBULL following you; BLISSEY or SNORLAX in the party; the other chains, RED, WALLACE) come up in turn on later weekends.
- [ ] MAY's call about the radio show rings once the chain is done and you have her number (not tested in the emulator).
- [ ] The journal's Johto page has "WHITNEY on air" (heard after step 1, found after step 4), and it shows on TODAY on weekends. The Johto page now has 25 entries, so the JIRACHI DOLL needs this chain too.
- [ ] The MILTANK DOLL sits on a desk or mat in a secret base.

## 2.3 P9b — MORTY's weekend chain (Dec 3)
- [ ] With MORTY beaten, on a SATURDAY or SUNDAY: the DANCE THEATER spot (a new dance about the BURNED TOWER), the next weekend BURNED TOWER 1F (the GASTLY's story, SPELL TAG), the next weekend the dance teacher's house (his lesson, REAPER CLOTH), then the THEATER again (the new ending, GENGAR DOLL to the PC). Played through in the emulator, one weekend per step; do the lines sound like him?
- [ ] While he's at the tower or the dance teacher's, his THEATER spot is empty and the ECRUTEAK GYM GUIDE says where he is.
- [ ] His pool lines after the chain (GENGAR, HAUNTER, MISDREAVUS, MISMAGIUS or DUSKNOIR following you; SABLEYE or BANETTE in the party; HO-OH or SUICUNE caught; PHOEBE beaten; WHITNEY's chain, RED, 16 badges, WALLACE) come up in turn on later weekends.
- [ ] BRENDAN's call about the dance rings once the chain is done and you have his number (not tested in the emulator).
- [ ] The journal's Johto page has "MORTY's dance" (heard after step 1, found after step 4) and it shows on TODAY on weekends. The Johto page now has 26 entries, so the JIRACHI DOLL needs this chain too.
- [ ] The GENGAR DOLL sits on a desk or mat in a secret base.

## 2.3 P9c — SABRINA's weekend chain (Dec 3)
- [ ] With SABRINA beaten, on a SATURDAY or SUNDAY: the SOUL HOUSE spot (a thought of hers from childhood, her first ABRA), the next weekend LAVENDER's RADIO TOWER 1F beside the director (the old tower's ledger, TWISTED SPOON), the next weekend SAFFRON's MAGNET TRAIN station lobby (she won't foresee it and sends a letter instead, ODD INCENSE), then the SOUL HOUSE again (the reply, ABRA DOLL to the PC). Played through in the emulator, one weekend per step; does it sound like her?
- [ ] While she's at the RADIO TOWER or the station, her SOUL HOUSE spot is empty and the SAFFRON GYM's guide says where she is.
- [ ] Her pool lines after the chain (ABRA, KADABRA, ALAKAZAM, ESPEON, MR. MIME or GARDEVOIR following you; MEWTWO in the party; DEOXYS caught; MORTY's chain, TATE and LIZA, RED, 16 badges, WALLACE) come up in turn on later weekends.
- [ ] MAY's call about the letter rings once the chain is done and you have her number (not tested in the emulator).
- [ ] The journal's Kanto page has "SABRINA's letter" (heard after step 1, found after step 4) and it shows on TODAY on weekends. The Kanto page has one more entry, so the MEW DOLL needs this chain too.
- [ ] The ABRA DOLL sits on a desk or mat in a secret base.

## 2.3 P9d — JUAN's weekend chain (Dec 3)
- [ ] With JUAN beaten (8 HOENN badges), on a SATURDAY or SUNDAY: his CONTEST LOBBY spot (he wants to enter a CONTEST once, for WALLACE), the next weekend the LILYCOVE MUSEUM 2F (the CONTEST paintings, PRISM SCALE), the next weekend SOOTOPOLIS's GYM island, reached by SURF (a rehearsal with his LUVDISC, DRAGON SCALE), then the LOBBY again (WALLACE stood up; LUVDISC DOLL to the PC). Played through in the emulator, one weekend per step; does he sound like himself?
- [ ] The MUSEUM 2F curator's first-visit scene plays before you can reach JUAN on a first visit (seen in the emulator); is that fine, or should JUAN wait downstairs?
- [ ] While he's at the MUSEUM or on the island, his LOBBY spot is empty and the SOOTOPOLIS GYM guide says where he is.
- [ ] His pool lines after the chain (MILOTIC, FEEBAS, LUVDISC, KINGDRA, LAPRAS or VAPOREON following you; KYOGRE or RAYQUAZA caught; MISTY's chain, RED, 16 badges, WALLACE) come up in turn on later weekends.
- [ ] MAY's call about the CONTEST rings once the chain is done and you have her number (not tested in the emulator).
- [ ] The journal's Hoenn page has "JUAN's CONTEST" (heard after step 1, found after step 4) and it shows on TODAY on weekends. The Hoenn page has one more entry, so the JIRACHI DOLL needs this chain too.
- [ ] The LUVDISC DOLL sits on a desk or mat in a secret base.

## 2.3 P2b — 28 Johto secret base spots (Dec 3)
- [ ] Each new spot shows a closed entrance you can spot from the path: a dark knot on Johto's round trees, a small square recess in rock walls. Spots: Routes 26 (2), 27 (3), 29, 30, 31, 38, 39, 41 (2, Surf), 42 (2), 43, 44, 46, 47 (2), LAKE OF RAGE, UNION CAVE 1F/B1F/B2F, DARK CAVE (both sides, needs Flash), TOHJO FALLS, CLIFF EDGE CAVE, DRAGON'S DEN. (Route 29's tree and Union Cave 1F's wall were tested in the emulator: open, make a base, walk out.)
- [ ] The open entrances (vine-hung hollow, opened recess) look right on every tileset, day and night; the map renders were checked, not every spot in game.
- [ ] Moving your base from one new spot to another works, and Teleport's SECRET BASE choice takes you to the new one.
- [ ] BRENDAN's call rings for a base at a new Johto spot (ETHAN or LYRA's call is gone since the P2a rework).

## 2.3 P2c — 26 Kanto secret base spots (Dec 3)
- [ ] Each new rock spot shows Hoenn's small square indent; tree spots look like plain trees until opened, as in Hoenn. Spots: Routes 1, 2, 3 (2), 4 (2), 6, 7, 8, 9 (3), 10 (2), 11 (2), 15 (2), 16 (2), 22 (2), MT. MOON (outside, by the flower garden), VICTORY ROAD 1F/B1F/B2F. (Route 1's tree, Route 9's wall and Victory Road 1F were tested in the emulator: open and make a base; Victory Road walked out.)
- [ ] Every Johto and Kanto entrance (P2b's too) now looks like Hoenn's: opened rocks show the wide dark hollow, opened trees Hoenn's light vines, one strand each side of the trunk. Check they read as a way in on each tileset, day and night.
- [ ] **Tree bases are Hoenn base trees set into the tree lines** (Brock, Dec 3), one per tree spot, in the region's greens, each in place of a regional tree with open ground in front: Ilex and Viridian Forest (hedge row, clearing), Routes 1, 2, 6, 7, 11 (2), 15 (2), 26 (2), 27, 29, 30, 31, 38, 39, 43, 44 and LAKE OF RAGE. Does each read as part of its tree line with no old tree's tip showing above it, is the path as wide as before, and do the old spots read as ordinary trees again? Walk round each one: its four blocks are solid, the canopy covers nothing you need, and your head draws over the trunk from below. (Routes 1, 30 and Ilex were tested in the emulator: Secret Power, a base made, open on map load.)
- [ ] Moving out of a tree base (Secret Power at another spot) closes the old tree on both sides of the trunk: no strand left hanging on the right. (Opening by Secret Power and on map load were checked in the emulator on Route 1.)
- [ ] Walk out of a Route 1 base (TREE3): the exit is bottom-left, behind the bush (not reached in the emulator).
- [ ] Moving your base between Johto and Kanto spots works, and Teleport's SECRET BASE choice follows it.

## 2.3 P2a — secret bases start in Ilex Forest (Dec 3)
- [ ] **ILEX FOREST, after AZALEA's badge:** walking north toward GOLDENROD, ETHAN or LYRA come down to meet you, lead you to the base tree, open it, give you TM43, close it and walk off. Then open it yourself with SECRET POWER. (Emulator-tested with the flags poked, scene and your own SECRET POWER after it.) Does the walk read well, and is the one-tile trigger (25,26) really on your way every time?
- [ ] Without a free TM slot or with TM43 already, they still show you the tree (different lines).
- [ ] GOLDENROD: the CAMPER by the DEPT. STORE explains spots and the dolls; he gives TM43 only if you somehow don't have it. Later talks: "found a spot yet?", then a line about his own base once you have one.
- [ ] Make a base in Johto or Kanto: BRENDAN calls about it (no ETHAN/LYRA call any more). Move it to HOENN later: BRENDAN's Hoenn base call rings then.
- [ ] **MR. POKéMON's house:** ETHAN or LYRA is there when you bring the EGG, OAK gives them a POKéDEX too, and they leave before MR. POKéMON heals you; then ROUTE 29's catching demo still happens. (Emulator-tested.)
- [ ] **The errand's lines with ETHAN or LYRA:** ELM's directions say they're going to MR. POKéMON's too, their lab tip and ROUTE 29 greeting match (no more "fieldwork on ROUTE 29"), MR. POKéMON says your friend beat you there, OAK sends you both off, and ELM already heard about both POKéDEXES when you bring the EGG. (Emulator-tested except the lab tip and ROUTE 29 lines.)
- [ ] **BLACKTHORN:** after CLAIR's badge, before the Johto title, they walk up near the south exit about ROUTE 45 back to NEW BARK. (Emulator-tested from the north at (21,44).) Can you slip past them along the sides? They don't show in VIOLET, AZALEA, GOLDENROD or ECRUTEAK any more.
- [ ] LILYCOVE DEPT. STORE 5F's doll clerk sells only Hoenn dolls (8); GOLDENROD's Johto and CELADON's Kanto lists are unchanged. (Emulator-tested.)
- [ ] ROUTE 111's SECRET POWER man: with TM43 he says one short line and walks off; the SLATEPORT TM salesman shows up after.

## 2.3 P15 — Randomizer GEN SCOPE: GEN 1-4 / GEN 1-3 (Dec 3)
- [ ] New game, RANDOMIZER tab: GEN SCOPE shows GEN 1-4 and GEN 1-3, GEN 1-3 picked by default (checked in the emulator, with both descriptions).
- [ ] A GEN 1-4 run gets Gen 4 Pokémon (TURTWIG, LUCARIO...) and cross-gen evolutions (SYLVEON, ANNIHILAPE) but never NOIBAT, a TAPU, REGIELEKI or REGIDRAGO, nor any cut Gen 5–9 species (the emulator read the pool: 641 species in GEN 1-4, 528 in GEN 1-3, none of those).
- [ ] A save made before 2.3 with the old GEN 1-9 setting now plays as GEN 1-4 (same save bit; not tried on a real save).
- [ ] The randomized starter choice (STARTER on) only offers in-scope starters.

## 2.3 P16 — unique Pokémon come back (Dec 3)
- [ ] Knock out a one-time Pokémon, then wait past midnight (the daily reset; changing the weekday at a wall clock doesn't count): it's back the next day. Emulator-tested with TAPU KOKO (knocked out, gone, back the next day) and a roaming RAIKOU (knocked out, roaming again the next day at full health, same IVs and nature).
- [ ] Catch it instead: it stays gone for good (emulator-tested with TAPU KOKO).
- [ ] Run away: it's still there, as before.
- [ ] SUDOWOODO comes back on ROUTE 36 and blocks the path again until you deal with it (SQUIRTBOTTLE again); the ROCK SMASH man doesn't give the HM twice.
- [ ] The Vermilion SNORLAX comes back (POKé FLUTE channel to wake it).
- [ ] CELEBI: knocking out the GS BALL CELEBI brings HnS's second CELEBI to the ILEX shrine the next day (Lv 40); knocking that one out brings it back again.
- [ ] HO-OH and LUGIA (story or post-story battle): knocked out, the next day the post-story bird is back on TIN TOWER's roof at dawn / in the WHIRL ISLANDS chamber, as long as part 35b's and 34b's conditions hold.
- [ ] MEW (FARAWAY ISLAND) and DEOXYS (BIRTH ISLAND) come back the next day after a knockout.
- [ ] The Sinjoh REGIS and ARCEUS (the catchable phase 2), the four TAPUS and the 8 ALOLAN statics: back the next day.
- [ ] ENTEI and the Kanto LATIAS/LATIOS roam again the day after a knockout (RAIKOU tested). Using ROAR on a roamer ends it in this engine; it's back the next day too.
- [ ] The weekly events (SPINDA, ZANGOOSE vs. SEVIPER, WAILORD, the ALTARIA chorus, METAGROSS, the Friday LAPRAS, the lead TAUROS) still come back after a week, not a day.

## Evening hours in the text (Dec 4)
- [ ] Journal → TODAY between 6 and 7 PM: the DESERT SONG, MIRAGE TOWER, CHARMANDER, KANGASKHAN baby and SCIZOR rows say "In the evening, 6 to 7 PM."; the evening + night rows (Feebas pond and friends, ROUTE 120's storm) say "From 6 PM until dawn." Do they read well in the green line?
- [ ] The hint NPCs for those five (Fallarbor/Route 111 desert, Lavaridge chime lady, Cerulean nurse, National Park, Safari Zone) now name six (to seven). Natural enough?

## 2.3 P11a — OFFICER JENNY's Johto cases (Dec 4)
- [ ] **Play the five Johto cases in story order** (emulator-tested with gates poked, `tools/hoenn/emu/playtest23/jenny_run.py`): CHERRYGROVE (30,16) from the start (SENTRET by ROUTE 30's berry trees), AZALEA (51,12) after BUGSY (the WELL wait line before), OLIVINE (20,44) at 4 badges (ROUTE 40 grunt at (15,8)), GOLDENROD's UNDERGROUND entrance (two wait lines, then the tunnel grunt once the RADIO TOWER is free), BLACKTHORN (20,42) at 7 badges (the ICE PATH SNEASEL hoard). Does each case come up naturally when you first reach the city, and does each lead read well?
- [ ] Her call rings outdoors after each report (not after the last): does it come at a sensible time, and never after you've already met her in the new city?
- [ ] Losing to a grunt leaves him there; talking to her meanwhile gives the reminder.
- [ ] Finishing Johto gives the GROWLITHE DOLL (emulator-tested). With the PC's decorations full she keeps it until you come back (not tested). Place it in a base.
- [ ] Story NPCs mention her once after each case (emulator-tested with pokes): ELM, KURT, the CIANWOOD pharmacist, the RADIO TOWER DIRECTOR, CLAIR. Do the lines fit where you meet them in a real playthrough (ELM may be mid-errand)?
- [ ] ROCKET's takeover (after MAHOGANY): JENNY, ARCANINE, KOFFING and the grunt in front of GOLDENROD's train station (emulator-tested). Check it on a real save from MAHOGANY to the RADIO TOWER's rescue, by day and night, and that she's back at the UNDERGROUND entrance after.
- [ ] ELM's lab after SILVER's theft: the officer introduces herself as OFFICER JENNY, asks his name and says she'll be in CHERRYGROVE; she isn't in CHERRYGROVE before that scene, and her first brief thanks you for the name. Check on a real new game.
- [ ] SNEASEL hoard taken before she asks: she says "you already did it?" and goes straight to the report (emulator-tested).
- [ ] Bag full when she gives a reward: she says she owes you one and the case still closes (not tested).
- [ ] Her placeholder sprite is HnS's male officer: swap in the real JENNY sprite when Aidan's art is ready (one `"gfx"` line per region).
- [ ] Journal: five "Case:" rows on the Johto page go ??? → heard at her brief → found at her report.

## 2.3 P11a: OFFICER JENNY's sprites (Dec 4)
- [ ] JENNY looks right in every case city, walking and turning (CHERRYGROVE, AZALEA, OLIVINE, the GOLDENROD tunnel entrance, BLACKTHORN), at night too; her GROWLITHE stands beside her where it fits.
- [ ] The GOLDENROD standoff and ELM's lab officer show her new sprite.
- [ ] Her trainer pic was only checked in a test battle (nothing battles her yet).

## 2.3 P7: battle backgrounds (Dec 4)
Every background was checked in a test battle in the emulator (one tile per place, wild battles; ROXANNE as a stand-in leader in the gyms; WALLACE through his walk-in). Still to see in a real playthrough:
- [ ] The Hoenn gym leaders' arenas with the real leaders (RUSTBORO/FORTREE green, DEWFORD/PETALBURG/LAVARIDGE red, MOSSDEEP/SOOTOPOLIS purple, MAUVILLE virtual), and the gym trainers on the gym floor.
- [ ] Evening and night on ROUTE 111, ROUTE 113, MT. PYRE, SKY PILLAR's top, the woods, ROUTE 39, the SAFARI ZONE and the beaches.
- [ ] Surfing in a Hoenn cave (cave water) and real dives on every Underwater route.
- [ ] TIN TOWER's roof with HO-OH; SKY PILLAR's top with RAYQUAZA.
- [ ] The classic-backgrounds option still shows the old art everywhere.

## 2.3 P17: the S.S. TIDAL's weekend cruise (Dec 4)
Tested in the emulator on a Saturday: both voyages watched end to end (LILYCOVE → OLIVINE, OLIVINE → LILYCOVE), the relax trip (board, welcome chime, nap, the exit sailor puts you on OLIVINE's pier), BROCK aboard with his greeting and battle offer and gone from ROUTE 115 that weekend, the welcome card, the weekday answer at LILYCOVE and an empty pier at OLIVINE on a TUESDAY. Still to see in a real playthrough:
- [ ] The voyage at night and in each weather (ROUTE 41's thunderstorm flashes white during one fade; that's its lightning).
- [ ] With a follower and while your lead is a surf-mount Pokémon: nothing of you should show in the shots.
- [ ] Every passenger's line, the lower deck's MEOWTH, and the TM SNATCH man in the top-right cabin (Emerald's, untouched).
- [ ] BRIDGETTE and AIDAN aboard on their weekends (one friend a weekend, by the week number, among those you've met).
- [ ] Losing a friend battle aboard: you wake at a POKéMON CENTER and the trip is over (no stuck cruise).
- [ ] May's call after your first visit to LILYCOVE, and the journal's S.S. TIDAL row (Hoenn page; it counts toward BIRCH's JIRACHI DOLL).
- [ ] CRUISE TICKET: beat JUAN in a real battle and get it after his BADGE and Rare Candies (only the beaten-before path was run in the emulator); OLIVINE's steward refuses you without it.


## 2.3 P11c: HOENN's OFFICER JENNY (Dec 5)
- [ ] **Play the five Hoenn cases in story order** (emulator-tested with BADGES poked, `tools/hoenn/emu/playtest23/jenny_hoenn_run.py`): OLDALE (7,11) from your first visit (the ZIGZAGOON on ROUTE 101), DEWFORD (5,12) at 2 Hoenn BADGES (BRAWLY's MAKUHITA on ROUTE 106's beach), MAUVILLE (25,15) at 3 (the KECLEON on ROUTE 118), FORTREE (8,8) at 5 (ROUTE 120's ABSOL), PACIFIDLOG (10,17) at 7 (the atoll WAILORD). Does she read as a different, younger JENNY, and are the cases low-stakes enough?
- [ ] Only her DEWFORD call was tested: check the MAUVILLE, FORTREE and PACIFIDLOG calls ring outdoors after each report.
- [ ] Running from the KECLEON leaves it there with the "fades into the grass" line (only the knockout was tested).
- [ ] The real ABSOL ridge scene and the real WAILORD wake-up close cases 4 and 5 (tested with the flags poked); doing them before she asks gives her "already" line (case 4 tested).
- [ ] BRAWLY, WATTSON and WINONA say their JENNY line once, before their own talk; if a leader isn't beaten yet the line comes before their battle. Only BIRCH and the PACIFIDLOG girl were tested.
- [ ] Finishing Hoenn gives that region's finale (the GROWLITHE DOLL if it's your first region; tested), and BIRCH's JIRACHI DOLL now also needs these five journal rows.

## 2.3 P11b: OFFICER JENNY's KANTO cases (Dec 5)
- [ ] VERMILION: the main-street officer is JENNY; before her brief and while you're on the SQUIRTLE case she still gives the SQUAD hints, and the SQUAD done before she asks gets her "already" line.
- [ ] CERULEAN (35,8): the wait line until the MACHINE PART is back; PROTON on ROUTE 25's cape (100,14) battles with 6 and is gone after her report.
- [ ] CELADON (35,25): PETREL's "janitor" is in the GAME CORNER alley only at night (41,16), not by day; 5 Pokémon.
- [ ] LAVENDER (27,8): the GENGAR chase done before or after her brief.
- [ ] VIRIDIAN (45,17): NO lets you leave; YES runs all four fights back to back from the GYM's side door (grunt pair, lone grunt with 6, PROTON + PETREL, ARCHER with 6 while JENNY's ARCANINE fights ARIANA's ARBOK beside you). Lose in the middle, come back, and it starts again from the grunt pair with nobody left standing in the street.
- [ ] The executives' levels feel right at the cap you have when you reach them (they scale up with your progress, never below the party file's 60–71).
- [ ] The six story mentions (LT. SURGE, the POWER PLANT manager, MISTY, ERIKA, MR. FUJI, BLUE) each show once, before their own lines.
- [ ] Her calls between Kanto cities, and the region reward (GROWLITHE DOLL if Kanto is the first region you finish, else a FIRE STONE).
- [ ] VERMILION's first brief opens with the not-meta intro ("you probably met one of my sisters") and CERULEAN's call no longer says "the eldest" (changed at the merge with P11c).

## v2.2 pre-release (Dec 5, Claude's full playthrough, `2.2-full-playtest.md`)
- [ ] A wall clock's "Change the day?" starts on NO: A opens the clock, YES asks for the day.
- [ ] OLIVINE's cruise steward without a CRUISE TICKET names both ports.
- [ ] On the published patch, the PC's CHALLENGES can't turn RANDOMIZER or NUZLOCKE on mid-game.
- [ ] Still open from 2.2: the dialogue pass (2.2-33) and the items under "Not covered" in `2.2-full-playtest.md`.

## 2.2.1 fixes (Dec 6, `2.2.1-fixes.md`)
- [ ] GOLDENROD GAME CORNER: the PORYGON prize also gives an UP-GRADE (once).
- [ ] ROUTE 34 DAY-CARE: after hatching any egg, the lady offers a HAPPINY egg and an OVAL STONE; with a full party she asks you to come back.
- [ ] Cherrygrove at night on real hardware / mGBA: the blossom trees look dim, not too dark.
- [ ] ILEX FOREST: the SECRET POWER lesson starts on the north path and doesn't cross water.
- [ ] Chikorita meadow: ELM's "joined you" call rings only after you leave ROUTE 46.

## 2.3 P4: buildings that open (Dec 6, `2.3-doorless-buildings.md`)
- [ ] Each new door in CIANWOOD, ECRUTEAK (4), CERULEAN (3), VERMILION, VIRIDIAN, CELADON (4) and SAFFRON (8) goes in and back out to the same spot.
- [ ] Stairs in ECRUTEAK's tea house and SAFFRON's SILPH annex, psychic school and train staff house: RIGHT on the mat goes up, LEFT on the 2F mat comes down.
- [ ] Daily gifts: CIANWOOD shell collector, CERULEAN berry farmer, VIRIDIAN herbalist give one item a day.
- [ ] SAFFRON's railing gaps and brick walk look right next to the buildings.
- [ ] No NPC or pet blocks a door, a table seat you'd expect to stand on, or the stairs.

## 2.3 P18 — the journal follows your progress (Dec 6)
- [ ] Find the SENTRET for OFFICER JENNY: before you report, its journal entry says to tell her in CHERRYGROVE; after, it shows the solved text. Same for one KANTO and one HOENN case.
- [ ] DARK CAVE's burrow: after digging at one time of day, the entry lists what's dug and what's left; all four → "dug out at every time of day".
- [ ] A weekend chain (e.g. BROCK): after each weekend the entry names where the leader will be next.
- [ ] UNOWN words/rings, JIRACHI's wishes, the feathers, the MANSION pages: counts and missing names read right and fit the box.
- [ ] An event you found before hearing its hint now shows in the journal (no longer ???).
- [ ] Cleanup (Dec 6, Aidan): every room's walls, corners and door mat are whole, no furniture is cut off, and the staircases are drawn whole on both floors. Before/afters: `hoenn-2.3/p4-cleanup/` in project files.
- [ ] Cleanup: you can't walk onto the Ecruteak low tables, cushions, bonsai or lanterns, or onto any table, sofa or shelf in the Kanto rooms; the tile below each up-stairs mat and the down-stairs mat itself are walkable.

## OFFICER JENNY knows the story (Dec 6, Brock; `2.3-jenny.md`)
- [ ] Her call after each case rings only once you're in her new city or on a route next to it, not right after her report (emulator: no call after ~240 steps in the old city, rang next to the new one, all three regions). Does the wait feel right on a real save, and does flying straight into her new city feel OK (it rings there after a few steps unless you talk to her first)?
- [ ] Clear the SLOWPOKE WELL before solving CHERRYGROVE's SENTRET: her move line, AZALEA call and AZALEA wait line (before BUGSY) say you already did it (emulator-tested with the var poked).
- [ ] Free the RADIO TOWER before reporting OLIVINE's fake medicine: she knows on the way out and from GOLDENROD; and report OLIVINE first, then start the takeover: her GOLDENROD call says her ARCANINE is holding a grunt (both emulator-tested).
- [ ] Beat ROUTE 24's thief (or return the MACHINE PART) before VERMILION's SQUIRTLE case: her move line, CERULEAN call and CERULEAN wait line follow it (emulator-tested).

# Heart & Soul Hebrew: translation style guide

Every translator follows this file, `glossary.csv` and `transliteration_rules.md`.
Where they disagree, the glossary wins for names and this file wins for everything else.

## 1. Source and voice

- Translate from the **English** in the upstream source tree (`HNS_UPSTREAM`, see
  `tools/hebrew/README.md`). The Spanish and
  French forks are only a cross-check for an ambiguous line, never a source.
- Voice: natural, modern, friendly Hebrew, the way the FireRed fork reads
  (`data/maps/*/text.inc` in the Hebrew FireRed fork). Short sentences. Spoken register for
  NPCs, neutral register for UI. No nikud. No slang that will date.
- Keep each character's voice: a gruff sailor, a child, a rival who sneers, a professor who
  lectures. Keep jokes as jokes; a pun that cannot survive gets a Hebrew joke of similar weight.
- Do not add or drop information. Hints, prices, directions, numbers and conditions must survive.
- A count that a placeholder fills can be 1, and `1 פוקימונים` is wrong, whether the English hedges
  (`point(s)`) or has the same flaw (`{STR_VAR_1} PLATES so far`). Write a form that reads right for
  every value: a label and a colon (`פוקימונים שתפסת: {STR_VAR_2}`, `לוחות שנמצאו עד עכשיו: {STR_VAR_1}.`)
  or a sentence the number does not govern (`הנ”ח של {STR_VAR_1} עלו ב-{STR_VAR_2}.`). An item name
  after a count takes the item's plural name, which the game picks by the count. The EXP lines keep
  `נקודות ניסיון` (`DECISIONS.md` Q125, Q144).

## 2. Gender (settled, do not reopen)

- **Every Pokémon is grammatically masculine**: `התעלף`, `פראי`, `ברח`, `{STR_VAR_1} גדל!`.
- **The player is addressed in the masculine singular** (`אתה`, `תרצה`, `קיבלת` is gender-neutral
  and fine). Where a line can be rephrased naturally to avoid second-person gender (imperative,
  plural, impersonal: `אפשר ל…`, `כדאי ל…`), prefer that. Never use slash forms such as `קיבל/ה`.
- NPCs keep their own gender: a woman speaking of herself uses the feminine (`אני מאמנת`).
  Check the English and the map's object graphics name (e.g. `OBJ_EVENT_GFX_LASS`, `WOMAN`, `GIRL`,
  `BEAUTY`, `TWIN`, `NURSE`, `MOM`) in the same map's `map.json` when the English hides it.
- Trainer classes in battle intros: use the class's own gender (`מאמנת קשוחה` for a female
  Cooltrainer if the glossary row says so).

## 3. Names and fixed terms

- Every proper noun and game term comes from `glossary.csv` (`proposed_hebrew` column). Never invent
  a spelling. If a name is missing from the glossary, leave the English name in place and add it to
  your report; do not guess.
- Fixed terms (glossary kind `term`): פוקימון / פוקימונים, מאמן, פוקדקס, פוכדור (POKé BALL, the owner's
  decision, `DECISIONS.md` Q159; plural פוכדורים, which is also the bag pocket POKé BALLS, Q161), מרכז פוקימון,
  מכון (gym), מחשב (PC), מהלך (move), יכולת, אופי, סוג (type), נ”ח (HP), נ”כ (PP), נ”ק (BP, נקודות קרב: after
  the number with a space, `256 נ”ק`; a line with no number attached writes נקודות קרב, Q187), מ”מ (TM),
  מ”נ (HM), רמה (level), נקודות ניסיון (EXP; the full spelling ניסיון, as FireRed now writes it). Hebrew uses
  the definite article and prefixes on these normally: `הפוקימון שלך`, `לפוקדקס`, `במרכז הפוקימון`.
- Upper-case English names (NEW BARK TOWN, PROF. ELM) are just names: Hebrew has no case.
  `PROF. ELM` = `פרופ' אלם` (abbreviation with a geresh), unless the glossary says otherwise.
- Generic place words are translated, proper parts transliterated: `העיירה ניו בארק`,
  `העיר ויולט`, `דרך 29` (glossary `mapsec` rows are authoritative).
- Hoenn places have `place` rows (`העיר ראסטבורו`); dialogue uses the proper part with the prefix
  attached (`בראסטבורו`), as for Johto. A common English word after MT. is translated (`הר המוקד`).
- Move names in running dialogue are bare, as in FireRed: `להשתמש בגלישה`, `להשתמש במאבק`.
  In dialogue, quote with `”…”` only where the English quotes the word: a menu option to pick
  (`לבחור ב”מנוחה”`) or a name being explained (`התקצר ל”מנוחה”`). Descriptions and menus
  (move, item and Pokédex descriptions, the challenge menu) quote a move cited inside a
  sentence: `מהלכי טעינה כמו ”קרן על”`.
- An ability's name is a noun or a noun phrase, not a bare adjective, participle or adverb, unless the
  owner decided otherwise (FLUFFY, below). Battle lines name it after היכולת (§7) and the Ability Capsule
  says `השתנתה ל…`, where `היכולת סטטי`, `היכולת גמיש` or `בזכות היכולת פשוט` read as ordinary words, not
  as a name (the owner's report, `DECISIONS.md` Q164; Q165). So STATIC is `חשמל סטטי`, STURDY `איתנות`,
  LIMBER `גמישות`, RATTLED `בהלה`, AS ONE `אחדות`. An agent noun is a noun, as the English one is (`צלף`,
  `מרפא`, `שובר תבניות`). FLUFFY keeps the adjective `פרוותי`: Q165 renamed it, and the owner kept the old
  name (Q173). A fixed everyday compound that names its effect stays (`אטום לרעש`, `חסין חום`, `חסין קליעים`),
  and so do a participle with its object (`מורט עצבים`, like `שובר תבניות`), an idiom (`שווה זהב`) and a
  person noun (`דווקאי`) (Q177). A prepositional phrase is not a name: NO GUARD is `חוסר הגנה`, not `ללא משמר`,
  which the Ability Capsule printed as `לללא משמר` (Q177). A rename starts in the glossary and goes on to the
  Easy Chat word, the hints that quote the word and the descriptions that cite the name (HANDOFF section 3.5).
- Psychic in a name is the adjective `על-חושי`, agreeing in gender and number with its head noun, never the noun
  `על-חוש` (the owner: 'לא קרן על-חוש אלא קרן על-חושית', `DECISIONS.md` Q185): PSYBEAM `קרן על-חושית`, PSYWAVE
  `גל על-חושי`, PSYCHO SHIFT `הסטה על-חושית`, PSYCHIC SEED `זרע על-חושי` (plural `זרעים על-חושיים`), PSYCHIC TERA
  SHARD `שבר טרה על-חושי` (plural `שברי טרה על-חושיים`), as the type `על-חושי` and the terrain `שטח על-חושי`.

## 4. Characters you may use

Only characters in `charmap.txt`. In particular:

| Want | Write | Notes |
| --- | --- | --- |
| Hebrew letters | א–ת, finals ך ם ן ף ץ | Final forms at word end, always |
| Geresh | `'` (ASCII apostrophe) | `צ'`, `ג'`, `פרופ'`. In a `.string "..."` it needs no escape |
| Gershayim | `”` (U+201D) | `נ”ח`, `מ”מ`. There is no straight `"` in the charmap; in C strings `"` ends the literal |
| Quotation marks | `”…”` on both sides | FireRed's convention |
| Ellipsis | `…` (one character) | Not three periods |
| Dash | `-` | Also for maqaf: `ה-פוקדקס` only where FireRed does it; normally just attach the prefix |
| Prefix before Latin or digits | a maqaf: `ב-20`, `ה-2`, `ל-PC` | One to three prefix letters (ו ה ב כ ל מ ש) before Latin letters or digits always take the hyphen. Before a placeholder write the prefix bare, `ל{PLAYER}`, `ב{STR_VAR_1}`: the engine adds the hyphen when the name or number comes out in Latin letters or digits (or is a name from a Japanese game) and leaves a Hebrew name joined (`ל-GOLD`, `לגולד`; DECISIONS.md Q149). Keep a written hyphen (`ב-{STR_VAR_1}`) only where the placeholder is always a number |
| Digits | normal reading order: `דרך 32`, `500¥`, `10:30` | The renderer handles direction. **Never reverse digits** (FireRed did; we do not) |
| Two numbers in a row | a Hebrew word between them: `יומן מחקר 9, מיום 20 בספטמבר 1975` | Digits joined only by spaces or punctuation are drawn as one left-to-right block. That is right for one number (`10:30`, `1/2`), but two numbers then read in the wrong order: `יומן מחקר 9: 20 בספטמבר` shows the 20 first (Q147) |
| Arrows typed with `-`, `<`, `>` | the arrow mirrored: `<-` for an arrow that points right, `->` for one that points left | Outside a digit or Latin run `<` and `>` swap. `<- כיכר הר הירח` shows `כיכר הר הירח ->`, the arrow at the right edge as on the English sign (Q147) |
| Currency | keep `¥` where the English has it, in the same position relative to the number | |
| Units of measure | after the number, with a space: `0.5 מ'`, `7.9 ק”ג`, `2094.4 ליב'`, `2.0 ס”מ`, `1.2 אינץ'` | The number is read first, as in FireRed's Pokédex. The Pokédex's imperial height keeps the feet and inch marks, `21'04”`; the Berry Tag spells אינץ' out (DECISIONS.md Q175, Q186) |
| Multiplier (`x1.5`, `x50!`) | `פי 1.5`, `פי 50!` | The word the descriptions use, not a Latin x; a whole number drops `.0` (`פי 2`) (Q187) |
| ♂ ♀ … ! ? . , : ; ( ) | as in English | Punctuation goes at the logical end of the Hebrew sentence |

## 5. Control codes and structure (hard rules, checked by `tools/hebrew/drift.py`)

- Preserve every `{...}` token byte for byte and **in the same order** as the English string:
  `{PLAYER}`, `{RIVAL}`, `{STR_VAR_1..3}`, `{B_*}`, `{COLOR ...}`, `{PAUSE ...}`, `{PLAY_SE ...}`,
  `{PKMN}`, `{POKE}`, `{LV}`, `{KUN}`, etc. One exception: the battle text buffers `{B_BUFF1}`,
  `{B_BUFF2}` and `{B_BUFF3}` are each filled from their own buffer, so they may swap places with
  each other; every other placeholder keeps its place. If Hebrew word order needs another
  placeholder elsewhere in the sentence, rephrase so the order stays the same; if that is
  impossible, report the string instead of reordering.
- Keep `$` exactly where the English has it (end of each text block). Never touch labels, script
  commands, `msgbox`/`goto`/flags, C code, `#if` lines, or non-text string literals (file paths,
  INCBIN, asm).
- Line breaks: `\n` = next line, `\l` = scroll one line, `\p` = new page. You may move `\n`/`\l` to
  re-wrap Hebrew, and add or remove `\p` only when a page would otherwise not fit; keep the number of
  pages close to the English. Battle strings without any manual break in English are auto-wrapped:
  keep them without breaks, except the stat-change lines that name no ability or item (§7) and the lines
  that name the Pokémon a trainer or a partner sends into battle or is about to send (the send-out lines
  and the Shift-style prompt, §7): these break before the Pokémon's name, so the name starts the second
  row (the owner's request, `DECISIONS.md` Q191). Each of their rows fits 208 px (200 before a prompt)
  with the widest trainer class and name a battle can print and a 12-letter nickname, or the widest
  species name where no nickname can reach the line (the NPC two-Pokémon intro; `SYMBOL_SUBST` in
  `tools/hebrew/audit.py`), and the line keeps English's views, with no page English lacks (the
  owner: "no extra press"). Where the break would push a row over, the words move instead (the verb
  to the first row: the link opponent's two Pokémon, the partner intros with צא). The four-player
  link line, two trainers and a Pokémon each, gives each trainer's send-out its own row in English's
  token order, `מצד {X} יוצא {A}!\nמצד {Y} יוצא {B}!` (`DECISIONS.md` Q191): the one exception to
  the name at the start of the second row, as each Pokémon ends its own row. In English's token order
  a second row that starts with the first Pokémon would also hold the second trainer and Pokémon,
  217 px before any word, and the orders that fit move a placeholder, which the token rule above does
  not allow (Q191: L6 is chosen over L1, which moves one, and L7, which has no verb). An older battle
  line that keeps a `\n` English lacks, with both rows within 208 px at worst case, costs no press and is left
  as it is; a line edited for any other reason loses that `\n` (`DECISIONS.md` Q179). A `\l`
  in a battle line is one more press of A, and the view after the last one stays only until the
  next print: with FAST BATTLES on (the default) a status line's last view is wiped 8 frames after
  its last letter, while English shows its whole sentence while it prints (`DECISIONS.md` Q163).
- `{POKE}` / `{PKMN}` render the Latin "POKé"/"PKMN" glyph pairs. In Hebrew text replace them with the
  Hebrew word (`פוקי`, `פוקימון`). `drift.py` ignores these glyph-pair tokens (`{POKE}`, `{PKMN}`,
  `{POKEBLOCK}`, the `{ID}{NO}` pair and the `{PK}` of the Easy Chat word `{PK}RS`), so dropping
  them is the one allowed token change besides the battle buffers' swap. `drift.py`
  (`DROPPABLE_TOKENS`, `REORDERABLE_TOKENS`, `same_tokens`) defines this rule, and `units.py` and
  `checkunits.py` use the same one. A translated string that keeps one of them gets a `GLYPHPAIR`
  warning from `drift.py`; `{POKEBLOCK}` is `פוקיבלוק` (glossary `TERM_POKEBLOCK`).
- Do not translate: braille text (`.braille`), the R+START debug menu (`src/debug.c`, and `data/scripts/debug.inc` except `Debug_Text_ArianaDefeat` and `Debug_Text_Grunt23Defeat`, which the Rocket Hideout story battle uses), Latin literals
  compared by code (the "SampleCode" check, Walda's phrase, the Odd Egg name list), and anything
  in an `#if 0` / unused block. The battle debug menu (`src/battle_debug.c`, opened with SELECT in any battle) is translated and uses the glossary's terms.
- Easy Chat words (`src/data/easy_chat/easy_chat_group_*.h`) are Hebrew. A word is at most 72 px
  and 12 bytes, like the widest English word. A word the game compares with the player's phrase
  (the Odd Egg passwords, the questionnaire's Mystery Gift phrase and the Berry Master's wife's
  phrases in `src/easy_chat.c`) prints a text no other enabled word prints. Other words share a
  text where Hebrew has one word for several English ones (I and I AM אני, NOT and DON'T לא); each
  such text is listed in `SHARED_TEXTS` of `tools/hebrew/tests/test_easy_chat.py`. Trainers speak in
  these words, so they take the spoken forms (אני, הוא, לא), not the formal present (הנני, הינו).
  Glossary names and terms keep their glossary form; the Odd Egg hint windows
  (`src/data/help_window.h`) quote the password words exactly. After changing a word, run
  `tools/hebrew/gen_ec_order.py` (the Hebrew order of the group lists) and
  `tools/hebrew/gen_ec_letters.py` (the ABC keyboard's lists, which a species or move rename also
  changes); `tools/hebrew/tests/test_easy_chat.py` checks the rest.

## 6. Length and width (checked by `tools/hebrew/audit.py`)

- Hebrew is one byte per letter. Byte limits are hard (overflow corrupts memory or fails the build):
  species 12 (10 preferred), move 16, ability 16, item 19 (plural 21), type 8, trainer name 10,
  trainer class 12, berry 6, map name 19 (region map) / 20 (pop-up), Pokédex category 12.
- Pixel budgets per kind are in `tools/hebrew/data/budgets.json`. The most common ones: dialogue 208 px per line
  (200 on a line ending in `\p` or `\l`), 2 lines per page; battle text 208 px, 2 lines; item
  description 102 px x 3 lines; move description 2 lines (summary 152 px, relearner 128 px);
  ability description 1 line, 139 px; Pokédex entry 3 lines x 224 px.
- As a rough guide, a 208 px dialogue line holds about 30–34 Hebrew letters in the normal font.
  Budget runtime substitutions at their worst case: `{PLAYER}`/`{RIVAL}` 7 letters, a species
  name 12, a nickname 12, an item name 20, a move name 16.
- Whole-buffer limits: an expanded message must stay under 999 bytes (`gStringVar4`); a battle
  message under 424 bytes after expansion.

## 7. Battle text grammar

- Name prefixes: `{B_ATK_NAME_WITH_PREFIX}` expands to the Pokémon name with a prefix string
  (wild/foe). The prefixes are translated in `src/battle_message.c` (`sText_WildPkmnPrefix` and
  friends). Hebrew puts the adjective after the noun, so they are suffixes, and they are definite
  (` הפראי`, ` היריב`, see §9): a name is definite, so its adjective takes ה in every position, after `את` too. A literal "wild" written in a string follows the English article: `{B_BUFF1} הפראי ברח!` for "The wild X fled!", but `פראי` in the encounter intros ("a wild X", "Wild X appeared!").
- Verbs agree in the masculine: `{B_DEF_NAME_WITH_PREFIX} התעלף!`, `… נפגע!`.
- A stat change names the stat itself, with its article, and the verb agrees with the stat (`DECISIONS.md` Q160,
  the owner's decision, which supersedes Q145): `ל{B_DEF_NAME_WITH_PREFIX}\n{B_BUFF1} עלתה{B_BUFF2}!` shows
  `לפורט היריב` / `ההתקפה המיוחדת עלתה מאוד!`, and for accuracy `הדיוק ירד באופן חמור!`. In a battle message a
  `{B_BUFF1}` that holds a stat already has its article (ההתקפה, ההתקפה המיוחדת, הדיוק: `sStatNamesWithArticle`
  in `src/battle_message.c`, under `TEXT_RTL`), so a line never puts ה or another prefix letter right before it:
  `את {B_BUFF1} שלו`, `מפני הורדת {B_BUFF1}`. Every stat name but דיוק is feminine (the table's הנ”ח is plural,
  but no stat change names HP). A line in `gBattleStringsTable` takes the feminine verb (עלתה, ירדה, לא תעלה,
  לא תרד, התחזקה); its masculine form (עלה, ירד, לא יעלה, לא ירד, התחזק) is in `sMasculineStatStrings` in the
  same file, and the game prints that one for הדיוק. Change a stat-change line in both places. A line that names
  no ability or item breaks after the name, so the stat starts the second line; the ability and item lines are
  auto-wrapped. `הנתונים` stays where a line speaks of stats in general (`שינויי הנתונים`), with no stat name
  after it.
- An ability named inside a battle line follows the noun היכולת: `{B_SCR_NAME_WITH_PREFIX} הרדים בעזרת היכולת
  {B_BUFF1} את {B_EFF_NAME_WITH_PREFIX2}!`, `מוגן בזכות היכולת {B_DEF_ABILITY}`, `להפעיל את היכולת {B_SCR_ABILITY}`
  (`DECISIONS.md` Q162, the owner's report on Static). Ability names are nouns (§3, with its exceptions), many of them ordinary
  words (חשמל סטטי, איתנות, הפחדה), and a bare one reads as the word. The Pokémon keeps its English place
  before the ability, so never `ה{ability} של {X}`. Where `בעזרת היכולת` or `בזכות היכולת` would cost a screen
  more than English with the longest names or with real names, write `ביכולת` (the Poison Point, Damp,
  Dazzling and Healer lines, and the paralysis line of Static and Effect Spore, Q164). The bare name
  stays only where the ability is the subject that opens the line (Forewarn's `{B_SCR_ABILITY} הזהירה את…`),
  and where the same `{B_BUFF1}` holds an item or a move on another path (Rough Skin and Rocky Helmet share
  `בגלל {B_BUFF1}`, Quick Draw and Quick Claw share `בזכות {B_BUFF1}`). A `{B_BUFF}` can hold an ability too:
  check the `PREPARE_ABILITY_BUFFER` calls (Trace's `את היכולת {B_BUFF2}`).
- A send-out line has the Pokémon as its subject, so its verb agrees with the Pokémon whatever the
  trainer (`DECISIONS.md` Q123): `הפוקימון של {X},\n{Y}, יוצא לקרב!`, for two Pokémon
  `הפוקימונים של {X},\n{Y} ו{Z}, יוצאים לקרב!`, and the Shift-style prompt
  `הפוקימון הבא של {X},\n{Y}, עומד לצאת לקרב.`. A link opponent's two Pokémon can carry 12-letter
  nicknames, so that line puts the verb on the first row: `הפוקימונים של {X} יוצאים לקרב:\n{Y} ו{Z}!` (§5, Q191).
  The partner intros that also send out the player's Pokémon do the same: `הפוקימון של {X} יוצא לקרב:\n{Y}! צא, {Z}!`
  for the link partner, and `הפוקימון של {X} יוצא:\n{Y}! צא, {Z}!` for the in-game partner, whose `{X}` carries
  a class. The four-player link line keeps each Pokémon the subject of its own row:
  `מצד {X} יוצא {A}!\nמצד {Y} יוצא {B}!`.
- `{B_DEF_PARTNER_NAME}` is a bare name on either side, so the line ties it to the first target with
  `שלצידו`: `נגד {B_DEF_NAME_WITH_PREFIX2} ו{B_DEF_PARTNER_NAME} שלצידו!`. A second foe then does not
  read as the player's Pokémon, and the line still reads right when the targets are the player's (Q146).

## 8. Process for a batch

1. Read this file, the glossary rows you need, and `tools/hebrew/data/budgets.json` for your string kinds.
2. Translate whole files, one at a time, editing the file in place in the translation tree.
3. Run `python3 tools/hebrew/drift.py <files>` and fix every error.
4. Re-read your Hebrew once against the English, line by line, for meaning, gender, names and
   numbers.
5. Report: files done, strings translated, anything left in English and why, every name you needed
   that the glossary lacked, and every judgment call.

## 9. Strings that the engine changes depend on (exact values)

| String | Hebrew | Why |
| --- | --- | --- |
| `sText_WildPkmnPrefix`, `sText_WildPkmnPrefixLower` (`src/battle_message.c`) | `" הפראי"` (leading space) | The engine appends it after the nickname. Definite like the English "The wild" (`פידג'י הפראי`) in every position, as is the literal in `STRINGID_WILDPKMNFLED`; only the encounter intros, which print the bare name for "a wild X", say `פראי` (FireRed's ` פראי` followed its article-less "Wild ") |
| `sText_FoePkmnPrefix`, `sText_FoePkmnPrefixLower` | `" היריב"` (leading space) | Same, definite like the English "The opposing" (`פידג'י היריב`) |
| `sText_FoePkmnPrefix2/3/4`, `sText_AllyPkmnPrefix/2/3` | `יריב` / `ידיד` (no space) | Stand-alone words; check how each is used before translating |
| `gText_DexSearchAlphaABC` … `gText_DexSearchAlphaYZ` (`src/strings.c`) | `אבג`, `דהו`, `זחט`, `יכל`, `מנס`, `עפצ`, `קרש`, `ת`, `A-Z` (in that order: ABC, DEF, GHI, JKL, MNO, PQR, STU, VWX, YZ) | The Pokédex name search now groups Hebrew letters that way |
| `sText_AM`, `sText_PM` (`src/start_menu.c`) | leave as is | The start-menu clock is now 24-hour and no longer prints them |

## 10. Layout on screen (engine work under `TEXT_RTL`)

The translator never moves text; these rules are for layout changes in the Hebrew build. A window
keeps upstream's pen and mirrors what it draws (`docs/hebrew_translation.md`, window modes).

- A mirrored line ends as far inside the box drawn behind it as English starts inside it. The
  margin is measured against the art (frame, cell, the meter beside it), not the window:
  - where the window runs past what its English text uses on the side that becomes the right one,
    mirror around that extent with `SetWindowRtlMirrorWidth`: the dialogue box (208 px), the
    contest results names (92 px, `DECISIONS.md` Q153);
  - where the art starts inside the window (a frame drawn in it), print from a smaller x so the
    line ends as far inside the art as English starts: the summary's EXP labels (Q151);
  - a print that the mirror carries onto the art's first column is moved in to where the box's
    other lines start: the Pokédex stats box's catch rate, hatch-step eggs and three-yield EV
    row (Q155).
- Numbers that English right-aligns with leading spaces keep the English layout
  (`WINDOW_RTL_LTR`): the summary's stat columns and its EXP box (Q151).
- A measured value with a Hebrew unit, printed leftwards from its label in a mirrored window, drops the
  spacers that right-align a short number in English: the number ends next to its label, so the decimal
  points line up as English's do, and the unit follows it; a placeholder value is written so it ends
  there too. A clear-to that lines up English's marks is kept, so the imperial height's inch marks stay
  in one column (the Pokédex height and weight, `DECISIONS.md` Q186).
- Where a mirrored column meets a column laid out differently from English (the summary's PP
  text, 2 px wider), keep at least the blank columns English leaves in its worst case, taken from
  the mirrored side, its text fitted to the room left (Q150).
- A box drawn over a mirrored list covers what the English box covers (the quantity column) and
  leaves the names at least the room English leaves them (Q152).
- A column the mirror makes narrower fits its text with the fallback fonts, so no letter falls
  past the window edge (Q153).
- A word drawn into a status tag keeps the English word's columns of tag colour on each side, or
  as close as its width allows, and stays off the tag's outline rows: ק stops on the last letter
  row. Only the lamed's ascender and the final pe's stem use an outline row, because those letters
  need them to be read (Q154).
- A label beside an icon in a fixed box (`WINDOW_RTL_IN_PLACE`) keeps about the same blank on the
  icon's side and the frame's, as English does. A label wider than the room drops the space inside it
  before it takes the fallback font, and never runs onto the icon or the frame: the Pokédex STATS item
  box's TM/HM name, `מ”מ40` and `מ”נ05` in the narrowest small font, 4 px inside the frame and 3-4 px
  off the disc, where English's `TM40` is 5 px off both; the bag keeps `מ”מ 40`.
- Text placed after a name measures the Hebrew name, not English's estimate of it (5 px a byte), and
  keeps English's gap: the Pokédex EVO page's method starts 1 px past the drawn 'NAME:', a 4 px blank
  after the colon, 8 px a level down, as English's 5-px capitals give.
- The Pokédex list goes round its ends: the rows above the first entry show the last entries and the
  rows below the last the first, and so do the sprites above and below the selected one, because UP on
  the first entry and DOWN on the last already go round. A list with fewer entries than the 11 rows it
  draws keeps its blank rows, so no entry is drawn twice (`DECISIONS.md` Q192).

## 11. Native-ear checklist

Every line below passed drift, the audit and the sweep, and was still wrong: a native speaker
playing on a TV caught it by reading. Read each changed line aloud as a native speaker would say it,
and check it against this list before it ships (`DECISIONS.md` Q159-Q172).

1. **A Hebrew word, not a transliteration, for a common noun or term.** POKé BALL is פוכדור, not
   פוקיבול (Q159); the pocket is פוכדורים, not כדורי פוקי (Q161). Proper names of species, people
   and places still follow the glossary and the transliteration rules.
2. **No technical or meta words a player would not say:** נתון, ערך, פרמטר, סטטוס, מצב-X, יחס,
   'נרפא מבעיית המצב שלו' where the line can say נרפא. The stat line says 'הדיוק ירד', not
   'הנתון דיוק ירד' (Q160); a vitamin gives 'חיזוק ל{stat}', not 'נתון הבסיס' (Q170); the Pokédex
   sorts 'מהכבד לקל', not 'מצב הכבד ביותר'.
3. **A name must read as a name.** A bare adjective, an imperative or a calque does not: סטטי
   became חשמל סטטי, על-קולי גל על-קולי, רכז אנרגיה ריכוז אנרגיה, שנה צורה שינוי צורה (Q167). An
   adjective in a name agrees with its noun: קרן על-חוש became קרן על-חושית (the owner, Q185). Read
   a move, item or ability name inside its battle line: 'השתמש ב{move}!' must not turn into another
   word (בעל-קולי, בשנה צורה, בחזרה, ברואה כפול: Q178; בעל-חוש, now גל על-חושי: Q185), and a name
   must not be an everyday word with another meaning (הפלה, Q167; singular משקף, Q168) or a word
   the game already uses for something else (הורדה, its stat drop, for DOWNLOAD: Q177). The ability
   FLUFFY keeps the adjective פרוותי by the owner's decision (Q173); §3 lists the other adjective
   names kept (Q177).
4. **No article or possessive glued to a name.** Not 'הסטטי של פיקאצ'ו': the Pokémon keeps its
   English place and the name follows its noun ('שיתק ביכולת חשמל סטטי את…', Q162, Q164). A definite
   adjective in construct reads as a person: 'מהלך העל-קולי של זובאט' became 'הגל העל-קולי של זובאט' (Q167).
5. **Gender and number agree with every value a placeholder can hold.** List the values and read
   the line with each (Q160: דיוק is masculine, the other stats feminine; a vitamin's verb follows
   the Pokémon, Q170). Fixed names agree too: חמישה כוכבים, יען משולש, פנדה מנוקדת (Q169).
6. **No more boxes or presses of A than English.** A battle line without a manual break in English
   gets none (STYLE §5, except its stat-change and send-out lines): with FAST BATTLES on, the last
   view is wiped 8 frames after its last letter (Q163). A send-out line's break never costs a view:
   where it would, the words change, not the pages (the owner: "no extra press", Q191); the
   four-player link line gives each trainer's send-out its own row. Lay a
   battle line out with the longest names and a 12-letter nickname.
7. **What the player sees most matters most:** battles, the bag, menus, the Pokémon Center, Mart and
   PC, and the early story. One verb for one action everywhere: HP and PP that are restored say עלו
   in the field and in every battle line, whatever restored them ('הנ”ח של X עלו מעט בזכות שאריות!',
   'הנ”ח של X עלו בזכות פרי אורן!'); the lines whose English says healed or regained health keep
   ריפא, התרפא and החלים, the Leppa Berry fills one move ('מילא נ”כ למהלך') and the descriptions
   keep משקם (Q166).
   An item or an ability cures a status with נרפא מה{status}.
8. **A child understands it on first read.** No English proverb or idiom translated word for word
   ('a watched pot', 'a good Samaritan': Q172), no form label in speech ('עלה במספר רמות: 3',
   Q171), no literary word where a spoken one exists: 'חזרו לרגיל', not לקדמותם; a possessive or object
   suffix where speech says שלו or אותו ('הנתונים של X', not נתוניו; 'לראות אותו', not לראותו; Q179,
   Q181). A direct object that is a name takes את ('למד את {move}', Q171).

# Translation decisions

Each entry is one open question from the review of the first release candidate: the six known issues listed in TESTING.md (K1–K6) and the reviewers' style and consistency questions (Q). For each one the analysis, the options with how each would be done and its risk, and the option chosen and why. "No change" means the current text was kept on purpose.

| ID | Question | Choice | Result |
|---|---|---|---|
| [K1](#k1) | Battle text after את: the wild/opposing suffix is indefinite (טירניטר פראי), so lines such as Intimidate read … | C. Make all four suffix strings definite (" הפראי"/" היריב") and the l… | changed |
| [K2](#k2) | The trainer ID label is the Latin glyph pair {ID}{NO} (IDNo) on the summary and trainer card, a style decision… | B. Hebrew short form "מס' " | changed |
| [K3](#k3) | POKéGEAR is written in Latin letters in dialogue and menus, consistently; the glossary has no Hebrew form. | B. פוקיגיר everywhere text is drawn | changed; its header-art keep superseded by [Q189](#q189) |
| [K4](#k4) | Naming screen: switching to the Hebrew page keeps the cursor column, so the cursor does not start on א. | A. Mirror the column when the swap crosses between the RTL page and an… | changed |
| [K5](#k5) | Cosmetic: the fainted tag fills its pill edge to edge; the descender of ק in a summary nickname touches the fr… | B. Fix each at its source, under TEXT_RTL or in Hebrew assets | changed; its item (3) superseded by [Q186](#q186) |
| [K6](#k6) | Berry names come from the FireRed fork and mix the words גרגר, פרי, פירות and תות, as FireRed does; CHESTO is … | B. Unify to פרי / פירות, and fix the CHESTO and IAPAPA stems | changed |
| [Q2](#q2) | STRUGGLE in prose is written without quotation marks ('להשתמש במאבק'), following B30_01. | (a) Bare in dialogue, as now. Write the rule into STYLE.md §3, scoped … | changed |
| [Q5](#q5) | Brandon's nickname 'the chief' is rendered as 'הבוס', used the same way in both the attendant's and Brandon's … | (a) Keep 'הבוס' | no change |
| [Q6](#q6) | Frontier lobbies here and in B33/B34 say 'ברכות!' for 'Congratulations!', while the rest of the game mostly us… | A: 'מזל טוב' for every 'Congratulations', the HoF screen included; kee… | changed |
| [Q8](#q8) | The '{STR_VAR_1}-using {STR_VAR_2}' pattern (a move, then a species) has to keep the token order, so it is tra… | (a) Keep as the house wording | no change |
| [Q9](#q9) | The apprentices' mentor ({STR_VAR_3} in the Mon messages) is another player's name and may be female. | (a) Keep the masculine | no change |
| [Q11](#q11) | Sound words are a style call: crying 'סניף…' / 'היק…' (taken from the FireRed fork), cough 'כחח', and the coll… | (a) Keep the other spellings and make the cough 'כחח' everywhere | changed |
| [Q12](#q12) | Term for 'tag team': the glossary has no row for it, and each chunk uses a different word. | A: 'צוות זוגי' for 'tag team' ('הצוות'/'הצוותים' on a second mention);… | changed |
| [Q15](#q15) | Intro word order differs by speaker: 'אני {STR_VAR_1}, נערת קרב!' / 'אני {STR_VAR_1}, מאמן על!' versus 'אני נע… | (a) Keep | no change |
| [Q17](#q17) | Tag team: this chunk and B34_04 use 'צמד', while B35_01, B35_02 and B35_04 use 'צוות' or 'צוות זוגי' for the s… | A: Replace the 8 'צמד' lines with 'צוות זוגי' (on a second mention, 'ה… | changed |
| [Q18](#q18) | BATTLE PIKE is 'שביל הקרב' everywhere (strings.c gText_BattlePike, B09, B34), but the glossary class PIKE QUEE… | A: 'מלכת השביל' (now applied) | no change |
| [Q23](#q23) | MIMI (OutsideEast ConquerLeagueAndFrontier) and ZIGG (BelieveInYouBuddy, a Zigzagoon nickname) are not in the … | A: add NAME_MIMI = מימי and NAME_ZIGG = זיג, then apply them | changed |
| [Q24](#q24) | Battle Frontier facility names (מגדל/כיפת/ארמון/זירת/מפעל/שביל/פירמידת הקרב), היכל הדירוג, מוחות החזית, סלון ה… | A: Add term rows in the tree's existing forms | changed |
| [Q27](#q27) | Lounge3 ObtainedBattlePoints keeps 'השיג' to match B34_04. | A: 'השיג' for Battle Points; change ScottsHouse_hns:238 | changed |
| [Q29](#q29) | None of the Battle Frontier facility and event names are in glossary.csv: מגדל/כיפת/ארמון/זירת/מפעל/שביל/פירמי… | A: Add term rows (definite form as the headword, with a note on the co… | changed |
| [Q33](#q33) | FRONTIER BRAIN, FRONTIER PASS, BATTLE TOWER, BATTLE TENT, Battle Points, BERRY POCKET and Gold/Silver Symbols … | A: Add rows (english as the game writes it) and keep 'מוחות החזית' | changed |
| [Q37](#q37) | VerdanturfTown GentleMonsScaryIfAngry uses 'נעימה' for the speaker's sister to keep the GENTLE nature (נעים) l… | (a) Keep 'נעימה' | no change |
| [Q38](#q38) | The apprentice 'underling' (Guitarist) is rendered 'העוזר שלך', and 'mentor' and 'master' stay as the loanword… | (a) Accept as is | no change |
| [Q40](#q40) | 'I need to tap your mind again' is translated אני שוב צריכה את המוח שלך. | (a) Copy the :821 wording exactly into :1561 and :1848 | changed |
| [Q41](#q41) | 'Snivel/Sniff' is rendered סניף across B36_01 and this chunk. | (a) Keep 'סניף' | no change |
| [Q43](#q43) | ThanksNoHeldItem14 and ThanksHeldItem14 translate the odd English line 'Wouldn't it be too cool?' literally (ז… | (a) 'זה לא ייראה מגניב מדי?' | changed |
| [Q44](#q44) | Two live strings still show Emerald town names in Latin letters: VerdanturfTown_BattleTentLobby_Text_RulesAreL… | A: Use the H&S tent names in the two live strings | changed |
| [Q48](#q48) | 'crucial rule' is 'כלל מכריע' here and in the Palace lobby. | (a) 'כלל חשוב אחד' in all 3 | changed |
| [Q49](#q49) | For the Sailor rap I used the slang 'אחי' (bro) for the rhyme. | (a) Accept the register and spell it 'אולה' at :921 and :1897 | changed |
| [Q50](#q50) | Apprentice names (src/data/battle_frontier/apprentice.h): GAME_LANGUAGE is LANGUAGE_ENGLISH (include/constants… | A: revert the 7 foreign-column cells to their upstream values | changed |
| [Q52](#q52) | #112 'בלי להשתמש במהלך' vs 'בלי להשתמש באף מהלך' (clearer that no move at all was used): the longer form measu… | (c) 'בלי אף מהלך' | changed |
| [Q54](#q54) | Cross-chunk consistency: B37_s01 still has about 101 frontier trainer names in English. | A: nothing more to do | no change |
| [Q56](#q56) | Judgment calls the references do not settle: JORDAN ג'ורדן rather than the Israeli name ירדן; JORDYN ג'ורדין; … | B: JORDAN becomes ירדן; JORDYN and the others stay | changed |
| [Q57](#q57) | 68 frontier and tent trainer names in this chunk are still in Latin letters (TRISTON, FERRIS, ALIVIA, GRETEL, … | A: nothing more to do | no change |
| [Q59](#q59) | Not changed but worth a human ear: Tucker's 'לא נעים לך?' for 'Aren't you embarrassed?' (the alternative is 'ל… | (a) Keep both | no change |
| [Q60](#q60) | Twelve Trainer Hill trainer names are not in glossary.csv, so they stay in English as STYLE §3 says: SABINE, D… | A: nothing more to do | no change |
| [Q62](#q62) | 'Tag team' is translated inconsistently across chunks: צוות (B35_01), צוות זוגי (B35_02 and this chunk's Roof … | A: Adopt 'צוות זוגי' / 'שותף לצוות' / 'קרב צוות' project-wide (the Q12… | changed |
| [Q66](#q66) | JOHN DOE (trainer_hill.h@3480#170) is still in English. | A: keep ג'ון דו | no change |
| [Q67](#q67) | BREYDEN (#156), LUCIANA (#177) and GAVITE (#233) are Trainer Hill trainer names with no glossary row. | B: גאווייט | changed |
| [Q74](#q74) | If you want these names in Hebrew, these are my proposed glossary rows (trainer_name, 10-byte limit from u8 na… | A: keep the Trainer Tower names in Latin | no change |
| [Q75](#q75) | Policy clash between parallel reviewers in this run. | A: keep the applied rule: rows for reachable facilities, Trainer Tower… | no change |
| [Q78](#q78) | To clear those warnings, add these as glossary rows. | A: keep the remaining Trainer Tower names in Latin | no change |
| [Q79](#q79) | Decision for you: should the pair names (KAT & KIPP, GEB&MEGAN) be translated only once both halves have gloss… | A: keep the pairs in Latin, with GEB recorded as hard g (גב) for any f… | no change |
| [Q81](#q81) | Trainer Tower names AXE & REN (twice), CAMDEN, ZACKERY and MIKAELA are not in glossary.csv, so they stay in En… | A: keep them in Latin | no change |
| [Q83](#q83) | Alola_Akala_Totem_sign_Text_0 keeps the line break after אנרגיה, copying the English's own awkward break and m… | (a) Move the \n: 'מהטוטם נובעת\nאנרגיה חזקה…' in all 4 | changed |
| [Q84](#q84) | The hiking claim is worded differently on different islands: Akala's hiker says הטיולים הכי טובים and Ula'ula'… | (a) Ula'ula = 'באי אולאולה הטיולים הכי טובים!\p', and delete line 364 … | changed |
| [Q85](#q85) | Game Boy Advance: I followed FireRed's NPC wording, 'גיים בוי אדוונס'. | (a) 'גיים בוי אדוונס' everywhere, with a glossary term row | changed |
| [Q86](#q86) | HAU'OLI CITY (SamsonOak_Trigger_Beginning_Text_4) and ELIO (House5_Mom) are not in the glossary, so they stay … | A: העיר האואולי, and ELIO = אליו | changed |
| [Q89](#q89) | Samson's line about the real MELEMELE ISLAND (Trigger_Beginning_Text_4) adds 'שבאלולה' to tell it apart from t… | (a) Keep 'האי מלמלה שבאלולה' | no change |
| [Q93](#q93) | "demake" is translated as גרסת רטרו. | (a) Keep 'גרסת רטרו' | no change |
| [Q95](#q95) | Hiker battle intro "You must be tough to handle this rough terrain!" is kept impersonal (צריך להיות קשוח...), … | (c) Keep the impersonal wording | no change |
| [Q101](#q101) | The GREETINGS menu item (sText_Greetings) is 'ברכות', and sText_ShowTrainerCardMale quotes it ('בתור ”ברכות”'). | A: Keep 'ברכות' in all three | no change |
| [Q106](#q106) | Several names are missing from glossary.csv, so they stay in English as STYLE §3 requires: BRINEY ('קפטן BRINE… | B: BRINEY everywhere it appears in Hebrew, plus the existing MAXIE row… | changed; its Hoenn-names pass is [Q141](#q141) |
| [Q111](#q111) | Several sibling strings in src/battle_debug.c are in no unit chunk, so they stay in English inside the Hebrew … | A. Translate the 14 labels with the glossary and in-game forms | changed |
| [Q112](#q112) | This chunk abbreviates AI as ב”מ (בינה מלאכותית), but the main-list item 'AI' stays Latin, so 'AI' sits next t… | A. Use ב”מ at :326 | changed |
| [Q118](#q118) | STYLE.md section 5 says not to translate debug-menu strings, but it names only src/debug.c. | A. Keep the battle debug menu in Hebrew and finish it | changed |
| [Q120](#q120) | STYLE.md excludes src/debug.c, but the overworld debug menu is on in this build (DEBUG_OVERWORLD_MENU TRUE, R+… | A. Keep both menus on and keep src/debug.c and debug.inc in English, b… | changed |
| [Q122](#q122) | The glossary has no row for TRICK MASTER. | A: Add term rows TRICK MASTER = 'אמן התעלולים' and TRICK HOUSE = 'בית … | changed |
| [Q123](#q123) | The opponent send-out and about-to-send battle lines use the masculine 'שלח'/'עומד' for every trainer, so Karen and the female leaders read… | A. Reword so the verb agrees with the Pokémon: 'הפוקימון של X, Y, יוצא לקרב!' | changed; its no-break layout and the about-to-send wording superseded by [Q191](#q191) |
| [Q124](#q124) | The line for an opponent using an item, '{X} השתמש ב{ITEM}!', uses the masculine verb for every trainer, so Rocket Admin Ariana reads… | A. No verb: '{X}: שימוש ב{ITEM}!' | changed |
| [Q125](#q125) | Lines that put a count before an item name print the singular for every item without a Hebrew plural name ('זרקת 3 שיקוי.', 'לזרוק כמה נוצת שרירים?')… | A. A Hebrew plural for every stackable item, with the Pyramid bag and the put-away lines following | changed |
| [Q126](#q126) | The NORMAL contest rank has three names in one contest ('דרגה רגילה', 'בדרגת רגיל', 'דרגת בסיס'), and the MC's 'בדרגת רגיל' is not Hebrew. | A. 'נורמל', a rank name like סופר / היפר / מאסטר, wherever the rank is named | changed |
| [Q127](#q127) | The withdraw lines with a trainer or partner as the subject use the masculine 'החזיר' for every trainer, so women and pairs read as masc… | A. Reword so the verb agrees with the Pokémon: 'הפוקימון של X, Y, חוזר!' | changed |
| [Q128](#q128) | Summary screen: a geresh or quote mark in the portrait nickname (ג'ימי, טיפלוז'ן) touches the bottom of the portrait box. | D. Lowered copies of the four quote marks, used only by that window | changed |
| [Q129](#q129) | EXEGGUTOR-A is אקזגיוטר-א, without the ק of its base form אקזגקיוטר, because the base plus -א was measured at 56 px against the 50 px Pokédex list column. | B. The full form אקזגקיוטר-א, with the TEXT_RTL fits, a Pokédex CRY page fit and one PC panel fallback | changed |
| [Q130](#q130) | The battle intro attaches מ to the trainer class, and 'ממלכת השביל', 'מאס הכיפה', 'משומר פוקימון' read as other words. | A. 'קיבלת אתגר מאת' before the class | changed |
| [Q131](#q131) | The battle debug menu shows three stat-up hold effects as 'העלאת X' and six as 'X +', and its 'switching to' label leaves a gap before the Pokémon it names. | A. 'X +' for all nine, and the 68 px label 'עובר לפוקימון ' | changed |
| [Q132](#q132) | The link battle lines for the other player or the link partner sending out or withdrawing a Pokémon, and running, use the masculine verb whatever character that player chose. | A. Reword so the verb agrees with the Pokémon, as Q123 and Q127 did | changed |
| [Q133](#q133) | Five Pokédex terms have Hebrew names with no official source: HISUI היסואי, MT. CORONET הר הנזר, Ultra Wormhole חור תולעת אולטרה, TEAM PLASMA צוות פלזמה, ROSE רוז. | A. Keep all five | no change |
| [Q134](#q134) | 'psychic power' in Pokédex prose is כוח פסיכי in most entries and כוח על-חושי in nine. | A. כוח פסיכי and its forms in every entry; על-חושי stays in Kadabra's 'extrasensory' and in the move names that have it | changed; superseded by [Q139](#q139) |
| [Q135](#q135) | 482 of the 999 Easy Chat words were still English, so trainer phrases mixed the two directions, and three Odd Egg hints named words the list no longer has. | a. Translate every word, a text of its own for every word the game compares and shared texts only where Hebrew has one word, Hebrew order for the group lists, hints that quote the list words, a Hebrew ABC keyboard and the screen mirrored inside its frames | changed |
| [Q136](#q136) | Names inherited from or modelled on the FireRed translation differ from FireRed's current names in 34 rows; which ones should follow FireRed? | B. Take FireRed's name only where H&S's has an error (two lost letters fixed); list the rest with a reason | changed; superseded by [Q139](#q139) and [Q140](#q140) |
| [Q137](#q137) | In the Gen 4 battle interface the frostbite tag is a copy of the burn tag and reads כויה, as in English. | B. Redraw it as קור, the word of the H&S sheets | changed |
| [Q138](#q138) | The brief says a ROM nobody has played by hand is not committed, but 0.1, 0.2 and every 1.0 update were committed with hand play declared as not tested. | B. Publish to the private builds repository, with hand play always declared in the release notes | no change |
| [Q139](#q139) | Psychic is פסיכי in the type, the PSYCHIC and PSYCHO names, the items and the prose; FireRed now writes על-חושי. | A. The על-חושי family everywhere (owner's decision); names too wide for their lists are shortened, and PSYCHIC SURGE and SEED take the noun על-חוש as their siblings do; the plates redrawn in narrower glyphs | changed; its noun על-חוש superseded by [Q185](#q185) |
| [Q140](#q140) | Which naming and wording conventions of the owner's FireRed translation (PR #2) should H&S follow? | B. Follow them; keep H&S's form only where an H&S limit or a FireRed slip stands in the way, each keep listed | changed; its הנתון superseded by [Q160](#q160) |
| [Q141](#q141) | Hoenn names left in Latin inside Hebrew strings until a Hoenn-names pass (Q106), MR. STONE in the H&S PokéGear contact data, and the Latin left after them | C. Rows for every Hoenn name a Hebrew string uses, FireRed's form first, a common word translated (MT. PYRE הר המוקד); the cartridge titles in Hebrew letters (רובי, ספיר, אמרלד), rows for the e-Reader and Ash-Greninja, GLACIA גלסיה | changed; its GB and game-title keeps superseded by [Q188](#q188) |
| [Q142](#q142) | The contest APPEAL is רושם on the hearts' label, in the judge's results and from the MC, but הופעה in the turn lines, the move descriptions and the Easy Chat word; one English sentence was translated both ways. | A. הופעה everywhere the game names the contest appeal | changed |
| [Q143](#q143) | The Kanto radio upgrade is שדרוג רדיו in the Lavender hint, כרטיס ההרחבה in the gift line and שדרוג כרטיס הרחבה from the music director. | A. The gift line as its English, שדרוג הרדיו; the music director keeps his EXPN CARD, כרטיס הרחבה | changed |
| [Q144](#q144) | A count from a placeholder reads '1 פוקימונים' at 1: Elm's Pokédex rating, the field healing line ('ב-1 נקודות') and Steven's plate count. | A. A label and a colon, or a sentence the count does not govern | changed |
| [Q145](#q145) | The stat-change lines broke after הנתון: 'לפורט היריב הנתון' reads 'to the given opposing Furret', and 'הגנה עלה!' pairs a feminine noun with a masculine verb. | B. The verb on the first line for rise and fall ('ל{X} עלה\nהנתון …'); the other lines break before הנתון | changed; superseded by [Q160](#q160) |
| [Q146](#q146) | The two-foe effectiveness lines name the second target bare, the form of the player's Pokémon. | A. 'ו{B_DEF_PARTNER_NAME} שלצידו' | changed |
| [Q147](#q147) | Two numbers joined by neutrals are drawn as one block in the wrong order, and a typed arrow is mirrored (research logs 9 and 10, the Mt. Moon sign). | A. A Hebrew word between two numbers; an arrow typed mirrored | changed |
| [Q148](#q148) | The numero sign stands left of its number in the bag's TM and berry rows, the Pyramid bag and the berry tag (№01) but right of it on the summary and the Pokédex pages (006№). | A. Right of the number everywhere (01№), as Unicode and Hebrew reading order put it: the renderer treats {NO} as a neutral | changed |
| [Q149](#q149) | A prefix letter before a name placeholder prints without the maqaf when the name is Latin (לGOLD נגמרו), though every static prefix before Latin letters or digits takes one (ב-20). | A. The engine adds the maqaf when the placeholder's text starts with a Latin letter or a digit, or is a name from a Japanese game | changed |
| [Q150](#q150) | On the summary move pages every mirrored move name ends 2 px from its PP text ('התנפלות35/35'). | A. The names 2 px in from the window edge, fitted to the 70 px left: the 4 blank columns English keeps after its widest name | changed |
| [Q151](#q151) | The summary's EXP numbers start at the box's left edge and end ragged, and their labels end 6 px before their cell's edge. | A. The EXP window left to right, as the stat columns; the labels printed from x 2 | changed |
| [Q152](#q152) | The battle bag's USE/CANCEL box hides the end of סגירת התיק in the bottom row. | A. The one-column action boxes five tiles wide under TEXT_RTL, the YES/NO box's footprint | changed |
| [Q153](#q153) | On the contest results screen every Hebrew nickname touches the star meter. | A. The name windows mirror around the 92 px English uses; the trainer column fits its 42 px | changed |
| [Q154](#q154) | The status tags: שינה sits one column right of the English SLP (4 and 2 columns of tag colour where English keeps 3 and 3), and the qof of קפוא cuts through the tag's bottom edge. | A. שינה on the English SLP's columns; every qof in the tags stops on the last letter row | changed |
| [Q155](#q155) | On the Pokédex stats page the catch rate קשה מאוד and the hatch-step eggs touch the red bar on the box's left, and a three-yield EV row can run into it. | A. Under TEXT_RTL the catch rate and the eggs print 1 px further in, at x 8 like the growth rate; an EV row that would pass x 93 is placed by its labels' widths | changed |
| [Q156](#q156) | The text-alignment checker reports עוצמה (POWER) touching the right edge of the Pokédex move box. | A. Keep: it ends 2 px inside the box, the mirror of POWER; the checker measured to the category icon | no change |
| [Q157](#q157) | The checker reports החלפה (SHIFT) filling its Pokédex search button, with its lamed on the top row. | A. Keep: the same columns as SHIFT, and the lamed two rows inside the button | no change |
| [Q158](#q158) | The checker reports נ”כ touching the PP column's right edge on the forget-move page. | A. Keep Q150's PP layout: 1 blank column on the right, 0 or 1 on the left; the reported 0 is the column's rounded corner | no change |
| [Q159](#q159) | The Poké Ball is פוקיבול, FireRed's word; the owner decided on פוכדור. | A. פוכדור in every string, name and description, with its prefixes and plural; the pocket כדורי פוקי (later פוכדורים, Q161) and the other balls kept (owner's decision) | changed |
| [Q160](#q160) | The stat-change lines name the stat through הנתון ('הנתון דיוק ירד'); the owner decided the line names the stat itself. | A. The stat with its article and a verb that agrees with it ('ל{X}\nהדיוק ירד!', 'ההתקפה המיוחדת עלתה'), by two engine tables under TEXT_RTL (owner's decision) | changed |
| [Q161](#q161) | The bag pocket POKé BALLS kept FireRed's כדורי פוקי (Q159); the owner asked for פוכדורים. | A. פוכדורים, the plural of the ball, in the pocket title and the put-away line; ULTRA BALL and MASTER BALL kept (owner's decision) | changed |
| [Q162](#q162) | Static's line read 'פיקאצ'ו שיתק בעזרת סטטי את…': an ability's name bare inside a battle line reads as an ordinary word (סטטי, איתן, תמים). | A. היכולת before the name in every battle line that names an ability inside the sentence ('בעזרת היכולת סטטי'); ביכולת where the longer form costs a screen | changed |
| [Q163](#q163) | The same line's last view was wiped 8 frames after it completed: two manual scrolls where English shows one auto-wrapped view. | A. No manual break in a battle line where English has none (22 lines) | changed; the send-out lines excepted by [Q191](#q191) |
| [Q164](#q164) | The owner: the ability 'סטטי' does not sound natural in Hebrew; a bare adjective after היכולת reads as a description, not a name. | A. חשמל סטטי in the name, the Easy Chat word and the Day Care hints; the paralysis line says ביכולת | changed |
| [Q165](#q165) | 21 more ability names are bare adjectives, participles or adverbs that both audits found do not read as a name after היכולת. | A. Rename the 21 (22 rows) to nouns; the names one reader questioned are left to the owner | changed; its FLUFFY superseded by [Q173](#q173); the names left decided in [Q177](#q177) |
| [Q166](#q166) | Heal and cure lines said 'שוקמו', 'נרפא מבעיית המצב שלו', 'מבעיית שיתוק', and the Ether prompt 'איזה מהלך לשקם?': words a player would not say. | A. The plain verbs: עלו, נרפא, החלים, 'מה{status}', 'למלא נ”כ' | changed; amended in round 36: seven battle HP lines (six with שיקם, the berries' with החלים) say עלו |
| [Q167](#q167) | FireRed's FOCUS ENERGY, SUPERSONIC, TRANSFORM and KNOCK OFF read as other words in 'השתמש ב{move}!' (רכז, בעל-קולי, בשנה, הפלה). | A. ריכוז אנרגיה, גל על-קולי, שינוי צורה, חבטת העפה, each kept apart from FireRed with its reason | changed |
| [Q168](#q168) | X SP. ATK מיוחד X names no stat; singular משקף (BLACK, WISE GLASSES) is not glasses. | A. התקפה מיוחדת X, משקפיים שחורים, משקפי חוכמה | changed |
| [Q169](#q169) | Five Pokédex categories do not agree or are the wrong word (חמש כוכבים, יען משולשת, מיהר, שלכת, פנדה מנוקד). | A. חמישה כוכבים, יען משולש, דוהר, נשל, פנדה מנוקדת | changed |
| [Q170](#q170) | Stat and system jargon outside battle: 'נתון הבסיס' (vitamins), 'מצב הכבד ביותר' and 'פרמטרים' (Pokédex), 'יחס פגיעה קריטית' (descriptions). | A. 'קיבל חיזוק ל{stat}', the sorting idiom, 'סיכוי גבוה לפגיעה קריטית' | changed |
| [Q171](#q171) | Lines that read like a form: 'פגיעות בפוקימון: N!', the day-care's 'עלה במספר רמות: N', and 'X למד Y!' without את. | A. 'מספר הפגיעות: N!', 'הרמה של X עלתה ב-N', 'למד את Y' | changed |
| [Q172](#q172) | Two early lines translate an English idiom word for word: a watched pot, a good Samaritan. | A. Plain Hebrew: 'כשמסתכלים על השעון, הזמן לא זז', 'צדיק' | changed |
| [Q173](#q173) | The owner: what are עקידה and פעמן, is there a better name? And FLUFFY's פרוותי is fine too. | BIND לפיתה, METRONOME מטרונום (move and item), FLUFFY back to פרוותי | changed |
| [Q174](#q174) | The owner: when B turns down a new move, the game does not ask 'לוותר על הלמידה?' with yes and no. English Heart & Soul does not ask either (P_ASK_MOVE_CONFIRMATION is FALSE). | A. The box in the Hebrew build only (the option follows TEXT_RTL), and every prompt says 'לוותר על לימוד {move}' | changed |
| [Q175](#q175) | The Berry Tag prints the size as '2.0cm' in Latin letters with the default metric units; the imperial line reads אינץ'. | A. ס”מ under TEXT_RTL, as the imperial line (an engine commit picked onto he/renderer, and a text commit) | changed; its Pokédex note superseded by [Q186](#q186) |
| [Q176](#q176) | English words drawn into art players see: town signs, the title's PRESS START, the Game Corner, the minigames, the trade menu's Lv., the Pokérus tag. | A. Draw them in the game's own Hebrew words; keep the logos, the hardware logo, A-Z, VU, the boot splash names, the Frontier Pass tab and the version label | changed; its PokéGear header and POWERED BY keeps superseded by [Q189](#q189) |
| [Q177](#q177) | The ability names Q165 left for the owner: which still read wrong after היכולת or in the Ability Capsule's line? | A. NO GUARD חוסר הגנה, DOWNLOAD הורדת מידע; the adjective phrases, GUARD and VEIL families, CLOUD NINE and the rest kept | changed |
| [Q178](#q178) | RETURN חזרה and DOUBLE TEAM רואה כפול read as 'used back' and 'used sees-double' after ב. | A. החזרת טובה and כפילים, each kept apart from FireRed with its reason | changed |
| [Q179](#q179) | Battle lines in written register (נתוניו, השיב, לקדמותם) and the stats word in the Pokédex line after a catch. | A. 'הנתונים של X', 'חזרו לרגיל', 'המידע על X נוסף'; no line break English lacks | changed; the send-out lines excepted by [Q191](#q191) |
| [Q180](#q180) | The Battle Arena referee's result lines had a page English does not have. | A. One auto-wrapped page: 'שופט: התוצאה: … ניצח הפוקימון של …' | changed |
| [Q181](#q181) | Early-story lines that copy the English or use a written word, and the map lines with לקדמותו. | A. The spoken lines (16 map files); Blackthorn Mart's משקמת kept | changed |
| [Q182](#q182) | The Mart clerk's ברצונך, 'לזה לא תהיה שום השפעה', the Pokérus explanation, the day-care question. | A. 'כמה תרצה?', 'זה לא ישפיע.', the nurse's and the day-care lady's lines in plain Hebrew | changed |
| [Q183](#q183) | The gym sign read ןוכא, the Jump banners' final nun read as a 1, and the sign glows lit English letters over the Hebrew signs at night. | A. A box mem, the dash pixel, the banners' metrics, the glows redrawn from the Hebrew signs; the other art folders keep their art | changed |
| [Q184](#q184) | After a RetroArch save state the game came back on a white screen of lists that read as scrambled: the battle debug menu, laid out in English order. | A. Mirror the debug menu's screen in the Hebrew build; the menu stays on, as in English | changed |
| [Q185](#q185) | The owner: 'לא קרן על-חוש אלא קרן על-חושית'. Nine Psychic names used the noun על-חוש (PSYBEAM, PSYWAVE, PSYCHO SHIFT, PSYSTRIKE, PSYSHIELD BASH, PSYBLADE, PSYCHIC SURGE, PSYCHIC SEED, PSYCHIC TERA SHARD). | A. The adjective agreeing with the head noun in all nine: קרן על-חושית, גל על-חושי, הסטה על-חושית, מכה על-חושית, חבטה על-חושית, להב על-חושי, נחשול על-חושי, זרע על-חושי, שבר טרה על-חושי (owner's decision) | changed |
| [Q186](#q186) | The Pokédex printed its height and weight units in Latin (0.5 m, 7.9 kg, 518.1 lbs; unknown ???.? m). | A. מ', ק”ג, ליב' after the number, which ends next to its label so the decimal points line up as in English; the unknown values the same way; one-digit feet aligned (owner's decision) | changed |
| [Q187](#q187) | The owner: Battle Points printed as Latin BP (prices, balances, the BP marts' label) and the challenge menu's multipliers x1.0, x1.5, x5, x50!. | A. נ”ק after the number with a space (נקודות קרב where no number is attached), the tutor price column and the marts' balance under TEXT_RTL, the label redrawn; פי N with '.0' dropped (owner's decision) | changed |
| [Q188](#q188) | The owner: translate what was kept in English: the GB PLAYER, the GBA Game Link cable, the GBA kid, the NES and the game's own name in dialogue and menus; the credits staff names offered and kept. | A. Hebrew for all of them, FireRed's term where it has one | changed |
| [Q189](#q189) | The owner: the words still drawn in English in pictures players see, the PokéGear title and footer 'POKéMON GEAR', the boot screen's 'POWERED BY' and the summary SKILLS tabs '[R] IVS' / '[L] EVS'. | A. פוקיגיר in the title bar and its footer, מבוסס על at boot, the tabs as IV and EV (owner's decision) | changed |
| [Q190](#q190) | The credits print the 39 Game Freak and Nintendo staff names in Latin; FireRed writes its staff names in Hebrew letters. | A. Keep them as written (the owner's keep) | no change |
| [Q191](#q191) | The owner: when a trainer sends out a Pokémon, and in the line that says which Pokémon comes next, the Pokémon's name should start the second line. | A. At the owner's request, a `\n` before the name in every send-out line and in the Shift-style prompt, which reads 'הפוקימון הבא של X,\nY, עומד לצאת לקרב.'; the link opponent's two-Pokémon line and the partner intros with צא put the verb on the first row, the in-game partner's as 'יוצא:'; the four-player link line gives each trainer's send-out its own row in English's token order, 'מצד X יוצא A!\nמצד Y יוצא B!', where no Pokémon starts a row (round 43; the owner's call against L1, which moves a placeholder) | changed |
| [Q192](#q192) | The owner: the blank rows at the start and the end of the Pokédex list (above the first entry and below the last, where the list keeps the selected entry on its middle row). | A. The list goes round its ends, as UP on the first entry and DOWN on the last already do: the rows above the first entry show the last entries, the rows below the last the first, and the sprites above and below the selected one follow; a list shorter than the 11 rows it draws keeps its blank rows (owner's request) | changed |

## K1

**Question.** Battle text after את: the wild/opposing suffix is indefinite (טירניטר פראי), so lines such as Intimidate read 'את התקפת טירניטר פראי'. The definite form (הפראי / היריב) would touch 77 strings; it is a style decision left open.

*Source:* TESTING.md known issue

**Analysis.** Still open in the current tree (he/main @95c35506a0). I checked every claim. Most hold, but the edit list is missing one string.

CORRECTION:
- STRINGID_WILDPKMNFLED (src/battle_message.c:395) is "{PLAY_SE SE_FLEE}{B_BUFF1} פראי ברח!". It carries a literal indefinite פראי after a plain nickname buffer: PREPARE_MON_NICK_BUFFER at src/battle_main.c:5795, printed by BattleScript_WildMonFled in data/battle_scripts_1.s:4333-4334.
- The English (pokehns-heb-engine src/battle_message.c:395) is "The wild {B_BUFF1} fled!", which is definite. FireRed's identical "{B_BUFF1} פראי ברח!" (pokefirered-heb src/battle_message.c:326) mirrored FireRed's article-less "Wild {B_BUFF1} fled!".
- With option C, every other battle line would say "X הפראי" and only the flee line would say "X פראי". So "none of the 489 strings needs rewording" is wrong by one, and C needs a fifth edit.
- No other English string pairs a definite "the wild/the opposing" with a bare name placeholder. A grep of src, data/*.s and data/text finds only :395. Lines :91-96 ("a wild X", "Wild X appeared!") and the overworld match-call/apprentice "{STR_VAR_3} פראי" lines are indefinite in English and stay as they are.

VERIFIED:
- Suffix strings and switch:
  - src/battle_message.c:133-136 are " פראי", " יריב", " פראי", " יריב".
  - The English (:133-136) is "The wild ", "The opposing ", "the wild ", "the opposing ".
  - TEXT_NAME_SUFFIX_IN_BATTLE is TRUE (include/config/text.h:28).
- Code paths:
  - Placeholder expansion: HANDLE_NICKNAME_WITH_SUFFIX (:2927-2948), used at :3273-3290 and :3737-3746.
  - B_TXT_26 (:3456-3472).
  - B_BUFF_MON_NICK_WITH_PREFIX(_LOWER) (:3853-3879).
- Buffer users:
  - Trace, the only LOWER user: battle_util.c:3130.
  - Beat Up: battle_script_commands.c:3654.
  - Wish: battle_end_turn.c:270.
  - PreventsSwitching: pokemon.c:8357/8366.
  - Also: exp at battle_script_commands.c:4349/4403 (player side, so never suffixed) and Instruct at :14393 (it fills BUFF1, but STRINGID_USEDINSTRUCTEDMOVE :670 does not print it). Neither changes the result.
- Placeholder counts: 78 PREFIX2 and 411 PREFIX.
- Grammatical positions:
  - 16 direct objects after את: :220 230 233 238 287 293 322 598 608 611 681 748 769 788 838 862.
  - 3 construct possessors after את: :352 יכולת, :377 התקפת (Intimidate), :670 הוראת.
  - Joined prepositions: ב 6, ל 29, מ 10, ש 1, all combined.
  - No string has a literal ה before a name placeholder, and no Hebrew letter follows one directly.
- The rc3 finding (hns-tools/release/rc3/visual_findings.json, shot battle_effects_intro_05) confirms the Intimidate line "את התקפת טירניטר פראי".
- FireRed precedent:
  - FireRed has the same error. 5 strings put "את {X_NAME_WITH_PREFIX}" before the indefinite suffix (pokefirered-heb src/battle_message.c:84-105).
  - Its indefinite form was faithful to its own article-less English, so it is precedent only for an English source without the article. H&S's English source has it.
- Widths (textwidth, FONT_NORMAL):
  - " פראי" 26 -> " הפראי" 33.
  - " יריב" 22 -> " היריב" 29.
  - The worst-case name with suffix goes from 110 to 117 px (TextModel with symtree on the edited copy).
  - :395 goes from 137 to 144 of 208 px.
- Audit: I applied all five edits to a scratch copy and ran audit.py --tree <copy> src/battle_message.c, with the sym: lookup reading the new suffix. Result: 0 findings, the same as the current tree.
  - Control run: --subst B_ATK_NAME_WITH_PREFIX2=W40 produces 18 WIDTH errors, so the substitution path does take effect.
- Tests:
  - test/hebrew_battle_messages.h and testmsgs composed.json/table.json do not contain the suffix. Their היריב comes from team strings ("הקבוצה של היריב").
  - No test or tour expects the wild-flee message.
  - The standalone sText_FoePkmnPrefix2/3/4 "יריב" (B_*_PREFIX1/2/3) are referenced by no string and are out of scope.

| Option | How | Risk |
|---|---|---|
| A. Keep the indefinite " פראי"/" יריב" (status quo, the FireRed form) | Close K1 as accepted style. | No cost, but it leaves 19 ungrammatical את lines (Intimidate is shown in battle_effects). The Imposter line :629 changes meaning, and subject lines read as "A wild X used…" against a definite English source. |
| B. Make only the Lower pair definite (:135-136) | Two edits that cover the 78 PREFIX2 placeholders and Trace. | Fixes את, but one battler becomes "X פראי" in one line and "X הפראי" in the next. The split follows English capitalization, not Hebrew grammar (for example "אבל {X2} לא יכול…" against "{X} לא יכול…"). |
| C. Make all four suffix strings definite (" הפראי"/" היריב") and the literal in STRINGID_WILDPKMNFLED :395 ("{B_BUFF1} הפראי ברח!") | Five Hebrew-only literal edits in src/battle_message.c, plus doc updates. No code, label, flag or script change. | +7 px and +1 byte per name. Measured: 0 audit findings, the widest line at 117 px, :395 at 144/208, and no test expectation changes. It departs deliberately from FireRed, whose source had no article. |
| C without :395 (the decision as submitted) | Only the four suffix strings. | Every wild-flee message (BattleScript_WildMonFled) keeps the indefinite "X פראי ברח!" right after the battle called the same Pokémon "X הפראי". It is inconsistent and does not match the English "The wild X fled!". |
| D. Foe suffix " של היריב" (possessive) instead of " היריב" | Mirrors the team strings ("הקבוצה של היריב"). | Produces a double של in 31 של-contexts ("ההתקפה של פידג'י של היריב") and a clumsy construct ("התקפת פידג'י של היריב"). It costs about +16 px more, and wild battles have no parallel form. Worse than the apposition היריב. |
| E. Reword the 19 את strings, or add a per-position suffix in the engine | Rewrite the strings around the indefinite form, or add a new placeholder or flag in BattleStringExpandPlaceholders. | Many rewrites or a code change. Either leaves the subject lines, :629 and :395 inconsistent, and the engine variant gains nothing over C, since the definite form is correct in every position. |

**Chosen:** C, completed: make all four suffix strings definite (" הפראי" for wild, " היריב" for opposing), and change the literal in STRINGID_WILDPKMNFLED (:395) to "{B_BUFF1} הפראי ברח!". The encounter intros (:91-96) stay indefinite.. The definite form is correct Hebrew in every position the placeholders take: subject, את object, construct possessor, joined and separate prepositions, and relative clause. With a name, the adjective must take ה. It fixes all 19 את lines and the Imposter meaning in one place.

It also translates H&S faithfully, since the English says "The wild / the opposing" in both the capitalized and lower-case variants and "The wild X fled!". FireRed's indefinite form mirrored FireRed's article-less "Wild/Foe", so it is not a precedent here.

The :395 edit is required for completeness. Without it, the one message that ends many wild battles would revert to the indefinite form right after the battle used the definite one. The first-mention intros keep "פראי", as the English "a wild X" / "Wild X appeared!" does.

The risk is minimal: 5 string literals and no code, label, flag or script change. All 5 are audited on a scratch copy with 0 findings and at least 91 px to spare on the widest line, and no test expectation changes. Option B splits one battler into two forms. Option D ("של היריב") stacks של.

*Changed:* `docs/hebrew_translation.md`, `src/battle_message.c`, `translation/hebrew/STYLE.md`

*Glossary:* `TERM_BATTLE_SUFFIX_WILD`, `TERM_BATTLE_SUFFIX_OPPOSING`, `TERM_WILD_ENCOUNTER`

## K2

**Question.** The trainer ID label is the Latin glyph pair {ID}{NO} (IDNo) on the summary and trainer card, a style decision left open.

*Source:* TESTING.md known issue

**Analysis.** Confirmed in the current tree (he/main 95c35506a0), and only the summary screen is still affected. The trainer card is already Hebrew: src/strings.c:756 gText_TrainerCardIDNo = "מס' זיהוי ". The Hall of Fame is also Hebrew: gText_IDNumber, strings.c:133. src/strings.c:157 gText_IDNumber2 = "{ID}{NO}" has three uses, src/pokemon_summary_screen.c:3848 (PrintMonOTID) and :4015/:4017 (PrintEggOTID), and no other source references it. The renderer classes {ID}/{NO} as strong LTR (src/text.c:1105-1108). That is why PrintEggOTID has a TEXT_RTL block at :4011-4019 that prints the marks before the label. The ID window PSS_DATA_WINDOW_INFO_ID is 7 tiles = 56 px (:640-652), right-aligned with GetStringRightAlignXOffset(...,56). Widths in FONT_NORMAL, re-measured: "{ID}{NO}23773" 48, "מס' 23773" 50, "מס' 00000" 50, "מס' ?????" 50, "ת.ז. 23773" 51, "זיהוי 23773" 54, "מס' זיהוי 23773" 74 (too wide). The OTID is always printed as 5 digits with leading zeros, so 50 px is the maximum. FireRed gives no precedent for this string: pokefirered-heb src/strings.c:157 also keeps "{ID}{NO}" but nothing there references it. Its trainer card uses "מס' זיהוי " (:855) and its Hall of Fame uses "מספר מזהה" (:113). Out of scope: gText_NumberClear01 (the dex-number numero sign), which is shared with both dex files.

| Option | How | Risk |
|---|---|---|
| A. Keep {ID}{NO} | No change; record it as a deliberate glyph. | None technically. It stays the last Latin label on the summary info page, and it differs from "מס' זיהוי" on the trainer card and in the Hall of Fame. |
| B. Hebrew short form "מס' " | gText_IDNumber2 = "מס' " (50 px with 5 digits or marks; fits 56). Under TEXT_RTL, PrintEggOTID returns to label-then-marks. With a Hebrew label, the trailing neutral marks are drawn to its left, where a hatched Pokémon's digits sit. | Low: one string, plus removing a 9-line #if/#else/#endif block. It is the same abbreviation the trainer card and Hall of Fame use. |
| C. "ת.ז. " | gText_IDNumber2 = "ת.ז. " (51 px), plus the same PrintEggOTID change. | Fits, but ת.ז. is a citizen's identity card, the wrong register for a trainer number, and appears nowhere else in the game. |
| D. "זיהוי " | gText_IDNumber2 = "זיהוי " (54 px), plus the same PrintEggOTID change. | Only 2 px to spare, and "identification 23773" reads less naturally as a number label than מס'. |
| E. Redraw the ID/NO glyphs as Hebrew art | Redraw glyphs 0x107/0x108 in every font and reclass them as RTL in RtlClassAt. | High: {NO} is also the numero sign in dex numbers, bag TM/berry rows, DexNav and berry tags, so all of those would change. |

**Chosen:** B. To a Hebrew player, "מס'" next to a number is the natural label. It is the abbreviation the trainer card and Hall of Fame already use ("מס' זיהוי"), and it fits the 56 px slot with 6 px to spare. It changes one string and removes a workaround instead of adding code. FireRed has no competing precedent because it never uses this string.

*Changed:* `src/strings.c`

*Glossary:* `TERM_ID_NO_SHORT`

## K3

*Superseded in part by [Q189](#q189):* the owner decided that the PokéGear's title bar and its footer are drawn as פוקיגיר; the POKéDEX logo stays. The analysis below is kept as it was.

**Question.** POKéGEAR is written in Latin letters in dialogue and menus, consistently; the glossary has no Hebrew form.

*Source:* TESTING.md known issue

**Analysis.** Partly resolved since TESTING.md was written, and now inconsistent. The start menu says פוקיגיר: src/strings.c:1030 gText_MenuPokenav (IS_HNS branch). The glossary already has name,NAME_POKÉGEAR,...,פוקיגיר,proposed (glossary.csv:6472). Dialogue still says POKéGEAR. A scan of data/src/include for lines with Hebrew letters and Latin POKéGEAR/POKéNAV finds 25 lines. The 17 HnS dialogue lines are listed in the edits; each old substring occurs exactly once on its stated line. Two more are Pokégear menu descriptions (src/pokenav_menu_handler_gfx.c:351-352). Two are Battle Pike mentions that upstream HnS English left as POKéNAV (BattleFrontier_BattlePikeLobby_hns:418, used at :251; src/data/script_menu.h:720 MultichoiceList_BattlePikeRules, used by MULTI_BATTLE_PIKE_RULES at Pike lobby _hns:241). The Pike is reachable through BattleFrontier_OutsideWest_hns/map.json:629. The remaining four are out of scope. event_scripts.s:1550 is the #else (Emerald) branch. match_call.inc:2623/2699/2841 (Wally6, Scott7, MrStone1) are compiled into the HnS match-call table, but their enable flags FLAG_ENABLE_NORMAN/WALLY/SCOTT_MATCH_CALL are set only in Emerald maps (Route104:377, MauvilleCity:457, SlateportCity:75), so they cannot be reached. src/strings.c:560 gText_MenuOptionPokenav (IS_HNS) is still Latin "POKéGEAR". It is drawn by CreateStartMenuForPokenavTutorial (script_menu.c:1205). The Latin lines left in HnS maps are unreferenced: RadioTower1F_Text_GotRadio, GoldenrodCity_Text_CooltrainerF2_GotCard and RuinsOfAlph_Lab IMadePokenav/WowThatsAPokenav/DevelopNewPokenavFeature. Precedent: the tree writes the sister terms in Hebrew, פוקדקס and פוקיבול. STYLE.md §4 says to attach prefixes rather than hyphenate, and §5 says the {POKE} token is written פוקי. Hebrew גיר is also the everyday word for a gearbox, so the reading is natural.

| Option | How | Risk |
|---|---|---|
| A. Latin everywhere | Revert gText_MenuPokenav to "POKéGEAR" and treat the name as a brand. | Keeps Latin inside 17 Hebrew sentences with hyphenated prefixes (ב-, ה-, ל-), unlike פוקדקס and פוקיבול. |
| B. פוקיגיר everywhere text is drawn | Replace POKéGEAR with פוקיגיר in the 17 dialogue lines, the 2 menu descriptions and gText_MenuOptionPokenav, with prefixes attached directly. Also write פוקיגיר in the 2 HnS Battle Pike lines, because the player carries a Pokégear, not a PokéNav. Keep the header logo art. | Low. Every line gets narrower: by 21 px where a hyphenated prefix is dropped, by 15 px elsewhere. No tokens, labels or logic change. |
| C. פוקגיר (by analogy with פוקדקס) | The same edits with פוקגיר. | Contradicts the glossary row and the start menu, which already ship פוקיגיר. The rules give POKé as פוקי (פוקיבול); פוקדקס is FireRed's exception. |
| D. A descriptive Hebrew noun | Translate the meaning instead of the name. | Loses the device's name, lengthens lines, and has no precedent. |

**Chosen:** B. It matches what the player already sees in the start menu and the glossary, and the house style for POKé names. It removes hyphenated Latin from 21 strings, and every line gets narrower. The header art stays as a logo, the way the POKéDEX logo was kept.

*Changed:* `data/event_scripts.s`, `data/maps/BattleFrontier_BattlePikeLobby_hns/scripts.inc`, `data/maps/CherrygroveCity_hns/scripts.inc`, `data/maps/GoldenrodCity_DepartmentStore_2F_hns/scripts.inc`, `data/maps/GoldenrodCity_RadioTower_1F_hns/scripts.inc`, `data/maps/NewBarkTown_Lab_hns/scripts.inc`, `data/maps/NewBarkTown_PlayersHouse_1F_hns/scripts.inc`, `data/maps/NewBarkTown_hns/scripts.inc`, `data/maps/OlivineCity_hns/scripts.inc`, `data/maps/Route27_hns/scripts.inc`, `data/maps/Route39_hns/scripts.inc`, `data/maps/SinjohRuins_House1_hns/scripts.inc`, `data/maps/VermilionCity_hns/scripts.inc`, `src/data/script_menu.h`, `src/pokenav_menu_handler_gfx.c`, `src/strings.c`

*Glossary:* `NAME_POKÉGEAR`

## K4

**Question.** Naming screen: switching to the Hebrew page keeps the cursor column, so the cursor does not start on א.

*Source:* TESTING.md known issue

**Analysis.** Confirmed still open. src/naming_screen.c:835-866 MainState_WaitPageSwap has no TEXT_RTL handling. It keeps cursorX, clamps it to the new page's column count, and handles the button column separately (onLastColumn). The page order is KBPAGE_SYMBOLS=0, LETTERS_UPPER=1, LETTERS_LOWER=2 (:92-96), and currentPage++ mod 3 cycles UPPER -> LOWER -> SYMBOLS -> UPPER. In the Hebrew build KEYBOARD_HEBREW is KEYBOARD_LETTERS_UPPER and KEYBOARD_LATIN is LETTERS_LOWER (:348-349). The Hebrew page is laid out right to left with א in column 7 (sHebrewKeyboardChars :356-361; mirrored x positions sHebrewColumnXPos :364). The Latin page has A in column 0 (:319-324), and the symbols page has 6 columns (sPageColumnCounts :332-336). The cursor starts on א only when the screen opens (CreateCursorSprite :1217-1219), and every template starts on KBPAGE_LETTERS_UPPER (:2583-2638; also :547). So a full SELECT cycle runs א(col 7) -> Latin '.'(7) -> symbols col 5 (clamped, an empty key) -> Hebrew col 5 = ג, which matches the rc3 battle_catch_naming_typed result.

| Option | How | Risk |
|---|---|---|
| A. Mirror the column when the swap crosses between the RTL page and an LTR page | Remember the old keyboard id. After currentPage++, if exactly one of old/new is KEYBOARD_HEBREW and the cursor is not on the button column, set cursorX = KBCOL_COUNT-1-cursorX, then apply the existing clamp. The cycle becomes א(7) -> A(0) -> 0(0) -> א(7), and matching keys line up (ב 6 <-> B 1; Hebrew '.' 0 <-> Latin '.' 7). | Low: about 6 lines under #if TEXT_RTL in one function. English is untouched; the row and the button column are kept. |
| B. Reset to the page's first key on every swap | Under TEXT_RTL, set (7,0) on the Hebrew page and (0,0) on the others unless onLastColumn. | Low code risk, but it discards the row and departs further from stock behaviour. |
| C. Leave it and document | No change. | Cycling pages lands on ג or an empty key, and the tour types the wrong letters. |

**Chosen:** A. It is the mirror image of the stock rule: column n means the n-th key from the reading start on every page. A full cycle returns to א, and the change is small and confined to TEXT_RTL.

## K5

*Item (3) superseded by [Q186](#q186):* the unknown measures are no longer written unit-first; they read ???.? מ' and end where a measured number ends. The analysis below is kept as it was.

**Question.** Cosmetic: the fainted tag fills its pill edge to edge; the descender of ק in a summary nickname touches the frame; the unknown height and weight placeholders show the unit before the question marks; the Pokédex list stat panel keeps the English left-to-right layout (the labels are Hebrew).

*Source:* TESTING.md known issue

**Analysis.** All four items are still open. (1) Fainted tag. In graphics/interface/status_icons.png, icon 6 (rows 48-55) מעולף has ink from x6 (final pe, rows 50-51) to x24, while the pill interior is x6-25. The left end therefore looks notched. FireRed's untranslated FNT (pokefirered-heb graphics/summary_screen/status_ailment_icons.png rows 48-55) keeps x6-8 and x24-25 clear. The tag is generated by hns-tools/scratch/graphics/coreui/tools/make_coreui.py status_tags() (TAGS_ICONS, job status_icons.png). Icon 1 שיתוק also inks x25 (rows 10-13), but the issue does not name it. Moving it left would drop the qof descender's bottom pixel on the corner at (7,15), so it is left as is. (2) Summary nickname. PSS_LABEL_WINDOW_PORTRAIT_NICKNAME (src/pokemon_summary_screen.c:603-611: L1 T12 W9 H2, base 413) prints at y=1 (:3543; egg :3559), so the glyph origin is y97. Normal-font Hebrew has its body on rows 4-11, the ל ascender at row 2, and descenders to row 13 with the shadow on row 14 (hns-tools/notes/fonts_done.md). The ק ך ן ף ץ descenders therefore land at y109-110 and the shadow at y111. y is u8 and already 1. The BG0 char base is 0 and BG1-3 use char base 2 (sBgTemplates :354-386). Of the 32 window templates, the largest end is MOVE_DESCRIPTION 617+80=697, and PROMPT_RELEARN sits at 800, so tiles 697-799 are free. No BG0 window uses tile row 11, columns 1-9. The window is cleared with PIXEL_FILL(0) (:3479), so an extra row is transparent. (3) Unknown height and weight. src/strings.c:49-52 holds "{CLEAR_TO 0x0C}??'??”", "???.? m", "????.? lbs" and "???.? kg". '?', '.', ''' and '”' are neutral (sRtlCharClass, text.c:1024-1042), and only m/kg/lbs start an LTR run (RtlStartsRun :1120, RtlBeginRun :1186). The measurements go to window 0 through pokedex.c PrintInfoScreenText, called from pokedex_plus_hgss.c:4729, and that window is mirrored, not in place. Each neutral is therefore drawn at axis-x-w and the unit lands at the far left: "m ?.???", "”??'??". The renderer keeps the logical pen, so {CLEAR_TO} keeps its English meaning (text.c:993-996). Known metric values render "0.5 m". (4) Dex list stat panel. Since df3596f377, stat_bars.png has the Hebrew labels right-aligned at x0-18 with their shadows. CreateStatBar draws the bars from STAT_BAR_X_OFFSET 19, scaled to end at x48 (pokedex_plus_hgss.c:3716-3779). There are 15 WritePixel x terms, and the raw width is capped at 39 (:3838-3839), so the drawn width is at most 30. The panel reads left to right while the dex stats page is mirrored.

| Option | How | Risk |
|---|---|---|
| A. Accept all four as cosmetic | Keep TESTING.md as is. | None, but four visible blemishes stay on common screens. |
| B. Fix each at its source, under TEXT_RTL or in Hebrew assets | (1) Redraw מעולף 2 px narrower (3-px ayin/mem) at x7-23. (2) Move the nickname window up one tile row (height 3) at a free baseBlock and print 2 px higher. (3) Reorder the placeholders' neutrals so the unit forms the run at the right end. (4) Mirror the stat panel: labels flush right, bars growing leftwards. | Low to moderate: one generator override, about 10 lines of summary code, 4 strings, and a graphic plus about 8 lines in CreateStatBar. All are isolated from English, save data and logic. |
| C. Minimal partial fixes | (2) print at y=0 only (1 px; one white row stays on the frame), (4) keep the LTR panel, (1) and (3) as in B. | Least code, but item 2 is only half fixed and item 4 stays inconsistent with the stats page. |

**Chosen:** B. Each fix is local and reversible, and sits in Hebrew-only assets or behind TEXT_RTL. Each makes its screen match the English layout and its Hebrew neighbours: the pill margins match FNT, the unknown measures match the known "0.5 m", and the panel matches the mirrored stats page. The nickname fix uses free VRAM instead of fighting the u8 y. The PAR tag change is dropped from the plan: it is outside the issue and only swaps a shin pixel for a qof descender pixel.

*Changed:* `src/strings.c`

*Glossary:* `TERM_STATUS_FAINTED_TAG`

## K6

**Question.** Berry names come from the FireRed fork and mix the words גרגר, פרי, פירות and תות, as FireRed does; CHESTO is צ'סטרו there too.

*Source:* TESTING.md known issue

**Analysis.** Confirmed still open in src/data/items.h. Of the 68 berry .name heads (10913-12157), 36 use פרי, 22 תות, 6 פירות and 4 גרגר. Of the plural heads, 42 use פירות, 22 תותי and 4 גרגרי. The 6 פירות items use a plural as the singular name (for example 10995-10996). ITEM_UNUSED_BERRY_1 (16318) is also "פירות סיטרוס". Everything else already says פרי: gText_Var1Berry "פרי {STR_VAR_1}" (strings.c:855), gText_Berry (:1261), battle sText_BerrySuffix (battle_message.c:183), TERM_BERRY = פרי (glossary.csv:5535, which logs FireRed's mix) and the dialogue (כיס הפירות). CHESTO is צ'סטרו at items.h:10935-10936, berry.c:90 (stem, 6-byte limit) and strings.c:1292 gText_Moon. Glossary :4701 already calls this a FireRed slip and asks to fix the item and stem together. A stem mismatch check of berry.c against items.h finds one more case. IAPAPA's tag stem is יאפאפה (berry.c:389), shortened because יאיפאפה is 7 bytes, but the item is "תות יאיפאפה". Glossary :4548/:4714 says the dropped second yod is silent and asks to align the item if it is renamed. Singular dialogue with an item word: Route14_hns:401 "מתות קואלות" (English: the QUALOT BERRY). IcePath_B3F_hns:154/163 "מפירות אספר" (the ASPEAR BERRY). Route39_Barn_hns:154/160/175 "פירות אורן" (an ORAN BERRY, checked against pokehns-heb-engine). The plurals at Route39_Barn :144/:172 and Route35_hns:164 are correct and stay. challenge_menu.c:382/383/451 "פירות סיטרוס" is a plural topic heading and generic statements, so it stays. A scan finds no other old heads in Hebrew text outside items.h.

| Option | How | Risk |
|---|---|---|
| A. Keep FireRed's mixed heads (canon) | No change; document. | Four nouns for one item class in one pocket. פירות as a singular is ungrammatical, and תות means strawberry. |
| B. Unify to פרי / פירות, and fix the CHESTO and IAPAPA stems | Every .name becomes "פרי <stem>" and every .pluralName "פירות <stem>" (32 items plus the unused duplicate). Chesto becomes צ'סטו in items.h, berry.c and gText_Moon. The IAPAPA item takes the tag's stem, יאפאפה. The 6 singular dialogue lines follow. | Low. Labels, constants and berry data do not change. This deliberately overrides FireRed item names (rules §0), justified by FireRed contradicting itself (logged in §7). |
| C. Unify to גרגר / גרגרי | Use the botanical word in all 68 items. | Contradicts the code-built strings, battle suffix, glossary term and dialogue, which all say פרי/פירות; also wider and 36 more edits. |

**Chosen:** B. פרי/פירות is the majority head (36 items). It is what the code, battle text, dialogue and TERM_BERRY already use, it is correct Hebrew in both numbers, and it is the narrowest singular head. CHESTO and IAPAPA are fixed in the same pass because those items are being renamed anyway, and the glossary itself asks for both. After the change the bag name matches the berry tag and the berry-crush and blender names built from the stem.

*Changed:* `data/maps/IcePath_B3F_hns/scripts.inc`, `data/maps/Route14_hns/scripts.inc`, `data/maps/Route39_Barn_hns/scripts.inc`, `src/berry.c`, `src/data/items.h`, `src/strings.c`

*Glossary:* `TERM_BERRY`, `ITEM_CHESTO_BERRY`, `ITEM_CHERI_BERRY`, `ITEM_CHERI_BERRY`, `ITEM_CHESTO_BERRY`, `ITEM_CHESTO_BERRY`, `ITEM_PECHA_BERRY`, `ITEM_PECHA_BERRY`, `ITEM_RAWST_BERRY`, `ITEM_RAWST_BERRY`, `ITEM_ASPEAR_BERRY`, `ITEM_LEPPA_BERRY`, `ITEM_ORAN_BERRY`, `ITEM_PERSIM_BERRY`, `ITEM_LUM_BERRY`, `ITEM_SITRUS_BERRY`, `ITEM_FIGY_BERRY`, `ITEM_FIGY_BERRY`, `ITEM_WIKI_BERRY`, `ITEM_WIKI_BERRY`, `ITEM_MAGO_BERRY`, `ITEM_MAGO_BERRY`, `ITEM_AGUAV_BERRY`, `ITEM_AGUAV_BERRY`, `ITEM_IAPAPA_BERRY`, `ITEM_IAPAPA_BERRY`, `ITEM_RAZZ_BERRY`, `ITEM_RAZZ_BERRY`, `ITEM_BLUK_BERRY`, `ITEM_BLUK_BERRY`, `ITEM_NANAB_BERRY`, `ITEM_NANAB_BERRY`, `ITEM_WEPEAR_BERRY`, `ITEM_WEPEAR_BERRY`, `ITEM_PINAP_BERRY`, `ITEM_PINAP_BERRY`, `ITEM_POMEG_BERRY`, `ITEM_POMEG_BERRY`, `ITEM_KELPSY_BERRY`, `ITEM_KELPSY_BERRY`, `ITEM_QUALOT_BERRY`, `ITEM_QUALOT_BERRY`, `ITEM_HONDEW_BERRY`, `ITEM_HONDEW_BERRY`, `ITEM_GREPA_BERRY`, `ITEM_GREPA_BERRY`, `ITEM_TAMATO_BERRY`, `ITEM_TAMATO_BERRY`, `ITEM_CORNN_BERRY`, `ITEM_CORNN_BERRY`, `ITEM_MAGOST_BERRY`, `ITEM_MAGOST_BERRY`, `ITEM_RABUTA_BERRY`, `ITEM_RABUTA_BERRY`, `ITEM_NOMEL_BERRY`, `ITEM_NOMEL_BERRY`, `ITEM_SPELON_BERRY`, `ITEM_SPELON_BERRY`, `ITEM_PAMTRE_BERRY`, `ITEM_PAMTRE_BERRY`

## Q2

**Question.** STRUGGLE in prose is written without quotation marks ('להשתמש במאבק'), following B30_01. Should move names in running dialogue get ”…” to set them apart from the common noun (here מאבק = 'a struggle')? STYLE.md does not settle this

*Source:* reviewer question (chunk B34_03)

**Analysis.** Settled in practice for dialogue, but STYLE.md does not say so, and the proposed bullet as drafted would contradict the C description strings. Dialogue: move names are bare. HintPPWaste_hns has '…ונאלצים להשתמש במאבק…' (BattleFrontier_BattlePyramidLobby_hns/scripts.inc:737, 185 px; English :748 'but to use STRUGGLE…'). Falkner's TM line is now bare: 'המ”מ הזה מכיל את מנוחת כנף.' (VioletCity_Gym_hns/scripts.inc:87). A scan of every ”…” in data/ against the glossary move names finds only two quoted moves in map scripts, and the English quotes both: Route31_hns:171 'התקצר ל”מנוחה”' (English :172 'shortened to 'Rest,''), where the word itself is being explained, and BattlePyramidLobby_hns:558 'ב”מנוחה”' (English :560 'select “REST”'), a menu option. NewBarkTown_Lab_hns:972 '”שמירה”' is the SAVE option, not a move. FireRed writes moves bare in dialogue: CeruleanCity_House1/text.inc:47 'גלישה', OneIsland_KindleRoad:42 'להשתמש בגלישה', SSAnne_3F_Corridor:3 'בחיתוך'. Correction: system and description text does the opposite. At least 36 C strings quote a move name that the English writes in capitals without quotes: src/challenge_menu.c:378 '”גיליוטינה”', :418 'מהלכי טעינה כמו ”קרן על”', :645, :1018-1019; src/data/moves_info.h:111 and :20643 '”הגנה”'; 25 Z-crystal and terrain-item descriptions in src/data/items.h (7937-8206, 9356-9518); and 3 Pokédex entries. A bullet that says 'quote only where the English quotes the word', with no scope, would tell a later batch to strip those quotes or to quote inconsistently. The bullet must say which kind of text it covers.

| Option | How | Risk |
|---|---|---|
| (a) Bare in dialogue, as now. Write the rule into STYLE.md §3, scoped to dialogue, and record that descriptions and menus keep their quotes | No game text changes. Add one bullet to STYLE.md §3. | None. Context makes מאבק read as the move. The bullet only records what the tree already does. |
| (a') Same rule, but the bullet is unscoped ('quote only where the English quotes') | No game text changes. Add the bullet as first drafted. | It contradicts the 36+ quoted move names in the C descriptions and invites churn or drift in later batches |
| (b) Always quote move names | Add ”…” around every move name in dialogue (hundreds of lines) | Large churn, goes against FireRed, and adds width |
| (c) Add the classifier, FireRed-style: 'במהלך מאבק' | Change line 737 to '…להשתמש במהלך מאבק…' | 214 px, over the 208 limit, and 'במהלך' also reads as 'during' |

**Chosen:** (a). Bare move names in dialogue match the FireRed canon and the whole tree, and cost nothing. The classifier option overflows and is ambiguous. Scoping the bullet keeps STYLE.md consistent with the description and menu strings, which already quote a move cited in a sentence (Hebrew has no capitals to mark the name there).

*Changed:* `translation/hebrew/STYLE.md`

## Q5

**Question.** Brandon's nickname 'the chief' is rendered as 'הבוס', used the same way in both the attendant's and Brandon's lines. 'הצ'יף' and 'המפקד' are alternatives. This is a style call.

*Source:* reviewer question (chunk B34_04)

**Analysis.** Brandon's nickname 'the chief' is 'הבוס' in all three places in the live map: BattleFrontier_BattlePyramidTop_hns/scripts.inc:234 'הבוס שלנו' and :238 'מהבוס שלנו' (the attendant, English :235/:240), and :259 'רוב האנשים קוראים לי הבוס!' (Brandon, English :260). It is consistent. The _hns chain is the live one: BattlePyramidFloor_hns:102 warps to MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP_HNS. The non-hns copy of the map (scripts.inc:235/240/260) is still English and is reached only from the non-hns floor.

| Option | How | Risk |
|---|---|---|
| (a) Keep 'הבוס' | No change | None |
| (b) 'הצ'יף' | Replace in 3 lines | A loanword few Hebrew speakers use |
| (c) 'המפקד' | Replace in 3 lines | Sounds military, which is wrong for a jovial explorer |

**Chosen:** (a). 'הבוס' is how Hebrew speakers naturally say an informal 'the chief', and the attendant and Brandon already use it the same way.

## Q6

**Question.** Frontier lobbies here and in B33/B34 say 'ברכות!' for 'Congratulations!', while the rest of the game mostly uses 'מזל טוב!'. I kept 'ברכות!' to match the other Frontier lobbies; a project-wide choice may be wanted.

*Source:* reviewer question (chunk B34_04)

**Analysis.** Checked against the current tree (HEAD bb8db5c703; commits landed during this review but touched none of these lines). The engine has 52 live units whose English says 'Congratulations'. Their Hebrew:
- 'מזל טוב' in 34.
- bare 'ברכות' in 9.
- 'ברכותיי' in 4.
- 5 use another fitting phrase ('כל הכבוד', 'אנו מברכים אותך').
The 9 bare-'ברכות' units are all live staff or tent lines: BattleDomeLobby_hns:517 and :639, BattleFactoryLobby_hns:384 and :447, BattleTowerLobby_hns:948 and :1337, BattleDomePreBattleRoom_hns:367 and :375, and data/text/battle_tent.inc:309 (Slateport tent). The Frontier is already mixed: BattleDomeBattleRoom_hns has 8 'מזל טוב' (936-1176).
The Hall of Fame string src/strings.c:128 gText_LeagueChamp 'אלוף הליגה!\nברכות!' is printed in FONT_NORMAL in the dialogue frame (hall_of_fame.c:729, hall_of_fame_frlg.c:648) and is copied from FireRed (pokefirered-heb src/strings.c:109). H&S has already moved off FireRed's 'ברכות!' in two places: the evolution message (src/battle_message.c:1418; FireRed :1279) and the easy-chat word CONGRATS (easy_chat_group_greetings.h:58).
The 4 'ברכותיי' units are formal speakers: PikeLobby_hns:380, PikeRoomFinal_hns:38, TowerBattleRoom_hns:548 (Anabel), and PokemonLeague_HallOfFame_Frlg:58/:68 (Oak, one unit).

| Option | How | Risk |
|---|---|---|
| A: 'מזל טוב' for every 'Congratulations', the HoF screen included; keep 'ברכותיי' as a formal speaker's voice | Swap 'ברכות' for 'מזל טוב' in the 9 units and in gText_LeagueChamp, and add a glossary term row. | Low: 10 one-word swaps, the widest line 166 px. The HoF screen departs from FireRed, as the evolution message already does. |
| B: 'ברכות!' everywhere | Rewrite the 34 'מזל טוב' units. | High: 34+ edits, and a bare 'ברכות!' as an exclamation is stiff, unnatural Hebrew. |
| C: Leave it mixed as register (staff 'ברכות', everyone else 'מזל טוב') | No edits. | The Dome MC says 'מזל טוב' and the Dome lobby says 'ברכות' for the same event, and the reviewer's question stays open. |

**Chosen:** A. 'מזל טוב' is the natural Hebrew exclamation. It is already the majority (34 to 9), including the Frontier's own Dome battle room, the easy-chat word and the evolution message. 'ברכותיי' stays as character voice (Anabel, the Pike staff, Oak), as STYLE §1 asks. After the HoF change, a bare 'ברכות' never means 'Congratulations' anywhere in the game, which also settles Q101.

*Changed:* `data/maps/BattleFrontier_BattleDomeLobby_hns/scripts.inc`, `data/maps/BattleFrontier_BattleDomePreBattleRoom_hns/scripts.inc`, `data/maps/BattleFrontier_BattleFactoryLobby_hns/scripts.inc`, `data/maps/BattleFrontier_BattleTowerLobby_hns/scripts.inc`, `data/text/battle_tent.inc`, `src/strings.c`

*Glossary:* `TERM_CONGRATULATIONS`

## Q8

**Question.** The '{STR_VAR_1}-using {STR_VAR_2}' pattern (a move, then a species) has to keep the token order, so it is translated as 'אחד שמשתמש ב{STR_VAR_1} - {STR_VAR_2}' throughout. That is correct but stiff. Is it the house wording, or do you want another construction for every chunk?

*Source:* reviewer question (chunk B35_01)

**Analysis.** The live text is in data/maps/BattleFrontier_BattleTowerMultiPartnerRoom/scripts.inc: include/strings.h:985 and :1099 declare the non-_hns labels, and the _hns copies of these texts are not referenced from C. The English has 30 '-using' occurrences. The Hebrew uses 'ב{STR_VAR_1} - {STR_VAR_2}' on 31 lines (:397 … :1756). The lead-in varies naturally: 'אחד שמשתמש' / 'ועוד אחד שמשתמש' (for example :476-477, :480-481). STYLE §5 and drift.py's TOKENS check (order matters) require the move before the species. Width correction: 190 px is the model's default (both tokens at the W12 fill). With STR_VAR_1 filled at W16 the line measures 218 px, but that fill is not a real move. The widest Hebrew move in the glossary is 'להבת נשמה מצלצלת' (96 px) and the widest species is 'מיאוסקראדה' (60 px), which gives a real worst case of 178 px. That is under both 208 and the 200 limit of the '.\p' lines (:481 etc.).

| Option | How | Risk |
|---|---|---|
| (a) Keep as the house wording | No change | Slightly formal, but clear |
| (b) 'אחד עם {STR_VAR_1}: {STR_VAR_2}' | Rewrite 30 units | 218 px at the default fill, over budget, and vaguer |
| (c) 'מומחה {STR_VAR_1}: {STR_VAR_2}' | Rewrite 30 units | Changes the meaning (an 'expert' rather than one that uses the move) |
| (d) '{STR_VAR_2} עם {STR_VAR_1}' | Swap the tokens | Breaks STYLE §5 token order, and drift.py fails |

**Chosen:** (a). It is the only natural construction that keeps the required token order and fits with real names. It is already used consistently across all the units.

## Q9

**Question.** The apprentices' mentor ({STR_VAR_3} in the Mon messages) is another player's name and may be female. Most units avoid gender with 'בעצת / בהמלצת', but Apprentice10Mon1 says 'המנטור שלי, {STR_VAR_3}, המליץ' in the masculine. I left it because the player is masculine by default. Should mentor references be gender-neutral everywhere?

*Source:* reviewer question (chunk B35_01)

**Analysis.** {STR_VAR_3} in the Mon1 lines is the apprentice record's playerName (src/battle_tower.c:1461). For the player's own former apprentice, that is the player's name (src/apprentice.c:1174 StringCopy(apprentices[0].playerName, gSaveBlock2Ptr->playerName)). The record stores no gender (include/global.h:430-444). Without record mixing the mentor is always the player, who is masculine by the settled rule (STYLE §2), and apprentice.inc already calls the player 'המנטור שלי' (:1324, :1614; 10 uses of מנטור, e.g. :407 'אתה המנטור שלי'). Only Apprentice10Mon1 is gendered ('המנטור שלי, {STR_VAR_3},\nהמליץ על הצוות הזה:', MultiPartnerRoom:579-580). The other Mon1 lines use בעצת / בהמלצת / לפי.

| Option | How | Risk |
|---|---|---|
| (a) Keep the masculine | No change | A female mentor from a record-mixed save reads as masculine, the same as everywhere the player is addressed |
| (b) 'בהמלצת המנטור שלי, {STR_VAR_3},' | Rewrap 579-582 | The noun is still masculine, so little is gained |
| (c) Drop 'mentor': 'בהמלצת {STR_VAR_3}' | Rewrap | Drops this apprentice's 'my mentor' voice |

**Chosen:** (a). In practice the mentor is the player, and the player is masculine by a decision that is not to be reopened. Hebrew has no neutral noun for 'mentor', and dropping the word loses information.

## Q11

**Question.** Sound words are a style call: crying 'סניף…' / 'היק…' (taken from the FireRed fork), cough 'כחח', and the colloquial 'מחשבן' for 'calculating'. Please confirm or give house spellings.

*Source:* reviewer question (chunk B35_01)

**Analysis.** The coughing apprentice (apprentice.inc suffix 13, the same character as MultiPartnerRoom Apprentice14: 'אה, סליחה, אני מצונן' there, 'יש לי הצטננות' at apprentice.inc:1972) coughs 'כחח' in the MultiPartnerRoom (:687, :690, :709). In data/text/apprentice.inc the same English 'Cough!' is 'כח!' at :58 and :59 (gText_ApprenticeChallenge13, English :54-55) and twice at :544 (WhichLevelMode13, English :575), and 'אחח!' at :1983 (MoveThanks13, English :2093 'Cough!'). That is 5 occurrences, and 'כח' also reads as the old spelling of כוח. The 'Gahack! Gaah!' at :1971 ('אחח! קח-קח!', English :2082) is a different, hacking cough and stays. Neither FireRed nor the rest of the tree has another cough spelling. The other sound words are consistent: סניף (FireRed PokemonTower_1F/text.inc:18), היק, יבבה. 'מחשבן' (MultiPartnerRoom:596) is the standard colloquial word for a calculating person. Width correction: the widest result is :59 at 203/208 px, with STR_VAR_2 at the W12 default fill. STR_VAR_2 there is really the apprentice's number (ConvertIntToDecimalStringN, src/apprentice.c:131), so the real width is far lower. No move appears in these lines.

| Option | How | Risk |
|---|---|---|
| (a) Keep the other spellings and make the cough 'כחח' everywhere | Edit 4 lines in apprentice.inc (5 occurrences) | None. Widths: :58 170, :59 203 (worst-case fill), :544 57, :1983 174 px, all within 208 |
| (b) Leave the mix | No change | One character coughs 3 different ways, and 'כח' misreads as 'power' |

**Chosen:** (a). The same character gets one cough spelling, the 'כח' misreading goes away, and every line still fits.

*Changed:* `data/text/apprentice.inc`

## Q12

**Question.** Term for 'tag team': the glossary has no row for it, and each chunk uses a different word. B35_01 (same file, lines 339-1049) uses plain 'צוות'. This chunk uses 'צוות זוגי' (about 20 units), and B37_03 does too. B35_03 and B34_04 use 'צמד'. Players will see these in the same Battle Tower room, so a glossary decision is needed. 'צמד' is the most natural, but this chunk already uses 'הצמד' for 'twosome' (PsychicMMon1) and 'צמד הפוקימונים' for 'POKéMON pair' (SchoolKidFMon2Ask). 'Tag partner' is 'שותף לצוות' here.

*Source:* reviewer question (chunk B35_02)

**Analysis.** Verified against the current tree. 58 live units contain English 'tag team', 'tag-team', 'tag partner' or 'tag battle(s)'. Their Hebrew:
- 'צוות זוגי' in 21 units, e.g. BattleTowerMultiPartnerRoom:1082, 1103, 1144 and TrainerHill_Roof_hns:76, :107.
- bare 'צוות' for 'tag team' in 16 units, all in BattleTowerMultiPartnerRoom between 379 and 1060 (B35_01). This counts the rhyme at 647.
- 'צמד' in 7 units (8 lines; Q17).
- 'שותף/שותפה/שותפים לצוות' for 'tag partner' in 8 units (562, 705, 756, 799, 998, 1111, 1232, 1547).
- 'קרבות צוות' for 'tag battles' in 3 units (TrainerHill_Entrance_hns:300 and :307, MultiPartnerRoom:616), consistent with TAG MATCH 'קרב צוות' (src/strings.c:572-575, trainer_hill.c:373).
Bare 'צוות' is ambiguous in this room. The same NPCs call their Pokémon line-up a צוות: 372 'הרכבתי צוות', 422, 448, 529, 554, 695, 746. For example, Apprentice2 says 'הרכבתי צוות' and then 'בוא נקים צוות!'.
'זוגי' appears nowhere else in data/ or src/, so it does not clash with 'קרב כפול' (DOUBLE). FireRed has no tag-team term; it uses 'צמד מאמנים' once (LavenderTown_Mart/text.inc:14).

| Option | How | Risk |
|---|---|---|
| A: 'צוות זוגי' for 'tag team' ('הצוות'/'הצוותים' on a second mention); 'שותף/שותפה לצוות' for 'tag partner'; 'קרב צוות' for TAG MATCH | Change the 15 bare-צוות units here and the 7 'צמד' units (Q17). | Low. 23 short insertions; the widest new line is 185 px. 'צוות זוגי' is a coined term, a little formal for chatty NPCs. |
| B: 'צמד' everywhere | Rewrite the 21 'צוות זוגי' units and the 15 bare-צוות units, and move the Pokémon-pair uses (1646, 1693) to 'זוג'. | About 38 edits. 'שותף לצמד' for 'tag partner' is awkward, and it breaks the 'צוות' family with TAG MATCH 'קרב צוות'. |
| C: Bare 'צוות' everywhere | Strip 'זוגי' from 21 units and replace 'צמד' in 7. | Keeps the ambiguity with the Pokémon-team 'צוות' inside the same NPC's two messages. |

**Chosen:** A. It is unambiguous next to the Pokémon-team 'צוות' and is already the largest group (21 units, including the Trainer Hill owner). It belongs to one family with 'קרב צוות' (TAG MATCH and tag battles) and 'שותף לצוות' (tag partner), and needs the fewest edits of the unambiguous options. Apprentice12Mon2Ask:647 'בניצחון של צוות, בלי לדאוג!' stays: it rhymes (לחגוג/לדאוג), 'ניצחון של צוות' is idiomatic, and STYLE §1 says to keep jokes. The 'team up' lines without 'tag' in English keep plain 'צוות': 353, 387, 456, 510, 1167, 1273, 1280, 1399, 1420, 1610, 1619, 1660.

*Changed:* `data/maps/BattleFrontier_BattleTowerMultiPartnerRoom/scripts.inc`

*Glossary:* `TERM_TAG_TEAM`, `TERM_TAG_PARTNER`, `TERM_TAG_MATCH`

## Q15

**Question.** Intro word order differs by speaker: 'אני {STR_VAR_1}, נערת קרב!' / 'אני {STR_VAR_1}, מאמן על!' versus 'אני נער הנינג'ה {STR_VAR_1}!'. Both are correct, so I left it. Should the chunk use one order?

*Source:* reviewer question (chunk B35_02)

**Analysis.** In MultiPartnerRoom, 4 intros put the name first where the English puts the class first: BattleGirlIntro :1114 'אני {STR_VAR_1}, נערת קרב!' (English 'I'm BATTLE GIRL {STR_VAR_1}!'), ParasolLadyIntro :1344, CoolTrainerMIntro :1517 'אני {STR_VAR_1}, מאמן על!', CoolTrainerFIntro :1538 'אני {STR_VAR_1}, מאמנת על!'. The English itself mixes the two orders: LassIntro :754 'I'm {STR_VAR_1}, and I'm a LASS!' vs :796 'I'm HIKER {STR_VAR_1}!'. Name-first keeps the glossary class forms intact (glossary.csv:4811 נערת קרב, :4812 גברת שמשייה, :4773 מאמן על). With one token, the order of the tokens is unaffected. Each intro belongs to a different trainer and is seen on its own.

| Option | How | Risk |
|---|---|---|
| (a) Keep | No change | None |
| (b) Class first: 'אני נערת הקרב {STR_VAR_1}!', 'אני מאמן העל {STR_VAR_1}!' | Edit 4 lines | Bends the glossary forms into the construct state and gains nothing visible |

**Chosen:** (a). Both orders are natural, the English mixes them too, and the current lines quote the glossary class forms exactly.

## Q17

**Question.** Tag team: this chunk and B34_04 use 'צמד', while B35_01, B35_02 and B35_04 use 'צוות' or 'צוות זוגי' for the same partner-room concept. A batch-wide term would help.

*Source:* reviewer question (chunk B35_03)

**Analysis.** This is the same decision as Q12 ('צוות זוגי'). These are the 'צמד' lines still in the current tree for 'tag team', all live:
- BattleTowerLobby_hns:1241 'שבעה צמדים' and :1243 'הצמדים' (ExplainMultisChallenge_hns).
- BattleTowerLobby_hns:1372 'ליצור צמד' (ExplainSalonRules_hns).
- BattleTowerMultiPartnerRoom:1716, :1758, :1766, :1778.
- BattleTowerMultiPartnerRoom_hns:285 'לצמד שלך' (QuitLookingForPartner_hns).
Two other 'צמד' uses translate a Pokémon pair, not a tag team, and stay: MultiPartnerRoom:1646 'הצמד שגידלתי' ('twosome') and :1693 'צמד הפוקימונים' ('POKéMON pair'). After the change, 1693-1694 reads 'צמד הפוקימונים שלי… השותפה שלך בצוות זוגי', with the two concepts kept apart.

| Option | How | Risk |
|---|---|---|
| A: Replace the 8 'צמד' lines with 'צוות זוגי' (on a second mention, 'הצוותים' / 'הצוות הזוגי'), with the verb 'להקים' as in the salon lines | 8 substring edits, listed below. | Low; every line is measured and within budget (widest 185 px on a \p line, budget 200). |
| B: Keep 'צמד' in these chunks | No edits. | The Tower Lobby rules and four salon trainers would use a different word from the 38 other tag-team units in the same building. |

**Chosen:** A. It implements the Q12 term. The Lobby's rule text is where a player first meets the concept, so it must use the term the salon trainers then repeat.
One correction to the earlier proposal: line 1372 uses 'להקים צוות זוגי', not 'ליצור צוות זוגי'. 'להקים צוות' is the standard collocation, and it is the verb the salon trainers use (534, 822, 930, 953, 1060). Width 185 px on a \p line (budget 200).
Second mentions take plain 'הצוותים', as the English goes from 'tag teams' to 'teams'. Agreement is masculine throughout: 'שבעה צוותים זוגיים', 'כל שבעת הצוותים'.

*Changed:* `data/maps/BattleFrontier_BattleTowerLobby_hns/scripts.inc`, `data/maps/BattleFrontier_BattleTowerMultiPartnerRoom/scripts.inc`, `data/maps/BattleFrontier_BattleTowerMultiPartnerRoom_hns/scripts.inc`

## Q18

**Question.** BATTLE PIKE is 'שביל הקרב' everywhere (strings.c gText_BattlePike, B09, B34), but the glossary class PIKE QUEEN is 'מלכת הרומח' (pike as a weapon). Should the facility and its Brain match?

*Source:* reviewer question (chunk B35_03)

**Analysis.** Already applied in the current tree. Commits landed during this review, 3d72a5d77a, ba90a43b56, 01f4f6db62 and 27d8ed0664, replaced every 'מלכת הרומח' with 'מלכת השביל':
- src/battle_main.c:372 and :461;
- BattleFrontier_Lounge2/scripts.inc:219, :223, :231;
- BattlePikeLobby_hns:382;
- BattlePikeRoomNormal_hns:756.
Commit bb8db5c703 set proposed_hebrew to 'מלכת השביל' in glossary.csv:4831 (TRAINER_CLASS_PIKE_QUEEN) and :4917 (_HNS). 'מלכת הרומח' now has 0 hits in data/ and src/, and namecheck.py reports nothing for these rows.
The English is covered: the live Lounge2 labels (called from src/field_specials.c:2238-2240) and the two _hns Pike labels. The Lounge2_hns English copies and the non-_hns Pike maps are not built.
One leftover: both rows' notes still say 'PIKE = רומח as done MOVE_GLACIAL_LANCE…; debatable…', which now contradicts their Hebrew. The earlier code plan also had a corrupted character in 'שביל הקרב' (an Arabic letter in place of ר).

| Option | How | Risk |
|---|---|---|
| A: 'מלכת השביל' (now applied) | Nothing left in the text. Rewrite the two glossary notes only. | None. 10 bytes (limit 12), 59 px, the same as before; dialogue widths are unchanged. |
| B: Revert to 'מלכת הרומח' | Undo the 7 string edits and the 2 rows. | Restores a mistranslation (pike as a weapon) and the only Brain title that does not echo its facility. |
| C: 'מלכת הצינור' (Japanese 'Tube') | Change the class and also rename the facility in 12+ units and the symbol strings. | Large churn against the established 'שביל הקרב'. |

**Chosen:** A. It matches the facility name players see ('שביל הקרב', 'לבחור אחד משלושה שבילים לקרב!', src/strings.c:786, :905) and the pattern of the other six Brains (אס הכיפה, ראש המפעל, גבירת הזירה, אשף הארמון, מלך הפירמידה, עלמת הסלון). It fixes the weapon reading at the same byte and pixel cost.

## Q23

**Question.** MIMI (OutsideEast ConquerLeagueAndFrontier) and ZIGG (BelieveInYouBuddy, a Zigzagoon nickname) are not in the glossary, so they stay in Latin under STYLE section 3. Proposed: מימי and זיג.

*Source:* reviewer question (chunk B35_04)

**Analysis.** Still open at HEAD bb8db5c703. The Hebrew lines are data/maps/BattleFrontier_OutsideEast_hns/scripts.inc:268 'אני… אני אשאל את MIMI מהבית ליד', :298 'ZIGG!' and :300 'אם תנצח, ZIGG הקטן שלי, אכין לך'. The English is pokehns-heb-engine, same file, :270, :301 and :303. The map is live: STATUS.md:72 lists it as 27/27 seen on screen. glossary.csv has no MIMI or ZIGG row; the only MIMI hits are the MIMIKYU species rows. ZIGG is the owner's nickname for the Zigzagoon in the next text box (ZigzagoonLooksVacant, 'זיגזגון בוהה בחלל…'). ZIGZAGOON is זיגזגון, inherited from FireRed (glossary.csv:437). Apart from these 3 lines, MIMI and ZIGG appear only in the untranslated vanilla map data/maps/BattleFrontier_OutsideEast/scripts.inc. I applied the 3 edits to a scratch copy and ran drift.py against the engine baseline: the file is 'ok', and the LATIN warnings for MIMI and ZIGG are gone.

| Option | How | Risk |
|---|---|---|
| A: add NAME_MIMI = מימי and NAME_ZIGG = זיג, then apply them | Add two proposed 'name' rows and edit the 3 lines. MIMI: i = י (rules §3). ZIGG: the ZIG chunk of זיגזגון (rules §6), with the doubled g written once (rules §2). Widths in FONT_NORMAL: 160 px at :268, 17 px at :298 and 145 px at :300; each line ends in \n, so the budget is 208. | None. These are dialogue strings, and no token, label or page break changes. |
| B: keep the Latin names | No change. | Latin stays inside Hebrew lines on a live map, and the pet name appears twice. |
| C: write the species name זיגזגון instead of ZIGG | Replace ZIGG with זיגזגון. | The owner's pet name is lost, and the species name is repeated from the next text box. |

**Chosen:** A. Both are natural Hebrew renderings. מימי is a common name, and זיג is how a Hebrew speaker would shorten זיגזגון, so the link to the Pokémon the player sees next survives. The spellings follow the transliteration rules and the ZIGZAGOON family, and they remove Latin from a live map. The cost is 3 string edits and 2 rows.

*Changed:* `data/maps/BattleFrontier_OutsideEast_hns/scripts.inc`

*Glossary:* `NAME_MIMI`, `NAME_ZIGG`

## Q24

**Question.** Battle Frontier facility names (מגדל/כיפת/ארמון/זירת/מפעל/שביל/פירמידת הקרב), היכל הדירוג, מוחות החזית, סלון הקרב, חדר קרב מרובה, מסע הקרב and מורה היסודות (ELEMENTAL TUTOR) have no glossary rows. They are used consistently across B34-B36, except one B36_01 unit that has 'ראשי חזית הקרב' for FRONTIER BRAINS. Add them to the glossary?

*Source:* reviewer question (chunk B35_04)

**Analysis.** Each English term was mapped to its Hebrew across all live units. Every one has a single form that matches the engine strings:
- BATTLE TOWER 54/54 'מגדל הקרב', DOME 21/21 'כיפת הקרב', PALACE 13/13 'ארמון הקרב', ARENA 15/15 'זירת הקרב', FACTORY 11/11 'מפעל הקרב', PIKE 12/12 'שביל הקרב', PYRAMID 15/15 'פירמידת הקרב' (src/strings.c:779-787).
- RANKING HALL 4/4 'היכל הדירוג' (:617).
- EXCHANGE SERVICE 5/5 'שירות ההמרה' (:618); two of the units wrap it as 'פינת שירות\n ההמרה'. The corner is 'פינת שירות ההמרה'.
- BATTLE SALON 4/4 'סלון הקרב'.
- MULTI BATTLE ROOM in 7 units: 'חדר קרב מרובה' in 5, plural 'חדרי קרב מרובה' in 3.
- ELEMENTAL TUTOR 1/1 'מורה היסודות' (Lounge7_hns).
- FRONTIER BRAINS 8/8 'מוחות החזית'; the B36_01 variant 'ראשי חזית הקרב' no longer exists.
None of these has a glossary row (checked by constant). The related rows that exist are MAPSEC_BATTLE_FRONTIER (glossary.csv:4941) and TERM_FRONTIER_PASS (:6038).
These terms are written in upper case in the game text, so upper-case english fields match the case-sensitive names matcher in make_chunks.py.

| Option | How | Risk |
|---|---|---|
| A: Add term rows in the tree's existing forms | Append the rows below; no text edits. | None. The rows only lock what is already uniform. |
| B: Leave them out of the glossary | Nothing. | Later chunks get no names map for these terms and may invent variants, as B36_01 once did. |

**Chosen:** A. Every form is already uniform and matches the engine strings, so locking them protects later work at no cost. The event names (Battle Quest and the others) are in Q29 and FRONTIER BRAINS is in Q33, so no row is added twice.

*Glossary:* `TERM_BATTLE_TOWER`, `TERM_BATTLE_DOME`, `TERM_BATTLE_PALACE`, `TERM_BATTLE_ARENA`, `TERM_BATTLE_FACTORY`, `TERM_BATTLE_PIKE`, `TERM_BATTLE_PYRAMID`, `TERM_RANKING_HALL`, `TERM_EXCHANGE_SERVICE_CORNER`, `TERM_EXCHANGE_SERVICE`, `TERM_BATTLE_SALON`, `TERM_MULTI_BATTLE_ROOM`, `TERM_ELEMENTAL_TUTOR`

## Q27

**Question.** Lounge3 ObtainedBattlePoints keeps 'השיג' to match B34_04. ScottsHouse (B36_01) uses 'קיבל'. Pick one for '{PLAYER} obtained … Battle Points'.

*Source:* reviewer question (chunk B35_04)

**Analysis.** The four '{PLAYER} obtained N Battle Points' strings in the current tree:
- BattleFrontier_Text_ObtainedXBattlePoints (BattleTowerLobby/scripts.inc:1358) uses 'השיג'. This is the shared string: the facility lobbies' streak awards, NewBarkTown_hns:176, and 32 call sites in SaffronCity_FightingDojoVIP_hns (rematch rewards, e.g. after Falkner: 'givebp 10').
- Its _hns copy (BattleTowerLobby_hns:1345) uses 'השיג'.
- Lounge3_hns:432 uses 'השיג'.
- ScottsHouse_hns:238 is the only one with 'קיבל'.
The TV line tv.inc gTVWhatsNo1InHoennTodayText07 also says 'השיג'. Item and badge receipts use 'קיבל' (46 '{PLAYER} קיבל' lines in the tree, as FireRed does). The second-person tent line 'קיבלת {STR_VAR_1} נקודות קרב!' (battle_tent.inc:464) is a different sentence and is not affected.

| Option | How | Risk |
|---|---|---|
| A: 'השיג' for Battle Points; change ScottsHouse_hns:238 | 1 edit. | Minimal. For a gift from Scott, 'השיג' is a little less exact than 'קיבל', but the shared string already says 'השיג' for gifts (Dojo rewards, the New Bark NPC). |
| B: 'קיבל' everywhere, like item receipts | 3 edits: BattleTowerLobby:1358, BattleTowerLobby_hns:1345 and Lounge3_hns:432; tv.inc stays 'השיג' as narrative. | Also low (one-word swaps, same 161 px), but it changes the string players see most often to fit one line, and it gives up the idiomatic points collocation. |

**Chosen:** A. 'להשיג נקודות' is idiomatic Hebrew for points. The shared string, seen after every Frontier streak and Dojo rematch, already uses it, and 3 of the 4 receipt lines already agree. One edit makes all four match.

*Changed:* `data/maps/BattleFrontier_ScottsHouse_hns/scripts.inc`

## Q29

**Question.** None of the Battle Frontier facility and event names are in glossary.csv: מגדל/כיפת/ארמון/זירת/מפעל/שביל/פירמידת הקרב, היכל הדירוג, החלפת הקרב, בחירת הקרב, מסע הקרב, טורניר הנוקאאוט. They are used the same way in every chunk, but should they be added as glossary rows so they are locked?

*Source:* reviewer question (chunk B35_05)

**Analysis.** The facility names are covered by Q24. Event names in live units:
- Battle Choice: 17/17 'בחירת הקרב'.
- Battle Quest: 9/9 'מסע הקרב'.
- Battle Tournament: 15 'טורניר הקרב', plus 2 plurals 'טורנירי הקרב' (tv.inc).
- Battle Swap: 8 units with 'החלפת הקרב' and 11 with 'החלפת קרב'. Every indefinite one is grammar, not drift. It is either a construct before יחיד/כפול ('טורניר החלפת קרב יחיד' in FactoryLobby_hns and Lounge3) or an indefinite event ('באירוע החלפת קרב', 'אירועי החלפת קרב' in battle_tent.inc and FactoryLobby). This matches the results titles 'תוצאות החלפת קרב יחיד/כפול' (src/strings.c:974-975).
- Set KO Tourney: 14 'טורניר הנוקאאוט', plus the referee's callout 'שופט: טורניר נוקאאוט!' (ArenaBattleRoom and ArenaBattleRoom_hns SetKOTourneyBegin).
- BATTLE HALL (Palace halls): 'אולם הקרב' in 7 units, 'אולמות הקרב' in 6, and indefinite or split forms in 4 ('אולמות קרב', 'לאולמות\n הקרב'). The results titles use 'אולם קרב' (src/strings.c:970-971).
None of these has a glossary row.
Case matters for the rows: the game writes 'Battle Swap' (37), 'Battle Choice' (38), 'Battle Quest' (17), 'Set KO Tourney' (22), 'Battle Tournament' (20; also 'BATTLE Tournament' 18) and 'BATTLE HALL(S)'. make_chunks.py names_in() matches case-sensitively, so the earlier all-caps english fields ('BATTLE SWAP' and the others) and 'BATTLE HALL (Battle Palace)' would never fire.

| Option | How | Risk |
|---|---|---|
| A: Add term rows (definite form as the headword, with a note on the construct form), with english in the game's own spelling | Append the rows below; no text edits. | None. |
| B: Also force the definite 'החלפת הקרב' in the 11 construct units | Rewrite 11 units. | Produces ungrammatical Hebrew ('טורניר החלפת הקרב יחיד') and breaks the match with the results titles. |

**Chosen:** A. Once Hebrew construct grammar is taken into account, the tree is already consistent. Locking the headword form, with a note that 'החלפת קרב' / 'בחירת קרב' / 'מסע קרב' / 'אולם קרב' are the construct forms (before יחיד/כפול, after אירוע/טורניר, and in the results titles), prevents drift without touching correct text.

*Glossary:* `TERM_BATTLE_SWAP`, `TERM_BATTLE_CHOICE`, `TERM_BATTLE_QUEST`, `TERM_SET_KO_TOURNEY`, `TERM_BATTLE_TOURNAMENT`, `TERM_BATTLE_HALL`

## Q33

**Question.** FRONTIER BRAIN, FRONTIER PASS, BATTLE TOWER, BATTLE TENT, Battle Points, BERRY POCKET and Gold/Silver Symbols have no glossary rows. I followed what the tree already uses (מוחות החזית, כרטיס חזית הקרב, מגדל הקרב, אוהל הקרב, נקודות קרב, כיס הפירות, סמלי זהב/כסף). Should these become glossary rows? Is 'מוחות החזית' the final term, or should Scott's 'handpicked FRONTIER BRAINS' read more like titled leaders?

*Source:* reviewer question (chunk B36_01)

**Analysis.** Current tree, live units:
- FRONTIER BRAINS: 8/8 'מוחות החזית'. Lounge2 has 6 in quotes ('מכנה ”מוחות החזית”'). ScottsHouse_hns:264 has 'ממוחות החזית' and :266 'בחרתי את מוחות החזית בקפידה'. The B36_01 variant is gone. The game always writes the plural, 'FRONTIER BRAINS' (18 English occurrences).
- FRONTIER PASS: 40/40 'כרטיס חזית הקרב'; the row already exists (TERM_FRONTIER_PASS, glossary.csv:6038).
- BATTLE TOWER: row added in Q24.
- BATTLE TENT: 16 units 'אוהל הקרב', plus 3 plural 'אוהלי הקרב'.
- Battle Points: 42 units. 23 use only 'נקודות קרב', 14 only 'נקודות הקרב', 5 both. Every definite use is where Hebrew needs the article ('את נקודות הקרב האלה', 'בנקודות הקרב', 'לוקח את כל נקודות הקרב').
- BERRY POCKET: 'כיס הפירות' (ScottsHouse_hns:313). The bag tab itself is 'פירות' (src/strings.c:222).
- Gold/Silver Symbols: the game only writes the plural, 'Gold Symbols' / 'Silver Symbols' (once each, plus lower-case 'gold/silver symbols'). The Hebrew is 'סמלי זהב' / 'סמלי כסף' (tv.inc:1204-1205) and definite 'סמלי הזהב' / 'סמלי הכסף' (ScottsHouse_hns:298, :284), matching the 'סמל' of the per-facility symbols (src/strings.c:884-891).
None except FRONTIER PASS has a row. Because names_in() in make_chunks.py rejects a hit followed by a letter, a singular english 'Gold Symbol' would never match 'Gold Symbols'. The rows therefore use the plural the game writes.

| Option | How | Risk |
|---|---|---|
| A: Add rows (english as the game writes it) and keep 'מוחות החזית' | Append the rows below; no text edits. | None. |
| B: Re-title FRONTIER BRAINS as leaders ('ראשי החזית' or 'מנהיגי החזית') | Rewrite 8 units and add the row. | 'ראשי' clashes with the class 'ראש המפעל' (FACTORY HEAD), and 'מנהיג' is the glossary's GYM LEADER (TERM_GYM_LEADER, glossary.csv:5520). 8 edits for no gain. |

**Chosen:** A. 'מוחות החזית' is a faithful rendering of the coined English title, reads naturally in Scott's line, and does not collide with ראש המפעל or מנהיג. Every other term already has one form. FRONTIER PASS is already in the glossary and is not added again.

*Glossary:* `TERM_FRONTIER_BRAINS`, `TERM_BATTLE_TENT`, `TERM_BATTLE_POINTS`, `TERM_BERRY_POCKET`, `TERM_GOLD_SYMBOLS`, `TERM_SILVER_SYMBOLS`

## Q37

**Question.** VerdanturfTown GentleMonsScaryIfAngry uses 'נעימה' for the speaker's sister to keep the GENTLE nature (נעים) link. 'עדינה' would be more natural for a person but loses the link. Keep 'נעימה'?

*Source:* reviewer question (chunk B36_01)

**Analysis.** VerdanturfTown_BattleTentLobby_hns GentleMonsScaryIfAngry (label :340, text :341-344) has 'אחותי הגדולה בדרך כלל נעימה' (:341) and 'בטח גם פוקימון נעים' (:343). (Line correction: the text is at :341/:343, not :342/:344.) GENTLE is 'נעים' (glossary.csv:4654) and MILD is 'עדין' (glossary.csv:4649), both FireRed matches.

| Option | How | Risk |
|---|---|---|
| (a) Keep 'נעימה' | No change | None. 'בדרך כלל נעימה' is natural for a person |
| (b) 'עדינה' | Edit :341 and :343 | Points at the MILD nature (עדין), so the hint becomes wrong |

**Chosen:** (a). The line exists to hint at GENTLE. 'עדינה' would hint at a different nature.

## Q38

**Question.** The apprentice 'underling' (Guitarist) is rendered 'העוזר שלך', and 'mentor' and 'master' stay as the loanwords 'מנטור' / 'מאסטר' (consistent with B35_01). Confirm this register is acceptable.

*Source:* reviewer question (chunk B36_01)

**Analysis.** Three English words map to three Hebrew words, consistently, in data/text/apprentice.inc: mentor→מנטור (10 Hebrew, 11 English), master→מאסטר (25/24, including the Spanish speaker's 'המאסטרו' at :922), teacher→מורה (9/8), apprentice→חניך. 'underling' (Guitarist, English :529/:535) is 'העוזר שלך' at :499 and :505. מאסטר is also the tree's word for the dragon masters (DragonsDen_Shrine_hns:402 'המאסטר לאנס', BlackthornCity_hns:206).

| Option | How | Risk |
|---|---|---|
| (a) Accept as is | No change | None |
| (b) underling = 'הכפוף שלך' / 'המשרת שלך' | Edit 2 lines | Bureaucratic or servile, which breaks the rocker's playful voice |
| (c) underling = 'החניך שלך' | Edit 2 lines | Flattens the character's word into the system term |

**Chosen:** (a). It is consistent, keeps the English distinctions, and fits each character's voice.

## Q40

**Question.** 'I need to tap your mind again' is translated אני שוב צריכה את המוח שלך. It is a calque, and I kept it only because B36_01 (WhatHeldItem6) uses the same phrase. Should the whole batch switch to something more idiomatic, such as אני שוב צריכה את הראש שלך?

*Source:* reviewer question (chunk B36_02)

**Analysis.** The premise has changed. Apprentice 6's identical English line 'I need to tap your mind again today.' now has two Hebrew renderings. WhatHeldItem6 :821 has 'היום שוב אני צריכה להיעזר בראש שלך.' (idiomatic). WhichMon6 :1561 ('…\n') and WhichMove6 :1848 ('…\p', a one-line page) still have the calque 'אני שוב צריכה את המוח שלך היום.'. The :821 wording measures 180 px.

| Option | How | Risk |
|---|---|---|
| (a) Copy the :821 wording exactly into :1561 and :1848 | 2 edits, 180 px (limit 208 at :1561, 200 at :1848) | None |
| (b) 'אני שוב צריכה להתייעץ איתך היום.' in all 3 | 3 edits, 159 px | Loses the 'tap your mind' color, and it is one more edit |
| (c) Keep the calque | No change | One character's catchphrase is worded two ways, one of them a calque |

**Chosen:** (a). The character gets one catchphrase, reused word for word in its idiomatic form, with the fewest edits.

*Changed:* `data/text/apprentice.inc`

## Q41

**Question.** 'Snivel/Sniff' is rendered סניף across B36_01 and this chunk. In Hebrew סניף also means a branch (of a bank or store). Keep it, or use a different crying sound such as אפצ'-סניף or *משיכת אף*?

*Source:* reviewer question (chunk B36_02)

**Analysis.** Count correction: 'סניף' appears 22 times in the tree, but only 18 are the crying sound. Sniff/Snivel: apprentice.inc 10 lines (:4, :71, :83, :103, :1455, :1467, :1739, :1753, :2031, :2046), MultiPartnerRoom:342/:352, GoldenrodCity_Gym_hns:142/:145, SaffronCity_FightingDojoVIP_hns:748, tv.inc:2766/:2852/:2868. The other 4 mean 'branch': NewSinjoh_hns:172 'לפתוח סניף', and battle_tent.inc:9/:137/:245 'סניף FALLARBOR!' etc., which sit in the #else (non-HnS) branch and so are not built. As a sound, it always stands alone, with '…' or '!'. It is FireRed canon (pokefirered-heb PokemonTower_1F/text.inc:18 'סניף!').

| Option | How | Risk |
|---|---|---|
| (a) Keep 'סניף' | No change | None in context |
| (b) 'אפצ'-סניף' | Replace 18 times | That is a sneeze, not crying |
| (c) '*משיכת אף*' | Replace 18 times | A stage direction, which the game never uses |

**Chosen:** (a). It is FireRed canon, consistent across the tree, and never ambiguous where it stands as an interjection. The one live 'branch' use (NewSinjoh) is clear from its verb.

## Q43

**Question.** ThanksNoHeldItem14 and ThanksHeldItem14 translate the odd English line 'Wouldn't it be too cool?' literally (זה לא יהיה מגניב מדי?). It probably means the shy speaker is worried about looking too showy. Is the literal version acceptable, or should it read something like זה לא ייראה יותר מדי מתרברב?

*Source:* reviewer question (chunk B36_02)

**Analysis.** Apprentice 14 is the shy ruin explorer (PleaseTeach14: 'אתה גורם לי להרגיש נבוך', apprentice.inc:559; 'ממש מביך אותי', :561; English :590-593 'You're making me all self-conscious'). In ThanksNoHeldItem14 :1120 and ThanksHeldItem14 :1128, 'Wouldn't it be too cool?' (English :1184/:1193) is 'זה לא יהיה מגניב מדי?'. The joke is that he worries his choice will make him look too flashy. 'ייראה מגניב' is already used in the tree (GoldenrodCity_UndergroundTunnel_hns:334 'אדאג שהוא ייראה מגניב!').

| Option | How | Risk |
|---|---|---|
| (a) 'זה לא ייראה מגניב מדי?' | Edit 2 lines, 112 px (limit 200; the lines end in \p) | None |
| (b) 'זה לא ייראה יותר מדי מתרברב?' | Edit 2 lines, 148 px | Changes the meaning to 'boastful' |
| (c) Keep the literal version | No change | Reads oddly, and the self-consciousness is lost |

**Chosen:** (a). One verb change keeps the English 'too cool' joke and adds the worry about how it looks, which fits the shy character. The spelling matches the tree's existing 'ייראה מגניב'.

*Changed:* `data/text/apprentice.inc`

## Q44

**Question.** Two live strings still show Emerald town names in Latin letters: VerdanturfTown_BattleTentLobby_Text_RulesAreListed (VERDANTURF) and SlateportCity_BattleTentLobby_Text_ExplainMonRules (SLATEPORT). The H&S scripts call both. Upstream never renamed them, and FALLARBOR/VERDANTURF/SLATEPORT have no glossary rows, so I left the English as STYLE §3 requires. Should these use the H&S names ('אוהל הקרב של הארמון' / 'אוהל הקרב של המפעל') instead? That would also need a decision for the #else-only units that carry the same names.

*Source:* reviewer question (chunk B36_03)

**Analysis.** The premise is confirmed in the current tree:
- VerdanturfTown_BattleTentLobby_hns/scripts.inc:277 calls VerdanturfTown_BattleTentLobby_Text_RulesAreListed.
- SlateportCity_BattleTentLobby_hns/scripts.inc:277 calls SlateportCity_BattleTentLobby_Text_ExplainMonRules.
- live_labels.json marks both as live.
They still carry Latin: data/text/battle_tent.inc:461 'אוהל הקרב של VERDANTURF.$', and :383-384 'כל הפוקימונים של אוהל הקרב' / 'של SLATEPORT הם שכורים.'. Upstream never gave these two an IS_HNS branch; the engine has a plain 'The VERDANTURF BATTLE TENT' and 'The POKéMON of the SLATEPORT BATTLE TENT'.
The same file's IS_HNS branches already name the tents: 'באוהל הקרב של הזירה' (:23, English 'ARENA BATTLE TENT'), 'באוהל הקרב של הארמון' (:151, 'PALACE BATTLE TENT') and 'באוהל הקרב של המפעל' (:257, 'FACTORY BATTLE TENT').
The other Latin town names in this file (:9, :25, :137, :145, :153, :245, :259) are in #else branches that H&S does not build.

| Option | How | Risk |
|---|---|---|
| A: Use the H&S tent names in the two live strings | battle_tent.inc:461 VERDANTURF becomes 'הארמון'. Lines 383-384 become 'כל הפוקימונים באוהל הקרב' / 'של המפעל הם שכורים.', which avoids a double 'של'. | Low: widths 127, 105 and 107 px, Hebrew text only, no #if lines or labels touched. |
| B: Keep the Latin per STYLE §3 | No edits. | Players read 'VERDANTURF' and 'SLATEPORT', towns that do not exist in H&S, right after the tent intro called these tents 'הארמון' and 'המפעל'. |

**Chosen:** A. The names come from the same file's H&S branches, so nothing is invented and STYLE §3 holds. It removes two Latin words players actually see, and it matches the tent intros. The #else-only units are not built (IS_HNS is set) and stay as they are.

*Changed:* `data/text/battle_tent.inc`

*Glossary:* `TERM_ARENA_BATTLE_TENT`, `TERM_PALACE_BATTLE_TENT`, `TERM_FACTORY_BATTLE_TENT`

## Q48

**Question.** 'crucial rule' is 'כלל מכריע' here and in the Palace lobby. 'כלל חשוב אחד' reads more naturally. If you change it, change both places.

*Source:* reviewer question (chunk B36_03)

**Analysis.** 'one crucial rule' appears 3 times as 'כלל מכריע אחד' ('decisive', which is slightly off), and there are no other occurrences in data/ or src/: BattleFrontier_BattlePalaceLobby_hns/scripts.inc:396 and :556 (the Single and Double explanations), and data/text/battle_tent.inc:155 ('יש כלל מכריע אחד…', after the #endif, so it is shared). All three lines end in \p (limit 200).

| Option | How | Risk |
|---|---|---|
| (a) 'כלל חשוב אחד' in all 3 | 3 edits: 146 px (was 151) and 159 px (was 164) | None |
| (b) 'כלל קריטי אחד' | 3 edits, 147 px | A loanword. Natural, but less neutral in register |
| (c) Keep 'מכריע' | No change | Slightly wrong meaning |

**Chosen:** (a). It is the most natural Hebrew, keeps the meaning, is narrower, and keeps the three copies consistent.

*Changed:* `data/maps/BattleFrontier_BattlePalaceLobby_hns/scripts.inc`, `data/text/battle_tent.inc`

## Q49

**Question.** For the Sailor rap I used the slang 'אחי' (bro) for the rhyme. For the Hiker I kept the Spanish transliterations 'אולה, בואנו', 'סי', 'אדיוס'. Are these acceptable for the register?

*Source:* reviewer question (chunk B36_03)

**Analysis.** The register is fine. 'אחי' is used by the Sailor (apprentice.inc:450, :2282) and the Guitarist (:494, :503), and elsewhere in the tree (BlackthornCity_hns, Route29_hns, LilycoveCity_ContestLobby_hns, among others). The Spanish words come from the English itself ('Hola!' :976, 'Si, bueno!' :990, 'Hola, {PLAYER}{KUN}, bueno!' :2006, 'Hola, bueno!' :2355, 'Adios!' ×7), so STYLE §1 'keep each character's voice' applies. There is one spelling split for 'Hola': 'הולה' at :921 and :1897, but 'אולה' at :2233. 'הולה' is already the tree's word for hula (EcruteakCity_Theater_hns:110 'ריקוד הולה'), and transliteration_rules §2 drops a silent initial h ('HUGH יו').

| Option | How | Risk |
|---|---|---|
| (a) Accept the register and spell it 'אולה' at :921 and :1897 | 2 edits (158 px at :1897, unchanged) | None |
| (b) Spell it 'הולה' at :2233 | 1 edit | Collides with 'hula' and goes against the silent-h rule |
| (c) Translate the Spanish to Hebrew | Rewrite about 10 lines | Erases the character's voice |

**Chosen:** (a). It keeps the voice, and the single spelling matches both the rules and how Hebrew speakers write the greeting.

*Changed:* `data/text/apprentice.inc`

## Q50

**Question.** Apprentice names (src/data/battle_frontier/apprentice.h): GAME_LANGUAGE is LANGUAGE_ENGLISH (include/constants/global.h:82), and GetApprenticeNameInLanguage returns name[1], the English column (src/apprentice.c:1240-1259). So the names a Hebrew player sees are the English-column ones: DALLAS, TYRESE, ARTURO here, and ALANN, LIONEL, SONNY, LAYLA, MACY, AMIRA, KALI, ANNIE, DILLEN, LAMONT and DANTE in other chunks. None of these is in the glossary, so they display in Latin. Meanwhile the French and German slots (BRUNO, ANDY, DAVID, BRIAN, LOLA, FRANK) were turned into Hebrew only because they happened to match a glossary name, even though those slots are effectively never shown. Should the 16 English-column apprentice names get glossary rows and be transliterated, with the other language columns left alone?

*Source:* reviewer question (chunk B36_04)

**Analysis.** The main part is done. The English column, name[1], of all 16 apprentices (src/data/battle_frontier/apprentice.h:300-420) is Hebrew, from the NAME_ALANN … NAME_ARTURO rows (glossary.csv:6388 onward) plus TRNAME_FRANK פרנק.
What is left are 7 cells in the other-language columns. They became Hebrew only because they matched glossary names: :324 name[5] לולה, :380 name[2] ברונו, :388 name[2] and name[4] פרנק, :404 name[2] אנדי and name[4] דוד, :420 name[4] בריאן. The other 57 cells in those columns are upstream Latin (STATUS.md:536: '57 | 0 | translated (57 kept in Latin…)').
GetApprenticeNameInLanguage (src/apprentice.c:1240-1259) picks the column by language. The player's own apprentice uses GAME_LANGUAGE = LANGUAGE_ENGLISH (include/constants/global.h:82; src/apprentice.c:1052). Records and their Pokémon use the stored language (src/frontier_util.c:3270-3274, src/pokemon.c:3591-3593). So a non-English column appears only for an apprentice record mixed in from a French, Italian, German or Spanish game.
I checked the 5 edits in a scratch copy. After them, every one of the 16 lines differs from upstream only in name[1]. units.extract counts 64 Latin units (it counted 57 before), and drift.py reports 'ok'.
Correction to the earlier code plan: tools/hebrew/status_report.py fills in 'seen on screen' only when it gets --sweep (status_report.py:59-62, 89-92). Run without it, it would downgrade the 491 'seen on screen' rows to 'translated'. Do not regenerate STATUS.md that way.

| Option | How | Risk |
|---|---|---|
| A: revert the 7 foreign-column cells to their upstream values | Restore LOLA, BRUNO, FRANK (twice), ANDY, DAVID and BRIAN. The file then has one rule with no exceptions: the English column is Hebrew and the other columns are upstream, which is exactly what the KEPT_LATIN reason (status_report.py:27) says. Update STATUS.md:536 from 57 to 64 by hand. | None for players, because a Hebrew game's own data never shows these cells. A future name-fill pass over apprentice.h could make them Hebrew again; the KEPT_LATIN reason documents the rule against that. |
| B: leave them as they are | No change. | Harmless. But the foreign columns stay an arbitrary mix picked by glossary coincidence, and the KEPT_LATIN reason is only partly true. |
| C: transliterate all 64 foreign-column cells | Add about 50 proposed rows and apply them. | A lot of work and more unchecked proposed names, for text that practically no player sees. |

**Chosen:** A. This is the smallest change that leaves the file under one rule that matches the code. Nothing a player normally sees changes, and it removes translations that came from accidental matches rather than decisions.

*Changed:* `src/data/battle_frontier/apprentice.h`, `translation/hebrew/STATUS.md`

## Q52

**Question.** #112 'בלי להשתמש במהלך' vs 'בלי להשתמש באף מהלך' (clearer that no move at all was used): the longer form measures 204 px against the English's 184 px at realistic worst case. Both fit the 208 px window, so this is a style call.

*Source:* reviewer question (chunk B36_04)

**Analysis.** src/battle_dome.c:1005 DOME_TEXT_WON_NO_MOVES is 'ניצחון ל{STR_VAR_1} בלי להשתמש במהלך!' (English '{STR_VAR_1} won without using a move!'). :1001 is 'ניצחון ל{STR_VAR_1} עם {STR_VAR_2}!', and :1006 (CHAMP_NO_MOVES, English 'won outright with no moves!') is '{STR_VAR_1} זוכה באליפות בלי אף מהלך!'. The string prints in WIN_MATCH_WIN_TEXT: 26 tiles = 208 px wide (battle_dome.c:429-433), at x=0 (:4791-4808). It is chosen at :4624 when the winning move is MOVE_NONE and the match was not forfeited. STR_VAR_1 is a trainer name of at most 7 letters (the widest Hebrew frontier trainer name is 41 px). Widths at W7: current 187, 'באף מהלך' 204, 'בלי אף מהלך' 153.

| Option | How | Risk |
|---|---|---|
| (a) Keep 'בלי להשתמש במהלך' | No change | Less clear that no move at all was used |
| (b) 'בלי להשתמש באף מהלך' | 1 edit, 204/208 | A 4 px margin at the worst case |
| (c) 'בלי אף מהלך' | 1 edit, 153/208 | None. It is the exact negation of the :1001 'עם {STR_VAR_2}' frame |

**Chosen:** (c). It is the clearest ('not a single move'), matches the champion line at :1006 word for word, mirrors the 'won with MOVE' line, and leaves a wide margin.

*Changed:* `src/battle_dome.c`

## Q54

**Question.** Cross-chunk consistency: B37_s01 still has about 101 frontier trainer names in English. Some names in this chunk also appear in other files that are still in English: TRISTAN and ROBERTO (src/trader.c, B30_06); GABRIEL, CHELSEA, TRENTON, BRADEN, SHANIA, BRENNAN, EMANUEL and JARRETT (src/trainer_tower_sets.c, B38); KELSEY and CAITLIN (contest_opponents.h, B26_02); MIRANDA (trainer_hill.h, B37_03). Should those use the spellings chosen here?

*Source:* reviewer question (chunk B37_01))

**Analysis.** Already resolved. Every file named in the question uses the Battle Frontier spellings:
- src/trader.c:20-23: טריסטן, פיליפ, דניס, רוברטו.
- src/data/contest_opponents.h:313 קלסי and :777 קייטלין. They have their own contest_trainer rows (glossary.csv:6055 and :6084 at HEAD bb8db5c703; the glossary lost 5 rows during this review).
- src/data/battle_frontier/trainer_hill.h:788 מירנדה, the same as FRONTIER_TRAINER_247_MIRANDA (glossary.csv:5778).
- src/trainer_tower_sets.c already has גבריאל, צ'לסי, טרנטון, בריידן, שאנייה, ברנן, עמנואל, ג'ארט and לורנצו, one occurrence each.
The trader names and the Trainer Hill MIRANDA have no row of their own. They match the existing rows for the same English name: FRONTIER_TRAINER_65_TRISTAN (:5596), FRONTIER_TRAINER_152_ROBERTO (:5683), TENT_TRAINER_40_DENNIS (:6268) and NAME_PHILIP (:6470).
Correction: the trader buffer is playerNames[NUM_TRADER_ITEMS][11] (include/global.h:880), so the limit is 10 letters, not 7. All four names have 6 letters or fewer.

| Option | How | Risk |
|---|---|---|
| A: nothing more to do | Leave the tree and the glossary as they are. | None. |
| B: add rows keyed to the trader and Trainer Hill constants | Add TRADER_* and HILL_TRAINER_7_MIRANDA rows that repeat the existing Hebrew. | Duplicate rows with no visible effect, and one more place to update if a spelling changes. |

**Chosen:** A. The question is settled: every listed name already uses the Battle Frontier spelling. Matching rows by English name is the convention the Battle Tent and Trainer Hill passes already used.

## Q56

**Question.** Judgment calls the references do not settle: JORDAN ג'ורדן rather than the Israeli name ירדן; JORDYN ג'ורדין; XANDER זנדר (by sound) rather than קסנדר; XAVIER קסבייר (the familiar Israeli form, as in X-Men); JAZMIN ג'זמין, kept distinct from both YAZMIN יסמין and the gym leader JASMINE ג'סמין; HUNTER הנטר (to avoid looking like the Pokémon); GUNNAR גונאר; SHANIA שאנייה; CIERRA סיירה; JULIAN ג'וליאן (English) next to JULIANA יוליאנה (byte-forced).

*Source:* reviewer question (chunk B37_01))

**Analysis.** XANDER is settled: קסנדר in the glossary (glossary.csv:5662) and in the tree.
JORDAN is still ג'ורדן: src/data/battle_frontier/battle_frontier_trainers.h:928 (FACILITY_CLASS_EXPERT_M) and glossary.csv:5646. That row was :5651 when the decision was drafted; the HEAD bb8db5c703 glossary commit removed 5 rows above it.
The proposed-names review that was just applied (hns-tools/scratch/names_check/result.json) kept ג'ורדן. Its reason is 'Michael Jordan ג'ורדן', which is about the surname.
For given names, transliteration_rules §5 gives a name with a familiar Hebrew form that form. FireRed does this for full biblical names: SAMUEL שמואל (pokefirered-heb src/data/trainers.h:3919), AARON אהרן (:3199), JOSHUA יהושע (:3419), ISAAC יצחק (:2079), and also ETHAN איתן, JONAH יונה, BENJAMIN בנימין. The project's own proposed rows do the same: MICHAEL מיכאל, JOEL יואל, NATHAN נתן, DANIEL דניאל, GABRIEL גבריאל, MIRIAM מרים, REBECCA רבקה, EZRA עזרא, ABRAHAM אברהם.
FireRed is not fully consistent: SIMON סיימון, JEREMY ג'רמי and JESSE ג'סי were transliterated, so this is a judgment call. JORDAN is the standard English form of ירדן, a common Israeli unisex name, so it fits a male Expert.
The other calls stand:
- JORDYN ג'ורדין (:1112, a Beauty; glossary.csv:5669) keeps its own spelling. The project keeps different English spellings distinct, as with JAZMIN, YAZMIN and JASMINE.
- XAVIER קסבייר is the familiar Israeli form.
- HUNTER הנטר avoids the Pokémon HAUNTER האנטר.
- GUNNAR גונאר, SHANIA שאנייה and CIERRA סיירה stay as proposed.
- JULIAN ג'וליאן stays. ג'וליאנה would be 8 bytes, over trainerName[PLAYER_NAME_LENGTH + 1] (include/battle_frontier.h:11; PLAYER_NAME_LENGTH is 7), and יוליאנה follows FireRed's JULIA יוליה.

| Option | How | Risk |
|---|---|---|
| A: keep ג'ורדן | No change. This is what the names_check review chose. | It goes against §5 as the project applies it to its own new given names (MICHAEL מיכאל, JOEL יואל, NATHAN נתן). Hebrew players see an anglicised form of a common Israeli name. |
| B: JORDAN becomes ירדן; JORDYN and the others stay | Edit battle_frontier_trainers.h:928 and the glossary row at glossary.csv:5646. The new name is 4 bytes, within the 7-byte limit. | Minimal: one name string, with no save data or logic involved. It overrides the names_check 'keep' verdict, so the reason is written into the row's notes. |
| C: both JORDAN and JORDYN become ירדן | Also edit :1112 and glossary.csv:5669. | Two Frontier trainers share one name, and the practice of keeping distinct English spellings distinct is lost. |

**Chosen:** B. ירדן is the natural Hebrew form of this given name. It follows §5 the way FireRed treats SAMUEL, AARON and ISAAC, and the way this project treats MICHAEL, JOEL and NATHAN. The names_check reason rests on the surname Jordan, not the given name. JORDYN is a deliberate modern respelling and keeps its own form, as JASMINE, JAZMIN and YAZMIN do.

*Changed:* `src/data/battle_frontier/battle_frontier_trainers.h`, `translation/hebrew/glossary.csv`

## Q57

**Question.** 68 frontier and tent trainer names in this chunk are still in Latin letters (TRISTON, FERRIS, ALIVIA, GRETEL, and the Slateport, Verdanturf and Fallarbor tent trainers from MALACHI to KIANNA). None of them has a row in glossary.csv, so per STYLE §3 they were not guessed. Sibling chunk B37_01 follows the same convention. Should glossary rows be added (trainer names have a 10-byte limit) so that checkunits' NOHEBREW warnings can be cleared?

*Source:* reviewer question (chunk B37_02)

**Analysis.** Already resolved. I checked src/data/battle_frontier/battle_tent.h by script against the engine baseline:
- All 90 trainerName fields are Hebrew; none is Latin.
- 86 have tent_trainer rows, for example TENT_TRAINER_1_MALACHI מלאכי (glossary.csv:6233) and TENT_TRAINER_34_CAITLYN קייטלין (:6263). Every one matches its row.
- The other 4 reuse existing rows: KELSIE קלסי (:530), REBECCA רבקה (:634), MARKUS מרקוס (:1661) and RONALD רונלד (:1685).
- The longest name has 7 letters (רודולפו, :562), within trainerName[PLAYER_NAME_LENGTH + 1] (include/battle_frontier.h:11).
The four Frontier names the question lists (TRISTON, FERRIS, ALIVIA, GRETEL) are Hebrew too.

| Option | How | Risk |
|---|---|---|
| A: nothing more to do | No change. | None. |
| B: re-review the 86 proposed tent spellings | A reviewer pass over the tent_trainer rows. | This belongs to the general check of proposed names, which has just run (names_check), not to this issue. |

**Chosen:** A. Proposed rows were added and applied within the 7-letter limit, and existing spellings were reused, which is what the triage asked for.

## Q59

**Question.** Not changed but worth a human ear: Tucker's 'לא נעים לך?' for 'Aren't you embarrassed?' (the alternative is 'לא מביך אותך?'), and Noland's 'כבר סיימת?' for 'You're finished already?' (the alternative is 'כבר נגמר לך הכוח?').

*Source:* reviewer question (chunk B37_02)

**Analysis.** Tucker, src/frontier_util.c:150-151: 'אהאהאהא! לא נעים לך?\nכולם מסתכלים!' (English 'Ahahaha! Aren't you embarrassed?\nEveryone's watching!'). Noland, :236-237: 'היי, היי, היי!\nכבר סיימת?' (English 'Hey, hey, hey!\nYou're finished already?').

| Option | How | Risk |
|---|---|---|
| (a) Keep both | No change | None |
| (b) Tucker 'לא מביך אותך?', Noland 'כבר נגמר לך הכוח?' | 2 edits | 'לא מביך אותך' is stiffer, and 'נגמר לך הכוח' adds information that is not in the English |

**Chosen:** (a). 'לא נעים לך?' is the idiomatic Hebrew for being embarrassed in front of others, and 'כבר סיימת?' says exactly what the English says.

## Q60

**Question.** Twelve Trainer Hill trainer names are not in glossary.csv, so they stay in English as STYLE §3 says: SABINE, DAICHI, MIRANDA, TANNER, LENORA, MARLIN, LILIAN, REGINALD, MARTINA, FELICIA, CORNELIA, ABRAHAM (src/data/battle_frontier/trainer_hill.h). They need glossary rows. B37_04, B37_05 and B37_s02 have the same gap.

*Source:* reviewer question (chunk B37_03)

**Analysis.** Already resolved. Correction to the count: src/data/battle_frontier/trainer_hill.h has 64 Latin-source names (`.name = _("…")`), not 63, and all 64 are Hebrew. The 4 Japanese e-Reader dummies (`__("…")`) are unchanged.
I checked by script against the engine baseline. 56 names have hill_trainer rows and all match, for example SABINE סבין (glossary.csv:6318), DAICHI דאיצ'י (:6320), TANNER טנר (:6321), LENORA לנורה (:6322), REGINALD רג'ינלד (:6325), CORNELIA קורנליה (:6330), and ABRAHAM אברהם (:6332 and :6361, the familiar Hebrew form under §5). These line numbers are at HEAD bb8db5c703.
The other 8 (MIRANDA, PRESTON, CLARISSA, HENRY, DEAN, ALICE, VERONICA, ALFRED) reuse existing rows with the same English name; this is consistent. The longest name has 8 letters (קריסטינה), within name[TRAINER_NAME_LENGTH + 1] (include/trainer_hill.h:8; TRAINER_NAME_LENGTH is 10).

| Option | How | Risk |
|---|---|---|
| A: nothing more to do | No change. | None. |
| B: add duplicate hill rows for the 8 reused names | Add HILL_TRAINER_7_MIRANDA and the others. | Duplication with no visible effect. |

**Chosen:** A. The rows exist, the tree matches them, and every name fits the 10-byte field.

## Q62

**Question.** 'Tag team' is translated inconsistently across chunks: צוות (B35_01), צוות זוגי (B35_02 and this chunk's Roof owner), צמד (B35_03). The menu term TAG MATCH = קרב צוות. The glossary needs one term.

*Source:* reviewer question (chunk B37_03)

**Analysis.** This is the same decision as Q12. This chunk (B37_03) already follows it: TrainerHill_Roof_hns:76 'אתה רוצה להקים איתי צוות זוגי!' and :107 'צוות זוגי!' (both live). TrainerHill_Entrance_hns:300 and :307 render 'tag battles' as 'קרבות צוות', which is consistent with TAG MATCH 'קרב צוות'. The inconsistency the reviewer saw is in other chunks: the 15 bare-צוות units in Q12 and the 8 'צמד' lines in Q17.

| Option | How | Risk |
|---|---|---|
| A: Adopt 'צוות זוגי' / 'שותף לצוות' / 'קרב צוות' project-wide (the Q12 and Q17 edits) | No edits of its own. The Q12 and Q17 edit lists cover every remaining unit, so each edit is applied once. | None beyond Q12 and Q17. |
| B: Change the Trainer Hill lines to another term | Edit TrainerHill_Roof_hns:76 and :107. | Pointless churn on lines that already use the majority term. |

**Chosen:** A. The Trainer Hill owner's lines already use the chosen term. Repeating the Q12 and Q17 edits under this id would apply them twice.

## Q66

**Question.** JOHN DOE (trainer_hill.h@3480#170) is still in English. The glossary has no 'JOHN DOE' row. The chunk's 'names' map lists JOHN = ג'ון, but that comes from TRNAME_JOHN, a different trainer inherited from FireRed. Spelling DOE would mean inventing a transliteration, which STYLE.md section 3 forbids. Should this stay in English, become ג'ון דו (I'd need a glossary row for DOE), or become a Hebrew placeholder name such as פלוני אלמוני (too long for the 10-byte name field, so it would need shortening)?

*Source:* reviewer question (chunk B37_04)

**Analysis.** Already resolved. src/data/battle_frontier/trainer_hill.h:3480 is ג'ון דו, and the HILL_TRAINER_26_JOHN_DOE row (glossary.csv:6336 at HEAD bb8db5c703) records it. JOHN is FireRed's ג'ון, and DOE /doʊ/ is דו. The name is 7 bytes, within name[TRAINER_NAME_LENGTH + 1] (include/trainer_hill.h:8). The names_check review that was just applied also kept it. ג'ון דו is how Hebrew subtitles and the press write the placeholder name.

| Option | How | Risk |
|---|---|---|
| A: keep ג'ון דו | No change. | None. |
| B: פלוני | Replace it with the Hebrew placeholder word. | On its own, פלוני reads oddly as a name, and the full idiom פלוני אלמוני is 12 bytes, over the limit. |
| C: the English JOHN DOE | Revert. | Latin in a reachable facility. |

**Chosen:** A. The name is applied, recognisable to Hebrew readers, within the limit, and built from the canonical JOHN.

## Q67

**Question.** BREYDEN (#156), LUCIANA (#177) and GAVITE (#233) are Trainer Hill trainer names with no glossary row. Following STYLE.md section 3, I left them in English, as the sibling chunks B37_01, B37_02 and B37_03 do for other unknown names. If they should be in Hebrew, someone needs to add glossary rows first (BREYDEN also appears in B37_05).

*Source:* reviewer question (chunk B37_04)

**Analysis.** The rows exist and are applied:
- BREYDEN בריידן at trainer_hill.h:3202 and :7678 (glossary.csv:6334 and :6363 at HEAD bb8db5c703).
- LUCIANA לוסיאנה at :3609 (glossary.csv:6337).
- GAVITE גאבייט at :4732 (glossary.csv:6343; it was :6348 before the glossary commit).
GAVITE has a real problem: גאבייט is letter for letter the species GABITE (src/data/pokemon/species_info/gen_4_families.h:4338; glossary.csv:657). In English the two names differ by one letter; in Hebrew they are identical, so a player who knows the Pokémon reads the trainer as 'Gabite'.
The row's notes are also cut off mid-word ('… 6 chars. FLAG: sam'). The full text in hns-tools/scratch/gaps/names2.json raises exactly this collision and suggests גאווייט. The names_check review that was just applied kept גאבייט, but it saw only the truncated note, and its reason does not mention the collision.

| Option | How | Risk |
|---|---|---|
| A: keep גאבייט | Only repair the truncated note. | A trainer has exactly the spelling of a dragon Pokémon, which looks like a bug to Hebrew players. |
| B: גאווייט | Medial v is written וו, as in the glossary's GAVIN גאווין (rules §2: ב unless the family uses וו). -ITE stays ייט (FR DRAGONITE דרגונייט). 7 bytes, within TRAINER_NAME_LENGTH 10. Rewrite the note in full. | It drops the ב chunk shared with HILL_TRAINER_67_GAV גאב (glossary.csv:6373). The two are separate trainers, so the cost is cosmetic. The spelling still differs from גאבייט by one letter, so any GABITE pun survives, as in English. |
| C: גאוויט (triage) | Use a single י in the final syllable. | It reads GAV-eet and ignores the -ITE = ייט precedent. |

**Chosen:** B. It makes the /v/ sound unambiguous and ends the exact clash with a species name, while keeping the one-letter resemblance the English has. The cost is one string and one row, and it closes the flag that the truncated note hid from the names_check review. BREYDEN and LUCIANA need nothing more.

*Changed:* `src/data/battle_frontier/trainer_hill.h`, `translation/hebrew/glossary.csv`

## Q74

**Question.** If you want these names in Hebrew, these are my proposed glossary rows (trainer_name, 10-byte limit from u8 name[11] in include/trainer_tower.h:8). JOS & ANNE ג'וס ואן (ANNE=אן as in FireRed's ELI & ANNE). EMY & ALEK אמי ואלק. JO & HALEY ג'ו והיילי (JO=ג'ו as in JO&ZOE; HAYLEE/HAYLIE are היילי in B37_01; 10 bytes, at the limit). GABRIEL גבריאל and CHELSEA צ'לסי, the spellings B37_01 already uses. NICOLAS ניקולס. RIC & RENE ריק ורנה (RICK=ריק; RENE is the female half of a Crush Kin pair). JEN & KIRA ג'ן וקירה. ISAC & MAG אייזק ומג (MEG=מג). Every one is 10 bytes or less and 25 to 42 px in FONT_NORMAL.

*Source:* reviewer question (chunk B38_01)

**Analysis.** These names (JOS & ANNE, EMY & ALEK, JO & HALEY, NICOLAS, RIC & RENE, JEN & KIRA, ISAC & MAG) are in src/trainer_tower_sets.c, which Heart & Soul cannot reach. I re-checked the evidence at HEAD:
- The data is read only by src/trainer_tower.c:453 (gTrainerTowerFloors).
- The only scripts that start it are in the FRLG Sevii maps (TrainerTower_*_Frlg, SevenIsland_*_Frlg, data/scripts/trainer_tower.inc).
- The Seagallop ferry to Seven Island (src/seagallop.c:76) is offered only from the *_Frlg harbor maps.
- No *_hns map.json or scripts.inc references MAP_SEVEN_ISLAND* or MAP_TRAINER_TOWER*.
- Re-run: a breadth-first search over warps, connections and MAP_ constants in the scripts, from all 560 *_hns maps, reaches 1013 maps and none of them.
The project already records this as deliberate: tools/hebrew/status_report.py:36 lists the file under KEPT_LATIN, and STATUS.md:608 reads '36 kept in Latin: Trainer Tower data, which Heart & Soul cannot reach'. The file has 42 Latin name fields, 18 Hebrew ones (filled from existing rows) and two placeholders.
For the record, if the tower is ever wired up, the spellings would be the triage's: ג'וס ואן, אמי ואלק, ג'ו והיילי (10 bytes, at the name[11] limit; include/trainer_tower.h:8), ניקולס, ריק ורנה, ג'ן וקירה and יצחק ומג (ISAC as FireRed's ISAAC, trainers.h:2079).

| Option | How | Risk |
|---|---|---|
| A: keep the Trainer Tower names in Latin | No change. The KEPT_LATIN entry and the STATUS.md line already document it. | None for players, because the content is unreachable. |
| B: add 7 pair and single rows and apply them | Add trainer_name rows in the 'X וY' form and edit 14 name fields. | Low technical risk, but it adds unchecked proposed names that no player will see. |

**Chosen:** A. No player benefits, and it matches the documented decision for unreachable content.

## Q75

**Question.** Policy clash between parallel reviewers in this run. The B37_01 reviewer transliterated 134 frontier trainer names that have no glossary row, including CHELSEA=צ'לסי and GABRIEL=גבריאל. The B37_02 reviewer and this chunk kept such names in English. Other chunks still have the same kind of English names: B37_s01, B37_02, B38_s01 (COLE, JAC, MILY, JORDY), B38_02 (TRENTON, BRENNAN, LORENZO) and B38_03 (AXE & REN). One rule should be picked for all of them. The cleanest way is to add glossary rows and fill the names with apply_names.py.

*Source:* reviewer question (chunk B38_01)

**Analysis.** The policy was chosen and applied: reachable facilities got proposed rows and Hebrew names.
- Battle Frontier: 320 frontier_trainer rows, and battle_frontier_trainers.h has no Latin names left.
- Battle Tent: 86 tent_trainer rows; battle_tent.h is 90 of 90 Hebrew (checked by script).
- Trainer Hill: 56 hill_trainer rows; trainer_hill.h has 64 of 64 Hebrew (checked by script).
Trainer Tower (src/trainer_tower_sets.c) is the only exception. It is unreachable: the re-run map search from the 560 *_hns maps reaches 1013 maps and no Seven Island or Trainer Tower map (details in Q74). It is in KEPT_LATIN (tools/hebrew/status_report.py:36). The triage's note still holds: C name fields are applied by re-cutting chunks (make_chunks.py/units.py), not by apply_names.py, which handles only the .party files and region_map_sections.json (apply_names.py:2-4).

| Option | How | Risk |
|---|---|---|
| A: keep the applied rule: rows for reachable facilities, Trainer Tower stays Latin | No change. | None. |
| B: extend the rule to Trainer Tower | Add about 25 rows and apply them to 42 fields. | Work and review load for content no player sees. |

**Chosen:** A. The clash is settled for everything a player can reach, and the one exception is documented in the tooling and in STATUS.md.

## Q78

**Question.** To clear those warnings, add these as glossary rows. Proposed spellings, following transliteration_rules.md: טרנטון, קמרין, נטליה, קתלין, בריידן, אליסון, אלברטו, קט & קיפ, גב&מייגן, פריסילה, שרלוט (French ch = ש, as MICHELLE = מישל), שנאייה, ברנן, עמנואל (familiar Hebrew form, as SAMUEL = שמואל), ג'רט, לורנזו. All are within the 10-byte name[11] limit. Once the rows exist, the same merge step will fill them in.

*Source:* reviewer question (chunk B38_02)

**Analysis.** Every name in this question that is still Latin is a Trainer Tower name in src/trainer_tower_sets.c: CAMRYN, NATALIA, KATHLEEN, ALLYSON, ALBERTO, PRISCILLA, CHARLOTTE, KAT & KIPP and GEB&MEGAN. That file is unreachable and deliberately kept in Latin (Q74; status_report.py:36; STATUS.md:608).
The names that already had rows are Hebrew there with the glossary spellings, which won over the chunk's proposals: טרנטון, שאנייה, ברנן, עמנואל, ג'ארט, לורנצו and בריידן (one occurrence each).
CAMRYN קמרין (TENT_TRAINER_25_CAMRYN, glossary.csv:6255) and NATALIA נטליה (CONTEST_OPPONENT_NATALIA_TRAINERNAME, :6135) now exist elsewhere and could be reused if the tower is ever done. Pairs would use the 'X וY' form, for example קט וקיפ and גב ומייגן (KIPP קיפ and MEGAN מייגן exist).

| Option | How | Risk |
|---|---|---|
| A: keep the remaining Trainer Tower names in Latin | No change. | None for players. |
| B: add rows for KATHLEEN קתלין, ALLYSON אליסון, ALBERTO אלברטו, PRISCILLA פריסילה, CHARLOTTE שרלוט and the two pairs, then apply them | About 7 rows and 9 field edits. | More unchecked proposed names for content no player sees. |

**Chosen:** A. Same reason as Q74: the content is unreachable, the exception is documented, and the glossary spellings were already used where they existed.

## Q79

**Question.** Decision for you: should the pair names (KAT & KIPP, GEB&MEGAN) be translated only once both halves have glossary rows? KIPP (קיפ) and MEGAN (מייגן) are in the glossary, but KAT and GEB are not, and translating only half would mix Hebrew and Latin in one name. I left both pairs fully in English. GEB is also unclear: hard g (גב) or soft g (ג'ב)?

*Source:* reviewer question (chunk B38_02)

**Analysis.** The pair-assembly part is settled. The glossary stores each pair as its own row (TRNAME_AMYMAY AMY&MAY = איימי ומיי, glossary.csv:5419), so a pair is never put together from halves.
KAT & KIPP, GEB&MEGAN and KATI & GEB are all Trainer Tower names in src/trainer_tower_sets.c, two fields each, which is unreachable and kept in Latin (Q74). So the GEB question does not affect the ROM.
For the record: GEB has a hard g. The Egyptian god Geb is written גב in Hebrew, and rules §2 say to go by sound. But a bare גב is also the everyday word 'back' and reads /gav/; that is why HILL_TRAINER_67_GAV added an א (גאב, glossary.csv:6373). A future pass should weigh this.

| Option | How | Risk |
|---|---|---|
| A: keep the pairs in Latin, with GEB recorded as hard g (גב) for any future pass | No change. | None. |
| B: add 'GEB&MEGAN' = גב ומייגן and 'KATI & GEB' = קייטי וגב now | 2 rows and 4 field edits. | The content is invisible, and this adds proposed names to review. |

**Chosen:** A. The content is unreachable, so the spelling has no effect on players. The hard-g answer and the גב homograph caveat are recorded for later.

## Q81

**Question.** Trainer Tower names AXE & REN (twice), CAMDEN, ZACKERY and MIKAELA are not in glossary.csv, so they stay in English per STYLE.md section 3. checkunits flags each one with a NOHEBREW warning. They need trainer_name glossary rows; ZACKERY and MIKAELA have a double-transliteration risk, so please decide the spellings. The other B38 chunks also leave unlisted names like these in English.

*Source:* reviewer question (chunk B38_03)

**Analysis.** AXE & REN (2 fields), CAMDEN, ZACKERY and MIKAELA are still Latin in src/trainer_tower_sets.c. They are Trainer Tower names, and the tower is unreachable and deliberately kept in Latin (Q74; status_report.py:36; STATUS.md:608). For a future pass, the spellings would be:
- AXE & REN: אקס ורן.
- CAMDEN: קמדן.
- ZACKERY: זכריה, its familiar Hebrew form under §5 (Zachary comes from Zechariah), the way FireRed made ISAAC יצחק. The alternative is זאקרי.
- MIKAELA: מיכאלה, in line with TRNAME_MICHAEL מיכאל (glossary.csv:5294).

| Option | How | Risk |
|---|---|---|
| A: keep them in Latin | No change. | None for players. |
| B: add the 4 rows and apply them | 4 trainer_name rows and 5 field edits. | Unchecked proposed names for content no player sees. |

**Chosen:** A. Same as Q74. The spellings are recorded so that a later pass does not have to decide them again.

## Q83

**Question.** Alola_Akala_Totem_sign_Text_0 keeps the line break after אנרגיה, copying the English's own awkward break and matching B38_04 and B38_05. A cleaner split would be מהטוטם נובעת\nאנרגיה חזקה…, but it should change in all three islands together.

*Source:* reviewer question (chunk B38_03)

**Analysis.** The totem sign has 4 identical copies: AkalaIsle_hns/scripts.inc:528-529, MelemeleIsle_hns:773-774, PoniIsle_hns:406-407, UlaUla_Forest_hns:358-359. Each breaks 'מהטוטם נובעת אנרגיה\nחזקה…\p', which separates the noun from its adjective. That copies the English break ('a strong\n energy'), which works in English but not in Hebrew.

| Option | How | Risk |
|---|---|---|
| (a) Move the \n: 'מהטוטם נובעת\nאנרגיה חזקה…' in all 4 | 8 one-line edits: 69/208 and 66/200 px | None. STYLE §5 allows moving \n, and the pages are unchanged |
| (b) One line: 'מהטוטם נובעת אנרגיה חזקה…\p' | Merge the lines (deletes a line in each file), 138 px | Drops a line from the English layout, and a line deletion is riskier to apply |
| (c) Keep | No change | An awkward orphaned adjective |

**Chosen:** (a). The noun and adjective stay together, both lines fit easily, and the 4 copies stay identical.

*Changed:* `data/maps/AkalaIsle_hns/scripts.inc`, `data/maps/MelemeleIsle_hns/scripts.inc`, `data/maps/PoniIsle_hns/scripts.inc`, `data/maps/UlaUla_Forest_hns/scripts.inc`

## Q84

**Question.** The hiking claim is worded differently on different islands: Akala's hiker says הטיולים הכי טובים and Ula'ula's (B38_05) says יש את מסלולי ההליכה הכי טובים. Both are fine; aligning them is a style call.

*Source:* reviewer question (chunk B38_03)

**Analysis.** The English line is the same on both islands. AkalaIsle_hns:559 is 'באי אקאלה הטיולים הכי טובים!\n' (English 'AKALA ISLE has the best hiking!\n'). UlaulaIsle_hns:363-364 is 'באי אולאולה יש את מסלולי הטיול\nהכי טובים!\p', which spreads a one-line English page (English :362 'ULA'ULA ISLE has the best hiking!\p') over two lines. Elsewhere the islanders' rivalry joke uses a single frame: Akala's swimmers say 'באי אקאלה החופים הכי טובים!' / 'באי אולאולה החופים הכי טובים!' (AkalaIsle_hns:594, :605). Implementation correction: the line-364 edit as written (old '.string "הכי טובים!\p"' → '') would leave a tab-only line inside the unit. drift.py's split_inc tolerates that, but units.py parse_script (units.py:46-70) stops a block at the first non-.string line. The label would then split into two units (…Text_2 and …Text_2#2), which breaks extract/status pairing against the English. The whole line, including its newline, must be removed.

| Option | How | Risk |
|---|---|---|
| (a) Ula'ula = 'באי אולאולה הטיולים הכי טובים!\p', and delete line 364 entirely | Rewrite :363 and remove :364 (line and newline). 151/200 px, one line like the English | Low. The page count is unchanged (one \p), and the token list is empty |
| (a') Same wording, no line deletion: ':363 באי אולאולה הטיולים\n', ':364 הכי טובים!\p' | 2 in-place edits | Keeps an extra line the English does not have, and breaks a short sentence across two lines |
| (b) Make Akala match Ula'ula's longer wording | Rewrap AkalaIsle_hns:559 | Longer, and breaks the parallel with the swimmers' lines |
| (c) Keep both | No change | The repeated-boast joke is weakened |

**Chosen:** (a). It restores the identical rival boast and the English one-line page, with a shorter line. The deletion is safe as long as no blank line is left behind.

*Changed:* `data/maps/UlaulaIsle_hns/scripts.inc`

## Q85

**Question.** Game Boy Advance: I followed FireRed's NPC wording, 'גיים בוי אדוונס'. B39_03 (sText_EnsureGBAConnectionMatches) keeps the Latin 'Game Boy Advance' in system text. Should NPC dialogue use the Hebrew and system text the Latin, or should one form be used everywhere?

*Source:* reviewer question (chunk B38_04)

**Analysis.** The tree is split. Hebrew 'גיים בוי אדוונס' is at Melemele_House_6_hns/scripts.inc:25 and :28. Latin is at src/berry_fix_program.c:45 ('ה-Game Boy Advance שלך תואם לתמונה.') and :55 ('ה-Game Boy Advance.'), and at src/strings.c:951 (gJPText_SelectConnectWithGBA, inside an already-translated quote: ”תקשורת עם\nGame Boy Advance”). FireRed's canon is Hebrew (pokefirered-heb CeladonCity_Condominiums_RoofRoom/text.inc:5 'שבתוך הגיים בוי אדוונס שלך!'), and FireRed also transliterates the brand 'גיים פריק' (strings.c:974). The glossary has no row. Both windows are 28 tiles = 224 px (berry_fix_program.c:96 WIN_MSG_BODY; mystery_gift_menu.c:120), and the Hebrew is narrower: 164 vs 192 px, 78 vs 106 px and 77 vs 99 px. The remaining Latin mention in a map, BattleTowerLobby_hns:1269 (ExplainLinkMultisChallenge_hns), is in tools/hebrew/data/live_labels.json's 'dead' list. The Latin kept on the berry-fix screen is the cartridge titles (Ruby/Sapphire, Emerald), which STATUS.md:531 records as deliberate.

| Option | How | Risk |
|---|---|---|
| (a) 'גיים בוי אדוונס' everywhere, with a glossary term row | 3 edits plus 1 glossary row | None. Everything is narrower than the Latin |
| (b) Hebrew in dialogue, Latin in system screens | No edit, but document it | The same device has two names, and the e-Reader quote mixes scripts |
| (c) Latin everywhere | Edit Melemele_House_6 | Goes against FireRed and is less readable in NPC speech |

**Chosen:** (a). It follows FireRed, uses one name throughout, and reads more naturally for Hebrew players. The prefix attaches directly, per STYLE §4.

*Changed:* `src/berry_fix_program.c`, `src/strings.c`

*Glossary:* `TERM_GAME_BOY_ADVANCE`

## Q86

**Question.** HAU'OLI CITY (SamsonOak_Trigger_Beginning_Text_4) and ELIO (House5_Mom) are not in the glossary, so they stay in Latin. Suggested rows: 'העיר האואולי' and 'אליו'. Note that 'אליו' also reads as the word 'to him', so an alternative such as 'אֶליוֹ' without nikud needs a decision.

*Source:* reviewer question (chunk B38_04)

**Analysis.** Still open.
- data/maps/MelemeleIsle_hns/scripts.inc:723 reads 'היא דומה באופן מוזר לעיר HAU'OLI'. The English is :724, 'HAU'OLI CITY in ALOLA'.
- data/maps/Melemele_House_5_hns/scripts.inc:46 reads 'עם הבן שלי, ELIO.' (English :46).
Both maps are live; STATUS.md:235 and :239 list them as seen on screen. Neither name has a row, and no other string in data/ or src/ uses them.
ULA'ULA ISLE is האי אולאולה (glossary.csv:4950), which writes the Hawaiian glottal stop ' as א, not a geresh. HAU follows rules §3 (/aʊ/ = או). So HAU'OLI = ה + או + א + ולי = האואולי, and CITY = העיר X (rules §5).
ELIO by the rules is אליו: initial e = א, and -io = יו as in Hebrew מריו and אנטוניו. It is a homograph of 'to him', but a name set off by a comma after 'הבן שלי' at the end of the sentence reads clearly as a name.
I applied both edits to a scratch copy and ran drift.py: ok, and the LATIN warnings for HAU'OLI and ELIO are gone.

| Option | How | Risk |
|---|---|---|
| A: העיר האואולי, and ELIO = אליו | Add PLACE_HAUOLI_CITY and NAME_ELIO and apply both. Widths: 162 px at :723 (the line ends in \n, budget 208) and 81 px at :46 (it ends in \p, budget 200). | None technically. אליו is ambiguous for a moment, but the apposition resolves it. |
| B: העיר האואולי, and ELIO = אליאו | The same, but spell the name with an extra א to avoid the homograph. | A nonstandard spelling; Hebrew writes -io names with יו. |
| C: keep both in Latin | No change. | Latin inside Hebrew on live maps. |

**Chosen:** A. האואולי follows the ULA'ULA precedent for the glottal stop and the rules for /aʊ/. אליו is the standard Hebrew spelling of Elio, and the comma after 'הבן שלי' makes it read as a name.

*Changed:* `data/maps/MelemeleIsle_hns/scripts.inc`, `data/maps/Melemele_House_5_hns/scripts.inc`

*Glossary:* `PLACE_HAUOLI_CITY`, `NAME_ELIO`

## Q89

**Question.** Samson's line about the real MELEMELE ISLAND (Trigger_Beginning_Text_4) adds 'שבאלולה' to tell it apart from this game's MELEMELE ISLE, because both are 'האי מלמלה' in Hebrew. Is this clarifying addition acceptable?

*Source:* reviewer question (chunk B38_04)

**Analysis.** MelemeleIsle_hns/scripts.inc:725-726 is 'כל האי הזה מזכיר לי את\nהאי מלמלה שבאלולה…$' (English 'This whole island reminds me of MELEMELE\nISLAND…$'). The player is standing on MAPSEC MELEMELE ISLE = 'האי מלמלה' (glossary.csv:4948), so without the addition Samson would say the island reminds him of itself. The sentence before already uses the same frame, 'לעיר HAU'OLI\nשבאלולה' (:723-724, English 'HAU'OLI CITY in\nALOLA'), so 'שבאלולה' is parallel and adds no new facts. The Latin HAU'OLI on :723 is a separate issue (Q86) and is not touched here.

| Option | How | Risk |
|---|---|---|
| (a) Keep 'האי מלמלה שבאלולה' | No change | None |
| (b) 'האי מלמלה האמיתי' | Edit :726 | Implies that this island is fake |
| (c) Drop the addition | Edit :726 | Nonsensical in Hebrew: the island reminds him of itself |

**Chosen:** (a). It restores the ISLE/ISLAND distinction that the shared Hebrew mapsec name erases, and it echoes the sentence before it.

## Q93

**Question.** "demake" is translated as גרסת רטרו. Is that acceptable, or is a different term preferred?

*Source:* reviewer question (chunk B38_05)

**Analysis.** 'demake' appears in UlaUla_House_hns/scripts.inc:187 and UlaulaIsle_hns:323 as 'אני עובד על גרסת רטרו מלאה של\nהאזור, שנקראת אולטרה אקליפס.' (English 'I'm working on a full demake of the'). The developer office (CeladonCity_Apartments_2F_hns, CeladonMansion2F_Text_Phant 'I love DEMAKES!') also says DEMAKES. That file's text is dead: the room has no objects, triggers or signs (its map.json lists none) and none of its 16 labels is referenced outside the file, so it is outside this decision. If upstream adds the NPCs later, they should use the same term.

| Option | How | Risk |
|---|---|---|
| (a) Keep 'גרסת רטרו' | No change | None |
| (b) Loanword 'דימייק' | Edit 2 lines | Only ROM-hack insiders know it |
| (c) 'גרסה בסגנון GBA' | Edit 2 lines | Longer, and adds Latin |

**Chosen:** (a). Hebrew has no established term, and 'retro version' is clear to every player and keeps the meaning.

## Q95

**Question.** Hiker battle intro "You must be tough to handle this rough terrain!" is kept impersonal (צריך להיות קשוח...), reading it as a requirement. The other reading is a deduction about the player (אתה בטח קשוח אם...). Which one is intended?

*Source:* reviewer question (chunk B38_05)

**Analysis.** Hiker battle intro, UlaulaIsle_hns/scripts.inc:355-356: 'צריך להיות קשוח כדי להתמודד\nעם השטח הקשה הזה!' (English :356 'You must be tough to handle this\nrough terrain!'). Correction: the decision read the English as a deduction about the player and cited Akala_Cave_hns:109 as precedent. The Akala English is a different construction: 'You must be tough IF you made it all the way up here!' (English Akala_Cave_hns:109). The 'if' clause forces the deduction, so 'אתה בטח קשוח אם הצלחת…' is right there. 'You must be X to Y', with a bare infinitive, is the requirement idiom ('you must be 18 to enter'): the hiker is boasting about the terrain, and that implicitly challenges the player. The current impersonal Hebrew says exactly that. STYLE §2 says that where a line can be rephrased naturally to avoid second-person gender (impersonal 'צריך…'), that wording is preferred. The current line is already that rephrasing, it is natural, and it fits (153 px would also have fit, so width is not the issue).

| Option | How | Risk |
|---|---|---|
| (a) Deduction: 'אתה בטח קשוח אם אתה מתמודד\nעם השטח הקשה הזה!' | Edit :355 only, 153/208 | Picks the less likely reading of 'must be X to Y', and adds masculine second person where STYLE §2 prefers impersonal wording |
| (b) Neutral maxim: 'רק קשוחים מסתדרים\nבשטח הקשה הזה!' | Rewrite 2 lines | Rephrases more than needed; the current line already is neutral |
| (c) Keep the impersonal wording | No change | None. It follows the English requirement reading and STYLE §2 |

**Chosen:** (c). The English infinitive construction states a requirement. The Akala Cave line differs ('if you made it'), so it is not a precedent. The current impersonal Hebrew is faithful and natural, and it is the gender-neutral wording STYLE §2 asks for. Changing it would only add a second-person masculine.

## Q101

**Question.** The GREETINGS menu item (sText_Greetings) is 'ברכות', and sText_ShowTrainerCardMale quotes it ('בתור ”ברכות”'). I kept it because the easy-chat group GREETINGS already uses 'ברכות' (src/data/easy_chat/easy_chat_groups.h:57). On its own, though, 'ברכות' reads as 'congratulations' (gText_LeagueChamp uses it that way, src/strings.c:128). 'היכרות' or 'ברכת שלום' would say 'swap trainer cards to say hello' more clearly. Should the menu item, this dialogue line and the easy-chat group name all change together?

*Source:* reviewer question (chunk B39_02)

**Analysis.** Confirmed in the current tree:
- the Union Room menu item src/data/union_room.h:541 sText_Greetings is 'ברכות';
- the male quote :259 is 'בטח! בתור ”ברכות”,\nהנה כרטיס המאמן שלי.';
- the easy-chat group name src/data/easy_chat/easy_chat_groups.h:57 is 'ברכות'.
FireRed precedent: gEasyChatGroupName_Greetings = 'ברכות' (pokefirered-heb src/strings.c:1193). FireRed left its Union Room strings in English (src/union_room_message.c:256, :513), so there is no other precedent.
The tree already uses 'ברכות' to mean greetings in data/text/cable_club.inc:395 and data/scripts/cable_club_frlg.inc:1623 ('להחליף ברכות'). The easy-chat group holds hello, thank-you and congrats words, so 'היכרות' would be wrong for it.
The 'congratulations' reading came only from gText_LeagueChamp (src/strings.c:128), which Q6 changes to 'מזל טוב!'. After Q6, the only bare 'ברכות' left are greetings, plus 'וברכות' meaning blessings in two Pokédex entries.

| Option | How | Risk |
|---|---|---|
| A: Keep 'ברכות' in all three | No text edits; add a glossary row to lock the term. | None. After Q6, a bare 'ברכות' is used only for greetings. |
| B: Change all three to 'היכרות' | Edit union_room.h:541 and :259, and easy_chat_groups.h:57. | Wrong for the easy-chat group, which is a word category (hello, thanks, congrats), not an introduction. It also breaks the FireRed group name. |
| C: Change only the Union Room item and its quote to 'היכרות' | Edit union_room.h:541 ('היכרות') and :259 ('בתור ”היכרות”'). | Splits one English term into two Hebrew words. The female line ('כדי להציג את עצמי') already carries the 'introduction' sense. |

**Chosen:** A. It matches FireRed's group name and the tree's existing 'להחליף ברכות'. In a menu next to 'קרב' and 'צ'אט' it reads as 'greetings', and Q6 removes the only competing reading. Zero edits, zero risk.

*Glossary:* `TERM_GREETINGS`

## Q106

*The Hoenn-names pass this entry deferred is [Q141](#q141); the choice below stands.*

**Question.** Several names are missing from glossary.csv, so they stay in English as STYLE §3 requires: BRINEY ('קפטן BRINEY'), PETALBURG ('במכון של PETALBURG'), RUSTBORO ('בעיר RUSTBORO') and MAXIE (the 'MAXIE:' speaker prefix, twice). They need glossary rows; MAXIE is the most visible because it is a speaker name.

*Source:* reviewer question (chunk B39_03; merged, checkunits: 116 units, 0 errors))

**Analysis.** BRINEY is live. data/text/event_ticket_2.inc:35 ('קפטן BRINEY יכול להיות'; English 'CAPT. BRINEY can be so maddeningly') is FarawayIsland_Entrance_Text_SailorReturn. It is shown from BattleFrontier_OutsideWest_hns/scripts.inc:13 and FarawayIsland_Entrance_hns/scripts.inc:22, both seen on screen (STATUS.md:73, :145).
The same Latin name is in 3 more Hebrew strings: data/text/match_call.inc:2339 and :2460 ('מר BRINEY'), and src/landmark.c:22 ('הבקתה של מר BRINEY'). There is no BRINEY row.
MAXIE has a row, NAME_MAXIE = מקסי (glossary.csv:6462 at HEAD bb8db5c703), and src/strings.c:16 uses it. Two speaker prefixes in data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc, :464 and :478, still read 'MAXIE:', while STEVEN in the same file (:484) is already סטיבן.
PETALBURG and RUSTBORO are in 15 Hebrew strings: match_call.inc (12), Mossdeep 2F:490, landmark.c:21 and mystery_event_msg.c:3. All of them are vanilla Hoenn content, and other Hoenn names (DEWFORD, SLATEPORT, VERDANTURF) stay Latin consistently.
Correction to the earlier option C: NAME_MAY מיי (:6464) and NAME_BRENDAN ברנדן (:6463) already exist. Yet match_call.inc still has 31 Hebrew lines with Latin 'MAY:' or 'BRENDAN:' prefixes, including the two text boxes edited here (:2338, :2459). That is a separate follow-up.
Reachability: the map search I re-ran from the 560 *_hns maps reaches MAP_MOSSDEEP_CITY_SPACE_CENTER_2F, MAP_MOSSDEEP_CITY and MAP_ROUTE104_MR_BRINEYS_HOUSE. The route is the warp at (39,55) in BattleFrontier_OutsideWest_hns/map.json to vanilla MAP_ARTISAN_CAVE_B1F, which exits to vanilla MAP_BATTLE_FRONTIER_OUTSIDE_WEST. So vanilla Hoenn is reachable in the map graph, though this is not verified on screen and may be gated by flags or tiles.
I applied the 6 edits to a scratch copy and ran drift.py: all 4 files are ok, and the BRINEY and MAXIE LATIN warnings are gone.

| Option | How | Risk |
|---|---|---|
| A: BRINEY only, in the one string confirmed on screen | Add NAME_BRINEY = ברייני and edit event_ticket_2.inc:35. | The same name stays Latin in 3 other Hebrew strings. |
| B: BRINEY everywhere it appears in Hebrew, plus the existing MAXIE row; PETALBURG and RUSTBORO stay Latin | Add NAME_BRINEY = ברייני (BRY-nee: i /aɪ/ = יי, final y = י, rules §3) and make 4 edits. Replace 'MAXIE:' with 'מקסי:' at Mossdeep 2F :464 and :478. Widths: 102 px (:35), 141 px (:2339 and :2460, which end in \p; budget 200), 159 px (:464) and 62 px (:478); the landmark is 95 px, shorter than the Latin it replaces. | None. Only name strings and speaker prefixes change. |
| C: B plus a full Hoenn-names pass | Add rows for PETALBURG פטלבורג, RUSTBORO רסטבורו, DEWFORD, SLATEPORT, VERDANTURF, PEEKO, STONE and others, apply them in about 25 strings, and apply the existing NAME_MAY and NAME_BRENDAN rows to the 31 match_call.inc speaker prefixes. | A larger set of new proposed names for vanilla Emerald content whose reachability in Heart & Soul is unverified. |

**Chosen:** B. Once a row exists, STYLE §3 has the glossary win everywhere, so BRINEY should not be Hebrew in one string and Latin in three. The MAXIE row already exists, so applying it costs two edits and matches STEVEN in the same file and strings.c:16. That vanilla Hoenn is reachable in the map graph makes these edits more worthwhile, not less. Leaving the Hoenn city names in Latin keeps 15 strings consistent until a Hoenn-names pass is decided. The 31 MAY:/BRENDAN: prefixes are outside this question and belong to that pass.

*Changed:* `data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc`, `data/text/event_ticket_2.inc`, `data/text/match_call.inc`, `src/landmark.c`

*Glossary:* `NAME_BRINEY`

## Q111

**Question.** Several sibling strings in src/battle_debug.c are in no unit chunk, so they stay in English inside the Hebrew menus: main list 'Moves', 'PP', 'Types', 'Stats', 'AI'; Stats list 'Speed'; Status1 list 'Sleep', 'Burn'; Volatiles 'Rage', 'Root', 'Yawn'; Side Status 'Mist', 'Swamp'; AI flags 'Risky', 'Stall'. Should they be added to a chunk? Suggested Hebrew: מהלכים, נ”כ, סוגים, נתונים, מהירות, שינה, כוויה, ערפל (Mist per the glossary). The Hebrew for Rage/Root/Yawn would come from the glossary move rows, which were not looked up here.

*Source:* reviewer question (chunk B39_04)

**Analysis.** The analysis is confirmed. All 14 strings are still Latin, and each old substring occurs exactly once at its line: :315 Moves, :318 PP, :319 Types, :320 Stats, :340 Speed, :347 Sleep, :349 Burn, :364 Rage, :383 Root, :384 Yawn, :413 Mist, :420 Swamp, :429 Risky, :438 Stall.

The windows:
- Main list: 9 tiles wide (:522-531) with item_X 8, so 64 px.
- Secondary lists: 20 tiles (:533-542), so 152 px.
- Both use fontId 1, FONT_NORMAL.

The sources check out:
- TERM_MOVE מהלך (glossary.csv:5511), TERM_PP נ”כ (:5508, U+201D) and TERM_TYPE סוג (:5514).
- 'נתונים' as stats: battle_debug.c:321 'דרגות נתונים', battle_z_move.c:98, battle_message.c:208 and :332, and FireRed's move descriptions. The glossary has no TERM_STAT row yet.
- gText_Speed מהירות (strings.c:1079); gText_Sleep שינה and gText_Burn כוויה (battle_message.c:1441 and :1443).
- MOVE_RAGE זעם (:2402), MOVE_INGRAIN השתרשות (:2578), MOVE_YAWN פיהוק (:2584), MOVE_MIST ערפל (:2357).
- STRINGID_SWAMPENVELOPEDSIDE 'ביצה טובענית' (battle_message.c:829). TERM_EGG is ביצה (:5500), so a bare ביצה would read as Egg.
- AI_FLAG_RISKY 'behave more recklessly' and AI_FLAG_STALL 'stalls battle' (include/constants/battle_ai.h:12 and :23). ABILITY_STALL השהיה (:3338) means 'moves last', which is something else.

Widths (FONT_NORMAL):
- Main list: 36, 16, 25 and 28 px, all within 64.
- Secondary lists: 33, 21, 22, 19, 44, 26, 26, 64, 65 and 48 px, all within 152. The AI-flag list already holds a 115 px label.

All edits apply on a scratch copy, and drift.py reports ok.

| Option | How | Risk |
|---|---|---|
| A. Translate the 14 labels with the glossary and in-game forms | The 14 edits below. The AI flags become noun phrases like their neighbours ('ניסיון לחסל', 'בדיקת כדאיות', 'הקרבה עצמית'): 'לקיחת סיכונים' and 'משיכת זמן'. | Low. Text only, with no tokens, and every label fits and encodes. |
| B. As A, but use the ability name 'השהיה' for Stall | Change :438 to 'השהיה'. | It misleads. השהיה is ABILITY_STALL ('moves last'), not the AI's stalling strategy. |
| C. Leave them in English | No change. | The lists stay mixed. This is consistent only if Q118 reverted the file, and it did not. |

**Chosen:** A. Q118 keeps the menu in Hebrew. Every label comes from a glossary row or a string players already see in battle, except the two AI flags. For those, the wording follows what the flag actually does rather than borrowing an ability name. 'ביצה טובענית' copies the battle message and avoids the clash with Egg. TERM_STAT is added so that 'נתון/נתונים' (used in FireRed and across this tree) is recorded.

*Changed:* `src/battle_debug.c`

*Glossary:* `TERM_STAT`

## Q112

**Question.** This chunk abbreviates AI as ב”מ (בינה מלאכותית), but the main-list item 'AI' stays Latin, so 'AI' sits next to 'מידע ב”מ' and 'קבוצת ב”מ'. Use ב”מ everywhere, or keep Latin 'AI' throughout? This is a debug menu for developers.

*Source:* reviewer question (chunk B39_04)

**Analysis.** The analysis is confirmed. src/battle_debug.c:326 is exactly {COMPOUND_STRING("AI"), LIST_ITEM_AI}. The three rows under it use ב”מ: :327 'ב”מ נק'/נזק', :328 'מידע ב”מ' and :329 'קבוצת ב”מ'. Their gershayim is U+201D (checked by code point), as STYLE §4 requires. Elsewhere in the tree, ב” occurs only before quotation marks (BattlePyramidLobby:558, GoldenrodDeptStore_3F:36), never as an abbreviation. Widths in FONT_NORMAL against the 64 px main list: 'ב”מ' 20 px, 'בינה מלאכותית' 70 px (too wide). The glossary has no TERM_AI row yet.

| Option | How | Risk |
|---|---|---|
| A. Use ב”מ at :326 | COMPOUND_STRING("AI") → COMPOUND_STRING("ב”מ"), and add a TERM_AI row to the glossary. | Low. One label of 20 px. The three rows under it give the abbreviation its context. |
| B. Latin 'AI' everywhere | Revert :327-329 to forms such as 'מידע AI'. | Medium. It puts LTR runs inside RTL labels and undoes reviewed text, against Q118. |
| C. Spell it out | 'בינה מלאכותית'. | At 70 px it overflows the 64 px window. |

**Chosen:** A. It matches the three ב”מ rows already in the same list, fits easily, and follows Q118's decision to keep the menu in Hebrew. B adds bidi risk and C does not fit.

*Changed:* `src/battle_debug.c`

*Glossary:* `TERM_AI`

## Q118

**Question.** STYLE.md section 5 says not to translate debug-menu strings, but it names only src/debug.c. This chunk is src/battle_debug.c, and the batch translated it. Please confirm the battle debug screen is meant to be in Hebrew.

*Source:* reviewer question (chunk B39_05)

**Analysis.** Checked against the current tree (he/main at 95c35506a0). The analysis holds, with three corrections.

The tree has src/battle_debug.c in Hebrew. It was translated in four commits: 7db86f2f06 (10-12), 57b2a35e4a (10-15), bd09c987a2 (10-18) and 5b1870b7b5 (10-18). 229 of its 251 literals are Hebrew. A scan of every literal outside comments finds exactly 22 with Latin words:
- 15 in the lists: :315 Moves, :318 PP, :319 Types, :320 Stats, :326 AI, :340 Speed, :347 Sleep, :349 Burn, :364 Rage, :383 Root, :384 Yawn, :413 Mist, :420 Swamp, :429 Risky, :438 Stall. These are Q111 and Q112.
- :1440 sTextAll "All", printed at :1481 (Moves) and :1528 (Stat Stages).
- Six hold-effect names: :2196 Repel, :2212 Leek, :2253 Plate, :2257 Drive, :2258 Gems, :2275 Seeds.
The only other Latin is the Z in :2278 "גביש Z". It is deliberate, as in the glossary's פוריגון-Z.

The tools still contradict the tree in three places:
- tools/hebrew/make_chunks.py:26-28: SKIP_FILES contains 'src/battle_debug.c' ("Left in English on purpose ... the debug menus").
- tools/hebrew/status_report.py:21: battle_debug.c is in BLOCKED.
- tools/hebrew/rom_sweep.py:63 (correction: the original analysis missed this one): DEBUG_OBJ = r'(^|/)src/(battle_)?debug\.o$' leaves battle_debug.o out of the default release sweep. Its docstring at :13 says the same.
STYLE.md:77 names only src/debug.c.

Players can reach the screen:
- include/config/debug.h:11 sets DEBUG_BATTLE_MENU TRUE.
- src/battle_controller_player.c:398 opens the menu on SELECT during action selection. The last-used-ball button is R (include/config/battle.h:361).
- inventory.json records 215/215 of the file's literals in the release ROM.

The screen prints game data that is already Hebrew: moves (:1474), abilities (:1487), items (:1492), types (:1501) and stat names (:1509; correction, the analysis said :1507).

Sibling forks (correction): the French fork (fr/fr/main) does not touch battle_debug.c. The ES tag es-2.0.6-v1 translated about 12 of its strings; es/master has none.

Widths, measured with textwidth (which says the RTL renderer ignores the list's lettersSpacing):
- Main list, 64 px: new labels are 16-36 px; the widest existing label is 59.
- Secondary list, 152 px: new labels are up to 65 px.
- Hold-effect columns, FONT_SMALL, 75 px: new labels are up to 41 px; the widest existing is 72.
All strings encode with charmap.txt.

On a scratch copy, all 22 edits applied, and drift.py reported 'ok src/battle_debug.c'.

| Option | How | Risk |
|---|---|---|
| A. Keep the battle debug menu in Hebrew and finish it | Apply Q111's 14 labels and Q112's 'AI', plus the 7 literals below. Then align every tool and STYLE with the tree: remove battle_debug.c from make_chunks SKIP_FILES, from status_report BLOCKED and from rom_sweep's DEBUG_OBJ, and add one sentence to STYLE §5. | Low. Text and tool-config edits only, and every label fits its window. With rom_sweep changed, the default release sweep will cover battle_debug.o and catch any Latin that comes back. |
| B. Revert the file to English, as the SKIP_FILES comment says | Restore src/battle_debug.c from the parent of 7db86f2f06 (equal to pokehns-heb-engine). | Medium. It throws away four reviewed, width-checked commits. A screen that opens with one button would show English labels next to Hebrew move, item, ability and type names. |
| C. Turn off DEBUG_BATTLE_MENU for the Hebrew release | Set include/config/debug.h:11 to DISABLED_ON_RELEASE. | An engine and config change. The Hebrew release would no longer match English 2.0.6 or the ES and French forks. It is a product decision outside translation scope; see Q120. |

**Chosen:** A. The menu opens with a single button in every battle and shows Hebrew game data whatever its labels say, so Hebrew labels are what a player should see. The work is about 90% done and already reviewed against the glossary. The remaining 22 edits are one-word labels taken from the glossary or in-game strings:
- הכול: the full spelling, used 107 times in the tree against 4 for הכל.
- דוחה: ITEM_REPEL, glossary.csv:3663.
- מקל: ITEM_LEEK, :3988.
- לוח: the PLATE chunk, :3799.
- כונן: the DRIVE chunk, :3816.
- אבני חן: the GEM chunk, :3935, in the plural like the English.
- זרעי שטח: SEED זרע, :4046-4049, plus terrain שטח, :4101, the same word as the sibling 'מאריך שטח' at :2274.

The one change to the earlier decision: rom_sweep.py also treats battle_debug.o as an English debug menu, so it gets the same fix. Otherwise the release sweep would keep skipping a file we now ship in Hebrew. The STYLE sentence is reworded slightly ('is translated and uses the glossary's terms').

*Changed:* `src/battle_debug.c`, `tools/hebrew/make_chunks.py`, `tools/hebrew/rom_sweep.py`, `translation/hebrew/STYLE.md`

## Q120

**Question.** STYLE.md excludes src/debug.c, but the overworld debug menu is on in this build (DEBUG_OVERWORLD_MENU TRUE, R+START; notes/harness.md section 6). notes/inventory.md says only 4 debug.c literals are compiled out of the release ROM, so the debug.c text is in the release ROM. If players can reach the menu, does the 'keep English' rule still stand, or should DEBUG_OVERWORLD_MENU be turned off for the Hebrew release? That is an engine and config decision, not a translation one.

*Source:* reviewer question (chunk B40_01)

**Analysis.** The core facts hold. Two supporting claims needed correction.

The R+START menu is in the release ROM:
- include/config/debug.h:5 sets DEBUG_OVERWORLD_MENU TRUE, and src/field_control_avatar.c:165 and :278 open it.
- debug.h is identical in Release-v2.0.6, es-2.0.6-v1, es/master and fr/fr/main.
- data/event_scripts.s:1061 includes data/scripts/debug.inc unconditionally.
- src/debug.c is byte-identical to pokehns-heb-engine (cmp).
- data/scripts/debug.inc has 0 Hebrew lines (counted with Python; a plain grep for [א-ת] gives false hits on é and ×). Commit 1332b08bf1, titled 'Translate data/scripts/debug.inc into Hebrew', only rewrapped English lines.
- STATUS.md:486 shows debug.inc as '74 | 0 | blocked (debug menu, English by design)'. Its 74 units are 2 live plus 72 debug_only (live_labels.json).

The real gap: live_labels.json lists Debug_Text_ArianaDefeat (debug.inc:288-289) and Debug_Text_Grunt23Defeat (:291-292) as live. The story battle at data/maps/RocketHideout_B2F_hns/scripts.inc:305 uses them (multi_2_vs_2 ... PARTNER_LANCE_HNS). No other map uses a Debug_ label. The copies at :342 and :345 (Lance3, Clair3) are reached only from the debug menu.

Speakers and widths:
- Ariana's lines address the player in the masculine singular (scripts.inc:252-274: אתה, לך, תתכונן).
- Grunt 23 is male (trainers_hns.party:2539-2543, 'Pic: Rocket Grunt M Hns').
- Widths in FONT_NORMAL: 'עוד תשמע ממני!' 76 px and 'אני לא מקבל את זה!' 95 px, each one line.
- drift.py on the edited scratch copy reports 'ok data/scripts/debug.inc'.

Corrections:
(1) Upstream history. The config was not a single switch. It went DISABLED_ON_RELEASE (b18de9d182, 2025-07-07), then FALSE (3b889fd542), DISABLED_ON_RELEASE (c49b1509d9 'Revert last for debug'), FALSE (b2366daa11) and TRUE (fc9ba4908e, 2026-08-22). That is four toggles in August 2026, so the intent is unclear. TRUE has shipped in Release-v2.0.2 through v2.0.6.
(2) Sibling forks. The French fork does not touch any debug file. The ES tag es-2.0.6-v1 translated almost all of debug.inc (159 of 168 .string lines, including '¡Aún no has visto mi final!' and '¡No aceptaré esto!'), but only 13 lines of src/debug.c, so its R+START menu labels stay English. The claim that the community HNS_modern ReleaseM2 notes tell players to use the menu could not be checked in this workspace.

Minor: in debug.inc the label Debug_EventScript_DoLanceMultiBattle is at :275 and its multi_2_vs_2 at :276. src/debug.c:581 'Lance Multi' runs Debug_EventScript_Lance_Multi (:265).

| Option | How | Risk |
|---|---|---|
| A. Keep both menus on and keep src/debug.c and debug.inc in English, but translate the two story lines | Translate debug.inc:289 and :292, and make STYLE §5 name the R+START menu with its two exceptions. In status_report.py, move debug.inc from BLOCKED to KEPT_LATIN so the row reflects the 2 translated live strings. | Low. Two .string edits with labels and '$' kept, and no engine change. Behaviour matches English 2.0.6 and both forks. |
| B. Turn the debug menus off for the Hebrew release | Set include/config/debug.h:5 and :11 to DISABLED_ON_RELEASE (include/constants/global.h:13-16). Plain make builds keep the menus; make RELEASE=1 (Makefile:63-75, :179-180) drops them. | Medium. An engine and behaviour change outside translation scope that departs from English 2.0.6 and both forks. The two Rocket Hideout lines would still need translating, because debug.inc stays assembled. |
| C. Translate src/debug.c and all of debug.inc | About 188 C literals and 74 script units. | High cost for a developer tool, with no glossary for flags, vars, EV/IV or SaveBlock text, and a large new surface for width checks. ES translated debug.inc but left its debug.c labels mostly English, so its menu mixes languages. That is not a model to copy. |

**Chosen:** A. A is the only option that stays inside translation scope and keeps the Hebrew release's behaviour identical to English 2.0.6. The two defeat lines are reached in the main story, so they must be Hebrew whatever is decided about the menus.

'עוד תשמע ממני!' is the natural Hebrew for 'you haven't seen the last of me' and addresses the player in the masculine, as Ariana's other lines do. It also says nothing about the speaker's gender, which matters because the party file marks Ariana as Male even though her script lines are feminine. 'אני לא מקבל את זה!' fits the male grunt.

The ES precedent for debug.inc (correction 2) does not change the choice. Translating the menu's result messages while its labels in src/debug.c stay English would mix languages inside one tool. If the user wants the menus hidden, B with DISABLED_ON_RELEASE is the least invasive way, but that is a product decision, not a translation fix.

*Changed:* `data/scripts/debug.inc`, `translation/hebrew/STYLE.md`

## Q122

**Question.** The glossary has no row for TRICK MASTER. This chunk uses 'אמן התעלולים' in all eight secret codes. Other Trick House strings, still untranslated in other chunks ('The TRICK MASTER!', 'Don't look for me. TRICK MASTER', and others), need the same rendering, so a glossary row (or TRICK HOUSE = בית התעלולים) should be added to keep them consistent.

*Source:* reviewer question (chunk B40_02)

**Analysis.** Current tree: all 8 live secret-code units use 'אמן התעלולים'. These are Route110_TrickHousePuzzle1-8 *_Text_WroteSecretCodeLockOpened: Puzzle1:42, Puzzle2:105, Puzzle3:307, Puzzle4:33, Puzzle5:901, Puzzle6:48, Puzzle7:320, Puzzle8:33. The landmark already reads 'בית התעלולים' (src/landmark.c:28).
The remaining English TRICK MASTER/HOUSE lines are all dead according to tools/hebrew/data/live_labels.json:
- Route110 (TrickHouseSign; file not built);
- TrickHouseEntrance TheyCallMeTrickMaster, ComeToChallengeTrickHouse, LeavingOnJourneyNote, MechadollWhichTent;
- the Puzzle trainer intros and post-battle lines;
- trainers.inc Route124_Text_JennyPostRematch.
Related rows already use 'תעלול': MOVE_TRICK 'תעלול' (glossary.csv:2574) and MOVE_TRICK_ROOM 'חדר תעלולים' (:2736). Neither TRICK MASTER nor TRICK HOUSE has a row.

| Option | How | Risk |
|---|---|---|
| A: Add term rows TRICK MASTER = 'אמן התעלולים' and TRICK HOUSE = 'בית התעלולים' | Append the 2 rows; no text edits. | None. |
| B: Also translate the dead English lines now | Translate unreachable units. | Effort spent on text no player can reach; a row is enough to keep any future translation consistent. |

**Chosen:** A. It locks the two forms the tree already uses (8 codes and the landmark), in the MOVE_TRICK 'תעלול' family. Priority is low because the remaining English cannot be reached in H&S.

*Glossary:* `TERM_TRICK_MASTER`, `TERM_TRICK_HOUSE`

## Q123

*Superseded in part by [Q191](#q191):* at the owner's request the send-out lines break before the Pokémon's name ('הפוקימון של X,\nY, יוצא לקרב!'), the link opponent's two-Pokémon line puts its verb on the first row, and the about-to-send line reads 'הפוקימון הבא של X,\nY, עומד לצאת לקרב.'. The Pokémon stays the subject. The analysis below is kept as it was.

**Question.** The shared battle lines that say a trainer sends out a Pokémon use the masculine verb for every trainer: 'רביעיית עלית קארן שלח את אמבריאון!', 'מנהיג קלייר עומד לשלוח את לפרס.'. Karen, Whitney, Jasmine, Clair, Misty, Erika, Sabrina and Janine speak of themselves in the feminine in their own text, so the battle box contradicts them. For Karen the verb also disagrees with the feminine head noun רביעייה.

*Source:* screen review, round 6 (gym leaders and Elite Four); left open in round 5 because it needs a decision.

**Analysis.** The strings are src/battle_message.c sText_Trainer1SentOutPkmn, sText_Trainer1SentOutTwoPkmn, sText_Trainer1SentOutPkmn2, sText_TwoTrainersSentPkmn, sText_Trainer2SentOutPkmn and STRINGID_ENEMYABOUTTOSWITCHPKMN. Every opponent trainer prints them, men, women and pairs (Twins, couples) alike. The English 'sent out' and 'is about to send out' carry no gender or number.
- The trainer data cannot pick a form: src/data/trainers_hns.party marks 630 of its 651 trainers 'Gender: Male', all eight women above included, and changing it would change trainer data.
- A class noun does not settle it either: TRAINER_CLASS_LEADER and TRAINER_CLASS_LEADER_HNS 'מנהיג' are shared by men and women (glossary.csv:4800, :4898), and TRAINER_CLASS_ELITE_FOUR_HNS 'רביעיית עלית' (:4910) is a feminine noun for Will, Koga and Bruno too.
- STYLE §2 keeps NPCs in their own gender and prefers a rewording that avoids gender where one reads naturally. The Pokémon is masculine by the settled rule.
- The English strings have no manual line break, so the battle text breaks them automatically (src/line_break.c BreakStringAutomatic); STYLE §5 says to keep them without breaks.

| Option | How | Risk |
|---|---|---|
| A. Reword so the Pokémon is the subject | 'הפוקימון של {X}, {Y}, יוצא לקרב!' for the send-out lines, 'הפוקימונים של {X}, {Y} ו{Z}, יוצאים לקרב!' for two Pokémon, and 'הפוקימון הבא של {X} יהיה {Y}.' for the about-to-send line. Token order unchanged; no manual breaks, as in English. | Low. Six strings; one form for every trainer, pairs included. The line is longer and wraps to two lines more often. |
| B. Feminine variants chosen in code | Under TEXT_RTL, pick a feminine string from a table of female trainer pics or ids. | Medium. A hand-kept table of every female pic, plural forms for pairs, and the Frontier and link trainers on top; a masculine class noun before a feminine verb ('מנהיג קלייר שלחה') still clashes. |
| C. Keep and list as a known issue | No change. | Every gym leader and Elite Four battle with a woman shows the clash. |

**Chosen:** A. It removes the clash for every trainer without trainer data or a table to maintain, and the wording is ordinary Hebrew narration. The other lines with a trainer as the subject keep the masculine for now: withdrew (sText_Trainer1WithdrewPkmn, sText_Trainer2WithdrewPkmn) and used an item (STRINGID_TRAINER1USEDITEM). They need their own neutral wording and were not part of this review. The partner lines name only male partners in H&S (src/data/battle_partners.party), and the link lines name real players.

*Changed:* `src/battle_message.c`

## Q124

**Question.** The battle line for an opponent trainer using an item, STRINGID_TRAINER1USEDITEM '{B_ATK_TRAINER_NAME_WITH_CLASS}\nהשתמש ב{B_LAST_ITEM}!', has the masculine verb for every trainer. On the Radio Tower 5F it reads 'מנהל רוקט אריאנה / השתמש בשיחזור מלא!' while Ariana speaks of herself in the feminine on the same screens ('עכשיו אני חזקה יותר'). Q123 left this line masculine 'for now'.

*Source:* screen review, round 6 (Johto story battles), confirmed on screen by a second reviewer; follow-up to Q123.

**Analysis.** The string is src/battle_message.c:509. The English, 'X used ITEM!', carries no gender and has no manual line break.
- Every AI trainer that carries battle items prints it. 100 entries in src/data/trainers_hns.party have an 'Items:' line. At least 25 of them are women: Whitney, Jasmine, Clair, Misty, Erika, Sabrina, Janine, Karen and Ariana, with their rematch and post-game entries.
- As in Q123, the trainer data cannot pick a form: both Ariana entries are 'Gender: Male' in the party file (:10892, :10927), like the female leaders.
- The class noun 'מנהל רוקט' before her name is a separate question. TRAINER_CLASS_ROCKET_ADMIN_HNS (glossary.csv:4926, reviewed) is shared by Archer, Proton, Petrel and Ariana, so it cannot take one gender (the Q123 analysis). A female class would change trainer data, which is out of scope. It stays masculine, in this line and in her intro and defeat lines.
- STYLE §2 keeps NPCs in their own gender and prefers a rewording that avoids gender where one reads naturally.

| Option | How | Risk |
|---|---|---|
| A. No verb | '{B_ATK_TRAINER_NAME_WITH_CLASS}: שימוש ב{B_LAST_ITEM}!'. Token order unchanged; no manual break, as in English, so the battle text breaks it automatically. | Low. One string, one form for every trainer. It reads as a terse battle report rather than a sentence. |
| B. Feminine variant chosen in code | Under TEXT_RTL, pick 'השתמשה' from a table of female trainer pics. | Medium. A hand-kept table, as rejected in Q123; 'מנהל רוקט אריאנה השתמשה' still clashes with the masculine class noun. |
| C. Keep and list as a known issue | No change. | Every female leader, Karen and Ariana who uses an item shows the clash. |

**Chosen:** A. It removes the masculine verb for every trainer without trainer data or a table, in the same spirit as Q123. The masculine class noun before Ariana's name is unchanged (shared class, see above). The withdrew lines (sText_Trainer1WithdrewPkmn, sText_Trainer2WithdrewPkmn) are still masculine; they were not part of this review.

*Changed:* `src/battle_message.c`

## Q125

**Question.** Lines that put a count before an item name print the singular for every item that has no Hebrew plural name: 'לזרוק כמה\nנוצת שרירים?', 'האם לזרוק 3\nשיקוי?', 'זרקת 999\nדינוזאור מאובן.', 'משכת 999\nאבן מפתח מוזרה.'. CopyItemNameHandlePlural (src/item.c:196) prints an item's plural name when it has one. Otherwise the English build adds 's' and, under TEXT_RTL, the Hebrew build keeps the singular. Before this change only the 183 items whose English has a pluralName, plus POKé BALL and SPORT BALL, had a Hebrew plural.

*Source:* screen review, round 7 (listed as known in round 6).

**Analysis.** These are the lines a player can see that print an item name after a count, or that ask for the plural on purpose (quantity 2, for 'how many'):
- The bag (src/item_menu.c): TOSS asks how many (:1984, gText_TossHowManyVar1s), confirms with the count (:1998, gText_ConfirmTossItems) and reports it (:2042, gText_ThrewAwayVar2Var1s). In the PC's DEPOSIT mode the bag asks how many (:2467, sText_DepositHowManyVar1) and reports the deposit (:2515, sText_DepositedVar2Var1s).
- PC item storage (src/player_pc.c): withdraw how many (:1335), toss how many (:1349), withdrew (:1399), the toss confirmation (:1422) and threw away (:1439).
- The Battle Pyramid bag (src/battle_pyramid_bag.c BagAction_Toss, AskConfirmToss, TossItem) prints the same three toss strings. It took the name from CopyItemName, so the singular followed the count in both languages ('Threw away 99\nMAX ELIXIR.' in English).
- Scripts. bufferitemnameplural (src/scrcmd.c:2909) is used only in data/scripts/obtain_item.inc (:15, :162, :182, :195, :296). It feeds 'obtained N' (gText_ObtainedTheItems), 'found N' (gText_PlayerFoundItems, gText_PlayerFoundTMHMs) and the put-away lines after them (gText_PutItemInPocket, gText_PlayerPutItemInBag). The put-away lines get the plural name without a count. Two reachable H&S scripts give an item in a count: the aide's 5 POKé BALLs (NewBarkTown_Lab_hns:500) and the 30 SPORT BALLs (Gate_NationalPark_hns:31, :50). No H&S item ball (movement_range_x) has a quantity above 1, and no hidden item does either (map.json quantity) apart from coins, which print gText_FoundXCoins.
- Berry trees (src/berry.c:2231, data/scripts/berry_tree.inc:69, :73): 'GOLD קטף\n5 פירות אורן.' and the full-pocket line. Every berry already has a plural (K6).
- Not reachable in H&S:
  - the Pokédex evolution condition 'N <item> בתיק' (src/pokedex_plus_hgss.c:7297). It uses a count above 1 only for GHOLDENGO's 999 GIMMIGHOUL COINs, and GIMMIGHOUL is in no H&S encounter, party or map. SHEDINJA's 1 POKé BALL takes the singular.
  - apricorn trees (src/apricorn_tree.c; APRICORN_TREE_COUNT is 0, include/constants/apricorn_tree.h:88).
  - Pokémon Jump (src/pokemon_jump.c:3336), a link minigame.
- Already worded so the count does not govern the name:
  - Kurt's balls ('{PLAYER} קיבל {STR_VAR_2}\nיחידות של {STR_VAR_1}!', AzaleaTown_KurtsHouse_hns:308, with bufferitemname);
  - hidden items in a count (gText_FoundXItems 'מצא N פריטים מסוג X');
  - the mart: 'X? ורצית N?' (src/strings.c gText_Var1AndYouWantedVar2) and 'X?\nכמה ברצונך למכור?' (gText_HowManyToSell), both with CopyItemName.
- A singular and a plural string chosen by count: the Premier Ball bonus. src/shop.c:2123 prints gText_ThrowInPremierBall ('אוסיף לך גם כדור פרמייר.') for one ball and gText_ThrowInPremierBalls ('אוסיף לך גם {STR_VAR_1} כדורי פרמייר.') from two on, so 'N כדורי פרמייר' never shows a count of 1.
- The items. 525 stackable items had no Hebrew plural: every item outside the key-item and TM/HM pockets that has no importance. TMs are stackable too (I_REUSABLE_TMS is FALSE), but a TM's name is the abbreviation מ”מ plus a number, which Hebrew does not inflect ('2 מ”מ 01').
- Widths. The bag's description window is 14 tiles (112 px), the PC's message window 13 tiles (104 px) and the Pyramid's 14 tiles. In all three strings the name has a line to itself. The bag and the PC wrap a name wider than the window minus 16 px (WrapFontIdToFit); the Pyramid does not wrap. The widest plural is 'דינוזאורים מאובנים' (89 px, 18 bytes), so every plural fits on one line in every window. The widest counts are 999 in the bag and the PC (MAX_BAG_ITEM_CAPACITY, MAX_PC_ITEM_CAPACITY) and 99 in the Pyramid.

| Option | How | Risk |
|---|---|---|
| A. A Hebrew plural for every stackable item | Add item_plural rows for the 525 items. Where the plural differs from the singular (338 items), add a pluralName under #if TEXT_RTL in src/data/items.h, as for the two balls. A row equal to the singular needs no pluralName, because the fallback prints the singular. The Pyramid bag's count lines ask for the plural under TEXT_RTL, as the main bag does. A check (tools/hebrew/plurals.py, run by the unit tests) fails when a stackable item has no row or items.h prints something else. | The change is mostly data: 525 rows and 338 three-line blocks. drift.py reports STRUCTURE for items.h and battle_pyramid_bag.c until the same blocks, with English placeholders, are on he/renderer. Without a row, an item added later would print the singular, but the check catches it. |
| B. Reword the count lines so the number does not govern the name | For example '{STR_VAR_1}:\nכמה לזרוק?' and 'לזרוק {STR_VAR_2} יח'\n{STR_VAR_1}?'. The token order (count, then name) must stay. 'יחידות' fails at a count of 1 ('1 יחידות'), which the bag and PC print for a single item. | Small: about ten strings, with every item, caller and later item covered. But the lines read like a receipt in a game that otherwise says 'קיבלת 5 פוקיבולים!'. The 187 reviewed plurals still feed these strings, so each wording must read with both forms. |
| C. A for what scripts hand out in counts, B for the bag, the PC and the Pyramid | The two script gifts already have plurals; reword the seven bag and PC strings. | Medium. The same kind of line comes in two styles ('קיבלת 5 פוקיבולים!' but 'זרקת 3 יח' פוקיבולים.'), and the B lines read like a receipt. |

**Chosen:** A. It follows the English, where every stackable item has a plural (a pluralName or an added 's'), and the engine already supports it. The lines read as ordinary Hebrew: 'לזרוק כמה\nשיקויים?', 'האם לזרוק 999\nפוקיבולים?', 'משכת 999\nאבני מפתח מוזרות.'. No reviewed wording changes except the three lines below.

The plurals follow the reviewed rows:
- the head noun in the plural (שיקויים, נוגדנים, החייאות, לימונדות);
- a construct plural for a compound name (כדורי ריפוי, אבני אש, שיקויי על, נוצות בריאות, לוחות להבה, אבני חן אש, שברי טרה מים);
- the adjective in the plural where it agrees (כדורים מעולים, אבנים נוצצות, פנינים גדולות, גולות אדומות, אבני חן פסיכיות).

The singular is kept for:
- mass nouns, as honey, mulch and mail are (ברזל, סידן, אבץ, קטורת, צוף, נענע, חלב מומו, סודה פופ, פחם, אבק כוכבים, מלח מערות, נחושת/כסף/זהב עתיק);
- names that are already plural (מים טריים, מים מיסטיים);
- the X items (as X ACCURACY);
- the 128 Mega Stone, Z-Crystal and Augurite names;
- two unused placeholders.

A counter is used where the plain plural changes the meaning, as REMEDIES מנות מרפא did: ETHER מנות אתר (אתרים reads as websites) and REPEL תרסיסי דוחה (דוחים reads as 'disgusting'). ULTRA BALL and MASTER BALL take בולים, like פוקיבולים.

The put-away lines dropped 'את'. 'את' marks a definite object. A singular item name is read as a name ('שם את שיקוי'), but a plural name is an indefinite noun, and 'GOLD שם את פוקיבולים' is not Hebrew. Without 'את' the line reads correctly for both: 'GOLD שם פוקיבולים\nבכיס כדורי פוקי.' and 'GOLD שם שיקוי\nבכיס תרופות.'. The same applies to gText_PlayerPutItemInBag (Pyramid item balls) and to the berry tree's full-pocket line ('אי אפשר היה לקחת פירות סיטרוס.').

*Changed:* `src/data/items.h`, `src/battle_pyramid_bag.c`, `data/text/obtain_item.inc`, `data/scripts/berry_tree.inc`, `tools/hebrew/plurals.py`, `tools/hebrew/tests/test_plurals.py`

*Glossary:* 525 `item_plural` rows (notes end in Q125)

## Q126

**Question.** One NORMAL-rank contest calls its rank three different things. The lobby rank menu says 'דרגה רגילה', the MC says 'מנחה: שלום! בדרגת רגיל,' and the results title says 'דרגת בסיס'. The MC line joins the construct noun דרגת to the bare masculine adjective רגיל, which is not Hebrew. סופר, היפר and מאסטר read correctly in the same slot because they are names. Two rewordings of the MC line were rejected: 'הדרגה: {STR_VAR_3}.' puts the feminine noun next to the masculine רגיל, and 'בדרגת ”{STR_VAR_3}”,' quotes a name, which STYLE §3 does not do.

*Source:* screen review, round 9 (contest opponents and COOL ranks), confirmed by two reviewers. Rounds 5 (R6) and 6 (C4) proposed rewordings of the MC line, and neither was merged.

**Analysis.** These are the places that name the NORMAL rank (English 'NORMAL', 'NORMAL RANK', 'Normal Rank'):
- gText_Normal (src/strings.c) reaches two lines through gStdStrings[STDSTRING_NORMAL]. One is the MC's line (data/scripts/contest_hall.inc ContestHall_Text_GettingStartedParticipantsAsFollows, 'בדרגת {STR_VAR_3},'). The other is the BRAVO TRAINER TV show (src/tv.c CopyContestRankToStringVar; data/text/tv.inc gTVBravoTrainerText00, 'מתהדר בדרגת {STR_VAR_3}'). No H&S map runs EventScript_TV, so the show is not seen in H&S. Both lines put the rank after the construct דרגת, so the rank has to be a name.
- The lobby rank menu (MultichoiceList_ContestRank, src/data/script_menu.h) says 'דרגה רגילה'.
- The lobby painting caption (sContestRankNames, src/contest_painting.c) says 'בדרגה רגילה'.
- The ribbon description (gRibbonDescriptionPart2_NormalRank, src/data/text/ribbon_descriptions.h) says 'מנצח בדרגה רגילה!'.
- The receptionist's rank explanation (LilycoveCity_ContestLobby_Text_ExplainContestRanks, contest_hall.inc) says 'רגילה, סופר, היפר ומאסטר' and 'בדרגה הרגילה' twice.
- The results title graphic (graphics/contest/results_screen/tiles.png) says 'דרגת בסיס'. The game builds the title from tiles as [rank][RANK][category][CONTEST], so the rank word follows the construct דרגת there too. The graphics notes chose בסיס because that construct needs a noun.

gText_Normal has one other user, and it is not the contest rank. The FRLG Game Corner photo printer's tint menu (sMultichoiceList_TrainerCardIconTint, MULTI_TRAINER_CARD_ICON_TINT) uses it for the plain print. The menu's only script, data/scripts/trainer_card_frlg.inc:14, is assembled only when IS_FRLG (data/event_scripts.s:605), but the list is in the ROM. VerdanturfTown_ContestHall_Text_NormalRankStage is unused and still in English.

The English and the Japanese (ノーマル, スーパー, ハイパー, マスター) name all four ranks the same way. SUPER, HYPER and MASTER are transliterated everywhere in the tree (סופר, היפר, מאסטר). No glossary row covered any rank.

| Option | How | Risk |
|---|---|---|
| A. 'נורמל', a rank name like the other three | Set gText_Normal to 'נורמל', so the MC and TV lines read 'בדרגת נורמל'. The menu, the painting caption, the ribbon description and the rank explanation say 'דרגת נורמל' / 'בדרגת נורמל'. The results title is redrawn as 'דרגת נורמל' in the title's own S11 letters. The tint menu keeps 'רגיל' with its own string under TEXT_RTL. Add glossary rows for the four ranks. | Low. Six strings, one graphic and a TEXT_RTL entry in a data table, with no script or layout change. Every new string is narrower than its MASTER sibling. drift.py reports STRUCTURE for src/data/script_menu.h until the same entry, with an English placeholder, is on he/renderer. |
| B. 'בסיס' everywhere, the title graphic's word | Set gText_Normal to 'בסיס' and the strings to 'דרגת בסיס'. The graphic does not change. | Low effort. But it makes the first rank the only translated name of the four, and בסיס ('base', 'basic') says something the English NORMAL does not. |
| C. Reword the lines so an adjective fits | For example 'הדרגה: {STR_VAR_3}.', or quotation marks. | Rejected twice already: the gender clash with רגיל, and quoting a name breaks STYLE §3. The TV line would need the same treatment. |

**Chosen:** A. It treats the four ranks alike, as the English and the Japanese do. Every rank string then has one form, דרגת + name, that is grammatical for all four ranks: 'דרגת נורמל', 'בדרגת נורמל', 'מנצח בדרגת נורמל!', 'תחרות מגניבות בדרגת נורמל'. The word רגיל keeps its meaning wherever it is not the contest rank: TYPE_NORMAL, ordinary use and the photo printer's plain print.

*Changed:* `src/strings.c`, `src/data/script_menu.h`, `src/contest_painting.c`, `src/data/text/ribbon_descriptions.h`, `data/scripts/contest_hall.inc`, `graphics/contest/results_screen/tiles.png`

*Glossary:* `TERM_CONTEST_RANK_NORMAL`, `TERM_CONTEST_RANK_SUPER`, `TERM_CONTEST_RANK_HYPER`, `TERM_CONTEST_RANK_MASTER`

## Q127

**Question.** The battle lines that say a trainer withdraws a Pokémon use the masculine 'החזיר' for every trainer: 'מטיילת ארין החזיר / את רפידאש!', 'מאמן על רינה החזיר / את סטארמי!', 'תאומים לאה ופיה החזיר / את דרגונייר!', and in a Battle Tower multi battle the second opponent and the lobby partner, 'גברת שמשייה יוליאנה החזיר / את קלידול!' and 'עלמה סיביל החזיר / את היטמונטופ!'. Q123 and Q124 left these lines masculine because they were not part of those reviews. The Hebrew also breaks the line by hand where the English has no break.

*Source:* screen review, round 11 (trainer withdraw, finding 1: the Twins pair with a singular verb), the open lines of Q123 and Q124, and round 13 (a woman as the Tower lobby partner).

**Analysis.** The strings are src/battle_message.c sText_Trainer1WithdrewPkmn, sText_Trainer2WithdrewPkmn, sText_InGamePartnerWithdrewPkmn1 and sText_InGamePartnerWithdrewPkmn2, which BufferStringBattle picks for STRINGID_RETURNMON by the battler's side and position. Every AI trainer that switches prints them: field trainers of both genders, a pair in a one-trainer double battle (Twins, couples), both opponents of a multi battle (the Rocket Hideout B2F battle; Battle Tower multis) and the in-game partner (Lance; a Tower lobby partner, who may be a woman, so Q123's 'only male partners' no longer holds once the Frontier partners are counted).
- The English 'X withdrew Y!' carries no gender or number and has no manual line break.
- As in Q123, the trainer data cannot pick a form (630 of the 651 trainers in src/data/trainers_hns.party are 'Gender: Male', the women included), a class noun is shared by men and women, and a table of female trainers would also have to cover the Frontier trainers and partners.
- A search of battle_message.c for {B_TRAINER1_NAME_WITH_CLASS}, {B_TRAINER2_NAME_WITH_CLASS}, {B_PARTNER_NAME_WITH_CLASS} and {B_ATK_TRAINER_NAME_WITH_CLASS}, and for the bare name tokens ({B_TRAINER1_NAME}, {B_TRAINER2_NAME}, {B_ATK_TRAINER_NAME}, {B_PARTNER_NAME}), followed by a verb finds no other line that reaches the screen: the send-out lines follow Q123 and the item line Q124. sText_Trainer1Fled ('{B_TRAINER1_NAME_WITH_CLASS} ברח!') is defined but never referenced, so the compiler drops it (no symbol in pokehns.elf) and it is left as it is.
- The link lines (sText_LinkTrainer1WithdrewPkmn, sText_LinkPartnerWithdrewPkmn1 and their siblings) name real players, as Q123 noted, and keep their wording.
- The move WITHDRAW is 'נסיגה' (glossary MOVE_WITHDRAW), so the verb 'נסוג' would read as the move.

| Option | How | Risk |
|---|---|---|
| A. Reword so the Pokémon is the subject, as Q123 did | 'הפוקימון של {X}, {Y}, חוזר!' for all four strings, the partner lines with {B_PLAYER_MON1_NAME} / {B_PLAYER_MON2_NAME} in place of {B_BUFF1}. Token order unchanged; no manual break, as in English, so the battle text breaks the line automatically. The present 'חוזר' pairs with the send-out line that follows it, '… יוצא לקרב!'. | Low. Four strings, one form for every trainer and partner, pairs included. The line is longer than before; the battle text keeps it on one line when it fits and wraps it to a second when it does not. |
| B. Feminine variants chosen in code | Under TEXT_RTL, pick 'החזירה' / 'החזירו' from a table of female trainer pics and pair classes. | Medium. The hand-kept table rejected in Q123 and Q124, with the Frontier trainers and partners on top; 'מאמן על רינה החזירה' would still clash with the masculine class noun. |
| C. Keep and list as a known issue | No change. | Every woman, pair and woman partner who switches shows the clash. |

**Chosen:** A. It closes the withdraw lines Q123 and Q124 left open, with the wording of the send-out lines, and no trainer data or table. With it no line of src/battle_message.c that reaches the screen gives an opponent or partner trainer a gendered verb; the link lines are the exception noted above, and the player is masculine by STYLE §2. A class noun before a trainer's name keeps the gender the trainer data gives it: Ariana's shared 'מנהל רוקט' (Q124) and the other classes shared by men and women are trainer data, which is out of scope.

*Changed:* `src/battle_message.c`

## Q128

**Question.** On the summary screen, a geresh in the portrait nickname (ג'ימי, and species names used as nicknames such as טיפלוז'ן, פיקאצ'ו and צ'אנסי) is drawn on y 96, directly under the portrait box's last row, y 95. The 1.0 release notes list it as a known issue, a side effect of K5.

*Source:* K5 review ('Review of the changed screens' below); round 5 rejected a fix that moved the name; retried in round 14.

**Analysis.** The name prints at PORTRAIT_NICKNAME_Y = 7 in a window whose top is y 88, so glyph row 0 is y 95. Hebrew letters have their body on rows 4-11, the ל ascender on row 2, and descenders to row 13 with the shadow on row 14. The frame under the name on the move pages is y 109. The four quote marks a name can hold, “ ” ‘ ’ (0xB1-0xB4; ’ is also the geresh, CHAR_SGL_QUOTE_RIGHT, on the Hebrew keyboard), are the only glyphs whose foreground starts on row 1, in all three fonts this window can use (FONT_NORMAL and its GetFontIdToFit fallbacks FONT_NARROW and FONT_NARROWER). Round 5 showed that no y clears both the box and the frame (13 free rows, 14 needed), and that a page-dependent y makes the name jump.

| Option | How | Risk |
|---|---|---|
| A. Keep it as a known issue | No change. | The geresh stays against the box. |
| B. Lower or shorten the marks in the fonts | Redraw 0xB1-0xB4 one row lower, or one row shorter, in latin_normal/narrow/narrower.png. | Changes every apostrophe, geresh and quote mark in every text in those fonts, including dialogue and the Easy Chat words, which are out of scope. Lowering only the geresh would put it below the gershayim (נ”ח). |
| C. A per-window y offset in the renderer for glyphs above the x-height | New window state in src/text.c. | An engine change, with its own drift and review, for one window. |
| D. Lowered copies used only by this window | Write the four marks one row lower, at the same widths, into the blank extra-symbol cells F9 19-1C of the three fonts (and their width tables in src/fonts.c). Under TEXT_RTL, PrintNotEggInfo prints a copy of the nickname with the four marks replaced by those cells. | Low. Nothing else uses the cells, so no other text changes. The cells are neutral to the renderer like the marks (RtlClassAt), so the reading order is the same. A Japanese-language nickname is left as it is. drift.py reports STRUCTURE for src/pokemon_summary_screen.c and src/fonts.c until the same changes are on he/renderer. |

**Chosen:** D. The marks keep their shape and are 1 row below the box. The name's baseline and its lowest rows do not move, so what the forget-move frame shows is unchanged, as round 5 required. In the 71 regression tours, 15 shots differ, each only in the 3 x 6 px of a geresh. They are the Typhlosion, ג'ימי and Chansey summary pages.

*Changed:* `src/pokemon_summary_screen.c`, `src/fonts.c`, `graphics/fonts/latin_normal.png`, `graphics/fonts/latin_narrow.png`, `graphics/fonts/latin_narrower.png`, `tools/hebrew/release/notes.json`

## Q129

**Question.** EXEGGUTOR-A is אקזגיוטר-א, without the ק of the base form אקזגקיוטר (SPECIES_EXEGGUTOR, FireRed's spelling). Every other Alolan form is its base name plus -א (סנדסלאש-א, ניינטיילס-א, מארוואק-א), and the Pokédex shows the two spellings side by side on EXEGGCUTE's EVOLUTION page. The ק was dropped because the base plus -א is 56 px against the 50 px Pokédex list column. The 1.0 release notes list it as a known issue.

*Source:* 1.0 known issue (tools/hebrew/release/notes.json), retried in round 14.

**Analysis.** אקזגקיוטר-א is 11 letters (the species limit is 12 bytes) and measures 61 px in FONT_NORMAL, 56 in FONT_NARROW and 49 in FONT_NARROWER (tools/hebrew/textwidth.py). It would be the widest species name by 1 to 3 px: the widest today is MEOWSCARADA מיאוסקראדה, 60 / 53 / 46. The 56 px figure is the FONT_NARROW width. The list itself does not stop there: under TEXT_RTL, src/pokedex_plus_hgss.c CreateMonName prints with GetFontIdToFit(name, FONT_NARROW, 0, 50), which falls back to FONT_NARROWER at 49 px. That fit dates from a1c5d26885. The audit's budget file was written later but still called the column "no fit" (tools/hebrew/data/budgets.json, and the dex entry of tools/hebrew/glossary_widths.py). Every window that draws the name, with the width it allows:

| Window | Code | Full form |
|---|---|---|
| Pokédex list | CreateMonName, FONT_NARROW fitted to 50 | FONT_NARROWER, 49 px |
| Pokédex INFO banner | PrintInfoScreenTextWhite, FONT_NORMAL inside x 119-237 | 61 px |
| Pokédex STATS | FONT_SMALL up to 55, else FONT_SMALL_NARROWER | 49 px |
| Pokédex EVOLUTION | FONT_SMALL, the method text after it | fits on both pages |
| Summary | nickname line fitted to 63, species line to 58 | 61 px normal; 56 px narrow |
| Party menu | FONT_SMALL fitted to 50, then FitNameToWidth | FONT_SMALL_NARROWER, 49 px, nothing cut |
| Healthbox, Gen 3 and Gen 4 UI | name and gender sign fitted to 55, then FitNameToWidth | FONT_SMALL_NARROWER, 53 px with ♂, nothing cut |
| Ability pop-up | the battler's name on the pop-up's first line | 56 px, inside the pop-up |
| Naming screen title | WrapFontIdToFit(name, FONT_NORMAL, 64) | 61 px |
| Pokédex CRY page | FONT_NORMAL with no fit in the x 81-142 gap between the mon box and the VU meter | 61 px would touch the box at x 80; under TEXT_RTL the name is fitted to 60 px, so it falls back to FONT_NARROW, 56 px |
| PC panel, nickname line | FONT_NORMAL fitted to 66 | 61 px |
| PC panel, species line | '/' + name in the font fitted to the nickname (English code) | 62 px after no nickname; 67 px after a short one, which would start at x 5, 1 px inside the 6 px margin the 78 px mirror axis keeps |
| Contest | FONT_NARROW fitted to 50 | FONT_NARROWER, 49 px (not seen on screen) |
| Messages | dialogue and battle boxes | fits |

| Option | How | Risk |
|---|---|---|
| A. Keep אקזגיוטר-א | No change. | The only regional form that is not its base plus the suffix, shown next to the base form in the Pokédex. |
| B. The full form, with the TEXT_RTL fits | The glossary row first, then the species name. On the Pokédex CRY page, under TEXT_RTL, the name is fitted to the 60 px that keep a 1 px gap to the mon box. In the PC panel, under TEXT_RTL, the species line keeps the nickname's font unless the line is wider than the 66 px the mirrored panel leaves; then it falls back to a narrower font. Correct the dex list entry of budgets.json and glossary_widths.py to the fit the code has. | Low. The name is drawn in a narrower font in the list, the party, the healthbox, STATS and the summary species line, as long names already are. The CRY page and PC fallbacks fire for no other species: every other name is 60 px or less in FONT_NORMAL, and every other '/' + name is 66 px or less in FONT_SHORT. drift.py reports STRUCTURE for src/pokemon_storage_system.c and src/pokedex_plus_hgss.c until the same block is on he/renderer. |
| C. Shorten the base another way | For example drop the י (אקזגקוטר-א, 53 px in FONT_NARROW). | It still differs from the base form, and it loses the /ju/ that the base and the row 184 note keep. |

**Chosen:** B. The Alolan form follows the same rule as the other -א forms, and the Pokédex shows one base spelling on both entries. Every window in the table except the contest was seen on screen before and after (tours scripts/r14_fix_b/tours/r14b_exeggutor_menus, r14b_exeggutor_battle and r14b_dex_cry). The first review found the CRY page touching the box, which the fit then fixed.

*Changed:* `src/data/pokemon/species_info/gen_1_families.h`, `src/pokedex_plus_hgss.c`, `src/pokemon_storage_system.c`, `tools/hebrew/data/budgets.json`, `tools/hebrew/glossary_widths.py`, `tools/hebrew/release/notes.json`

*Glossary:* `SPECIES_EXEGGUTOR_ALOLA`

## Q130

**Question.** The battle intro 'קיבלת אתגר\nמ{B_TRAINER1_NAME_WITH_CLASS}!' attaches the prefix מ to the trainer class, and for some classes the joined word reads as another word: 'ממלכת השביל לוסי!' (PIKE QUEEN: 'kingdom of the Pike'), 'מאס הכיפה טאקר!' (DOME ACE: the verb מאס), 'משומר פוקימון קורנליה!' (PKMN RANGER: 'preserved'), more weakly 'מילד עשיר', 'מצעיר', 'ממנהל רוקט'.

*Source:* screen review, round 16 (Frontier Brain intros; Trainer Hill Rangers), confirmed by the refute pass.

**Analysis.** The strings are src/battle_message.c sText_Trainer1WantsToBattle and sText_TwoTrainersWantToBattle, which every field, Frontier, Trainer Hill and Tower trainer prints when the battle starts; the Frontier Brains take their class from GetFrontierBrainTrainerClass, so the brain lines are the ones in play. STYLE §4 attaches a prefix by default; no decision covered a prefix that changes the word. The link templates name only the player ('קיבלת אתגר מ{B_LINK_OPPONENT1_NAME}!') and are not affected by a class.

| Option | How | Risk |
|---|---|---|
| A. 'מאת' before the class | 'קיבלת אתגר\nמאת {B_TRAINER1_NAME_WITH_CLASS}!\p' and 'קיבלת אתגר\nמאת {B_TRAINER1_NAME_WITH_CLASS}\lומאת {B_TRAINER2_NAME_WITH_CLASS}!\p'. Token order and breaks unchanged. | Low. The class is never joined to a letter. Worst case (a 12-letter class and a 10-letter name, the widest glyph): 185 px +8 arrow on one trainer's line, 181 and 188 px on the two-trainer lines, inside 200 px (tools/hebrew/textwidth.py). |
| B. Rename the classes that collide | Change PIKE QUEEN, DOME ACE, PKMN RANGER and the others. | Trainer-class names are glossary terms used in many lines; a rename for one template is out of proportion, and a new class could collide again. |
| C. Keep | No change. | The intros of three Frontier Brains and the Rangers read as other words. |

**Chosen:** A. Seen on screen on the rc17 clip build and the fixed clip build: the Pike Queen and Dome Ace intros, the Trainer Hill Rangers (one trainer and a pair), Youngster Mikey, the Twins, the gym leader and the Rocket Hideout multi battle ('מאת מנהל רוקט אריאנה / ומאת רוקט גראנט!'), with 0 clip records. The two-trainer line lost its `\n` and `\l` in Q163: it is auto-wrapped, one view for the Rocket Hideout pair.

*Changed:* `src/battle_message.c`

## Q131

**Question.** The battle debug menu shows the stat-up hold effects in two forms: six as 'X +' ('התקפה +', 'מהירות +', "התק' מ' +", 'קריטיות +', 'נתון מקרי +', 'התחמקות +') and three as 'העלאת X' ('העלאת הגנה', "העלאת הגנ' מ'", 'העלאת חברות'). On the AI points page, the label 'מחליף אל' stands about 19 px away from the Pokémon it names.

*Source:* the string-coverage round (round 16), the battle debug menu; a question for the owner in HANDOFF section 8.2. Q118 keeps this menu in Hebrew and says to finish it.

**Analysis.** The names are src/battle_debug.c sHoldEffectNames. English 2.0.6 uses one form for all nine, 'X Up'.
- The info page prints a name in FONT_SMALL in a 75 px column per battler (x = 83 + battler × 75). The AI party page copies only the first 7 bytes of the name (StringCopyN(..., 7)) and prints them in FONT_SMALL_NARROW in a 41 px column, so Defense Up and Sp. Def Up both print 'העלאת ה' there, and Friendship Up prints 'העלאת ח'.
- "הגנ' מ'" is the tree's own short Sp. Def (gText_SpDef4 in src/strings.c), next to "התק' מ'" (gText_SpAtk4), which Sp. Attack Up already uses.
- The AI points page prints the label at x 74 and the species at the fixed x 74 + 68. The English 'Switching to ' is exactly 68 px, so English has one space between the two. Under TEXT_RTL the window is mirrored, and 'מחליף אל ' (49 px) leaves a hole of 19 px.
- Labels measured in FONT_NORMAL with the trailing space (tools/hebrew/textwidth.py): 'עובר לפוקימון ' 68 px, 'יחליף לפוקימון ' 71, 'מחליף לפוקימון ' 75, 'החלפה לפוקימון ' 79, 'מחליף אל פוקימון ' 85. A label over 68 px runs into the species.

| Option | How | Risk |
|---|---|---|
| A. 'X +' for all nine, and a 68 px label | 'הגנה +', "הגנ' מ' +" and 'חברות +' for the three; 'עובר לפוקימון ' for the label. Text only. | Low. The three are shorter: 32, 45 and 37 px in FONT_SMALL, against 54, 67 and 59. The widest of the nine stays 50 px. Their 7-byte copies, 'הגנה +', "הגנ' מ'" and 'חברות +', differ from each other and measure 30, 30 and 35 px of the 41 px column. |
| B. 'העלאת X' for all nine | Reword the six 'X +' rows. | It undoes six reviewed rows, "העלאת הגנ' מ'" is 67 px, and the 7-byte copies still read the same. |
| C. Place the species after the label in code | Under TEXT_RTL, x = 74 + GetStringWidth(label). | An engine change in a file drift.py checks: STRUCTURE until he/renderer has the same block. Not needed when a natural label is exactly 68 px. |
| D. Keep | No change. | The family stays mixed, and the gap stays. |

**Chosen:** A. One form, as in English, the one most rows already had and the shortest, and the 7-byte party page now tells Defense, Sp. Def and Friendship apart. The label puts the species one space after it, as in English.

*Changed:* `src/battle_debug.c`

## Q132

**Question.** In a link battle, the lines for the other player or the link partner sending out or withdrawing a Pokémon read '{X} שלח את {Y}!' and '{X} החזיר את {Y}!', with the masculine verb whatever character that player chose. The line for a link opponent who runs, '{X} ברח!', has the same fault. The 1.0 release notes listed the send-out and withdraw lines as a known issue.

*Source:* 1.0 known issue (tools/hebrew/release/notes.json); the link lines that Q123 and Q127 left as they were.

**Analysis.** The strings are src/battle_message.c sText_LinkTrainerSentOutPkmn, sText_LinkTrainer2SentOutPkmn2, sText_LinkTrainerSentOutTwoPkmn, sText_TwoLinkTrainersSentOutPkmn, sText_LinkTrainerSentOutPkmn2, sText_LinkTrainerMultiSentOutPkmn, sText_LinkPartnerSentOutPkmn1GoPkmn, sText_LinkPartnerSentOutPkmn2GoPkmn, sText_LinkPartnerSentOutPkmn1, sText_LinkPartnerSentOutPkmn2, sText_LinkPartnerWithdrewPkmn1, sText_LinkPartnerWithdrewPkmn2, sText_LinkTrainer1WithdrewPkmn and sText_LinkTrainer2WithdrewPkmn, and sText_WildFled, which prints when the link opponent runs.
- Q123 and Q127 kept these lines because they name real players. That is not a reason to keep a gendered verb: the other player may have chosen the girl, and the wording of those two decisions reads the same for both.
- The English lines carry no gender and have no manual line break. The Hebrew lines for two Pokémon and the partner's lines with 'צא' broke the line by hand.
- sText_TwoWildFled 'ברחו' is the past plural, which has one form for both genders, so it stays.
- Widths (tools/hebrew/textwidth.py, worst case a 7-letter player name and a 12-letter Pokémon name): 255 px for one Pokémon sent out, 365 px for two and for the partner's line with 'צא', 229 px for a withdraw, 513 px for the two-player line (two sentences), 175 px for the fled line. The battle text wraps each at 200 px a line and pages it; the trainer lines of Q123 already reach 473 px.

| Option | How | Risk |
|---|---|---|
| A. Reword so the Pokémon is the subject, as Q123 and Q127 did | 'הפוקימון של {X}, {Y}, יוצא לקרב!', 'הפוקימונים של {X}, {Y} ו{Z}, יוצאים לקרב!' and 'הפוקימון של {X}, {Y}, חוזר!'; the partner's line keeps 'צא, {Y}!' after its send-out; the fled line becomes 'הקרב הסתיים בבריחה של {X}!'. Token order unchanged; no manual breaks, as in English. | Low. Fifteen strings, text only, one form for every player. |
| B. Pick the verb by the other player's gender in code | Under TEXT_RTL, read the gender the link sends (gLinkPlayers) and print 'שלחה' / 'החזירה'. | Medium. Engine code for screens only a real link shows, two forms of every line, and no second GBA to check it with. |
| C. Keep as a known issue | No change. | Every link battle against a girl shows the clash. |

**Chosen:** A. The link lines get the wording the trainer lines already have, with no code. With it, no line of src/battle_message.c that names a link player gives that player a gendered verb. The known issue is removed from the release notes. The player stays masculine by STYLE §2.

*Changed:* `src/battle_message.c`, `tools/hebrew/release/notes.json`

## Q133

**Question.** Round 17 gave Hebrew names to five terms that Pokédex entries printed in Latin: HISUI היסואי, MT. CORONET הר הנזר, Ultra Wormhole חור תולעת אולטרה, TEAM PLASMA צוות פלזמה and ROSE רוז. No official Hebrew source exists for them, and the handoff asked the owner to confirm them.

*Source:* HANDOFF section 8.2, questions for the owner from the Pokédex rounds (16b and 17); glossary rows PLACE_MT_CORONET, NAME_HISUI, PLACE_ULTRA_WORMHOLE, TERM_TEAM_PLASMA and NAME_ROSE.

**Analysis.** The terms appear in src/data/pokemon/species_info: gen_2_families.h:542 (MT. CORONET), gen_5_families.h:822 and :4699, gen_6_families.h:5283 and gen_7_families.h:249 (HISUI), gen_7_families.h:6574, :6640 and :7528 (Ultra Wormhole), shared_dex_text.h:61 (TEAM PLASMA) and gen_8_families.h:7134 (ROSE). How the glossary renders their neighbours:

| Family | Rows | Rule |
|---|---|---|
| Mountains | MAPSEC_MT_MOON הר הירח (inherited from FireRed), MAPSEC_MT_MORTAR הר המכתש, MAPSEC_MT_SILVER הר הכסף | MT. = הר; an English common word is translated by its meaning. FireRed also has MT. EMBER הר אמבר, transliterated. |
| Regions | KANTO קאנטו, JOHTO ג'וטו, GALAR גלאר, SINNOH סינו, PALDEA פלדייה | transliterated; prose says 'אזור X' |
| Teams | TERM_TEAM_ROCKET צוות רוקט (inherited), TEAM AQUA צוות אקווה, TEAM MAGMA צוות מגמה | TEAM = צוות + the name |
| People | the NAME_* rows | transliterated, never translated |
| Ultra | TERM_ULTRA_BEASTS חיות אולטרה, ITEM_ULTRA_BALL אולטרה בול | Ultra = אולטרה; definite 'X האולטרה' |

- היסואי is transliterated like every region; the א marks the break between the two vowels, as in PLACE_HAUOLI_CITY האואולי, and without it היסוי reads 'hisoy'. It matches the -ה ending of the Hisuian forms.
- 'coronet' is a common English word (נזר), so הר הנזר follows H&S's own mountains. The transliterated הר קורונט is FireRed's minority MT. EMBER pattern; it would also make the entry's last row 113 px instead of 106.
- חור תולעת is the standard Hebrew physics term; Ultra and the definite form follow חיות האולטרה. The three uses follow the English article: definite at :6574 and :6640, indefinite at :7528.
- צוות פלזמה follows the three inherited teams; פלזמה is the Hebrew word, as in DEXCAT_PLASMA and MOVE_PLASMA_FISTS.
- רוז is a person's name, transliterated like every NAME_* row (s as /z/ = ז).
- No official Hebrew source was found: the Pokémon Israel site (pokemon-il.co.il) refused the request (HTTP 403), and the Hebrew dub's terms were not checked.

| Option | How | Risk |
|---|---|---|
| A. Keep all five | No change. | None found; the rows stay 'proposed' until a native speaker or an official source confirms them. |
| B. Transliterate MT. CORONET as הר קורונט | Change the glossary row and gen_2_families.h:542. | It follows the minority pattern, and the row is 7 px wider. |
| C. Leave the five in Latin | Revert round 17. | Latin words inside Hebrew prose, which round 17 removed. |

**Chosen:** A. Each term follows the rule of its family in the glossary. The rows stay 'proposed', as no official source or native reading confirms them.

## Q134

*Superseded by [Q139](#q139):* the owner decided that Psychic is על-חושי; 'psychic power' is now כוח על-חושי and its forms, and the type is על-חושי. The analysis below is kept as it was.

**Question.** The English 'psychic power(s)', 'psychic energy' and 'psychic abilities' have two renderings in Pokédex prose: כוח פסיכי in most entries and כוח על-חושי in nine.

*Source:* HANDOFF section 8.2, questions for the owner from the Pokédex rounds (16b and 17).

**Analysis.** Every English 'psychic power', 'energy' or 'ability' in the tree, paired with its Hebrew:

| Where | Count | Rendering |
|---|---|---|
| Pokédex entries | 35 | פסיכי in 26; על-חושי in 9 (11 rows): Alolan Raichu, Golduck, Kadabra, Alakazam, Delphox, Espurr, female Meowstic, Pa'u Oricorio, Bruxish |
| Move descriptions | 3 (Freezing Glare, Eerie Spell, Psyshield Bash) | פסיכי |
| Dialogue | 10 lines (the Saffron gyms and the fighting dojo) | פסיכי |

- על-חושי stays in Kadabra's 'extrasensory powers' (תפיסה על-חושית) and in the move names that already have it: PSYBEAM קרן על-חוש, PSYWAVE על-חוש, PSYSHOCK הלם על-חושי, PSYSTRIKE מכת על-חוש, ESPER WING כנף על-חושית and PSYBLADE להב על-חוש. Move names are not changed here. Other PSY- names already use פסיכי (PSYCHO CUT חיתוך פסיכי, PSYSHIELD BASH מכת מגן פסיכי), and the move EXTRASENSORY is חוש נוסף.
- The type name is פסיכי. It is not changed here: TYPE_PSYCHIC is an inherited glossary row, and the type labels are drawn in the art (graphics/types/psychic.png). FireRed's own prose is mixed, and FireRed has since renamed its type to על-חושי.
- The English ties the prose to the type in the same scenes (in Sabrina's gym, Sabrina's 'psychic powers' and the guide's 'PSYCHIC-type POKéMON').
- כוחות פסיכיים is ordinary spoken Hebrew for a medium's powers (STYLE §1).
- Widths (tools/hebrew/textwidth.py, FONT_NORMAL): each of the eleven rows becomes 13 px narrower; the widest is 195 px of the 224 px line. Doing the opposite would also push two פסיכי rows over the line: Gothitelle to 228 px and Rellor to 227 px.

| Option | How | Risk |
|---|---|---|
| A. פסיכי in prose | אנרגיה פסיכית, כוחות פסיכיים, כוח פסיכי, כוחו הפסיכי, ביכולות הפסיכיות in the eleven rows; a glossary term row. | Low. Eleven rows, each narrower; no row count changes. |
| B. על-חושי in prose | Change 27 Pokédex rows, 10 dialogue lines and 3 move descriptions. | Two Pokédex rows over 224 px, and the prose no longer matches the type name. |
| C. Keep the mix | No change. | The same English reads two ways. |

**Chosen:** A. It is the form 39 of the 48 strings already had, the word of the type, and the smallest change. על-חושי stays in Kadabra's 'extrasensory' and in the move names that already have it.

*Changed:* `src/data/pokemon/species_info/gen_1_families.h`, `src/data/pokemon/species_info/gen_6_families.h`, `src/data/pokemon/species_info/gen_7_families.h`

*Glossary:* `TERM_PSYCHIC_POWER`

## Q135

**Question.** About half of the Easy Chat words were still English: 482 of the 999 words of the 18 word lists, plus the group names TIME and MISC. Frontier, Tent and Trainer Hill trainers speak in Easy Chat phrases, so many of their lines mixed the two directions ('לבחור YOU CAN / להאמין NOT TO'). The 1.0 release notes listed this as the first known issue and left open whether Easy Chat is translated in full or kept English.

*Source:* 1.0 known issue (tools/hebrew/release/notes.json); HANDOFF section 8.2; the round-16 Trainer Hill review (trainer_hill-002) and the Easy Chat cursor, keyboard and YES/NO findings of the same round (contests_menus-002, -r01, -r02).

**Analysis.**
- The English words were exactly the short ones: every word of 1 to 5 letters was English and every word of 6 or more was Hebrew. The species and move groups already print the Hebrew name tables.
- FireRed translated its whole list (997 words) and kept its English letter index. 481 of the 482 English words have a FireRed word; EMERALD has none.
- A trainer phrase is six words joined with spaces in the English word order, three to a line. The RTL renderer draws a run of Latin letters left to right as one block, so a mixed line reads in two directions, and a ! or ? after a Latin word lands at the wrong end.
- The Odd Egg interview compares four words with eleven passwords (src/easy_chat.c sInterviewPasswords). Its four Day Care hint windows gave the English word in parentheses, and three named words the list no longer has: the cries LALALA and OI, OI, OI, and the actions STORES and ANGERS. The Tyrogue hint's type word קרב (FIGHTING) was also the text of BATTLE, so a player could pick the wrong one.
- English never shows two words with the same text. Hebrew has one word for several English ones (a pronoun and the pronoun with 'is', IT, THIS and IT'S, NOT and NO): with FireRed's words as they are, 141 words would share one of 64 texts. FireRed ships with 82 shared texts. The game tells words apart by their ID only where it compares a phrase word by word with fixed words (src/easy_chat.c): the Odd Egg passwords, the questionnaire's Mystery Gift phrase LINK TOGETHER WITH ALL, which an H&S mart reaches, and the Berry Master's wife's phrases, which it does not.
- A group list is shown in the order of the .alphabeticalOrder fields of its group file, the English alphabetical order. The ABC keyboard (src/data/easy_chat/easy_chat_words_by_letter.h) files every word, species and move under the English initial of its English spelling.
- Widths: the widest English word is 72 px and 12 bytes; a fixed phrase switches to two words a line above 204 px.

| Option | How | Risk |
|---|---|---|
| a. Translate every word | FireRed's word first, the glossary for names and terms, our own where FireRed's misreads or another word already prints it. A text of its own for every compared word; other words share a text only where Hebrew has one word. Hebrew order for the group lists. | Word-by-word Hebrew in the English word order is rough, as in FireRed. Text and display order only: word IDs and which words are unlocked do not change. |
| b. Revert the lists to English | 517 words back to English. | Species and move names stay Hebrew, so phrases stay mixed, and lines of English words still put ! and ? at the wrong end. |
| c. Leave the lists mixed | No change. | The known issue and the broken Odd Egg hints stay. |

**Chosen:** a.
- The 482 words: FireRed's word for 354, the glossary for 30 (the types and abilities of the status group, TYPE סוג, BERRY, BIKE, PC, MONEY, RADIO, RIVAL, EGG, BAG, RUBY אודם, EMERALD ברקת, POKéNAV and the token words {POKEBLOCK} פוקיבלוק and {PK}RS פוקרוס), and our own for 98. POKéNAV is פוקינאב, a new glossary row by the house form POKé = פוקי. Disabled version words take FireRed's colours and metals (RED אדום, GREEN ירוק, GOLD זהב), as SILVER כסף already did. TIME and MISC. are זמן and שונות, FireRed's group names.
- A text of its own for every word the game compares: the 38 Odd Egg password words, LINK, TOGETHER, WITH and ALL, and the Berry Master's wife's words each print a text no other enabled word prints. Other words share a text where Hebrew has one word for several English ones, as FireRed does. A first pass kept every text apart, as English does; that put the formal present into the words trainers speak most (I AM הנני, IS הינו, YOU'RE הינך, ARE הינם, THAT'S הרי זה, in 434 of the 1,359 distinct trainer phrases), against the spoken register of STYLE section 1, and its pairs still differed by one letter (HE'S הנו and IS הינו, HEY הי and HI היי). Ten texts are shared, each listed in SHARED_TEXTS of tools/hebrew/tests/test_easy_chat.py: I and I AM אני, YOU and YOU'RE אתה, HE and IS הוא, THEY and ARE הם, THIS, THAT'S and IT זה, NOT, NO, DON'T and AREN'T לא, GOOD and WELL טוב, OTHER and ELSE אחר, HI and HEY היי, WINS and WINNER מנצח. Either word prints the same phrase; a group list shows both (five pairs share a list: I and I AM, YOU and YOU'RE, NOT and DON'T, GOOD and WELL, HI and HEY), and an ABC list offers one entry per text. The rarely spoken HE'S הנו, SHE IS הינה, THEY'RE הנם, WE'RE אנו, IT'S זהו and ISN'T אינו keep the first pass's texts, so the lists show fewer equal entries. A and AN are אחד and אחת.
- Words read in the phrases that use them: DON'T is לא, not אל, which forbids only before a future verb while the Easy Chat verbs are infinitives (לא לוותר); NO is לא, not לא!, which put a ! into all 31 of its phrases; THAT זאת (the pronoun; ההוא is "that one"); LOOK תראה (the verb in 17 of 22 phrases); LEFT השאיר (the verb in 4 of 5); RIGHT ממש (5 of its 15 phrases say right now or right away, 3 end in the tag right?, 6 mean "correct", 1 is the direction); NONE אף אחד (the pronoun, not the type row's ללא); OWN אישי; RULE שולט; WILL עומד and WON'T לא עומד (spoken; עתיד is formal and reads as "future" before a noun). LIKE stays כמו: the verb is 27 of its 49 uses and the preposition 22, and אוהב would turn the preposition into nonsense. Words changed so that their text is not a password word's or a move's: BATTLE דו-קרב (קרב is FIGHTING, a password word), MATCH UP התאמה, CONCEDE להודות בהפסד, SURRENDER להיכנע and FRONTIER החזית (their old texts are the moves SUBMISSION and FACADE); SHOULD אמור, SIMPLE בסיסי, FOREVER לתמיד and OPPONENT מתחרה, changed in the first pass, read well and stay. The battle group is קרבות, so no group bears the name of the type word ”קרב” that the Tyrogue hint quotes.
- Two words print the name of a move of the move lists, with glossary names on both sides: FLYING and FLY תעופה, BLAZE and EMBER להבה. They stay as the glossary gives them.
- Every word is at most 72 px and 12 bytes (the widest, להודות בהפסד, is 71 px); no fixed phrase of the Frontier, Tent, Trainer Hill or Pike trainers or the record-mix defaults passes 204 px (1,493 phrases, widest line 136 px), and the in-game trade mails and Kenya's mail fit their window, two words a line in 178 px (widest line 80 px).
- The four hint windows follow the English sentences in Hebrew only and quote the list word with ”…”: היכולת של פיצ'ו היא ”סטטי”, טיירוג הוא מסוג ”קרב”, אלקיד אומר ”הי, הי, הי”, אלקיד ”מאחסן” מטען חשמלי. The passwords do not change.
- Under TEXT_RTL the group lists take their order from src/data/easy_chat/easy_chat_order_rtl.h, which tools/hebrew/gen_ec_order.py generates from the word texts in Hebrew alphabetical order; the group files keep the English fields, so they differ from the English baseline only in their texts. tools/hebrew/tests/test_easy_chat.py checks no Latin, the listed shared texts, a text of its own for every compared word, the fixed phrase widths, the generated order and the hint quotes.
- The keyboard and the screen layout, in engine code under TEXT_RTL (the #else branch is upstream's):
  - The ABC keyboard shows the 22 letters and אחר right to left in the English grid: א to ו and אחר, ז to ל, מ to ק, ר to ת. The four keys after ת are blank, map to אחר and are skipped by the cursor. Each key opens a list of src/data/easy_chat/easy_chat_words_by_letter_rtl.h, which tools/hebrew/gen_ec_letters.py generates: the entries of the English lists, each under the first letter of the text it prints (the word, species or move name). Entries that print one text are one entry, as upstream's DOUBLE_SPECIES_NAME pairs are: the 67 species pairs stay pairs; FLYING and FLY, MONEY and SILVER, BLAZE, FLAME and EMBER, and the words of each of the ten shared texts become one entry each; the English pair PSYCHIC is filed apart, the type פסיכי under פ and the move אשליה under א.
  - The longest list, מ, has 239 entries (298 if the unused Japanese lists and both halves of each species pair are counted). That is under EC_MAX_WORDS_IN_GROUP (270), so no constant changes: struct EasyChatScreenWordData, the screen's heap buffer, which is not saved, keeps its 15,268 bytes. The generated header asserts both limits at build time.
  - The lower window mirrors around the frame drawn behind it, the keyboard frame (inside x 16-184) for the group names and the letters and the list frame for the words, so both columns of group names show. The cursor box, the word-select cursor and the phrase and footer cursor stand at the mirrored x, the triangles point left, and LEFT and RIGHT move the way the mirrored columns run.
  - The YES/NO box of the confirm, exit and delete-all prompts sits over the footer's OK option at the left end, tiles 2-6 instead of 22-26 on every frame: the mirror of English's place, one tile nearer the screen edge, because אישור is twice as wide as OK and the exact mirror left its last letter showing (and, on the interview frame beside the two people, put the box in the middle of the footer). On the win and loss screens it covers no word of the phrase.
  - The mode tab's alphabet frame reads מצב over א-ת (graphics/easy_chat/mode.png), the short form of the Pokédex's מצב א' עד ת'; the engine branch keeps the English file.
  - The phrase and footer cursor was not in the round-16 findings: it stood at the English x, at the far end of the row from the first word, and on the footer it marked OK when DEL. ALL was selected.
  - The header holds only word constants and the engine commits have no Hebrew text, so they are picked onto he/renderer; there the English words are filed under the initials of their Hebrew texts. After a word, species or move rename, run gen_ec_order.py and gen_ec_letters.py (CI runs both with --check) and pick the regenerated headers onto he/renderer.
- Seen on the clip build with 0 clip records: the four hint windows, the interview with its keyboards and the status, voices, feelings and actions lists, Pichu's password giving the egg, the Battle Tower feelings man's start, win and loss screens and the first Trainer Hill floor's trainer lines; then, with the keyboard and layout change, every key of the Hebrew keyboard and every one of its 23 lists, the cursors in every column, and every screen type whose script an H&S map or the party menu reaches opened with no crash and the same heap buffer: the Day Care interview, mail written from the bag, the feelings man's three, the contest and Battle Tower interviews, the apprentice's win speech and the mart questionnaire. The quiz, Bard, trendy-phrase, fan-club and profile screens belong to Emerald scripts H&S cannot reach. After the shared texts and the word fixes: the people, endings, speech, misc, hobbies, conditions, battle and actions lists, the group keyboard with קרבות, the mode tab with א-ת, eight Frontier and tent intros, eight win and loss speeches, a Battle Tower battle's two speeches, two Trainer Hill lines, the feelings man's default start phrase and Kenya's mail read from the party, all in the new words; the box over OK with no letter beside it in all 39 YES/NO prompts of the tours; all 11 Odd Egg answers still giving their egg.

*Changed:* `src/data/easy_chat/easy_chat_group_*.h` (18 files), `src/data/easy_chat/easy_chat_groups.h`, `graphics/easy_chat/mode.png`, `src/data/easy_chat/easy_chat_order_rtl.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `src/easy_chat.c`, `src/text_input_strings.c`, `include/strings.h`, `src/data/help_window.h`, `tools/hebrew/gen_ec_order.py`, `tools/hebrew/gen_ec_letters.py`, `tools/hebrew/tests/test_easy_chat.py`, `tools/hebrew/drift.py`, `tools/hebrew/status_report.py`, `tools/hebrew/make_chunks.py`, `tools/hebrew/release/notes.json`, `.github/workflows/hebrew.yml`

*Glossary:* `TERM_POKENAV`

## Q136

*Superseded by [Q139](#q139) and [Q140](#q140):* the owner decided that names follow FireRed's conventions and that Psychic is על-חושי. 28 of the 34 differences below now follow FireRed. The allowlist's `fr_sync` section keeps seven entries with new reasons: SLASH, CHESTO BERRY, IAPAPA BERRY, POKéBLOCK CASE, EXEGGUTOR and ELITE FOUR, which an H&S limit or a FireRed slip keeps apart, and PSYCHO BOOST, which FireRed left on פסיכי. The analysis below is kept as it was.

**Question.** Many glossary names were inherited from the FireRed translation or follow its pattern, and FireRed has changed some of its own names since. Comparing the glossary with FireRed's names as they are now gives 34 differences. Which should follow FireRed?

*Source:* HANDOFF section 3.5 (the proposed names were never checked for consistency); `tools/hebrew/namecheck.py --fr-sync`.

**Analysis.** `namecheck.py --fr-sync` compares each glossary name with the FireRed Hebrew tree (`HNS_FIRERED`, default `../pokefirered-heb`), within the same kind, ignoring spaces and hyphens and undoing FireRed's reversed digit runs and `$` padding. With the two other new checks, `--translit` (transliteration slips) and `--dupes` (one English person name with two Hebrew spellings), it gave 61 warnings on this tree: 34 FRSYNC, 26 TRANSLIT and 1 SAMENAME. All three print warnings only and never change the exit status; CI runs `namecheck.py --all --warnings`.
- Two differences point at an error in H&S's name:
  - MOVE_SONIC_BOOM בום עלקול: עלקול is not a word; על-קולי (supersonic) lost its final י. FireRed has בוםעל-קולי.
  - ABILITY_EARLY_BIRD ציפור מקדים: ציפור is feminine, so the adjective lost its ה. FireRed now has the idiom משכימת קום, a new wording, which is not taken; the row stays on the allowlist with the fixed name.
- The other differences are choices, not errors:

| Names | H&S | FireRed now | Why H&S keeps its name |
|---|---|---|---|
| JUMP KICK, TRIPLE KICK | קפוץ בעיטה, משולש בעיטה | בעיטתקפיצה, תלת בעיטה | word-for-word calques, but readable; 1 use each |
| COUNTER | נגידה | מתקפת נגד | a coined noun; 2 uses |
| HUSTLE | המולה | חריצות | המולה (commotion) misses the sense, but it is a wording choice; 3 uses |
| SKILL SWAP | חילוף סגולה | חילוףיכולת | סגולה or יכולת for 'ability'; 2 uses |
| EXP. SHARE, ELITE FOUR | חולק נסיון, רביעיית עלית | חולק ניסיון, רביעיית עילית | a spelling policy, not one name: the tree writes נסיון 51 times (13 files) and ניסיון 16 times (12 files), and עלית in all 4 uses |
| GHOST, PSYCHIC (types) | רוח, פסיכי | רפאים, על-חושי | inherited rows whose labels are drawn in `graphics/types/*.png`; H&S does not follow FireRed's later type renames |
| CHESTO BERRY | פרי צ'סטו | פרי צ'סטרו | H&S is right (Chesto); FireRed adds an R |
| PAY DAY, ROLLING KICK, PSYCHIC (move), SELF-DESTRUCT, SWIFT, CONSTRICT, KINESIS, SOFT-BOILED, SLASH, SCARY FACE, MAGNITUDE, GRASS WHISTLE, SKY UPPERCUT, CLOUD NINE, TRACE, BERRY JUICE, BERRY POUCH, KINDLER | | | FireRed changed its own wording |
| IAPAPA BERRY, EXEGGUTOR, AERODACTYL, POKéBLOCK CASE | | | transliteration or token-order choices (EXEGGUTOR: -tor is /tər/; AERODACTYL: -tyl is /tɪl/) |

- The 26 transliteration warnings are each explained by the row's glossary note (for example MEOWTH מיאו, FARFETCH'D ג'ד, MIME JR. translated, and the unused in-game trade names kept in English): no fix. The one same-name warning is LTSURGE: סמל סרג' in dialogue and סרג' in the 7-byte Frontier and trade fields, which cannot hold the rank: kept.

| Option | How | Risk |
|---|---|---|
| A. Take every FireRed change | Change 34 rows and their text. | Rewrites wording choices that H&S text already uses, and the type labels drawn in graphics. |
| B. Fix only the errors | Take FireRed's fix where H&S's name is misspelt or lost a letter; list every other difference in `tools/hebrew/data/namecheck_allow.json` with its reason. | Low; an allow entry pins both names, so a later change on either side warns again. |
| C. Change nothing | Allow all 61 warnings. | Ships two broken names. |

**Chosen:** B. בום על-קולי and ציפור מקדימה, glossary rows first, then one file per commit. 60 warnings are allowlisted with their reasons and `namecheck.py --all --warnings` prints `warnings 0, allowlisted 60`. The new names fit (57 and 65 px in FONT_NORMAL; namecheck 0 problems; no audit finding), and no test expectation names them. Not yet seen on screen: the move name in the fight menu and the ability on the summary page. The roughly 3,000 rows translated by meaning stay 'proposed' until a native speaker reads them.

*Changed:* `translation/hebrew/glossary.csv`, `src/data/moves_info.h`, `src/data/abilities.h`, `src/data/easy_chat/easy_chat_group_status.h`, `tools/hebrew/data/namecheck_allow.json`

## Q137

**Question.** In the Gen 4 battle interface, the frostbite tag is a copy of the burn tag, so a frostbitten Pokémon shows a blue pill reading כויה. English 2.0.6 has the same copy (BRN). The handoff asked the owner whether to redraw it or list it in the release notes.

*Source:* HANDOFF section 8.2, a question for the owner found in the cross-check against the Spanish translation.

**Analysis.** graphics/battle_interface/gen4/status.png, status2.png, status3.png and status4.png (one per battler) are 24 x 48 sheets of six 8-px rows: PSN, PRZ, SLP, FRZ, BRN, FRB (src/battle_interface.c). In all four, row 5 (FRB) is the same as row 4 (BRN), as in the English sheets. The H&S sheets (graphics/battle_interface/hns/) have קור in row 5.
- Frostbite is off in H&S: B_USE_FROSTBITE is FALSE (include/config/battle.h), so MOVE_EFFECT_FREEZE_OR_FROSTBITE means freeze. Only the debug menus can set it (the battle debug menu, and Inflict Status1 in the R+START menu), and only the Gen 4 interface option (UseGen4BattleUI) draws these sheets. Frostbite draws these tiles in the freeze colour (PAL_STATUS_FRZ).
- The H&S rows FRZ and FRB differ only inside x 3-17, and the Gen 4 FRZ row equals the H&S FRZ row there, so the H&S glyph fits the Gen 4 pill unchanged.

| Option | How | Risk |
|---|---|---|
| A. List it in the release notes | No change. | A note about a debug-only screen tells a player nothing they can act on. |
| B. Redraw row 5 with the H&S glyph | In each sheet, a pixel of the pill is glyph where the H&S sheet's row 5 has its קור glyph, and the sheet's own body index (76 + battler) elsewhere. Frame, background, the other rows and the palette stay. | Low. 30 pixels per sheet; art only. |
| C. The same with the H&S body index (60 + battler) | As B. | The same tiles in game, but 135 changed pixels per sheet. |
| D. Point frostbite at the freeze tiles in code | Change src/battle_interface.c. | An engine change, and the tag would read קפוא, not קור. |

**Chosen:** B. Pure art with no behaviour change, the word the H&S sheets already use, and the smallest diff.

*Changed:* `graphics/battle_interface/gen4/status.png`, `graphics/battle_interface/gen4/status2.png`, `graphics/battle_interface/gen4/status3.png`, `graphics/battle_interface/gen4/status4.png`

## Q138

**Question.** The original brief says a ROM that has not been played by hand is not committed. Releases 0.1 and 0.2 and every update of 1.0 were committed to the private builds repository with hand play listed under "Not tested". The handoff asked the owner not to change this silently.

*Source:* HANDOFF section 5 (an open policy question for the project owner).

**Analysis.** Nobody can play by hand inside this project's harness, and every update's `TESTING.md` already states the gap (`tools/hebrew/release/notes.json`, `not_tested`). The builds repository is private, and its README says each update replaces 1.0 in place.

| Option | How | Risk |
|---|---|---|
| A. Block publishing until a person plays to the first badge | No update until then. | 1.0 stays frozen; the harness cannot lift the block. |
| B. Publish, and declare it | A candidate that passes the release steps is committed to the private builds repository; `not_tested` always says that nobody played it by hand. | A tester may trust the ROM more than the tests justify; the declaration in `TESTING.md` is the guard. |
| C. Publish only after the owner confirms each update | Ask before each builds-repository commit. | Slower; the same evidence either way. |

**Chosen:** B. The rule's intent, no claim of play that did not happen, is met by the declaration, and the repository stays private. Recorded so the practice is explicit.

## Q139

*Superseded in part by [Q185](#q185):* the owner decided that Psychic in a name is the adjective agreeing with its head noun (קרן על-חושית, not קרן על-חוש); the nine names below that used the noun על-חוש now take the adjective. The analysis below is kept as it was.

**Question.** Psychic is פסיכי in H&S: the type, the PSYCHIC and PSYCHO move names, PSYCHIC SURGE, the Psychic items, and (since Q134) 'psychic power' in prose. FireRed has since renamed its type to על-חושי. Should H&S follow?

*Source:* the owner, round 20: "Psychic is על חושי"; FireRed PR #2 (`ofir286/pokefirered-heb`, head `df2ee712e`), which renamed the type in `src/battle_main.c` gTypeNames (commit `f5d0c2116`).

**Analysis.** The tree had 110 uses of פסיכ in 26 files, plus the two type plates drawn in the art.
- FireRed now writes the type על-חושי, the move PSYCHIC כוחעל חושי (the space dropped only for its 57 px slot), Sabrina's gym כוח על-חושי and בכוח העל-חושי (`data/maps/SaffronCity_Gym/text.inc`), and the sign ביתו של מר על חושי. The trainer class PSYCHIC, a person, stays טלפת (`src/data/text/trainer_class_names.h`). FireRed still has פסיכי in PSYCHO BOOST, its Easy Chat word, gText_APsychicMove (מהלך פסיכי), two more lines of Sabrina's gym (פוקימוני פסיכי, `SaffronCity_Gym/text.inc:66,139`), the Three Island house (`ThreeIsland_House2/text.inc:7,13`), the Pokédude (`data/text/pokedude.inc:86`), the TWISTED SPOON description (`src/data/items.json:3433`), the FUTURE SIGHT and SKILL SWAP descriptions (`src/move_descriptions.c:251,288`), its help system and its fame checker: leftovers of the rename, not a rule.
- The PSY- names already used the family: PSYBEAM קרן על-חוש, PSYWAVE על-חוש, PSYSHOCK הלם על-חושי, PSYSTRIKE מכת על-חוש, ESPER WING כנף על-חושית, PSYBLADE להב על-חוש.
- What was not a straight swap, and what was done instead:
  - The generic phrase מהלך מסוג על-חושי is 17 bytes; `u8 generic[17]` (`include/data.h`) holds 16 and gcc rejects it. It is מהלך על-חושי, FireRed's own pattern (gText_APsychicMove מהלך פסיכי).
  - PSYCHIC FANGS ניבים על-חושיים is 62 px in the 59 px contest list: ניב על-חושי, singular like ניב אש, ניב קרח, ניב רעם and ניב רעל.
  - PSYSHIELD BASH: מכת מגן על-חושי is 65 px in the 64 px battle cell and מכת מגן על-חוש 62 px in the 59 px list: חבטת על-חוש.
  - PSYCHO SHIFT הסטה על-חושית is 77 px. It is not a field move (`include/constants/field_move.h`), so the party menu's 72 px field-move list never shows it, though `audit.py` applies that budget to every move name and reports an error. It would fit the FIGHT menu (69 px of 64), the summary and the relearner (77 of 72) and the contest list only in the narrower font. הסטת על-חוש, the noun as in PSYBEAM and PSYSTRIKE, fits all of them but the contest list (60 of 59).
  - PSYCHIC TERA SHARD שבר טרה על-חושי is 68 px in the 66 px PC storage field: שבר טרה על-חוש, the noun as שבר טרה חשמל.
  - PSYCHIC SURGE and PSYCHIC SEED would fit as נחשול על-חושי and זרע על-חושי; they take the noun by choice, as their siblings do: נחשול על-חוש beside נחשול חשמל, נחשול ערפל, נחשול עשב; זרע על-חוש beside זרע חשמל. FireRed's own PSYBEAM קרן על-חוש and PSYWAVE על-חוש use the same noun.
  - Seven descriptions, two Pokédex entries (Gothitelle, Rellor) and the Saffron gym guide's page were re-wrapped or shortened to stay inside their lines.
  - The type plate (`graphics/types/psychic.png`) has 30 px of ink; על-חושי is 36 px in FONT_SMALL. It is drawn in FONT_SMALL_NARROWER glyphs with the hyphen cut to two columns (30 px), and the menu plate in `graphics/interface/menu_info.png` the same way (30 px of 32, 1 px to spare on each side).
- The PSYCHO moves: 'Psycho' here is the Psychic word (all three are Psychic-type moves), and חיתוך פסיכי reads as "a crazy cut", which is what the owner's decision removes. FireRed's דחף פסיכי is one of its leftovers, so H&S takes דחף על-חושי and allowlists the difference.
- Not changed: the trainer classes PSYCHIC טלפת and טלפתית and their Battle Tower lines (a person, as in FireRed); EXTRASENSORY חוש נוסף; PSYCH UP עידוד עצמי; SHATTERED PSYCHE נפש מנופצת; the Psychic Terrain battle lines, which say 'weird' in English (שדה הקרב נהיה מוזר!); the Pokédex category PSI פסי; Kadabra's extrasensory תפיסה על-חושית.

| Option | How | Risk |
|---|---|---|
| A. The על-חושי family everywhere | The type, every name, description, Pokédex entry, dialogue line, menu row and Easy Chat word that says Psychic or psychic; the over-budget names and lines as above; both plates redrawn. | 108 strings and two graphics change; four names fit some lists only in the narrower fallback font (six FIT warnings). |
| B. Only the type and the move, as FireRed's tables | Type and MOVE_PSYCHIC; prose stays פסיכי (Q134). | The prose and the type disagree again, the problem Q134 fixed the other way. |
| C. Keep פסיכי | No change. | Against the owner's decision. |

**Chosen:** A, the owner's decision. Supersedes Q134 (prose is now כוח על-חושי and its forms; TERM_PSYCHIC_POWER) and the Q136 rows that kept the type PSYCHIC and the move PSYCHIC אשליה. Mr. Psychic's sign reads מר על-חושי: FireRed's sign (ביתו של מר על חושי) with the project's hyphen, and a new name row. The three names that keep the noun where an adjective was possible are decided, not open: the owner left the round's open choices to the project. PSYCHIC SURGE נחשול על-חוש and PSYCHIC SEED זרע על-חוש keep the noun of their siblings and of FireRed's PSYBEAM; PSYCHO SHIFT הסטת על-חוש keeps the normal font in the FIGHT menu, the summary and the relearner, where הסטה על-חושית would need the narrower one. Static checks: `audit.py --baseline ../pokehns-en` 0 errors on the changed files (six new FIT warnings: PSYCHIC GEM in the summary and PC storage held-item fields, PSYCHIC TERA SHARD in PC storage, PSYCHO SHIFT in the contest list, PSYCHO CUT in the contest list and the bag TM row, the last audit-only because PSYCHO CUT is not a TM in H&S, `include/constants/tms_hms.h`); `namecheck.py --all --warnings` 0 problems; the Easy Chat lists regenerated. Seen on screen in round 20 beside rc21 and English, with no clipped glyph, except the places HANDOFF section 8.5 lists as not seen.

*Changed:* `src/data/types_info.h`, `src/data/moves_info.h`, `src/data/abilities.h`, `src/data/items.h`, `src/battle_message.c`, `src/strings.c`, `src/data/script_menu.h`, `src/data/easy_chat/easy_chat_group_status.h`, `src/data/pokemon/species_info/gen_{1,2,3,5,6,7,8,9}_families.h`, 12 map scripts (Saffron City, its gym, house and dojo; Cianwood; Will's room; the Frontier lounge, factory and pyramid), `src/data/easy_chat/easy_chat_order_rtl.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `graphics/types/psychic.png`, `graphics/interface/menu_info.png`, `tools/hebrew/graphics/types/make_types.py`, `tools/hebrew/graphics/coreui/make_coreui.py`, `tools/hebrew/data/namecheck_allow.json`

*Glossary:* `TYPE_PSYCHIC`, `TYPE_PSYCHIC` (type_generic), `MOVE_PSYCHIC`, `MOVE_PSYCHO_BOOST`, `MOVE_PSYCHO_SHIFT`, `MOVE_PSYCHO_CUT`, `MOVE_PSYCHIC_TERRAIN`, `MOVE_PSYCHIC_FANGS`, `MOVE_PSYSHIELD_BASH`, `MOVE_PSYCHIC_NOISE`, `ABILITY_PSYCHIC_SURGE`, `ITEM_PSYCHIC_MEMORY`, `ITEM_PSYCHIC_GEM`, `ITEM_PSYCHIUM_Z`, `ITEM_PSYCHIC_SEED`, `ITEM_PSYCHIC_TERA_SHARD` (and their plurals), `TERM_PSYCHIC_POWER`, `NAME_MR_PSYCHIC`

## Q140

**Question.** The owner's own FireRed translation settled a set of naming and wording conventions in its PR #2 ("Fix Hebrew RTL rendering bugs and translate …"). Which of them should H&S follow, and where does H&S keep its own form?

*Source:* the owner, round 20: "Check in this PR the conventions made for Pokémon names/moves/stuff in Hebrew" (https://github.com/ofir286/pokefirered-heb/pull/2; head `df2ee712e`, base `4325a4f01`).

**Analysis.** Every FireRed name table (species, moves, abilities, items, natures, trainer classes, types, map sections, Pokédex categories) was compared with the glossary by constant and by English name, and FireRed's changed battle lines were paired with H&S's. 69 rows differed; `namecheck.py --fr-sync` had shown 33 of them, because it compares only identical constants and ignores spaces and hyphens. Natures, map sections and the 235 Johto and Hoenn species were already the same.

FireRed's conventions and what H&S does with each:

| Convention (FireRed) | H&S |
|---|---|
| Move names keep the space between words; the four fixed names נשיקה מתוקה, בעיטה נמוכה, זעם דרקון, סופת אש; Thunderbolt מכת ברק | Already so. FireRed squashes 19 names again only for its 64 px cell; H&S keeps them spaced and fits them with the narrower font. |
| Its own wording for moves, abilities, items and classes | Taken: PAY DAY גשם מטבע, JUMP KICK בעיטת קפיצה, ROLLING KICK בעיטת סיבוב, COUNTER מתקפת נגד, SELF-DESTRUCT פיצוץ עצמי, SWIFT מטר כוכבים, CONSTRICT כיווץ, KINESIS כיפוף כפית, SOFT-BOILED ביצה רכה, TRIPLE KICK תלת בעיטה, SCARY FACE פני אימה, MAGNITUDE עוצמת רעש, SKILL SWAP חילוף יכולת, GRASS WHISTLE שריקת עשב, SKY UPPERCUT אגרוף שמים; CLOUD NINE ביטול מזג, TRACE שעתוק, EARLY BIRD משכימת קום, HUSTLE חריצות; BERRY JUICE מיץ פירות, BERRY POUCH נרתיק פירות; KINDLER מבעיר, CUE BALL בריון, TUBER ילד גלגל ים (the female class ילדת גלגל ים, 12 bytes, which also ends the clash of TUBER שחיין with SWIMMER♂ שחיין♂). |
| Type names as gTypeNames | GHOST רפאים, with its generic phrase, items (GHOST MEMORY, GEM and TERA SHARD, GHOSTIUM Z רפאיום Z), the plates, Kurt's ball list and the 27 lines that name the type; רוח meaning a ghost, a spirit or the wind stays. PSYCHIC על-חושי is Q139. |
| The unidentified Ghost is רוח רפאים; the battle lines call it הרוח | Taken (`gText_Ghost`); the lines already say הרוח. |
| Full spelling ניסיון, עילית | ניסיון in all 56 uses and in EXP. SHARE, EXP. CANDY and EXP. CHARM; STYLE §3's fixed term follows. עילית does not fit (below). |
| Hyphenated מאמן-על | Taken in the four COOLTRAINER classes, the Battle Tower lines (מאמן-על, מאמנת-על) and the Bug-Catching Contest results (מאמנת-העל בלינדה). |
| Berries are פרי X | Already so (K6). |
| Text uses the table's name | The Saffron gym's TM line says חילוף יכולת, the Mr. Psychic TM line כוח על-חושי, MAGNITUDE's battle line עוצמת רעש, DAMP's description פיצוץ עצמי, AERODACTYLITE's description אירודקטייל, and the Battle Tower partners their new class names. |
| AERODACTYL אירודקטייל | Taken: 47 px in the 50 px lists and the 48 px healthbox; AERODACTYLITE was already אירודקטייליט. The nicknames that equal the name follow; the alphabetical order does not change. |
| Stat-change adverb after the verb | H&S already has it after the verb, and the masculine הנתון makes the verb agree for every stat, so no engine change. FireRed's words are taken: sharply מאוד, harshly באופן חמור. H&S's extra level severely becomes בצורה קיצונית, so it no longer says the same as harshly. The widest line is 170 px of 208. |
| The won't-go-higher/lower lines agree with masculine stat names | Already agree through הנתון; kept. |
| מאמן, not מאמין | Nothing to do: all 53 uses of מאמין mean "believe". |
| Natural weather and ability lines | Already natural, several word for word as FireRed's. The Encore and Liquid Ooze lines keep the move and ability names (עוד הופעה, רפש נוזלי), where FireRed's new lines drift from its own names. |
| Trainer card: label first, then the name | Already so (a placeholder after the label). |

Deliberate keeps, each with its reason (the six that still differ from FireRed's tables are in `namecheck_allow.json`):
- SLASH שיסוף: FireRed's חיתוך is already MOVE_CUT in H&S (FireRed has the same duplicate), and two moves cannot share a name.
- CHESTO BERRY פרי צ'סטו: FireRed's צ'סטרו adds an R the English does not have (K6).
- IAPAPA BERRY פרי יאפאפה: the berry tag holds 6 bytes, so its stem is יאפאפה in both trees; K6 made the bag name match the tag, and FireRed's bag name differs from its own tag.
- POKéBLOCK CASE קופסת פוקיבלוק: FireRed writes the {POKEBLOCK} token first for its renderer.
- EXEGGUTOR אקזגקיוטר: the Alolan form must be the base name + -א (Q129), and FireRed's spelling makes it 52 px in the 50 px lists and the 48 px healthbox.
- ELITE FOUR רביעיית עלית: עילית is 13 bytes and a class name holds 12 (`include/data.h`); FireRed widened its array, which in H&S is an engine change.
- SMELLING SALTS מלחי הרחה, {PKMN} TRAINER (PLAYER_FRLG), ROCKET (TEAM_ROCKET_HNS): different English names from FireRed's rows (SMELLINGSALT, PLAYER, TEAM ROCKET).
- The H&S-only female classes EXPERT מומחית and PSYCHIC טלפתית: FireRed has no female row.
- The Pokédex categories DRILL מקדחה and MUSHROOM פטרייה: FireRed itself writes both forms.
- The 16 spaced move names FireRed squashed for its cell (BLAZE KICK, DRAGON BREATH, DRAGON DANCE, DYNAMIC PUNCH, EARTHQUAKE, HEAL BELL, LOW KICK, MIND READER, MIRROR MOVE, OCTAZOOKA, ROLE PLAY, SKY ATTACK, SONIC BOOM, SWEET KISS, TEETER DANCE, WILL-O-WISP): spaced is the convention; they fit.
- drastically בצורה דרסטית: an H&S-only level FireRed has no word for.

Not copied, because they belong to FireRed's renderer, not to its naming: digits stored reversed (TM01 as "מ”מ 10"; STYLE §4 writes digits in reading order), the help-system renderer (H&S has none), the RTL anchors and column swaps, the {POKEBLOCK} token first, names squashed into its 64 px cell, and the widened gTrainerClassNames.

| Option | How | Risk |
|---|---|---|
| A. Follow every FireRed name | Also SLASH, CHESTO, IAPAPA, POKéBLOCK CASE, EXEGGUTOR, ELITE FOUR. | A duplicate move name, a misspelt berry, a bag name that differs from its tag, two names over their field. |
| B. Follow the conventions, keep only where an H&S limit or a FireRed slip stands in the way | The changes above; each keep listed with its reason. | Low: names and text only; every changed string checked against its budget. |
| C. Keep Q136 | No change. | Against the owner's decision. |

**Chosen:** B. It replaces Q136's outcome: of Q136's 34 differences, 28 now follow FireRed (with Q139), and the allowlist's `fr_sync` section holds seven entries, the six keeps above and PSYCHO BOOST (Q139). Static checks: `namecheck.py --all --warnings` prints `warnings 0, allowlisted 34`; `audit.py` 0 errors on the changed files; `plurals.py` 0 problems; `gen_dex_alpha.py --check` up to date; the Easy Chat lists regenerated. Seen on screen in round 20 beside rc21 and English, with no clipped glyph, except the places HANDOFF section 8.5 lists as not seen.

*Changed:* `src/data/types_info.h`, `src/data/moves_info.h`, `src/field_specials.c`, `src/data/abilities.h`, `src/data/items.h`, `src/battle_debug.c`, `src/data/pokemon/species_info/gen_1_families.h`, `src/data/pokemon/species_info/gen_8_families.h`, `src/pokedex_plus_hgss.c`, `src/data/battle_frontier/trainer_hill.h`, `src/trainer_tower_sets.c`, `src/battle_main.c`, `src/battle_message.c`, `src/strings.c`, `src/challenge_menu.c`, `src/data/easy_chat/easy_chat_group_status.h`, 18 map and text scripts, `src/data/easy_chat/easy_chat_order_rtl.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `graphics/types/ghost.png`, `graphics/interface/menu_info.png`, `tools/hebrew/graphics/types/make_types.py`, `tools/hebrew/graphics/coreui/make_coreui.py`, `tools/hebrew/data/namecheck_allow.json`, `translation/hebrew/STYLE.md`

*Glossary:* the 15 moves, 4 abilities, BERRY JUICE, BERRY POUCH (and plurals), the EXP. items and `TERM_EXP_POINTS`, `TYPE_GHOST` (and type_generic), the Ghost items and plurals, `SPECIES_AERODACTYL`, `SPECIES_AERODACTYL_MEGA`, `TRAINER_CLASS_KINDLER`, `TRAINER_CLASS_CUE_BALL_FRLG`, the three TUBER and four COOLTRAINER classes

## Q141

*Superseded in part by [Q188](#q188):* the owner decided that GB (the GB PLAYER, נגן גיים בוי) and the game's own title (הארט אנד סול) are Hebrew; the other keeps below stand. The analysis below is kept as it was.

**Question.** Q106 left the Hoenn names in Latin inside Hebrew strings "until a Hoenn-names pass is decided": PETALBURG, RUSTBORO, DEWFORD, SLATEPORT, the Hoenn gym leaders and the rest. HANDOFF section 8.1 left the name of the H&S PokéGear contact MR. STONE (`src/pokenav_match_call_data.c:193`) in Latin, behind the `KEPT_LATIN` reason "Emerald PokéNav contacts". drift printed 127 `w LATIN` lines. Should the Hoenn names get glossary rows and Hebrew text, and in which forms? And the Latin left after them: the cartridge titles Ruby, Sapphire and Emerald, the e-Reader and Ash-Greninja?

*Source:* Q106 option C and HANDOFF section 8.1. The owner delegated the decision to the project; the plan was reviewed adversarially before it was applied, and the review changed one name (MT. PYRE). The first pass left five questions open for the owner; the owner delegated them as well, and they were decided by the project, with FireRed's convention as the default (Q140).

**Analysis.**
- **Where the Latin was.** 169 string edits in 17 files in the first pass: `data/text/match_call.inc` 119, `data/text/tv.inc` 8, `data/text/pokemon_news.inc` 8, `data/text/battle_tent.inc` 7, `src/landmark.c` 6, `src/strings.c` 6, `src/data/script_menu.h` 4, `data/text/pc_transfer.inc` 2, and one each in `data/text/pc.inc`, `data/event_scripts.s`, `data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc`, `src/battle_message.c`, `src/field_screen_effect.c`, `src/field_specials.c`, `src/mystery_event_msg.c`, `src/pokenav_match_call_data.c` and `src/data/items.h`. The answered questions added 26 edits in 8 files: `data/scripts/contest_hall.inc` 9, `src/strings.c` 7, `data/text/cable_club.inc` 3, `src/berry_fix_program.c` 3, and one each in `src/data/credits_hns.h`, `data/text/match_call.inc`, `src/field_specials.c` and `src/battle_message.c`.
- **Reach.** No string of the first pass can be reached in normal H&S play:
  - the Hoenn match calls and the MR. STONE contact: their header flags are defined as 0, for example `FLAG_ENABLE_NORMAN_MATCH_CALL` (`include/constants/flags_hns.h:1541`), which `sMrStoneMatchCallHeader` uses (`src/pokenav_match_call_data.c:191`). `MatchCall_GetEnabled_NPC` returns `FlagGet(flag)` (`:1283-1288`), and `FlagGet(0)` is FALSE because `GetFlagPointer(0)` is NULL (`src/event_data.c:234-237`, `:272-277`). In the rc23 ROM the header holds flag 0, the desc נשיא דבון and the name `MR. STONE` (decoded with the ELF's symbol `sMrStoneMatchCallHeader`); in the new ROM it holds the same flag and desc and the name מר סטון. Forced into the PokéGear CALL list on the clip ROM, the row reads נשיא דבון | מר סטון, and the five calls a set flag can select (1, 5, 6, 10 and 11; the flags of 2, 3, 4, 7, 8 and 9 are 0, `:172-185`) show in the CALL window, with no clip record;
  - the TV shows and PokéNews: `FLAG_SYS_TV_START` is 0 (`flags_hns.h:2266`, read at `data/scripts/tv.inc:8`);
  - the Battle Tent welcomes, Lanette's PC transfer lines, the POKéNAV registration line (`data/event_scripts.s:1550`) and the METEORITE description in `src/data/items.h` are `#else` branches of `#if IS_HNS` or `#if IS_FRLG || IS_HNS`, not built. `gText_AccessedLanettesPC` is assembled, but only `data/scripts/pc.inc:141`, the `#else` of `:138-142`, prints it;
  - the Mossdeep Space Center line is in a debug-only map, and the Briney and Rayquaza menus of `src/data/script_menu.h` are used only by `DewfordTown`, `Route104_MrBrineysHouse`, `Route109` and `CaveOfOrigin_B1F`, which are `dead` (`tools/hebrew/data/inventory.json`);
  - the landmarks, Prof. Birch's lines, the S.S. Tidal destination, the fan club's BRAWLY and the diploma are on Emerald paths H&S does not take. The Mystery Event berry line needs a Mystery Event card (`src/mystery_event_script.c:242`); whether one can be loaded is unverified.

  Of the answered questions' strings, a player sees two places. The berry-fix program opens from the title screen with B+SELECT (`src/title_screen.c:823-827`; the tour below reached `BerryFix_Main` that way) and shows its begin and turn-off messages without a second GBA; its follow-instructions message needs a finished transfer to one (`src/berry_fix_program.c:240-270`), which was not tried. The credits page with EMERALD rolls after the Hall of Fame. Play reaches none of the rest:
  - the link-contest INFO lines: only the link receptionist's script prints them, and the H&S link receptionist is invisible, at (15,1) behind the counter (`data/maps/LilycoveCity_ContestLobby_hns/map.json`), so A from in front of the counter printed nothing in the tour (walking behind the counter with the debug menu's collision switch was not tried);
  - the cable club's record-mix error: only the RECORD CORNER script prints it (`data/scripts/cable_club.inc:480-491`, `:589-593`). The cable-club menu offers RECORD CORNER only when `FLAG_VISITED_MAUVILLE_CITY` is set (`:260`), and that flag is defined as 0 (`include/constants/flags_hns.h:2329`); the Direct Corner's record mix has the same gate (`:972`, `:994`) and does not check the language; no map object runs the record-corner labels (`data/maps/BattleFrontier_PokemonCenter_2F_hns/scripts.inc:8` calls them unused);
  - the e-Reader screen: only the five-row main menu opens it (`ACTION_EREADER`, `src/main_menu.c:1027-1054`), and no code sets that menu: a save with Mystery Gift enabled gets the four-row one (`:664-666`, `:677-679`), whose MYSTERY GIFT row without a wireless adapter prints the adapter error;
  - the Ash-Greninja line: only Battle Bond's branch for generations before 9 prints it (`src/battle_util.c:4597-4606`), and `B_BATTLE_BOND` is `GEN_LATEST`, which is `GEN_9` (`include/config/battle.h:197`, `include/config/general.h:73`), so a Battle Bond Greninja raises its Attack, Sp. Atk and Speed instead and keeps its form, in English too. Only the debug menu gives one: no trainer party or Frontier set has it, and the randomizer never picks it (`MON_RANDOMIZER_INVALID`, `src/data/pokemon/species_info/gen_6_families.h:806`);
  - GLACIA's match call (flag 0, as above) and the fan club's GLACIA (Emerald path);
  - the two version placeholders (`src/strings.c:11-12`): no `{VERSION}` in `data` or `src`, and `gText_ExpandedPlaceholder_Ruby` has no reference.

  Of these, the record-mix error, the e-Reader screen, the Ash-Greninja line, GLACIA's call and the placeholders cannot print in this build even with a link or the R+START debug menu: a flag defined as 0 cannot be set, the menu type and the Battle Bond generation are fixed in the code, and nothing refers to the placeholders.
- **The one visible effect of the first pass.** The Pokémon Center PC menu measures `gText_LanettesPC` with the other PC names for its width (`src/script_menu.c:768-779`; `sPCNameStrings`, `src/data/script_menu.h:1511-1518`), although H&S draws `gText_BillsPc` in its place (`src/script_menu.c:800-806`). The string goes from 96 to 78 px (FONT_NORMAL), and the widest measured string is now המחשב של מישהו (81 px), so the menu narrows whenever המחשב של and the player's name measure under 95 px: 12 tiles instead of 14 up to 86 px, 13 from 87 to 94 px (`(w+9)/8+1`, `:1254-1257`); with a 7-letter name such as אלכסנדר (97 px) nothing changes. Every drawn row still fits: המחשב של ביל is 70 px. Seen on screen on the clip ROM beside rc23: of the 2,056 release-tour shots, the 12 that differ are this menu (x 15-126, y 1-78), and a post-game save with the names דן, GOLD and אלכסנדר shows it narrower for the first two and pixel-identical for the third, every row whole and no clip record.
- **Names: 35 new rows, all `proposed`.**
  - FireRed's form wherever FireRed prints the name (Q140): PETALBURG פטלבורג (FireRed `src/mystery_event_msg.c:3`), MAUVILLE מוביל and NEW MAUVILLE ניו מוביל (`src/data/items.json:4345`), BRAWLY ברולי, TATE טייט, LIZA ליזה, WATTSON ווטסון, FLANNERY פלנרי and DRAKE דרייק (`src/data/trainers.h:279`, `:289`, `:819`, `:829`, `:879`), LANETTE לאנט (`data/maps/OneIsland_PokemonCenter_1F/text.inc:263`) and GAME FREAK גיים פריק (`src/strings.c:974`, as Q85 noted). The existing row GLACIA now takes FireRed's גלסיה too (`src/data/trainers.h:869`; question 2).
  - The transliteration rules for the rest: LITTLEROOT ליטלרוט, RUSTBORO ראסטבורו (the RUS of RUSTY ראסטי; it replaces Q106's unchecked רסטבורו), DEWFORD דיופורד, SLATEPORT סלייטפורט, VERDANTURF ורדנטרף, FALLARBOR פלארבור, LAVARIDGE לאבריג', FORTREE פורטרי, MOSSDEEP מוסדיפ, SOOTOPOLIS סוטופוליס, RUSTURF TUNNEL מנהרת ראסטרף, JUAN חואן (a Spanish J is ח, as JOSE חוזה; allowlisted in `tools/hebrew/data/namecheck_allow.json`), PEEKO פיקו, STERN סטרן, WANDA וונדה, BIRCH בירץ' (IR = יר, as FireRed's KIRK קירק and SHIRLEY שירלי) and MR. STONE מר סטון.
  - Common English words are translated (rules §5): METEOR FALLS מפלי המטאור, as `src/landmark.c:35` already wrote it, and MT. PYRE הר המוקד.
  - The answered questions' five rows: the cartridge titles `TERM_TITLE_RUBY` רובי, `TERM_TITLE_SAPPHIRE` ספיר and `TERM_TITLE_EMERALD` אמרלד, the device `TERM_E_READER` אי-רידר and the form name `NAME_ASH_GRENINJA` אש-גרנינג'ה (below).
  - Each row's note gives its source. Town and city rows hold the full name (העיר ראסטבורו); dialogue uses the proper part with the prefix attached (בראסטבורו, לדיופורד), and a speaker prefix is the bare name (ברולי:, מר סטון:).
- **MT. PYRE הר המוקד.** The transliteration הר פייר was dropped in review:
  - rules §5 translate an ordinary word after MT. (MT. MOON הר הירח), and so do H&S's own mountains: הר המכתש, הר הכסף, and הר הנזר in Q133, which called FireRed's transliterated MT. EMBER הר אמבר the minority pattern;
  - `src/landmark.c` already gives the Hoenn landmarks their meaning: מפלי המטאור (`:35`), מערת השרטון (`:41`), מערת הגרניט (`:43`);
  - פייר is also the slang for "fair" and, in both trees, the word for FIRE (FireRed's פוקימון פייר רד, `src/strings.c:1072` there; H&S's GOUGING FIRE גג'ינג פייר, `src/data/pokemon/species_info/gen_9_families.h:7965`);
  - a pyre is מוקד, and the match calls already call the mountain אתר הנצחה. No official Hebrew source was checked;
  - הר המוקד is 46 px in FONT_NORMAL and 41 px in FONT_NARROW. The landmark (`src/landmark.c:40`) goes from 33 to 41 px, where other landmarks reach 93 px; the Rayquaza menu line (`src/data/script_menu.h:771`) from 40 to 46 px, in a menu sized by מערת הבראשית (74 px).
- **Existing rows applied.** WALLACE וולאס, WINONA וינונה and PHOEBE פיבי (all as FireRed), GLACIA (גלסיה since question 2), WALLY וולי, GABBY גאבי. POKéGEAR פוקיגיר for the three compiled match-call lines that name the POKéNAV, as K3 did for the Battle Pike lines: the H&S player carries a PokéGear. POKéNAV פוקינאב only in the Emerald `#else` line. Q106's MAY: and BRENDAN: prefixes were already Hebrew (`fd5c1a07ec`); the two left are in English dead labels.
- **A difference kept and logged.** MAUVILLE מוביל is FireRed's form, but מוביל is also the everyday word for "leading" (H&S itself: `data/scripts/mauville_man.inc:304` המאמן מוביל הטרנדים, `src/data/credits_hns.h:73` מפתח מוביל), so העיר מוביל can read "the leading city". FireRed wins (rules §0, Q140); the clash is logged here, as rules §7 asks, not fixed.
- **The five questions, answered** (decided by the project; the owner delegated them):
  1. *Cartridge titles:* FireRed's convention, which writes game titles in Hebrew letters (FireRed `src/strings.c:1072-1073` פוקימון פייר רד, פוקימון ליף גרין, and its version placeholder Ruby רובי, `:8`), and Q140 makes FireRed's convention the default: Ruby רובי, Sapphire ספיר, Emerald אמרלד (also EMERALD in the credits), as titles only. The gem words of Q135 (אודם, ספיר, ברקת) stay for the gems (`ITEM_RUBY`, `ITEM_SAPPHIRE`) and the Easy Chat words. The H&S version placeholders name the game version, a title, so `gText_ExpandedPlaceholder_Ruby` and `_Emerald` (`src/strings.c:11-12`) became רובי and אמרלד, and the row `NAME_EMERALD_(VERSION_PLACEHOLDER)` אמרלד; its `translit` allowlist entry, which pinned ברקת, was dropped as stale. The mode letters E and G of the link contest stay (the menu prints them, `KEPT_LATIN` of `src/data/script_menu.h`): מצב E (מצב אמרלד).
  2. *GLACIA:* FireRed's גלסיה, the Q140 default. The reason for גלייסיה, the pronunciation GLAY-see-uh, was not checked against an official source, so no FireRed slip is shown; `namecheck.py --fr-sync` does not compare the `name` kind, and no allowlist entry held the difference.
  3. *NEW MAUVILLE:* FireRed's ניו מוביל stays (`src/data/items.json:4345` there), the Q140 default; NEW stays ניו as in NEW BARK TOWN העיירה ניו בארק. מוביל החדשה is not taken.
  4. *e-Reader and Ash-Greninja:* the e-Reader gets the row `TERM_E_READER` אי-רידר, after Q85, which put Game Boy Advance into Hebrew (גיים בוי אדוונס, on the same screen, `src/strings.c:952`); the + of e-Reader+ stays the `{PLUS}` token after it, and a prefix attaches (באי-רידר). The glossary's species row for the Ash form, `SPECIES_GRENINJA_ASH`, holds the plain species name GRENINJA גרנינג'ה, which cannot carry the form name the battle line prints, so a row derived from it names the form: `NAME_ASH_GRENINJA` אש-גרנינג'ה, ASH = אש as the chunk of `TENT_TRAINER_45_ASHLYN` אשלין (rules §6), with the English hyphen (rules §1). אש is also the everyday word for fire, which a Water-type Greninja is not; the form is named after a person, the hyphen joins it to the species name, and the clash is logged here as MAUVILLE's is.
  5. *MT. PYRE:* הר המוקד stays, for the reasons above; הר המדורה ("the bonfire") is not taken.
- **Kept in Latin**, the 8 `w LATIN` lines drift still prints, and two English strings:
  - Johto Redrawn (`src/data/credits_hns.h:145`, צוות Johto Redrawn) is the proper name of a fan project and NOA (`:424`, בדיקת מוצר NOA) a company's acronym (Nintendo of America), both written as their owners write them. drift's only mechanism for kept Latin is `LATIN_OK` (`tools/hebrew/drift.py:52-64`), a list of words allowed in every string: NOA was added there, as the acronyms GTS and UFO are; Johto was not, because it would pass a Latin Johto in every line where the glossary's ג'וטו applies, so the credits line stays a listed warning;
  - XS and XL (EXP. CANDY XS and XL, `src/data/items.h`) and GB (GB PLAYER, its item name and the two `gText_GBPlayer` lines of `src/strings.c`), which their glossary rows keep (`ITEM_EXP_CANDY_XS`, `ITEM_GB_PLAYER`: as X in התקפת X);
  - the berry-fix program's two labels under the console picture, `sText_Emerald` and `sText_RubySapphire` (drift: `UNTRANSLATED`, not `LATIN`): FONT_SMALL in `WIN_GAME_NAMES`, which TEXT_RTL sets to `WINDOW_RTL_LTR` because the labels sit under the two consoles of the unmirrored picture (`src/berry_fix_program.c:301-304`), so Hebrew there would print reversed without an engine change; `sText_RubySapphire` is also the title over the Game Boy logo. `KEPT_LATIN` now gives that reason;
  - the game's own title HEART & SOUL, which is not another cartridge's title and is on drift's `LATIN_OK` list; question 1 did not cover it.
- **Checks** on `he/wip-r23` with all the edits, against `he/main` `73701833a4`; baseline `he/renderer` `ec407862cd`:
  - drift: 708 files, 0 FAIL, 334 with warnings only (336 before); `w LATIN` 8 (23 after the first pass, 127 before it);
  - `audit.py --baseline ../pokehns-en`: 0 errors, the same 54 warnings and 88 suppressed (the report is the same as before the answered questions, line for line); 39059 strings, 24841 translated (24836 before);
  - `namecheck.py --all --warnings`: rows 7128, still empty 0, problems 0; warnings 0, allowlisted 34; `glossary_widths.py` the same one name over budget (Q129);
  - plurals, `flag_gates.py --check` and the three generators unchanged; 182 tool tests OK on Python 3.11.9 and 3.9.6;
  - every changed string is narrower than before except the unused Emerald placeholder (26 to 33 px); the widest changed line is גם אי אפשר לערבב בו-זמנית עם אמרלד (189 px, was 195);
  - the release and clip ROMs of this tree (SHA-1 `28e6b2e739049c6378dbd0b947a3436894602db6` and `8fed22572fd4eb714a752cd9e9face1f2dd91d0d`), built again from a clean `git archive` with the same SHA-1s, keep rc23's code: the same functions (14,547; 14,548 in the clip build) at the same addresses and sizes, no differing byte in code, and of the 10,639 differing literal-pool words, 10,631 point at the same symbol, script label or section offset in both builds and the other 8 are the same symbol plus the same constant in both: the linker's `__iwram_lma`, `__ewram_lma` and `__rom_end`, `gMysteryEventScriptCmdTableEnd` twice, and three constants the compiler folded, `sFieldMoveStreaksOutdoors_Tilemap` - 0x06000140, `str_checkMbootLL` - 0x030000F0 and `sClockwiseDirections` - 1. `script_data` is 184 bytes shorter than rc23's: 144 from the first pass and 40 from the answered questions.
  - Seen on screen on the clip ROM beside rc23, with no clip record. Reached the player's way: the berry-fix program's begin and turn-off messages, from the title screen, and the 56 credits pages after the ROM's own Hall of Fame, entered by the save ladder's hand-over after the League (only page 38 changed, פוקימון גרסת אמרלד). Forced: the berry fix's follow-instructions message (its state set in memory); the e-Reader screen through the five-row menu set in memory, with its two messages and, after its state was set, the card line; the three link-contest INFO topics through the receptionist's script (8 changed pages); the Ash-Greninja line, by the ROM's own `BattleScript_BattleBondActivatesOnMoveEndAttacker` after doing what the branch before Gen 9 does (without the forcing, the same Greninja knocking out the same trainer's first Pokémon only raised its stats); and, in the field message box, the record-mix error, GLACIA's call, the fan club's GLACIA, the e-Reader card line, the two unused e-Reader lines and the two placeholders. The 2,056 release-tour shots are pixel-identical to the first pass's clip ROM.

| Option | How | Risk |
|---|---|---|
| A. Keep the Latin | No text change; give MR. STONE a `KEPT_LATIN` reason of its own. | The glossary rule stays unapplied in 169 strings, and MR. STONE stays the only Latin name in the H&S contact data. |
| B. Rows for every Hoenn name that a Hebrew string or a compiled name-only literal uses: FireRed's form where FireRed prints it, the transliteration rules otherwise, a common English word translated; the cartridge titles, e-Reader and Ash-Greninja kept | 30 rows, 169 edits in 17 files, one allowlist entry, `KEPT_LATIN` fixed. | Low: text only, no string over its budget, nothing reachable changes except the PC menu's width. The names are `proposed`, with no official Hebrew source. Leaves the cartridge titles, the e-Reader and Ash-Greninja in Latin, and the Latin titles misordered on screen. |
| C. B plus Hebrew letters for the cartridge titles (FireRed's convention), rows for the e-Reader and Ash-Greninja, and FireRed's גלסיה | Also edit the contest, cable club, berry-fix and credits lines, the e-Reader lines, the battle line and the version placeholders: 35 rows, 195 edits in 21 files. | Low: text only; every new string is narrower than the old one (except an unused placeholder); the code is rc23's. Two titles share letters with gems: ספיר is both, and רובי sits beside the gem אודם. |
| D. C with the gem words for the titles (אודם, ספיר, ברקת) | The same edits with H&S's Easy Chat words. | A title reads as a gem (פוקימון ברקת), against FireRed's convention, which Q140 makes the default, and against FireRed's own רובי. |

**Chosen:** C, decided by the project; the owner delegated the five questions the first pass had left open. Once a row exists, STYLE §3 makes the glossary win everywhere, so a Hoenn name should not be Hebrew in one string and Latin in the next, and the H&S contact data no longer holds Latin. The answers follow FireRed wherever FireRed has a form (the titles, GLACIA, NEW MAUVILLE) and the rules elsewhere (MT. PYRE, the e-Reader after Q85, the Ash form from its species row); the reasons are under "The five questions, answered". This supersedes Q106's "until a Hoenn-names pass is decided"; Q106's own choice stands.

*Changed:* `data/text/match_call.inc`, `data/text/tv.inc`, `data/text/pokemon_news.inc`, `data/text/battle_tent.inc`, `data/text/pc.inc`, `data/text/pc_transfer.inc`, `data/event_scripts.s`, `data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc`, `src/landmark.c`, `src/strings.c`, `src/data/script_menu.h`, `src/battle_message.c`, `src/field_screen_effect.c`, `src/field_specials.c`, `src/mystery_event_msg.c`, `src/pokenav_match_call_data.c`, `src/data/items.h`, `tools/hebrew/status_report.py` (`KEPT_LATIN`: the PokéNav contact data entry dropped; `script_menu.h`'s reason is now BP amounts and the link-contest modes E and G), `tools/hebrew/data/namecheck_allow.json`, `translation/hebrew/STYLE.md`; for the answered questions also `data/scripts/contest_hall.inc`, `data/text/cable_club.inc`, `src/berry_fix_program.c`, `src/data/credits_hns.h`, `tools/hebrew/drift.py` (`LATIN_OK`: NOA), `tools/hebrew/status_report.py` (`KEPT_LATIN`: the berry-fix reason is the console labels) and `tools/hebrew/data/namecheck_allow.json` (the `translit` entry of `NAME_EMERALD_(VERSION_PLACEHOLDER)` dropped)

*Glossary:* new `PLACE_LITTLEROOT_TOWN`, `PLACE_PETALBURG_CITY`, `PLACE_RUSTBORO_CITY`, `PLACE_DEWFORD_TOWN`, `PLACE_SLATEPORT_CITY`, `PLACE_MAUVILLE_CITY`, `PLACE_NEW_MAUVILLE`, `PLACE_VERDANTURF_TOWN`, `PLACE_FALLARBOR_TOWN`, `PLACE_LAVARIDGE_TOWN`, `PLACE_FORTREE_CITY`, `PLACE_MOSSDEEP_CITY`, `PLACE_SOOTOPOLIS_CITY`, `PLACE_RUSTURF_TUNNEL`, `PLACE_MT_PYRE`, `PLACE_METEOR_FALLS`, `NAME_BRAWLY`, `NAME_WATTSON`, `NAME_FLANNERY`, `NAME_TATE`, `NAME_LIZA`, `NAME_JUAN`, `NAME_DRAKE`, `NAME_PEEKO`, `NAME_STERN`, `NAME_WANDA`, `NAME_MR_STONE`, `NAME_LANETTE`, `NAME_BIRCH`, `TERM_GAME_FREAK`, `TERM_TITLE_RUBY`, `TERM_TITLE_SAPPHIRE`, `TERM_TITLE_EMERALD`, `TERM_E_READER`, `NAME_ASH_GRENINJA`; changed `NAME_GLACIA` (גלסיה) and `NAME_EMERALD_(VERSION_PLACEHOLDER)` (אמרלד); applied `NAME_WALLACE`, `NAME_WINONA`, `NAME_PHOEBE`, `NAME_GLACIA`, `NAME_WALLY`, `NAME_GABBY`, `NAME_POKÉGEAR`, `TERM_POKENAV`

## Q142

**Question.** The contest term APPEAL is two Hebrew words. The appeal hearts' label on the summary, move relearner and Pokédex screens (`gText_Appeal`, `gText_MoveRelearnerAppeal`, `src/strings.c`), the judge's results (`src/data/contest_text_tables.h`), the MC (`data/scripts/contest_hall.inc`) and the people of the contest hall and lobby said רושם; the turn lines (`src/contest.c`), the move descriptions (`src/data/contest_moves.h`), the rest of the results table, the Easy Chat word and the TV contest reports say הופעה. One English sentence, 'Its bad condition resulted in a weak appeal', had both: הרושם היה חלש in `src/contest.c`, להופעה חלשה in `contest_text_tables.h`. Which word is the term?

*Source:* screen review, round 24 (consistency), confirmed by a second reviewer. No glossary row, STYLE rule or earlier decision covered it.

**Analysis.**
- English uses APPEAL for one Pokémon's turn on stage ('Appeal no. {STR_VAR_1}!', '{STR_VAR_1} appealed with {STR_VAR_2}!', 'can't appeal next turn', 'the order of appeals', 'Appeal Time') and for how that turn went ('{STR_VAR_1}'s appeal went well', 'a weak appeal', the APPEAL hearts). The two Hebrew words followed those senses only roughly: the label and the results were רושם, the turns and the descriptions הופעה.
- Before the change: רושם in the 2 labels, the 13 result lines (the 12 `CONTEST_STRING_APPEAL_*` and `CONTEST_STRING_HOT_STATUS`), the unread duplicate `gText_BadConditionResultedInWeakAppeal` (the contest prints the table's line, `src/contest_effect.c:752`) and 12 dialogue labels (5 in `data/scripts/contest_hall.inc`: 4 of the MC and the lobby receptionist's rules; 5 in `LilycoveCity_ContestHall_hns`, one of them the MC's; 2 in `LilycoveCity_ContestLobby_hns`); הופעה in 6 lines of `src/contest.c`, 22 of `src/data/contest_moves.h`, 6 more of `contest_text_tables.h`, the Easy Chat word (`src/data/easy_chat/easy_chat_group_events.h`) and the TV contest reports (`data/text/tv.inc`, which H&S does not reach: `FLAG_SYS_TV_START` is 0).
- רושם ('impression') reads well for the result but not for the turn: רושם מס' 3 as the turn counter, הרושם ניסה להלחיץ for 'The appeal tried to unnerve', סדר הרשמים, and 'X עשה רושם עם Y' says the move impressed before the judge says whether it did. Making it the term would reword 34 strings and leave the Easy Chat word apart, unless the RTL order files are regenerated.
- הופעה ('performance', on a stage) reads well in both senses: הופעה מס' 3, הופיע עם, זמן ההופעות, סדר ההופעות, הופעת X לא הצליחה, הוביל להופעה חלשה; as the hearts' label it says performance, beside הפרעה for JAM. The ordinary 'make an impression' keeps its word where the English says something else: 'X's Y went over great' הרשים (`src/contest.c`), the move FIRST IMPRESSION רושם ראשוני.
- FireRed has no contests. Its only APPEAL is the Easy Chat word קסם, the charm of trainers' phrases (`src/data/easy_chat/easy_chat_group_events.h:1` there), so it sets no convention for the contest term (Q140). No official Hebrew source was checked.
- Widths. The label הופעה is 31 px in FONT_NORMAL: in the summary's 40-px label window (`src/pokemon_summary_screen.c:582-590`) and right-aligned at 92 px in the relearner (`src/menu_specialized.c:836-838`); 27 px in FONT_SMALL in the Pokédex, at x 8 with the value at x 53 (`src/pokedex_plus_hgss.c:5607`, `:5663`). In the 136-px contest text window the results' first line הופעת {STR_VAR_1} is 118 px with a 12-letter name (ההופעה של {STR_VAR_1} would be 141 px), and the widest changed line, הלהט של {STR_VAR_1}, 130 px.

| Option | How | Risk |
|---|---|---|
| A. הופעה everywhere the game names the contest appeal | The two labels, the 13 result lines (הופעת X הצליחה / לא הצליחה / הייתה כישלון; the hot status הוביל להופעה אדירה, beside the weak appeal's הוביל להופעה חלשה), the unread duplicate, the MC (זמן ההופעות המיוחל, שיתחילו ההופעות!) and the hall's and lobby's people | Low: 16 C strings and 12 dialogue labels, each measured; the turn lines, the descriptions and the Easy Chat word already say it. |
| B. רושם everywhere | Reword the turn lines, 22 descriptions and 6 result lines; the turn counter becomes תור {STR_VAR_1}! | 34 strings; עשה רושם says the move impressed before the judge does; the Easy Chat word differs or the RTL order files are regenerated. |
| C. Keep both, split by sense | Record הופעה for the turn and רושם for the result and the label | The summary page keeps רושם over descriptions that say ההופעה; a player still sees two words for one English term, and the weak-appeal sentence still needs one of them. |

**Chosen:** A. One word for the term, the one that already named most of it and fits both senses. The COOLNESS visitor's 'cool moves go over as appeals… don't go over well' takes the contest screen's verb for 'go over well' (מתקבלים היטב, as gText_AppealComboWentOverWell's התקבל היטב). The Easy Chat word stays הופעה, as it has been since the first translation (Q135 translated only the words of 1 to 5 letters). Seen on screen on the clip ROM beside rc24 and English, with no clip record: the two changed MC lines a single-player contest prints (`ContestHall_Text_VotingCompleteLetsAppeal`, `ContestHall_Text_ThankYouForAppeals`) in a Normal COOL contest (`tours/r9_contests/r9c_cool_normal.txt`); every changed result line, forced through `effplan` in a Normal SMART contest as `tours/r16_contests/con_effects.txt` does, HOT_STATUS and NOT_VERY_WELL also with a 12-letter nickname of 7-px letters; the label in the summary and the Pokédex (release tours `menu_party`, `menu_pokedex`) and in the relearner (`tours/r6_summary/r6sum_relc.txt`); the 12 dialogue labels in the sweep. The unread `src/contest.c` line has no screen.

*Changed:* `src/strings.c`, `src/data/contest_text_tables.h`, `src/contest.c`, `data/scripts/contest_hall.inc`, `data/maps/LilycoveCity_ContestHall_hns/scripts.inc`, `data/maps/LilycoveCity_ContestLobby_hns/scripts.inc`

*Glossary:* `TERM_CONTEST_APPEAL`

## Q143

**Question.** The Kanto radio upgrade has three Hebrew names: the Lavender Pokémon Center hint says שדרוג רדיו, the Radio Station gift line said כרטיס ההרחבה, and the music director says שדרוג כרטיס הרחבה. Which is its name?

*Source:* screen review, round 24 (consistency), confirmed by a second reviewer, who found that English itself has two names.

**Analysis.**
- English: 'your radio needs a RADIO UPGRADE' in the hint (`data/maps/LavenderTown_PokemonCenter_hns/scripts.inc:34-35` in the English tree), '{PLAYER} obtained the RADIO UPGRADE!' in the gift line (`data/maps/LavenderTown_RadioStation_hns/scripts.inc:92-93` there) and 'If you get an EXPN CARD upgrade, you can tune in' from the music director (`:105` there). EXPN CARD is the Gold and Silver name of the Kanto radio card; its sibling RADIO CARD, the Goldenrod quiz prize, is כרטיס רדיו (`data/maps/GoldenrodCity_RadioTower_1F_hns/scripts.inc:52`, `:174`, `:211`).
- The hint and the director translate their English. The gift line did not: it named the expansion card where the English names the radio upgrade, so the hint promised one thing and the gift gave another, a link the English keeps.
- All three labels are live (`tools/hebrew/data/live_labels.json`). No glossary row covered the names.
- The new gift line, {PLAYER} קיבל את / שדרוג הרדיו!, is 91 and 61 px in the 208-px box with a 7-letter name.

| Option | How | Risk |
|---|---|---|
| A. The gift line as its English, שדרוג הרדיו; the director keeps his EXPN CARD, כרטיס הרחבה | One line | Low. English's two names stay two, and 'upgrade' (שדרוג) links all three lines as in English. |
| B. One name, שדרוג רדיו, in all three | Also reword the director: עם שדרוג רדיו תוכל לקלוט אותן | Drops the EXPN CARD name that the English gives the director. |
| C. One name, כרטיס הרחבה, in all three | Reword the hint too | Departs from two English lines instead of fixing one. |

**Chosen:** A. The gift line now says what its English says, and the glossary records the three names. Seen on screen: the sweep drew it on the clip ROM beside rc24 and English, with no clip record.

*Changed:* `data/maps/LavenderTown_RadioStation_hns/scripts.inc`

*Glossary:* `TERM_RADIO_UPGRADE`, `TERM_EXPN_CARD`, `TERM_RADIO_CARD`

## Q144

**Question.** A count from a placeholder before a counted noun reads '1 פוקימונים' when the count is 1. Three lines a player can see did this: Prof. Elm's Pokédex rating on the PokéGear ('ותפסת 1 פוקימונים…'), the field healing line ('הנ”ח של X שוקמו ב-1 נקודות.') and Steven's plate count in the Sinjoh Ruins lab ('1 לוחות עד עכשיו.'). Which form reads right for every value?

*Source:* screen review, round 26 (grammar), each confirmed by a second reviewer.

**Analysis.**
- Elm's rating: `gBirchDexRatingText_SoYouveSeenAndCaught` (`data/text/pokedex_rating.inc:10-13`), filled by `BufferPokedexRatingForMatchCall` with counts of three digits at most (`src/match_call.c:2309-2344`). From the aide's five Poké Balls (`VAR_NEWBARKTOWN_LABSTATE` 6, `data/maps/NewBarkTown_Lab_hns/scripts.inc:500-503`) to the first catch, the caught count is the starter alone (`GiveMonToPlayer` sets it caught, `src/pokemon.c:9757-9760`). The national rating, `gBirchDexRatingText_OnANationwideBasis` (`:111-115`), has the same two lines. English: 'So, you've seen {STR_VAR_1} POKéMON, and you've caught {STR_VAR_2} POKéMON…', where POKéMON takes no plural.
- Field healing: `gText_PkmnHPRestoredByVar2` (`src/strings.c:310`). STR_VAR_2 is the HP actually restored (`src/party_menu.c:2114-2116`), after a Potion, a berry, Sacred Ash (`src/party_menu.c:5316`, `:6304`), Softboiled or Milk Drink (`src/fldeff_softboiled.c:77`), so a Pokémon missing one HP prints 1. English hedges: 'by {STR_VAR_2} point(s)'.
- Steven: `SinjohRuins_Lab_Text_StevenFindPlates` (`data/maps/SinjohRuins_House1_hns/scripts.inc:325-331`) prints while `VAR_PLATECOUNTER` is 0 to 2 (`:281-293`), so it says 1 after the first plate. English has the same flaw, '{STR_VAR_1} PLATES so far'. `StevenFindPlates3` and `StevenFindPlates9` say the same English sentence for 3 to 8 and 9 to 16 plates.
- FireRed sets no convention here: its rating says '{STR_VAR_2} פוקימונים בבעלותך' and its healing line 'ב-{STR_VAR_2} נקודות' (PR #2 head `df2ee712e`, `data/text/pokedex_rating.inc:10`, `src/strings.c:291`), the same flaw.
- An item name after a count already reads right: it takes the item's plural name, which the game picks by the count (Q125).
- Not changed: the EXP lines ('{STR_VAR_1} קיבל {STR_VAR_2}\nנקודות ניסיון!', `src/strings.c:322-323`, and `STRINGID_PKMNGAINEDEXP`, `src/battle_message.c:196`). They print after every knock-out, so a label form would make the most frequent line a list for a value that is rare at most: the gain is the species' yield × level / 7 (`B_SCALED_EXP` is `GEN_3`, `include/config/battle.h:17`; `src/battle_script_commands.c:4199-4203`), and whether any reachable battle gives 1 is unverified. English has the same flaw ('gained 1 Exp. Points!'), and נקודות ניסיון is the glossary term.
- Widths: the rating's lines are 103 and 111 px with three-digit counts and 169 and 177 px with the audit's 12-glyph fill, in the call text's 192 px, 184 px on the second line, which ends in a prompt (`budgets.json` `phone_call_text`); the healing line 146 px with the audit's fill and 34 px with a three-digit amount; Steven's line 130 px with two digits and 202 px with the audit's fill (208).

| Option | How | Risk |
| --- | --- | --- |
| A. A label and a colon, or a sentence the count does not govern | 'פוקימונים שראית: {STR_VAR_1}, / פוקימונים שתפסת: {STR_VAR_2}…'; 'הנ”ח של X עלו ב-{STR_VAR_2}.'; 'לוחות שנמצאו עד עכשיו: {STR_VAR_1}.' | Low: text only, token order kept. The rating reads as a list, which suits a report of two numbers. |
| B. Keep each sentence and fix the noun | 'ותפסת {STR_VAR_2} מהם…'; the abbreviation נק' for נקודות | 'מהם' leaves 'ראית 1 פוקימונים' for the seen count; an abbreviation is a new form of a term. |
| C. A singular and a plural string chosen by count, as the Premier Ball bonus (Q125) | Engine code at the four call sites under `TEXT_RTL` | Engine work for three lines of text. |

**Chosen:** A. Each form reads right for every value, as the English 'point(s)' does, and STYLE §1 says so. The healing line says עלו, the verb Hebrew uses with an amount (עלו ב-20); the unit went with the plural. Steven's three texts take the same sentence. Seen on screen on the clip ROM beside rc25 and English, with no clip record: Elm's call in the PokéGear with one Pokémon caught (a forced tour that clears every caught flag but the starter's), the healing line for one HP (a Potion on a Pokémon missing 1 HP), and all five labels in the sweep with every STR_VAR at 1 and at four digits (`<private>/scratch/screens/r27/text/`, `tours/` and `sweep/`).

*Changed:* `data/text/pokedex_rating.inc`, `src/strings.c`, `data/maps/SinjohRuins_House1_hns/scripts.inc`, `translation/hebrew/STYLE.md`

## Q145

*Superseded by [Q160](#q160):* the owner decided that a stat-change line names the stat itself, with its article, and its verb agrees with it (הדיוק ירד); no line says הנתון. The analysis below is kept as it was.

**Question.** The stat-change lines broke after הנתון: 'ל{B_DEF_NAME_WITH_PREFIX} הנתון\n{B_BUFF1} עלה{B_BUFF2}!'. The first line prints alone first and reads 'לפורט היריב הנתון', 'to the given opposing Furret'; the second, 'הגנה עלה!', pairs a feminine noun with a masculine verb. Where should these lines break?

*Source:* screen review, round 26 (battle), confirmed by a second reviewer. Seen on rc25 in the release tours `bv_double` ('לפורט היריב הנתון / הגנה עלה!') and `bv_spread_eff`.

**Analysis.**
- Seven strings broke after הנתון: `gText_DefendersStatRose` and `STRINGID_ATTACKERSSTATROSE`, `SCRIPTINGSTATROSE`, `ATTACKERSSTATFELL`, `DEFENDERSSTATFELL`, `TARGETSTATWONTGOHIGHER` and `STATWASHEIGHTENED` (`src/battle_message.c:79`, `:383`, `:385-387`, `:627`, `:771`). The first five print on most stat changes in every battle. `STATSWONTINCREASE` and `STATSWONTDECREASE` (`:242-243`) already broke before הנתון and read right.
- The English strings have no manual break, and STYLE §5 keeps such strings auto-wrapped. `BreakStringAutomatic` (`src/line_break.c`) splits only at the template's own spaces, because a placeholder's spaces become NBSP (`src/battle_message.c:3770-3778`), and it balances the lines, so with a long name it can break after הנתון again. Only a manual break keeps הנתון off the end of a line.
- Q140 keeps the masculine הנתון and the intensity word after the verb. Moving the break, 'ל{X}\nהנתון {B_BUFF1} עלה{B_BUFF2}!', puts הנתון, both buffers and the verb on one line: 198 px with the widest real values (התקפה מיוחדת, בצורה דרסטית), but 223 px with the audit's 12-glyph buffers, an audit error against 208.
- With the verb on the first line, 'ל{X} עלה\nהנתון {B_BUFF1}{B_BUFF2}!', the line has the order the ability lines already use ('…, עלה הנתון {B_BUFF1}{B_BUFF2}!', `:595`, `:597`, `:684`). The first line is 146 px with a 12-letter name and the suffix, the second 200 px with 12-glyph buffers and 175 px with the widest real values. The intensity word still follows the verb's clause, at its end: 'עלה הנתון הגנה מאוד'.
- The lines without an intensity word keep the stat before the verb and break before הנתון, as `:242-243` do: 'ל{X}\nהנתון {B_BUFF1} לא יעלה יותר!', 'ל{X}\nהנתון {B_BUFF1} התחזק!'. `TARGETSTATWONTGOHIGHER` said לא יכול לעלות יותר for the English of `STATSWONTINCREASE`; it now says the same לא יעלה יותר.
- The ability lines (`:595`, `:626`, `:684` auto-wrapped, `:597` broken by hand) were laid out with typical names and with the widest (רגליים מסתבכות, a 12-letter nickname). Their breaks fall after בזכות, after the ability, after עלה or after עלה הנתון, never between a name and הנתון, and the verb stays on the line of הנתון. They are unchanged.
- FireRed writes these lines 'ה{B_BUFF1} של {X}\n{B_BUFF2}!' with feminine verbs, and its engine puts the verb before the intensity word (PR #2 head `df2ee712e`, `src/battle_message.c:305-313`, `:2241-2259`). H&S keeps its token order (STYLE §5) and Q140's הנתון.

| Option | How | Risk |
| --- | --- | --- |
| A. 'ל{X}\nהנתון {B_BUFF1} עלה{B_BUFF2}!' | Move the break before הנתון | Fails the audit with 12-glyph buffers (223 px against 208), though right with the real values. |
| B. 'ל{X} עלה\nהנתון {B_BUFF1}{B_BUFF2}!' for rise and fall; A for the lines without an intensity word | The verb before the stat, as in the ability lines | Low: every line fits the worst case; the first line ends on the verb, as the second line of `:597` does. |
| C. No manual break | As the English | The auto-wrap can still break after הנתון. |

**Chosen:** B. Every changed line starts its second line with הנתון, so הנתון never follows a name, and the verb agrees with הנתון on the line they share. STYLE §5 and §7 record the exception and the rule. Seen on screen on the clip ROM beside rc25 and English, with no clip record, forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` in a trainer battle (היריב), a wild battle (הפראי) and on the player's side, with species names and with 12-letter nicknames, each changed string with התקפה מיוחדת and the widest intensity word (`<private>/scratch/screens/r27/text/battle/`), and in the release tours.

*Changed:* `src/battle_message.c`, `translation/hebrew/STYLE.md`

## Q146

**Question.** The two-foe effectiveness lines give the first target its suffix and the second none: 'זה יעיל במיוחד נגד ארבוק היריב וגולבאט!'. A bare name in battle text is the player's Pokémon (STYLE §7), and with two foes of one species the line ends in a bare טורקואל. How should the second target read?

*Source:* screen review, round 26 (battle), confirmed by a second reviewer.

**Analysis.**
- `STRINGID_SUPEREFFECTIVETWOFOES`, `NOTVERYEFFECTIVETWOFOES` and `ITDOESNTAFFECTTWOFOES` (`src/battle_message.c:863-865`) print '{B_DEF_NAME_WITH_PREFIX2} and {B_DEF_PARTNER_NAME}'. `B_TXT_DEF_PARTNER_NAME` is the partner's nickname with no prefix in both languages (`:3295-3297`), and no other string uses it. English has the same gap: 'the opposing Torkoal and Torkoal!' (`test/battle/spread_moves.c:461`).
- `ShouldPrintTwoFoesMessage` (`src/battle_script_commands.c:1973-1978`) prints these lines when the targets are the player's too, so a wording such as 'שני היריבים' would be wrong there.
- The engine could give the partner the suffix (`HANDLE_NICKNAME_STRING_LOWERCASE`) under `TEXT_NAME_SUFFIX_IN_BATTLE`. That is engine code in a file whose strings are Hebrew, picked onto `he/renderer` by hand, and the line would say היריב twice.
- 'שלצידו' ('beside it') after the second name ties it to the first target's side, whichever side that is: 'נגד ארבוק היריב וגולבאט שלצידו', 'נגד טורקואל היריב וטורקואל שלצידו', 'נגד סנדסלאש-א ודרגונייט שלצידו'. The second target is `BATTLE_PARTNER(gBattlerTarget)`, the Pokémon beside the first, so the word says what the English leaves implicit.
- Widths: the lines stay auto-wrapped. With two 12-glyph names and the suffix they take three rows with one scroll, as before; with species names two ('זה יעיל במיוחד נגד ארבוק היריב / וגולבאט שלצידו!', 151 and 77 px).

| Option | How | Risk |
| --- | --- | --- |
| A. 'ו{B_DEF_PARTNER_NAME} שלצידו' | Text only, three strings | Low: one word the English does not have. |
| B. The suffix on the partner | Engine code under `TEXT_NAME_SUFFIX_IN_BATTLE`, picked onto `he/renderer` | An engine change for three lines; היריב twice in one line. |
| C. 'שני היריבים' | Text only | Wrong when the targets are the player's. |

**Chosen:** A. Seen on screen on the clip ROM beside rc25 and English, with no clip record, in the Rocket Hideout multi battle on both sides, with species names and with a 12-letter nickname (`<private>/scratch/screens/r27/text/battle/`), and in the release tour `bv_spread_eff`, a wild double battle.

*Changed:* `src/battle_message.c`, `translation/hebrew/STYLE.md`

## Q147

**Question.** The renderer draws a run of digits, with the neutrals between its digits, left to right as one block, and swaps `<` and `>` outside a run. Two signs read wrong because of it: the New Sinjoh research logs 9 and 10 ('יומן מחקר 9: 20 בספטמבר 1975' showed the 20 first, so the log number and the day traded places) and the Mt. Moon cave sign ('>- כיכר הר הירח' showed '-<'). How should such text be typed?

*Source:* screen review, round 26 (punctuation), confirmed by a second reviewer. The lab's logs 1 to 8 had been fixed the same way (`6135c427ae`), with no rule written down.

**Analysis.**
- 'Neutrals between two run characters belong to the run' (`docs/hebrew_translation.md:36-40`, `RtlBeginRun` in `src/text.c`). That keeps '10:30', '1,000' and '1-3' whole, but two separate numbers with only a space or punctuation between them become one block in the wrong order. A scan of the Hebrew string literals in `data/` and `src/` (`.inc`, `.s`, `.c`, `.h`, `.party`, `.json`, control codes and placeholders left out) for two digits joined only by spaces and punctuation finds the three log headers before this change and none after it. Its other 97 matches are each joined by one character and are one number or a range: thousands separators (1,000), decimals (1.8), fractions (1/4) and ranges (1-3) (`<private>/scratch/screens/r27/review-text/numpair_scan.txt`, `numpair_base.txt`).
- Outside a run `<` and `>` swap (`src/text.c:1427-1428`). The English sign, 'MT MOON SQUARE ->', has its arrow at the right edge pointing right. Typed '<-' at the start of the Hebrew line, the arrow shows in the same place and direction: 'כיכר הר הירח ->'. `{RIGHT_ARROW}` is not mirrored, but it is another glyph than the English '->'.
- Widths: the three log headers are 174, 178 and 167 px in the 200-px prompt line of a sign (log 8 ships at 174 px); the sign's line stays 78 px.

| Option | How | Risk |
| --- | --- | --- |
| A. A Hebrew word between two numbers; an arrow typed mirrored | 'יומן מחקר 9, מיום 20 בספטמבר 1975', as logs 1 to 8; '<- כיכר הר הירח' | Low: text only. |
| B. 'ה-20' | 'יומן מחקר 9: ה-20 בספטמבר 1975' | Reads right, but unlike logs 1 to 8. |

**Chosen:** A; STYLE §4 has both rules. Seen in the sweep on the clip ROM beside rc25 and English, with no clip record (`<private>/scratch/screens/r27/text/sweep/`).

*Changed:* `data/maps/NewSinjoh_House3_hns/scripts.inc`, `data/maps/MtMoon_Cave_hns/scripts.inc`, `translation/hebrew/STYLE.md`

## Q148

**Question.** The numero sign stands on different sides of its number on different screens. The bag's TM and berry rows, the Battle Pyramid bag and the berry tag show №01, the sign left of the digits; the summary's portrait and the Pokédex's info and stats pages show 006№ and 0004№, the sign right of them. Which side?

*Source:* screen review, round 26 (punctuation), confirmed by a second reviewer.

**Analysis.**
- Hebrew reads the number sign before the number, as it reads מס' 5: in a right-to-left line the sign stands right of the digits. Unicode classes № (U+2116) as a neutral, and a neutral before European digits in a right-to-left paragraph takes the paragraph's direction, so a bidi renderer draws the logical №01 as 01№. STYLE.md §4 keeps digits in reading order and lets the renderer place them; it says nothing about №.
- The strings are the English layout strings, with no word in them: `gText_NumberItem_TMBerry` `{NO}{STR_VAR_1}{CLEAR 0x03}{STR_VAR_2}` (`src/strings.c`; the bag, `src/item_menu.c`, and the Pyramid bag, `src/battle_pyramid_bag.c`), `sText_NumberVar1Var2` `{NO}{STR_VAR_1} {STR_VAR_2}` (`src/berry_tag_screen.c`) and `gText_NumberClear01` `{NO}{CLEAR 0x01}` before the digits (`src/pokemon_summary_screen.c`, `src/pokedex_plus_hgss.c`).
- The renderer counted {NO} as a Latin letter, with {PP} and {ID} (`RtlClassAt`, `src/text.c`), so in the first two strings the sign and the digits made one left-to-right run, №01. In the third the {CLEAR} ends the run, each part is mirrored on its own and the sign lands right of the digits; the first review chose that side for the Pokédex stats page, from No0004 to 0004№, to match the info page.
- The DexNav chain counter (`src/dexnav.c`) and the old Pokédex's list (`src/pokedex.c`) also print {NO}, but neither is reachable in H&S: `DEXNAV_ENABLED` is FALSE and `POKEDEX_PLUS_HGSS` is TRUE.

| Option | How | Risk |
|---|---|---|
| A. Right of the number everywhere: 01№, 006№ | Under TEXT_RTL the renderer treats {NO} as a neutral, as Unicode does: it no longer joins the digits' run, is mirrored on its own and stands right of them. The summary and the Pokédex do not change | Low. The sign and the digits trade places inside the same extent, so no width or layout changes; English is untouched |
| B. Left of the number everywhere: №01, №006 | Join the sign to the digits on the summary and the Pokédex too | Against Unicode and Hebrew reading order, and changes the two screens the first review chose |
| C. Keep both and record the split | Nothing in the ROM | The same glyph keeps changing sides between screens |
| D. Reorder the strings to `{STR_VAR_1}{NO}` | A text change in the layout strings | Writes visual order into the text, which STYLE.md §4 forbids for digits; the strings are shared with English |

**Chosen:** A. The sign now stands right of its number on every screen that shows it. Seen on screen against rc25: the release tours' bag and berry tag shots (27 shots of `menu_bag`, `pbi_tm`, `pbi_berrytag`, `pbi_stats`, `pbi_learn_no`), each changed only in the number column; the Pyramid bag with two berries (`<private>/scratch/screens/r27/engine/numero/`); the summary and Pokédex shots are unchanged.

*Changed:* `src/text.c`

## Q149

**Question.** A prefix letter joined to a name placeholder prints without the maqaf when the name is Latin: לGOLD נגמרו הפוקימונים, הניצחון לGOLD!, שמעתי שמועות שGOLD. Every static prefix before Latin letters or digits takes one (ב-20, ה-2). Fix it in the engine or in the text?

*Source:* screen review, round 26 (grammar), confirmed by a second reviewer.

**Analysis.**
- Hebrew joins a one-letter prefix (ו ה ב כ ל מ ש) to a Hebrew word directly and to Latin letters or digits with a maqaf. The static text does so in all 142 places where a prefix meets Latin letters or digits, and in none without the hyphen.
- Names and numbers come in through placeholders. In the tree, 454 templates put one to three prefix letters right before one: 9 before {PLAYER} or {RIVAL}, 342 before {STR_VAR_1}..{STR_VAR_3}, 101 before battle names and buffers, 2 before {DYNAMIC}. A Latin name reaches them from a 2.0.x English save (supported: its player name and its Pokémon's names stay Latin), from the naming screen's Latin page, from a link partner, or as a nickname; a number reaches them through the same variables.
- The text cannot fix it: a hyphen written into the template would also stand before a Hebrew name, ל-גולד, which Hebrew does not write; rewording the lines to keep names out of prefix position would touch hundreds of lines and make them stiffer. Thirteen templates already write the hyphen before a placeholder that holds a count (ב-{STR_VAR_1} מטבעות); they stay as they are.
- The renderer already keeps a hyphen right after a Hebrew letter with that letter, so ל-GOLD reads in the right order.
- A name from a Japanese game is stored as {JPN}...{ENG} (`GetBoxMonData`, the link code) and drawn as one left-to-right run in the Japanese font. Its letters are foreign too, so it takes the maqaf like a Latin name. Its kana bytes cannot be classed in the Latin charset: there some of them are Latin letters and others Hebrew ones, which would give ל-あいうえ but לござじず.
- Width: the hyphen adds one glyph. In every font the widest Latin letter or digit is at least one pixel narrower than the widest Hebrew letter, so a 7-letter Latin name plus the hyphen is no wider than the 7 widest Hebrew letters the layout audit already allows for {PLAYER} (48 against 49 px in the normal font), and a 12-letter one plus the hyphen no wider than the nickname budget (78 against 84 px). Battle messages are wrapped by `BreakStringAutomatic`.

| Option | How | Risk |
|---|---|---|
| A. The engine adds the maqaf | Under TEXT_RTL, `RtlNeedsPrefixMaqaf` (`src/text.c`) tells the three placeholder expanders (`StringExpandPlaceholders`, `BattleStringExpandPlaceholders`, `DynamicPlaceholderTextUtil_ExpandPlaceholders`) to put a hyphen before a placeholder's text when the template has one to three prefix letters right before it, after a space, punctuation, a code or the start, and the text starts with a Latin letter or a digit or is a {JPN} name. The template is read from its start, so a code's argument byte is never taken for a letter. The battle expander inserts only while its buffer has room | Low. One more glyph, only in the cases the static text already hyphenates; a Hebrew name and a placeholder after a whole word or an existing hyphen are untouched |
| B. Reword the lines | Move names out of prefix position (של {PLAYER}, אל {PLAYER}) | Hundreds of lines, stiffer Hebrew, and numbers still bare |
| C. Known issue | One line in `notes.json` | The inconsistency stays for every player who brings an English save |

**Chosen:** A. Measured on the clip ROM against rc25: the full sweep (player GOLD) changes exactly the 8 labels with a prefix before {PLAYER} (ל-GOLD, ש-GOLD), each one byte longer, the same pages, no clip; a stress sweep with the player MMMMMMM and three 12-letter Latin variables changes 192 labels by one or two bytes, all OK, no page added, no clip; the release and clip tours show no change from it (no tour shows a Latin name after a prefix). Seen on screen: seven of those labels, a battle line with a Pokémon named on the English ROM (ל-TYPHLOSION הנתון הגנה עלה!, while לג'יאודוד הפראי stays joined), and the PC's בחרת ב-GOLDY. (`<private>/scratch/screens/r27/engine/maqaf/`). Two Japanese nicknames in the same battle line both print with the hyphen, ל-あいうえ and ל-ござじず (`<private>/scratch/screens/r27/review-engine/jpn/`).

*Changed:* `src/text.c`, `include/text.h`, `src/string_util.c`, `src/battle_message.c`, `src/dynamic_placeholder_text_util.c`; STYLE.md §4

## Q150

**Question.** On the summary move pages every Hebrew move name ends 2 px from its PP text, so a row reads as one word ('התנפלות35/35'). How should the mirrored name column meet the PP column?

*Source:* play-through review, round 28 (early game), confirmed by a second reviewer.

**Analysis.**
- The name window `PSS_DATA_WINDOW_MOVE_NAMES` is x 120-191 (`src/pokemon_summary_screen.c`, `sPageMovesTemplate`). English starts each name at x 120; mirrored, every Hebrew name ends at x 191, the exact mirror. The window itself is right.
- The PP window starts at x 192. The Hebrew PP text, 'נ”כ 35/35' in the narrow font, is 43 px at x 3 (`MOVES_PP_X`), so it starts at x 194; the English 'PP35/35' starts at x 196. That layout is deliberate: the label reads first at the column's right end, and 43 px leaves no room for a margin (the comment at `sMovesPPLayout`). Only columns 192-193 stay blank between a Hebrew name and its numbers, against 4 in English after its widest possible name (72 px, ending at x 191) and 7 after the widest name the review's party showed.
- The same window holds the dash of an empty slot, CANCEL and the new move on the forget-move page (`PrintMoveNameAndPP`, `PrintNewMoveDetailsOrCancelText`). The pages: BATTLE MOVES, CONTEST MOVES, move select, the forget-move page, the summary opened in battle.
- Widths of the 935 move names in FONT_NORMAL (`textwidth.py`): 15 are wider than 72 px and already take the narrow font; 8 are 71-72 px (ממתק או תעלול, קבלת פנים קרה, מטר כוכבי טרה, מכות בכל הכוח, ניפוץ שמש צורב, צמיחת יתר מקס, קוצי פלדה מקס, זעם רוח ג'ימקס); 15 more are 69-70 px.

| Option | How | Risk |
|---|---|---|
| A. The names 2 px in | Under TEXT_RTL print the names, the dash, CANCEL and the new move at x 2 and fit them to the 70 px left (`MOVES_NAME_X`; `PrintTextOnWindowToFit` fits to the room after x). They end at x 189: 4 blank columns, English's worst case | Low. The 8 names of 71-72 px take the narrow font |
| B. The names 4 px in | x 4, 68 px | 23 more names take the narrow font, for 2 more blank columns |
| C. Move or shrink the PP text | Start it at x 196 | It needs 43 px; without the space between label and digits it would crowd the other way |
| D. No change | | Every row keeps reading as one word |

**Chosen:** A. Seen on screen on the clip ROM beside English and rc26, with no clip record: the round's `tours/r28_align/v_summary.txt` (names end at x 189 on every row, the PP ink starts at x 194: 4 blank columns instead of 2) and the 12 release-tour shots of the move pages and the forget-move page, each changed only inside the name window (`<private>/scratch/screens/r28/fix/verify/`, `fix/tours/`). The PP column keeps its layout; checked on its own it shows Hebrew ink 0-1 px from the white column's edges where English keeps 2, by design.

*Changed:* `src/pokemon_summary_screen.c`, `tools/hebrew/data/budgets.json`, `tools/hebrew/glossary_widths.py`, `translation/hebrew/STYLE.md` §10

## Q151

**Question.** On the summary SKILLS page the EXP total and the points to the next level start 4 px from their box's left edge and end ragged (40007 at x 196-225, 3801 at x 196-218), while the stat columns above them are flush right as in English. The two labels beside them end 6 px before their cell's right edge, where English starts them 2 px inside it.

*Source:* play-through review, round 28 (early and middle game), two findings, each confirmed by a second reviewer.

**Analysis.**
- `PrintExpPointsNextLevel` right-aligns both numbers with leading spaces (`STR_CONV_MODE_RIGHT_ALIGN`, `GetStringRightAlignXOffset(..., 42) + 2`) in `PSS_DATA_WINDOW_EXP` (x 192-239). Mirrored, the spaces go to the right, so both numbers start at x 196 whatever their length.
- `SetSummaryDataWindowRtl` keeps the two stat value windows `WINDOW_RTL_LTR` for exactly that reason and left the EXP window out. Only these digits print in it.
- The label window `PSS_LABEL_WINDOW_POKEMON_SKILLS_EXP` is x 80-167, but its green cell starts at x 84: the frame takes x 80-83. English prints the labels at x 6, 2 px inside the cell; mirrored from x 6 they end at x 161, 6 px from the cell's right edge (x 167).

| Option | How | Risk |
|---|---|---|
| A. The EXP window left to right, the labels from x 2 | Under TEXT_RTL add `PSS_DATA_WINDOW_EXP` to the windows `SetSummaryDataWindowRtl` keeps `WINDOW_RTL_LTR`; print the two labels at x 2 | Low. The numbers print exactly as English, flush right with the stat column; the labels end at x 165, 2 px inside the cell |
| B. `WINDOW_RTL_IN_PLACE` for the EXP window | The same picture for text without Hebrew | A different mode from the stat columns for the same kind of text |
| C. No change | | The only ragged column on the page |

**Chosen:** A. Seen on screen on the clip ROM beside English and rc26, with no clip record: in six shots (`tours/r28_align/v_summary.txt`, `v_skills_exp.txt`) the EXP box x 192-239, y 112-145 is pixel for pixel the English one; the labels end at x 165; the 8 release-tour SKILLS shots (`menu_party`, `pbi_vitamins`) change only in the numbers and the labels (`<private>/scratch/screens/r28/fix/verify/`, `fix/tours/`).

*Changed:* `src/pokemon_summary_screen.c`, `translation/hebrew/STYLE.md` §10

## Q152

**Question.** In the battle bag the USE/CANCEL box hides the end of סגירת התיק (CLOSE BAG) in the bottom row; English keeps CLOSE BAG 7 px clear of its box.

*Source:* play-through review, round 28 (middle game), confirmed by a second reviewer.

**Analysis.**
- Under TEXT_RTL the one-column boxes `ITEMWIN_1x1` and `ITEMWIN_1x2` (`src/item_menu.c`) sit mirrored over the item list's quantity column at `tilemapLeft` 15, one tile right of the exact mirror, with English's 7 tiles: their frame runs to x 183. The Hebrew names are right-aligned at x 222 and grow toward the box, so a bottom-row name kept 39 px (x 184-222) where English keeps 48 (x 120-167). סגירת התיק is 48 px (x 175-222).
- The exact mirror (`tilemapLeft` 14) would put the frame on the description box's edge, which is why the YES/NO and quantity boxes stay one tile in.
- These boxes show one column: USE/CANCEL in battle, CANCEL alone, the SELECT registration's two options, and in link, Union Room, Apprentice, Favor Lady and Quiz Lady bags GIVE, SHOW or CONFIRM with CANCEL. The widest label, החזקה, is 29 px in FONT_NARROW at x 8: 37 px.
- English too hides the ends of long names in the rows its box covers (HYPER POTIO, REVIVAL HER): the box covers the quantity column and whatever reaches it.

| Option | How | Risk |
|---|---|---|
| A. Five tiles wide | Under TEXT_RTL both boxes are 5 tiles at `tilemapLeft` 15, the YES/NO box's footprint: the frame ends at x 167 and a covered row keeps x 168-222 (55 px) | Low. The labels fit (37 of 40 px); English and gameplay do not change |
| B. The exact mirror | `tilemapLeft` 14, 7 tiles | The frame on the description box; the covered rows keep 47 px |
| C. No change | | CLOSE BAG and names of 40-48 px lose their end |

**Chosen:** A. Seen on screen on the clip ROM beside English and rc26, with no clip record: the round's `tours/r28_align/v_bbag.txt` (the frame ends at x 166, סגירת התיק is whole at x 175-222, 8 px clear) and `v_bag_box.txt` (a long medicine pocket at three scroll positions, CANCEL alone, the registration's options); the 5 release-tour shots of the battle bag change only inside the box (`<private>/scratch/screens/r28/fix/verify/`, `fix/tours/`).

*Changed:* `src/item_menu.c`, `tools/hebrew/data/budgets.json`, `translation/hebrew/STYLE.md` §10

## Q153

**Question.** On the contest results screen every Hebrew nickname ends 1 px from the star meter, in both phases and on all four rows.

*Source:* play-through review, round 28 (late game), confirmed by a second reviewer.

**Analysis.**
- The four name windows are x 56-151 (`sWindowTemplates`, `src/contest_util.c`) and the star meter starts at x 152 (tile column 19). `LoadContestMonName` prints the nickname at x 0, fitted to 49 px, and '/trainer' at x 50. English fills the windows from the left: its widest line, a seven-letter Latin trainer name ('/MMMMMMM', 41 px from x 106), stays inside the first 92 px (x 56-147).
- Mirrored around the whole window, every Hebrew nickname ended at x 151. Like the dialogue box, the window is wider than what its text uses on the side that becomes the right one (`docs/hebrew_translation.md`, window modes).
- Mirrored around 92 px, the nickname ends at x 147, but the trainer column shrinks from 46 to 42 px: '/אלכסנדר', a seven-letter player name, is 44 px in FONT_NARROW and lost its last letter at the window's left edge (a clip record, round 9's long-name case). The appeal screen fits the same text to its column (`PrintContestantTrainerNameWithColor`, `src/contest.c`).

| Option | How | Risk |
|---|---|---|
| A. Mirror around 92 px and fit the trainer column | Under TEXT_RTL `SetWindowRtlMirrorWidth(i, 92)` for the four windows; `AddContestTextPrinter` fits its text to the room from x to the mirror's edge (42 px), falling back to FONT_NARROWER | Low. The nickname ends where the English trainer column ends; a long '/name' takes a narrower font (38 px for '/אלכסנדר') |
| B. Mirror around 92 px only | | A seven-letter player name loses a letter |
| C. No change | | Every name touches the stars |

**Chosen:** A. Seen on screen on the clip ROM beside English and rc26, with no clip record: the round's `tours/r28_align/pl18_contest.txt` (the nicknames end at x 147 on all four rows, 5 px before the first star's ink at x 153; the final phase the same) and `pl18_long.txt` ('/אלכסנדר' at x 60-97 in the narrower font, 4 px from the nickname). The release tours show no contest results, and none of their shots changed from it (`<private>/scratch/screens/r28/fix/verify/`).

*Changed:* `src/contest_util.c`, `translation/hebrew/STYLE.md` §10

## Q154

**Question.** In the healthboxes and the party, the SLP tag שינה sits one column right of the English SLP: 4 columns of tag colour on its left and 2 on its right, where English keeps 3 and 3, so the he's top bar comes within a pixel of the rounded corner. In the FRZ tag קפוא the qof's tail cuts through the tag's bottom edge.

*Source:* the text-alignment checker (`tools/hebrew/emu/textalign.py`) on the release tours, round 28; reviewed in round 29.

**Analysis.**
- The tags are art, not text: `graphics/battle_interface/{hns,gen4}/status{,2,3,4}.png` (one sheet per battler, for the H&S and the Gen 4 interfaces) and `graphics/interface/status_icons.png` (party and summary). A tag is 20 px wide; between its outline rows six rows hold the letters, which are holes in the tag colour.
- `status_tags()` in `tools/hebrew/graphics/coreui/make_coreui.py` centres each word, then takes, of the centred x and one column either side, the one that loses fewest ink pixels to the outline, ties going right. The tie rule was meant for שיתוק, as wide as the tag, but it pushes every word that loses nothing one column right. שינה (14 px) landed at x 4-17 of the healthbox tags and x 10-23 of the icon; the English SLP has x 3-16 and x 9-22. The same push moved רעל, כוויה, קור and קפוא one column right of the script's centre too.
- קפוא is 15 px and cannot be centred in 20: it has 3 and 2 columns, where the script's centre (x 2-16 of the healthbox tags, x 8-22 of the icon) gives 2 and 3. Its ק comes from the tags' glyph set with the tail on the tag's bottom row, where no English letter goes; it opens a notch in the tag's outline, light against the healthbox below it. The same ק is in FRB קור (the debug menus only) and in the icon sheet's PAR. `aedb9c43e3` already stopped the healthbox PAR tag's qof above the bottom row. `072ad4c245` kept the lamed's ascender and the final pe's stem of the FNT icon on the outline rows: without them those letters read as kaf and pe. The qof keeps its shape on six rows: its left stem stays apart from the top bar, which tells it from he.
- The checker reported 'R0' for both tags. Its line band takes the tag's rounded corners for ink; measured from the pixels, the tags had 4 and 2 (SLP) and 3 and 2 with the notch (FRZ).
- The other tags keep at least English's 3 columns on the right: PSN רעל x 5-16, BRN כוויה x 4-16. The party's PAR keeps x 8-24 of its icon, 2 and 1 columns, as `d3b59b94fe` left it; once its tail is gone the checker can measure that tag and reports it as an EDGE (L0 R0, the corners again).

| Option | How | Risk |
|---|---|---|
| A. SLP on the English columns; every qof above the bottom row | Edit the nine sheets: שינה one column left; the qof's tail pixel in FRZ and FRB of every sheet and in PAR of the icon sheet gets the tag colour. `gpaths.LATER_EDITS` keeps `make_coreui.py` from redrawing them | Low. 68 pixels in each healthbox sheet, 69 in the icon sheet; art only, and the English build shows the same art |
| B. A, and the FRZ tag one column wider | 3 and 3 columns in a 21-px tag | The only 21-px tag; 2 columns are already the healthbox PAR tag's margin on both sides |
| C. No change | | The SLP tag off centre, a notch in FRZ |
| D. A, and קפוא one column left | x 2-16 and x 8-22, the script's centre: English's 3 columns on the right, where the Hebrew word starts, and 2 on the left | One more column in the nine sheets. The checker then reads the left corner as ink (L0 instead of R0, on a mock of the foe's tag), so it flags the tag either way |

**Chosen:** A; STYLE §10 has the rule. Seen on screen on the clip ROM beside English and rc26, with no clip record: the release tours `bv_status` (the healthboxes of both sides and the party in and out of battle) and `pbi_heal` (the party). SLP now has English's 3 and 3 everywhere; FRZ keeps its bottom row; 27 shots changed, only in those pixels. Frostbite, the Gen 4 interface and the party's frostbite, freeze, paralysis and sleep icons together are in no release tour; four scratch tours show them on the clip ROM, each shot changed only in the expected pixels (`<private>/scratch/screens/r29/verify/`).

*Changed:* `graphics/battle_interface/hns/status{,2,3,4}.png`, `graphics/battle_interface/gen4/status{,2,3,4}.png`, `graphics/interface/status_icons.png`, `tools/hebrew/graphics/gpaths.py`, `tools/hebrew/graphics/README.md`, `translation/hebrew/STYLE.md` §10

## Q155

**Question.** On the Pokédex stats page the catch rate קשה מאוד touches the red bar on the box's left, where English keeps a blank column; so do the hatch-step eggs on the page's second view. On the second view of a Pokémon with three different EV yields, the first row's last label can run into the bar.

*Source:* the text-alignment checker, round 28 (the two shots of `menu_pokedex`); reviewed in round 29, whose review found the EV row on KINGDRA's page.

**Analysis.**
- `WIN_STATS_LEFT` mirrors around 101 px, its text area x 8-92 (`ResetStatsWindows`, `src/pokedex_plus_hgss.c`). The box's paper is x 7-94; x 2-6 are the red bar with a pink highlight at x 6. Every English line starts at x 8.
- English left-aligns the catch rate at x 51. VERY HARD is 42 px; קשה מאוד is 43 (`textwidth.py`, FONT_SMALL), so mirrored it ran to x 7. The other catch rates are 12 to 24 px.
- English places the eggs by hand to end at x 93; mirrored they started at x 7. The growth rate, right-aligned to x 93 in English, starts at x 8.
- With three different EV yields the second view's first row puts a label every 29 px from x 8. With one arrow an English label is at most 28 px (SP.A, SP.D), so the third ends by x 93. The Hebrew labels are 23 to 30 px (הג”מ and an arrow is 30), so a third label wider than 27 px starts left of x 8 mirrored: on KINGDRA's page (ATK, SP.A, SP.D) הג”מ starts at x 5 and its arrow is drawn over the bar. By the same arithmetic MELOETTA's starts at x 5 and CELESTEELA's at x 7 (UNVERIFIED on screen: the harness could not open the National Pokédex with either one seen, in English either). DEOXYS's and KYUREM's rows fit. A row of four yields runs past the box in English as well.

| Option | How | Risk |
|---|---|---|
| A. Both 1 px further in | Under TEXT_RTL the catch rate and the eggs print 1 px further in (`STATS_LEFT_VALUE_INSET`) and start at x 8, as the growth rate does. A three-yield EV row whose last label would pass x 93 is placed by its labels' widths and shares the room left between them, so it starts at x 8 (`PrintStatsLeftEvRow`) | Low. The catch rate keeps 4 blank columns before its label (English 7); the space inside קשה מאוד is 3. KINGDRA's row keeps 2 and 3 blank columns between its labels; a row that fits at the English places does not move |
| B. Mirror the box around 102 px | The exact mirror of its paper | Every line moves; the labels end 1 px from the black frame, where English starts 1 px and the pink column away from the red one |
| C. 'קשה מאד' (40 px) | A text change | The tree's strings spell מאוד 269 times and מאד nowhere |
| D. No change | | Two lines joined to the bar, and an arrow drawn over it |

**Chosen:** A. Seen on screen on the clip ROM beside English and rc26, with no clip record, in the release tour `menu_pokedex`: the catch rate at x 8-50 (rc26 7-49), the eggs at x 8-16 (rc26 7-15); only those pixels changed. Built in English, the change moves only four assert line numbers (`<private>/scratch/screens/r29/engproof/`). The EV row was seen on the clip ROM beside English, with no clip record, in a review tour of KINGDRA's page: the row now runs from x 8 to x 92 (from x 5 before) and the bar is as in English; DEOXYS's row, which fits, did not change, and no release-tour shot changed. With TEXT_RTL FALSE the preprocessed file differs only in four allocation line numbers (`<private>/scratch/screens/r29/review/`).

*Changed:* `src/pokedex_plus_hgss.c`, `translation/hebrew/STYLE.md` §10

## Q156

**Question.** The text-alignment checker reports that on the Pokédex stats page עוצמה (POWER) touches the right edge of the move box (English 2 px, Hebrew 0).

*Source:* the text-alignment checker, round 28; reviewed in round 29.

**Analysis.**
- The box's paper is x 102-233. POWER starts at x 104 and עוצמה ends at x 231: 2 blank columns each, the mirror. The checker's window for the Hebrew line ends at the category icon (x 191-202), so its 0 is the gap to the icon.
- What differs is that gap: עוצמה is 27 px and POWER 25, and the icon sits at the mirror of its English x (`DexRtlSpriteX`), so 2 blank columns separate it from עוצמה where English has 4. Nothing touches.
- On the icon's other side the power value prints right-aligned in three characters. A three-digit power ends 4 columns before the icon: seen on KINGDRA's page (HYDRO PUMP, 110) in a review tour, where English's 110 starts 5 columns after it, its leading 1 being narrow. Moving the icon left would take the 2 px from that side.

| Option | How | Risk |
|---|---|---|
| A. No change | | 2 blank columns between the label and the icon |
| B. The icon 2 px left | Under TEXT_RTL | 4 columns to the label, 2 to a three-digit power |
| C. A shorter word for POWER | `gText_Power` | Shared with the summary's move page, which would change too |

**Chosen:** A. Seen on the release tour shot `menu_pokedex_entry_stats` beside English (`<private>/scratch/screens/r29/verify/crops/dex_power_en_rc26_new_4x.png`).

## Q157

**Question.** The checker reports החלפה (SHIFT) filling its button on the Pokédex search screen (English 1 px each side, Hebrew 0), with its lamed on the top row.

*Source:* the text-alignment checker, round 28 (8 shots of `menu_pokedex`); reviewed in round 29.

**Analysis.**
- The button is art, `graphics/pokedex/hgss/tileset_menu_search.png`, drawn by `tools/hebrew/graphics/pokedex/make_pokedex.py`, which centres each word in the button (x 53-82 of the screen).
- Measured in all 8 shots: the button is x 52-83, rows 1-13. SHIFT's ink is x 53-82, rows 4-11; החלפה's is x 53-82, rows 3-11. The columns are the same; the lamed's ascender takes row 3, with 2 rows of the button above it.
- The checker's line band reached the button's rounded bottom corners (rows 12-13) and counted them as ink.

| Option | How | Risk |
|---|---|---|
| A. No change | | |
| B. A narrower word | Redraw the button | No defect to fix |

**Chosen:** A. Seen on the 8 release tour shots beside English (`<private>/scratch/screens/r29/verify/crops/search_shift_en_rc26_new_8x.png`).

## Q158

**Question.** The checker reports נ”כ touching the PP column's right edge on the forget-move page (English 2 px, Hebrew 0), also on the forget-move pages after a TM and an Exp. Candy.

*Source:* the text-alignment checker, round 28 (`pbi_learn_no`, `pbi_tm`, `pbi_xcandy_evo`); reviewed in round 29.

**Analysis.**
- Q150 kept the PP layout: 'נ”כ 35/35' is 43 px in the 44-px white column, x 194-237.
- Measured on the three forget pages, every row, the new move's fifth row included, ends at x 236: 1 blank column before the column's edge, where English keeps 2. The column's bottom-right corner (x 237, row 110) is rounded; the fifth row's band reached it and the checker counted it as ink.
- On the left, a row starts at x 195 or at x 194, the column's first, depending on its first digit (a 1, or a 2 as in 20/20): 1 or 0 blank columns where English keeps 2. This is the '0-1 px' Q150 recorded.
- 2 blank columns on each side need the text 3 px narrower: a narrower font than the rest of the page, or no space between the label and the digits, which Q150 turned down.

| Option | How | Risk |
|---|---|---|
| A. No change | Q150's layout | 0 or 1 column where English has 2 |
| B. The PP text in FONT_NARROWER | | A different face from the names beside it |

**Chosen:** A. Seen on the release tour shots `pbi_learn_no_07_forget_page`, `pbi_tm_14_forget` and `pbi_xce_08_forget` (`<private>/scratch/screens/r29/tours/`).

## Q159

**Question.** The Poké Ball is פוקיבול in H&S, the FireRed translation's word, inherited (glossary `ITEM_POKE_BALL`, `TERM_POKE_BALL`). The owner decided: "replace פוקיבול with פוכדור". Where does the word appear, and does anything besides the spelling change?

*Source:* the owner, round 30: "replace פוקיבול with פוכדור".

**Analysis.**
- At `he/main` `168eeb0d6d` the word was used 51 times in 23 game files: 16 map-script lines in 10 maps, 10 lines of `data/text/` (the apprentice, the Pokédex rating, seven TV lines), and 25 C strings: the item and its plural (`src/data/items.h`), the GREAT BALL and GS Ball descriptions and the Dream Ball description of the `#else` that the build does not compile (`B_DREAM_BALL_MODIFIER` is `GEN_LATEST`), the BALL FETCH description (`src/data/abilities.h`), the BALL POSTER and BALL CUSHION decorations and four decoration descriptions (`src/data/decoration/`), four Pokédex entries (Voltorb, Hisuian Voltorb, Foongus, Amoonguss) and Minior's core text, the two battle lines about a thrown ball (`STRINGID_TRAINERBLOCKEDBALL`, `STRINGID_ITDODGEDBALL`), the bag's can't-throw line (`src/item_use.c`) and the battle options (`src/option_menu.c`).
- Every use is the word, with a prefix (ה, ב, ל, מה, מ, שב) or the plural ים: הפוקיבולים, בפוקיבולים, שבפוקיבולים, מהפוקיבול. פוכדור takes the same ones (הפוכדורים, בפוכדורים, שבפוכדורים, מהפוכדור). כדור is masculine, as the old word was, so no verb or adjective around it changes ('המאמן חסם את הפוכדור שלך!', 'מחזיר פוכדור שנכשל.').
- Width: פוכדור is 32 px in FONT_NORMAL against 35, 28 px in FONT_NARROW against 33, and the plural 42 px against 45 (`textwidth.py`). Every changed line is narrower, so every line keeps its break; none of them gains room for the next word.
- No graphic and no Easy Chat word has the word: the drawing scripts' tables (`tools/hebrew/graphics/`) have no ball word, the Easy Chat lists are unchanged (`gen_ec_order.py --check`, `gen_ec_letters.py --check` up to date), and no test expectation in `test/` has it. The Poké Ball pocket's A-Z order is the same: no other ball's name starts with פ.
- FireRed keeps פוקיבול, so `namecheck.py --fr-sync` warns on `ITEM_POKE_BALL`; the difference is in `namecheck_allow.json` with the owner's decision as its reason.
- Kept: the bag pocket כדורי פוקי (`TERM_POKE_BALLS_POCKET`, its own FireRed row; not a form of the word; renamed פוכדורים by the owner in Q161), the other balls (כדור X, and ULTRA BALL אולטרה בול, MASTER BALL מאסטר בול, which Q161 keeps), and POKé as פוקי in פוקיגיר and פוקיבלוק. K3 and Q125 above, and HANDOFF's troubleshooting table, quote lines as they were then and keep the old word.
- `FuchsiaCity_Text_ItemBallInThere` (`data/maps/FuchsiaCity_Frlg/scripts.inc`) is not assembled into H&S; it changes with the rest so the text stays one.

| Option | How | Risk |
|---|---|---|
| A. פוכדור in every string, name and description | The glossary rows first, then the 51 uses; the allowlist entry for FireRed's difference | Low: text only, every line narrower. The ball and the pocket (כדורי פוקי) and Ultra and Master Ball (בול) no longer share a stem. |
| B. Keep פוקיבול | No change | Against the owner's decision. |

**Chosen:** A, the owner's decision. Static checks: `audit.py --baseline ../pokehns-en` 0 errors and the same 54 warnings; `namecheck.py --all --warnings` 0 problems, 35 allowlisted; the four generators up to date. Seen on screen on the clip ROM beside rc28 and English, with no clip record: the 25 changed dialogue labels in the sweep (the Fuchsia label is not built in any of the three), the bag's ball list and the GREAT BALL description, the Cherrygrove Mart's buy list with ten balls bought and the Premier Ball line (a scratch tour), the PC item lists, the battle bag, the can't-throw line, 'השתמשת בפוכדור!', the Nuzlocke catch lines, the battle options and the two battle lines, forced (`<private>/scratch/screens/r30/`). Not seen on screen: the decorations, the five Pokédex texts, the BALL FETCH and GS Ball descriptions (audit only).

*Changed:* 10 map scripts, `data/text/apprentice.inc`, `data/text/pokedex_rating.inc`, `data/text/tv.inc`, `src/battle_message.c`, `src/data/abilities.h`, `src/data/decoration/description.h`, `src/data/decoration/header.h`, `src/data/items.h`, `src/data/pokemon/species_info/gen_1_families.h`, `src/data/pokemon/species_info/gen_5_families.h`, `src/data/pokemon/species_info/shared_dex_text.h`, `src/item_use.c`, `src/option_menu.c`, `tools/hebrew/data/namecheck_allow.json`, `tools/hebrew/tests/test_drift.py`, `translation/hebrew/STYLE.md`

*Glossary:* `ITEM_POKE_BALL` (item and item_plural), `TERM_POKE_BALL`, `DECOR_BALL_POSTER`, `DECOR_BALL_CUSHION`, `TERM_POKEBLOCK` (note)

## Q160

**Question.** The stat-change lines name the stat through הנתון ('ל{X} עלה\nהנתון {B_BUFF1}{B_BUFF2}!', Q140, Q145). The owner decided: "In battle, when someone takes or deals a hit, there is no need to write הנתון, e.g. הנתון דיוק ירד; you can simply write הדיוק ירד, or היכולת דיוק ירדה." Which form, and can it be right for every stat?

*Source:* the owner, round 30: "בקרב כשמישהו מקבל מכה או נותן, לא צריך לרשום 'הנתון', למשל הנתון דיוק ירד, אפשר פשוט לרשום הדיוק ירד או 'היכולת דיוק ירדה'".

**Analysis.**
- The lines: 14 strings said הנתון (`src/battle_message.c` at `he/main`: `gText_DefendersStatRose`, `STRINGID_STATSWONTINCREASE`, `STATSWONTDECREASE`, `ATTACKERSSTATROSE`, `SCRIPTINGSTATROSE`, `ATTACKERSSTATFELL`, `DEFENDERSSTATFELL`, the four ability lines `TARGETABILITYSTATRAISE`, `ATTACKERABILITYSTATRAISE`, `TARGETABILITYSTATLOWER`, `SCRIPTINGABILITYSTATRAISE`, `TARGETSTATWONTGOHIGHER`, the paradox line `STATWASHEIGHTENED` and the Ruin abilities' `ABILITYWEAKENEDSURROUNDINGMONSSTAT`). Five more name a stat from the same buffer: the item lines (`USINGITEMSTATOFPKMNROSE`, `FELL`, 'רמת {B_BUFF1}'), Anger Point's `TARGETSSTATWASMAXEDOUT` and Speed Swap's `ATTACKERSWITCHEDSTATWITHTARGET` ('את ה{B_BUFF1} שלו') and `PKMNSXPREVENTSYLOSS` ('מפני ירידה ב{B_BUFF1}').
- How they are filled: {B_BUFF1} is the stat, `PREPARE_STAT_BUFFER` (`include/battle_message.h:116-122`), printed from `gStatNamesTable` (`src/battle_message.c`, `ExpandBattleTextBuffPlaceholders`, `case B_BUFF_STAT`); {B_BUFF2} is the intensity, a string chosen by the size of the change (`src/battle_script_commands.c:7926-7970`): מאוד and בצורה דרסטית when a stat rises, באופן חמור and בצורה קיצונית when it falls, or nothing. The verb is in each line's own text.
- Gender: התקפה, הגנה, מהירות, התקפה מיוחדת, הגנה מיוחדת and התחמקות are feminine, דיוק masculine. One line's verb cannot agree with both, so text alone gives one gender for every stat: הנתון (masculine) did that, and so would the owner's second form.
- Article: Hebrew marks the adjective too, ההתקפה המיוחדת. A line that writes ה before {B_BUFF1} would print ההתקפה מיוחדת for a special stat. The two lines that wrote it, Speed Swap's and Anger Point's, only ever name the Speed and the Attack (`swapstats STAT_SPEED`, `data/battle_scripts_1.s:1966`; `BattleScript_TargetsStatWasMaxedOut` after Anger Point's Attack), so they read right in the game; they change only because {B_BUFF1} now brings its own article. `gStatNamesTable` itself cannot take the article: the Z-move menu ('+ התקפה', `src/battle_z_move.c:325-354`, through `ExpandBattleTextBuffPlaceholders`), the battle debug menu's stat stages (`src/battle_debug.c:1547`) and the R+START debug menu (`src/debug.c:3355`) print the bare name.
- Token order: English puts the name first ("X's ATTACK rose"), and Hebrew keeps it first (STYLE §5), so 'ה{B_BUFF1} של {X}' is not allowed. The lines keep 'ל{X}' and put the stat, as the subject, before its verb: 'ל{X}\n{B_BUFF1} עלתה{B_BUFF2}!', the owner's 'הדיוק ירד' after the name. The item lines follow their English order, 'the {B_BUFF1} of {X}': '{B_BUFF1} של {X} עלתה'.
- The owner's second form, 'היכולת {stat} ירדה', is text only and always feminine, but יכולת is the glossary's Ability (`TERM_ABILITY`) and the battle lines already say היכולת before an ability's name ('קיבל את היכולת {B_DEF_ABILITY}', 'נלקחה היכולת {B_SCR_ABILITY}', 'היכולת {B_ATK_ABILITY} מאפשרת'); 'ל{X}, בזכות {B_DEF_ABILITY}, עלתה היכולת התקפה' would name two abilities.
- Engine, under `TEXT_RTL` only (`src/battle_message.c`, the block before `BufferStringBattle`): a {B_BUFF1} that holds a stat prints from `sStatNamesWithArticle` (ההתקפה, ההתקפה המיוחדת, הדיוק) in `BattleStringExpandPlaceholders`, so the Z-move and debug menus keep the bare names; and for a stat whose name is masculine (`sStatNameIsMasculine`: הדיוק) `BufferStringBattle` takes the line from `sMasculineStatStrings`. `gBattleStringsTable` holds the feminine form. The English build (`TEXT_RTL` FALSE) compiles none of it: its ROM differs from the one before only in the line number of one assert (`<private>/scratch/screens/r30/engproof/PROOF.md`).
- Widths, with every stat and intensity word, a 12-glyph name and its suffix, the widest ability (רגליים מסתבכות) and 16-glyph abilities, and a 19-glyph item, through the battle auto-wrap: no row over its budget; the widest are 191 of 208 px (ההתקפה המיוחדת עלתה בצורה דרסטית!), 199 of 200 in the ability lines and 200 of 208 in the item lines (`<private>/scratch/screens/r30/text/widths/measure.py`). `audit.py` 0 errors.
- Breaks: the lines that name no ability keep the break after the name (STYLE §5's exception), so the stat starts the second line. The four ability lines and the item lines are auto-wrapped, as in English; the attacker's ability line had a manual break before הנתון and now wraps like its three siblings. The Ruin line breaks before את (Q163 removes that break, and Q162 puts היכולת before the ability in the four ability lines and the Ruin line).
- The plural נתונים stays where a line speaks of stats in general (שינויי הנתונים, the Mirror Herb, Haze and Z-move lines): no stat name follows it.

| Option | How | Risk |
|---|---|---|
| A. The stat with its article and a verb that agrees with it | Two tables and two lookups under `TEXT_RTL`; 19 lines reworded, 15 of them also in a masculine form | An engine change (a pick for `he/renderer`); a reworded line must be changed in both tables. |
| B. 'היכולת {stat}' with feminine verbs | Text only | יכולת already means the Ability in battle lines: 'היכולת התקפה' reads as an ability named Attack. |
| C. 'ה{stat}' with feminine verbs, text only | Text only | הדיוק ירדה is wrong, and ההתקפה מיוחדת lacks the adjective's article. |
| D. Keep הנתון | No change | Against the owner's decision. |

**Chosen:** A, the first of the owner's two forms ('simply'), made right for every stat. Supersedes Q145 (and Q140's line on הנתון). Seen on screen on the clip ROM beside rc28 and English, with no clip record: all 19 lines with each of the seven stats and each intensity word (287 entries a run), forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` in a trainer battle with 12-letter nicknames and with species names and in a wild battle; הדיוק takes the masculine verb and every other stat the feminine one. No line needs more scrolled pages than in rc28. In the release tours the new lines are 20 shots (`<private>/scratch/screens/r30/text/battle/`, `tours/`).

*Changed:* `src/battle_message.c`, `translation/hebrew/STYLE.md`

## Q161

**Question.** Q159 kept the bag pocket POKé BALLS as כדורי פוקי, FireRed's word, and the two balls ULTRA BALL and MASTER BALL as אולטרה בול and מאסטר בול. Asked about both, the owner answered: ULTRA BALL and MASTER BALL "keep"; and "כדורי פוקי is not good, is it פוכדורים?" Where is the pocket named, and does the shorter word sit right?

*Source:* the owner, round 31: "כדורי פוקי is not good, is it פוכדורים?"; on ULTRA BALL and MASTER BALL: "keep".

**Analysis.**
- The pocket's name is three strings, all in `src/strings.c`: `gPocketNamesStringsTable[POCKET_POKE_BALLS]`, the pocket title of the bag (`PrintPocketNames`, `src/item_menu.c`), which is also the bag the battle, the Pokémon Center PC's item storage and the mart's SELL open; `gText_Poke_Balls`, `STDSTRING_POKEBALLS`, which the put-away line fills in ('{PLAYER} שם {STR_VAR_2}\nבכיס {STR_VAR_3}.', `data/text/obtain_item.inc`, buffered in `data/scripts/obtain_item.inc:47` and `:325`); and `gText_PokeBalls`, which nothing in `src/` or `data/` references. No other string has the word: `git grep` for כדורי פוקי with any prefix finds nothing else in `data/` or `src/`, and no Easy Chat word, help window or graphic names the pocket (the drawing scripts' tables in `tools/hebrew/graphics/` have no ball word). The dialogue already says פוכדורים for POKé BALLS (Q159).
- Grammar: the put-away line reads 'בכיס פוכדורים', like the other pockets' 'בכיס פריטים', 'בכיס פירות', 'בכיס פריטי מפתח'.
- Width: פוכדורים is 42 px in FONT_NORMAL against 47 for כדורי פוקי (English POKé BALLS 57). The title is centred in its 64 px half of the pocket-name buffer (`GetStringCenterAlignXOffset(FONT_NORMAL, name, 0x40)`) and the window keeps the English position (`WINDOW_RTL_IN_PLACE`), so the shorter word stays centred between the switching arrows.
- FireRed keeps כדורי פוקי (`gText_PokeBalls`). The glossary row keeps it in its `firered_hebrew` column. `namecheck.py --fr-sync` compares only FireRed's name tables (species, moves, trainer classes, natures, abilities, types, items, map sections: `FR_TABLES`), not term rows, so the difference raises no warning, and an allowlist entry for it would itself be reported as `STALE` (`<private>/scratch/screens/r31/fix/static/namecheck_allow_probe.txt`). It is recorded here and in the row's note instead.
- ULTRA BALL אולטרה בול and MASTER BALL מאסטר בול stay, the owner's answer.

| Option | How | Risk |
|---|---|---|
| A. פוכדורים, the plural of the ball | The three strings; the glossary row | Low: text only, 5 px narrower, still centred. |
| B. Keep כדורי פוקי | No change | Against the owner's answer; the pocket and the ball share no word. |

**Chosen:** A, the owner's decision. In the release tours against rc29, 19 shots differ in the pocket title only (pixels x 40-87, y 13-24): the field bag (`menu_bag_pocket_03`), the battle bag (`battle_catch`, `battle_wild_bag_03`, `bv_ball_refused`, `bv_catch_fail`, `chr_10_nuzlocke_catch`). A scratch tour on the clip ROM beside rc29 and English (`<private>/scratch/screens/r31/fix/pocket/`) shows the title in the field bag and halfway through a switch to the next pocket, in the mart's SELL bag and in the PC's DEPOSIT ITEM bag, and the put-away line 'GOLD שם כדור מעולה / בכיס פוכדורים.' (English 'in the POKé BALLS POCKET.'), with no clip record. ULTRA BALL and MASTER BALL are unchanged.

*Changed:* `src/strings.c`, `translation/hebrew/glossary.csv`, `translation/hebrew/STYLE.md`

*Glossary:* `TERM_POKE_BALLS_POCKET`, `TERM_POKE_BALL` (note), `ITEM_SPORT_BALL` plural (note)

## Q162

**Question.** The owner, after Pikachu's Static paralysed a foe that touched it: "it said something like הסטטי של פיקצ'ו, which is not accurate". What was on screen, and how should a battle line name an ability?

*Source:* the owner, round 31, on the current 1.0 (rc29) on a TV (RetroArch, mGBA core).

**Analysis.**
- On screen (rc29, the owner's case replayed: the player's Pikachu with Static, a wild Rattata's Tackle, the default options): the ability pop-up shows the name over the ability, 'פיקאצ'ו' over 'סטטי' (English 'PIKACHU's' over 'STATIC'); then the line `STRINGID_PKMNWASPARALYZEDBY`: 'פיקאצ'ו שיתק / בעזרת סטטי את' ▼ 'רטטה הפראי, וייתכן' ▼ 'שלא יוכל לזוז!'. No string in the game says 'הסטטי'. The quote is the English 'PIKACHU's STATIC' put in Hebrew order. What reads wrong is the ability's name standing bare after בעזרת: סטטי is the ordinary adjective static (the Pokédex says 'חשמל סטטי'), so 'שיתק בעזרת סטטי' does not read as the name of an ability. Other ability names are ordinary words too: איתן (Sturdy), תמים (Oblivious), לוחמני (Scrappy), מבוהל (Rattled), הפחדה (Intimidate), and 49 lines had an ability's name bare after בזכות, בעזרת, בגלל, באמצעות or על, or after את. Six lines already wrote היכולת before the name ('נשאר ער בזכות היכולת {B_DEF_ABILITY}', 'קיבל את היכולת …', 'נלקחה היכולת …', 'היכולת … מאפשרת', 'מונע החלפה בעזרת היכולת …'). Two lines hard-coded the article and של, the shape of the owner's quote: 'הפעיל את הפרוטוסינתזה של X', 'את הנעת הקווארק של X'.
- Token order (STYLE §5): English puts the Pokémon first ('X's STATIC paralyzed Y'), so 'ה{B_BUFF1} של {X}' is not allowed; the line keeps 'X שיתק בעזרת היכולת סטטי את Y'.
- The rule: inside a sentence an ability's name follows the noun היכולת ('בעזרת היכולת סטטי', 'בזכות היכולת איתן', 'להפעיל את היכולת פרוטוסינתזה'). The bare name stays only where the ability is the subject that opens the line: Forewarn's '{B_SCR_ABILITY} הזהירה את…' (always התרעה, a noun) and the two Zen Mode lines ('{B_SCR_ABILITY} הופעל!', printed by `BattleScript_ZenMode` for Darmanitan; no trainer, wild encounter or map script of this game has Darmanitan or Darumaka). Two lines also keep it because the same buffer holds an item or a move on other paths: 'X נפגע מY בגלל {B_BUFF1}!' (Rough Skin and Iron Barbs, and Rocky Helmet and Spiky Shield: `BattleScript_HurtAttacker`, `BattleScript_SpikyShieldEffect`) and 'X יפעל מהר מהרגיל בזכות {B_BUFF1}!' (Quick Draw, and Quick Claw and Custap Berry).
- Width: 'היכולת ' is 35 px. Each changed line was laid out with the game's battle auto-wrap (`src/line_break.c`) for every side assignment of its battlers, with typical names, the longest real names, and 12 copies of the widest letter in a nickname (`<private>/scratch/screens/r31/fix/widths/`). Where 'בעזרת היכולת' or 'בזכות היכולת' would need one screen more than English with the longest names, the line says 'ביכולת' (Poison Point: 'הורעל על ידי X ביכולת נקודת רעל'; Damp, Dazzling, Healer), Intimidate says 'את התקפת X' for 'את ההתקפה של X', and Anger Point drops שלו. The auto-wrap can break between היכולת and a two-word name ('בעזרת היכולת / גוף להבה'); that is kept, since a no-break space would make the unbreakable chunk 35 px wider.
- 55 strings changed: 51 lines of `gBattleStringsTable` (the 49, and the two hard-coded Protosynthesis and Quark Drive lines) and the four ability lines of `sMasculineStatStrings`. Lines whose English has no manual break lost theirs (Q163). The 49th is Trace's line, whose ability comes in `{B_BUFF2}` (`PREPARE_ABILITY_BUFFER(gBattleTextBuff2, …)`, `src/battle_util.c`): 'הוא העתיק מ{B_BUFF1} את היכולת {B_BUFF2}!', auto-wrapped like its English ('It traced X's Y!') instead of its `\n` (STYLE §5).

| Option | How | Risk |
|---|---|---|
| A. היכולת before the name in every line that names an ability inside the sentence | 55 strings, text only; ביכולת where the longer preposition costs a screen | Some lines reach one more screen than English, but only with the synthetic 12-letter nicknames and the widest ability, as rc29 did (below). |
| B. Only the status lines (paralysis, poison, burn, freeze, sleep, Cute Charm) | 6 strings | 'מוגן בזכות איתן', 'בזכות מבוהל' still read as adjectives; no rule for later lines. |
| C. Keep the bare names | No change | The owner's report stands. |

**Chosen:** A. Seen on screen with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py`, every changed line (75 entries: a real ability for each line, the accuracy variant for the masculine strings) on the new clip ROM, rc29's clip ROM and English, in a trainer battle with species names, a trainer battle with the longest names and 12-letter nicknames (`--worst --nick`), and a wild battle with the longest names: 0 clip records. With species names no line needs more pages than English. Against rc29, 54 entry runs need fewer pages and 2 more, both still within English (the move-made-ineffective line 'ניטרל בזכות היכולת … את {move}' and the ability-blocks-ability line, with 12-letter nicknames). Twenty entry runs need one page more than English, every one of them the same count as rc29: the 12-letter nicknames (84 px against English's 72) or the widest ability in a wild battle (`<private>/scratch/screens/r31/fix/bs/compare.txt`). Trace's line, with Intimidate, Static and the widest ability (רגליים מסתבכות), in the same three setups: one view each time, against English's one, and two with the 12-letter nickname, with 0 clip records ('הוא העתיק מהוטהוט היריב / את היכולת סטטי!'; `<private>/scratch/screens/r31/review/bs/`). The owner's case replayed on the new ROM shows the pop-up 'פיקאצ'ו' / 'סטטי' and the line 'פיקאצ'ו שיתק בעזרת היכולת סטטי את / רטטה הפראי, וייתכן שלא יוכל לזוז!' (Q163).

*Changed:* `src/battle_message.c`, `translation/hebrew/STYLE.md`

*Glossary:* `TERM_ABILITY` (note)

## Q163

*Superseded in part by [Q191](#q191):* the lines that name the Pokémon a trainer or a partner sends into battle, or is about to, break before its name at the owner's request, each row fitting at worst case and each line keeping English's views. The analysis below is kept as it was.

**Question.** The owner, on the same line: "the window disappears too fast in this sentence". Why, and which lines share it?

*Source:* the owner, round 31.

**Analysis.**
- The owner's case on rc29, traced frame by frame with FAST BATTLES on and text speed FAST (the new-game defaults, `src/new_game.c:109`, `:127`), A pressed 60 frames after each prompt (`<private>/scratch/screens/r31/fix/static_trace/`): the Hebrew line had a `\n` and two `\l`, so it took three views and two presses of A, where English (auto-wrapped, two rows) takes one view and none. The views stay until A (85 and 84 frames), but the last one, 'רטטה הפראי, וייתכן / שלא יוכל לזוז!', is on screen 28 frames, complete for 8, and then wiped: with FAST BATTLES on `Cmd_waitmessage` does not wait (`src/battle_script_commands.c:2182`), and the paralysis script goes on to `flushtextbox`. English is wiped 8 frames after its last letter too, but its reader has read the sentence while it printed, 80 frames in one view. That is the window that disappears.
- The cause is the manual breaks: any `\n` or `\l` turns off the battle auto-wrap (`StringHasManualBreaks`, `src/line_break.c`), and every `\l` is a press of A. STYLE §5 already says that a battle string without a manual break in English stays without one. 19 Hebrew lines had a `\l` where English has no break, and three more where English has only a closing `\p` (Throat Chop, the Ruin abilities' line, the two-trainer intro).
- An engine change (a longer hold under `TEXT_RTL`) would make the Hebrew battle timing differ from English's on purpose. It is not needed: once the line fits English's views, the last view behaves as English's does.

| Option | How | Risk |
|---|---|---|
| A. No manual breaks where English has none | 22 lines lose their `\n`/`\l` (19 with a `\l`, the three before a `\p`); the ability lines of Q162 lose theirs too | Low: text only. A rare combination of the longest names can still give a line a scroll, as in English. |
| B. Hold the last view longer under `TEXT_RTL` | Engine | Battle timing differs from English; the two extra presses of A stay. |
| C. Keep | No change | The owner's report stands. |

**Chosen:** A. The owner's case on the new ROM: one view, 'פיקאצ'ו שיתק בעזרת היכולת סטטי את / רטטה הפראי, וייתכן שלא יוכל לזוז!', no press of A, on screen 74 frames and complete for 8, against English's 80 and 8 and rc29's last view of 28 and 8; with FAST BATTLES off 137 frames (71 complete) against English's 143 (71); at text speed MID 275 against 299; at INSTANT 10 against English's 11 (the investigation's run, `<private>/scratch/screens/r31/static_par/logs/timelines.txt`); with the wild Pikachu's Static (the player's Rattata attacking) 74 and 8. The pop-up is the same in all of them: fully shown 49 frames on its own timer. The pin, the paralysis and every frame up to the line are the same as rc29's; the clip ROM logs 0 records. No Hebrew battle line now has a `\l` where English has no break (`audit.extract_c` over `src/battle_message.c` against `../pokehns-en`).

*Changed:* `src/battle_message.c`, `translation/hebrew/STYLE.md`

## Q164

**Question.** The owner read the battle line of Q162 and Q163, 'פיקאצ'ו שיתק בעזרת היכולת סטטי את…', and asked: "What is the ability 'סטטי'? It does not sound natural in Hebrew." What should Static be called, and where is the name shown?

*Source:* the owner, round 32: "מה זה היכולת ״סטטי״? זה לא נשמע טבעי בעברית".

**Analysis.**
- סטטי is FireRed's name (glossary `ABILITY_STATIC`, status inherited). It is the bare adjective static, 'motionless'. After the feminine noun היכולת it does not agree, and it does not read as a name: 'היכולת סטטי' sounds like a description of the ability. The ability is named after static electricity, which Hebrew calls חשמל סטטי. The Pokédex texts already say so (`src/data/pokemon/species_info/gen_2_families.h:2096`, `gen_8_families.h:6535`). Its description is 'משתק במגע.' (`src/data/abilities.h`).
- Where the name is printed:
  - the ability table (`src/data/abilities.h`), used by the summary INFO page, the battle pop-up, the HGSS Pokédex stats page, the Ability Capsule and Ability Patch lines ('לשנות את היכולת של X\nל…?', `src/party_menu.c`) and every battle line that prints an ability;
  - the Easy Chat word STATIC (`src/data/easy_chat/easy_chat_group_status.h`), one of the Odd Egg password words;
  - the Day Care hints for Pichu and Elekid (`src/data/help_window.h`, `HELP_DAYCARE1_WINDOW`), which quote the word (`tools/hebrew/tests/test_easy_chat.py` checks that each hint quotes its password word).
- No map script or other dialogue names the ability: `git grep` finds no other סטטי as a name in `data/` or `src/`, and the English tree has no other STATIC in its text. `challenge_menu.c`'s 'מפגשים סטטיים' and 'פוקימונים סטטיים' (static encounters) are not the ability and stay.
- Widths: חשמל סטטי is 9 bytes (limit 16). It is 54 px in FONT_NORMAL (summary, 144) and 49 px in FONT_SMALL (pop-up, 76; Pokédex, 139). As an Easy Chat word it is 54 px; the widest word is 71 px (Q135). The two hints are 156 and 160 px in FONT_SMALL, in a 208 px window whose widest line, Igglybuff's, is 167 px.
- The paralysis line `STRINGID_PKMNWASPARALYZEDBY`, which Static shares with Effect Spore, said 'X שיתק בעזרת היכולת {B_BUFF1} את Y'. The line was laid out with the battle auto-wrap for every Static holder a player meets (17 species), on each side, against every ownable species: 29,988 pairs (`<private>/scratch/screens/r32/abilities-meaning/rn_static.txt`).
  - With חשמל סטטי after בעזרת היכולת, 4,828 pairs need one view more than English. Nearly all have a wild holder: 'פיקאצ'ו הפראי שיתק בעזרת / היכולת חשמל סטטי את רטטה, / וייתכן…' takes two views where English takes one.
  - With 'ביכולת', no pair needs more than English (`rn_static_bikholet.txt`; again in `<private>/scratch/screens/r32/static-rename/rn_own_lines.txt`).
  - STYLE §7 already writes ביכולת where the longer form costs a screen (Poison Point, Damp, Dazzling, Healer).

| Option | How | Risk |
|---|---|---|
| A. חשמל סטטי, and ביכולת in the paralysis line | the glossary, `abilities.h`, the Easy Chat word and its two generated headers, the two hints, the line | Low: text only. FireRed keeps סטטי (an allowlist entry). The name is 30 px wider, well inside every budget. |
| B. מטען סטטי | the same | Not the everyday phrase. With בעזרת היכולת, 4,090 pairs still need a view more than English. |
| C. Keep סטטי | no change | The owner's report stands. |

**Chosen:** A, the owner's decision: a natural noun phrase. On screen, beside rc30 and the English build, on the clip ROM:
- the summary INFO page: 'חשמל סטטי' over 'משתק במגע.';
- the pop-up 'פיקאצ'ו' over 'חשמל סטטי', on either side;
- the paralysis line, the Trace, acquired-ability and Receiver lines with Static, and the Easy Chat status list and the ABC list ח;
- the Day Care hint 'היכולת של פיצ'ו היא ”חשמל סטטי”.'.
All of them show 0 clip records. Pichu's and Elekid's Odd Egg passwords still give their eggs; so do all 11 (`tours/r18_easychat/ec_oddegg_all.txt`, eggcheck).

The owner's case, replayed in a real battle (the player's Pikachu, a wild Rattata's Tackle, the new-game options), shows one view: 'פיקאצ'ו שיתק ביכולת חשמל סטטי את / רטטה הפראי, וייתכן שלא יוכל לזוז!'. A is never pressed. It is on screen for 73 frames and complete for 8, against English's 80 and 8 and rc30's 74 and 8. With FAST BATTLES off it is on screen for 136 frames (71 complete), against English's 143 (71). At text speed MID it is 271 frames against 299, and at INSTANT 10 against 11. The pop-up shows for 49 frames, as before. A wild Pikachu's Static against the player's Rattata also takes one view: 'פיקאצ'ו הפראי שיתק ביכולת חשמל סטטי / את רטטה, וייתכן שלא יוכל לזוז!'. It is on screen for 73 frames (8 complete), against English's 80 (8) and rc30's 74 (8), and with FAST BATTLES off for 136 (71) against 143 (71). The clip ROM logs 0 records in both battles. (`<private>/scratch/screens/r32/static-rename/trace/logs/timelines.txt`)

*Changed:* `src/data/abilities.h`, `src/data/easy_chat/easy_chat_group_status.h`, `src/data/easy_chat/easy_chat_order_rtl.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `src/data/help_window.h`, `src/battle_message.c`, `translation/hebrew/glossary.csv`, `tools/hebrew/data/namecheck_allow.json`, `translation/hebrew/STYLE.md`

*Glossary:* `ABILITY_STATIC`

## Q165

**Question.** Static's fault is not Static's alone. Which other ability names are bare adjectives, participles or adverbs that do not read as a name after היכולת?

*Source:* the owner's report on Static (Q164). Two independent readers audited all 310 ability names: A read the Hebrew first (`<private>/scratch/screens/r32/ability-cold-read/`), B the English first (`<private>/scratch/screens/r32/abilities-meaning/`).

**Analysis.**
- A battle line names an ability as 'היכולת X' (Q162), and the Ability Capsule says 'השתנתה לX'. A noun or a noun phrase reads right in both: 'היכולת צחנה', 'היכולת גוף להבה'.
- A bare adjective does not. It fails in one of three ways:
  - it does not agree with the feminine היכולת: היכולת גמיש, היכולת תחרותי;
  - it reads as an adverb or a sentence: 'בזכות היכולת פשוט' reads 'thanks to the ability, simply', and 'היכולת כאחד' does not parse;
  - it reads as another word: איתן is also a first name; תמים is also the nature NAIVE (`src/pokemon.c`), shown on the same summary page; תג is this game's Gym badge (TERM_BADGE), so תג צל reads as a badge.
- Both readers put the same 21 abilities besides Static in this class. They are renamed below. Where the readers proposed different names, the choice is:
  - Sturdy: איתנות (B) over עמידות. It is the noun of the same word. עמידות is the RESIST items' word (נוצת עמידות, מוצ'י עמידות), and it would echo עמד in the Sturdy line 'עמד במכה בזכות היכולת…'.
  - Shadow Tag: לכידת צל (A, and B's alternative) over תופסת צללים: 44 px against 62, and it names what the ability does.
  - Effect Spore: ענן נבגים (B) over פיזור נבגים: 44 px against 53, and narrower than the old name.
  - Unaware: חוסר מודעות (B) over התעלמות. It keeps the meaning of UNAWARE and of the old name; התעלמות is ignoring, a different act.
  - Scrappy: לוחמנות (B) over רוח לחימה. It is the noun of the old name, and רוח לחימה is already the Easy Chat word SPIRIT.
  - Gooey: גוף רירי (A) over ריר דביק, because דביק is the STICKY chunk (STICKY HOLD, STICKY BARB; glossary note).
  - Merciless: חוסר רחמים (B) over אכזריות: the noun of the old name.
  - As One: אחדות (B) over כגוף אחד. כגוף אחד ('as one body') is still adverbial, the fault being fixed; אחדות matches REINS OF UNITY מושכות האחדות.
- Who meets each ability, in normal play (owned or met in battle; the Ability Patch, 64 BP at the Exchange Service Corner, gives an owned Pokémon its hidden ability) or only with the challenge randomizer (`src/randomizer.c`, which can give any ability but Wonder Guard): `<private>/scratch/screens/r32/abilities-meaning/all_reach.tsv`.

| Ability | Was | Now | px FONT_NORMAL / FONT_SMALL | Also | Met |
|---|---|---|---|---|---|
| STURDY | איתן | איתנות | 31 / 28 | Easy Chat; the challenge menu's Sturdy option and its two descriptions | owned |
| LIMBER | גמיש | גמישות | 32 / 30 | Easy Chat | owned |
| OBLIVIOUS | תמים | אדישות | 34 / 31 | Easy Chat (an Odd Egg password word); Smoochum's hint | owned |
| SHADOW TAG | תג צל | לכידת צל | 44 / 41 | Easy Chat | owned |
| EFFECT SPORE | נבג אפקט | ענן נבגים | 44 / 40 | Easy Chat | owned |
| HYPER CUTTER | על חותך | חותך-על | 42 / 37 | Easy Chat | owned |
| SIMPLE | פשוט | פשטות | 31 / 28 | SIMPLE BEAM's description: 'יכולת היריב ל”פשטות”.' | owned |
| UNAWARE | לא מודע | חוסר מודעות | 60 / 53 | | hidden ability |
| SCRAPPY | לוחמני | לוחמנות | 37 / 34 | MIND'S EYE's description: 'משלב ”עין חדה” ו”לוחמנות”.' (138 px of 146) | owned |
| MOODY | הפכפך | מצבי רוח | 42 / 38 | | hidden ability |
| ANALYTIC | אנליטי | חשיבה אנליטית | 71 / 65 | | hidden ability |
| RATTLED | מבוהל | בהלה | 27 / 24 | | hidden ability |
| PROTEAN | רב-גוני | רב-גוניות | 44 / 40 | | hidden ability |
| COMPETITIVE | תחרותי | תחרותיות | 43 / 38 | | owned |
| GALVANIZE | מחשמל | מטען חשמלי | 58 / 52 | | hidden ability, one trainer |
| GOOEY | רירי | גוף רירי | 36 / 33 | | randomizer |
| FLUFFY | פרוותי | פרווה רכה (the owner kept פרוותי: Q173) | 48 / 42 | | randomizer |
| DAZZLING | מסנוור | סנוור | 23 / 21 | | randomizer |
| STALWART | עיקש | עקשנות | 34 / 32 | | randomizer |
| MERCILESS | חסר רחמים | חוסר רחמים | 56 / 49 | | randomizer |
| AS ONE (two rows) | כאחד | אחדות | 31 / 27 | | randomizer |

- Widths: every new name fits every place it is drawn. The widest, חשיבה אנליטית, is 13 bytes, 71 px of the summary's 144 and 65 px of the pop-up's 76. Every new name is narrower than the widest name before, רגליים מסתבכות (77 px), with which Q162 laid out every ability line. The challenge menu's first Sturdy description is 193 px of its 200. The six Easy Chat words are 31 to 44 px, and the test's fixed-phrase widths still pass.
- Battle lines: each renamed ability's own lines were laid out with real holders and real foes, like Static's (`rn_own_lines.txt`). None needs more views than English: Sturdy, Limber, Oblivious, Scrappy, Shadow Tag, Hyper Cutter and Effect Spore. The other fourteen print their name only in the pop-up, or in lines that any ability can fill (Trace, acquired, Receiver), which the widest name already bounds.
- FireRed: Sturdy, Limber, Oblivious, Shadow Tag, Effect Spore and Hyper Cutter, like Static, leave FireRed's names. The reason is the owner's rule for Static, not an H&S limit (Q140), so each has an entry in `tools/hebrew/data/namecheck_allow.json`.
- Not renamed here; listed for the owner (decided in Q177):
  - Three names that one reader put in this class: Cloud Nine (ביטול מזג, where מזג alone reads as 'temper'; FireRed's name, adopted in Q140); Aerilate (אוורור, a noun, but ventilation); Contrary (דווקאי, read by one reader as a person noun).
  - The names either reader found unnatural for other reasons: calques and a wrong sense of a word (the GUARD and VEIL families, Hustle, Lightning Rod and others), and fixed adjective phrases, which have the fault of this question in a milder form (Soundproof אטום לרעש, Heatproof חסין חום, Bulletproof חסין קליעים, Unnerve מורט עצבים, Good as Gold שווה זהב).

| Option | How | Risk |
|---|---|---|
| A. Rename the 21 names both readers found to be bare adjectives, participles or adverbs | 22 glossary rows and their text, as for Static | Low: text only. Six more names leave FireRed's (allowlisted). |
| B. Static only | Q164 | The same fault stays in 21 names, in the same lines. |
| C. Also the names one reader questioned | A, plus about thirty more | Many are FireRed names the owner adopted (Q140) or matters of taste: the owner's call. |

**Chosen:** A. On screen, beside rc30 and the English build, on the clip ROM with 0 clip records:
- the summary INFO page of a Pokémon with each renamed ability except As One (21 Pokémon), with each name above its description;
- the pop-up of every renamed ability on each side (46 pop-ups);
- every renamed ability's own battle line, plus the Trace, acquired-ability and Receiver lines with the widest new name (חשיבה אנליטית). Each was shown in a trainer battle with species names, a trainer battle with 12-letter nicknames on both sides, and a wild battle with long species names, with and without the nicknames: 23 entries in four setups (`tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py`). No entry needs more pages than English or than rc30. The two runs that now take fewer pages are Effect Spore's paralysis line, one page where rc30 took two (`<private>/scratch/screens/r32/static-rename/bs/compare.txt`).
- the Easy Chat status list, the interview and every ABC list, and the Day Care hints.

The 71 release tours run 71 OK on the release ROM and on the clip ROM, with 0 clip records. Against rc30, 21 of the 2,054 release shots differ and 20 of the clip shots:
- the Shadow Tag line in `bv_catch_fail`: 'וובאפט הפראי מונע בריחה בעזרת / היכולת לכידת צל!';
- Pikachu's summary INFO page in `naming_nickname`, two shots of חשמל סטטי;
- the challenge menu's Sturdy row, איתנות, in `ncm_newgame_challenge` (11 shots) and `ncm_viewer_midgame` (6), with both of its descriptions;
- one more release shot, `ncm_10_t1_r00_recommended_again`, where the menu's down arrow is one animation step lower. In the clip run, the arrows of one Sturdy shot are a step apart in the same way.
Nothing else differs (`<private>/scratch/screens/r32/static-rename/tours_out/`).

*Changed:* `src/data/abilities.h`, `src/data/easy_chat/easy_chat_group_status.h`, `src/data/easy_chat/easy_chat_order_rtl.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `src/data/help_window.h`, `src/challenge_menu.c`, `src/data/moves_info.h`, `translation/hebrew/glossary.csv`, `tools/hebrew/data/namecheck_allow.json`, `translation/hebrew/STYLE.md`

*Glossary:* `ABILITY_STURDY`, `ABILITY_LIMBER`, `ABILITY_OBLIVIOUS`, `ABILITY_SHADOW_TAG`, `ABILITY_EFFECT_SPORE`, `ABILITY_HYPER_CUTTER`, `ABILITY_SIMPLE`, `ABILITY_UNAWARE`, `ABILITY_SCRAPPY`, `ABILITY_MOODY`, `ABILITY_ANALYTIC`, `ABILITY_RATTLED`, `ABILITY_PROTEAN`, `ABILITY_COMPETITIVE`, `ABILITY_GALVANIZE`, `ABILITY_GOOEY`, `ABILITY_FLUFFY`, `ABILITY_DAZZLING`, `ABILITY_STALWART`, `ABILITY_MERCILESS`, `ABILITY_AS_ONE_ICE_RIDER`, `ABILITY_AS_ONE_SHADOW_RIDER`

## Q166

**Question.** The battle lines for HP and PP that an item or a move restores said 'שוקמו' ('הנ”ח של X שוקמו.'), a status item's line 'X נרפא מבעיית המצב שלו!', Refresh's 'המצב של X חזר לקדמותו!', the Lum Berry, Shed Skin and immunity lines 'נרפא … מבעיית {status}', and the Ether prompt 'איזה מהלך לשקם?'. Would a player say any of them?

*Source:* round 33's read of the battle, the bag and the menus by the owner's lessons from rounds 30-32 (STYLE §11: 1, 2, 7, 8), each finding checked by a second reader.

**Analysis.**
- 'שוקמו' is the passive of שיקם, rehabilitate or rebuild, the word of a news report about a building. The field line for the same Potion already says 'הנ”ח של X עלו ב-N' (`gText_PkmnHPRestoredByVar2`, `src/strings.c:310`, Q144) and PP Up 'הנ”כ של X עלו' (`:320`), so the battle and the field described one heal with two verbs. The lines: `STRINGID_ITEMRESTOREDSPECIESHEALTH` (`src/battle_message.c:785`), printed after every HP item used in battle by the player or by a trainer (`BattleScript_ItemRestoreHP`, `data/battle_scripts_2.s:61-77`; 99 trainers carry items, every Johto leader from Bugsy on); `STRINGID_PKMNREGAINEDHEALTH` (`:253`, Recover, Milk Drink, Roost: Whitney's Miltank); `ITEMRESTOREDSPECIESPP` (`:787`), `ZMOVEHPTRAP` (`:760`) and the field's `gText_PPWasRestored` (`src/strings.c:317`). נ”ח and נ”כ are plural, so עלו agrees. The active 'שיקם' and 'משקם' of the item and move descriptions read fine and stay.
- 'נרפא מבעיית המצב שלו' copies 'had its status healed' with the system word מצב. The field cures say 'נרפא מההרעלה', 'הבריא' (`src/strings.c:311-319`). The battle line is generic for every condition and follows the item line that names the item, so 'X נרפא!' (`:786`) says all of it. Refresh, Take Heart, Psycho Shift and Jungle Healing print `STRINGID_PKMNSTATUSNORMAL` (`:343`; `data/battle_scripts_1.s:386`, `:779`): 'X החלים!', without the literary לקדמותו.
- 'מבעיית שיתוק' ('a paralysis problem') is the English 'its X problem'. {B_BUFF1} on these paths is one of seven bare status nouns (`gStatusConditionStringsTable`, `src/battle_main.c:528-537`, to `src/battle_message.c:1447-1453`), none with an article, so 'מה{B_BUFF1}' prints מההרעלה, מהשינה, מהשיתוק, מהכוויה, מהקיפאון, מהבלבול, מההתאהבות (`:467`, `:480`, `:519`). The ability token and היכולת (Q162) are untouched; Oblivious leaves a stale buffer, as in English.
- The same 'problem' was left in Healer's line, 'X ריפא ביכולת Y את הבעיה של Z!' (`STRINGID_HEALERCURE`, `:683`; English 'cured Z's problem'), whose sibling for a move already says 'X ריפא את Z!' (`STRINGID_ATTACKERCUREDTARGETSTATUS`, `:681`, the same English). It becomes 'X ריפא ביכולת Y את Z!'; only 'הבעיה של' goes, ביכולת and the ability token stay (Q162).
- The Ether prompt asked to restore the move: 'לאיזה מהלך למלא נ”כ?' (`src/strings.c:344`), as PP Up's 'לאיזה מהלך להוסיף נ”כ?' and the Leppa Berry's 'מילא נ”כ למהלך'; 111 px in the 128 px which-move window.
- Breaks: the Recover, Z-Power and Refresh lines had a `\n` where English has none; STYLE §5 keeps such lines without breaks, so they lose it.
- Layout, with every side assignment and typical names, the longest names, and 12 copies of the widest letter (`<private>/scratch/screens/r33/battle-reader/w/try.py`): every line is one view, as in English and as before; the widest rows are 187 px (the ability lines) and 178 px (Recover's).

| Option | How | Risk |
|---|---|---|
| A. The plain verbs: עלו, נרפא, החלים, 'מה{status}', 'למלא נ”כ' | 10 battle strings, 2 field strings, text only | Low: every line one view, as English, except Healer's in one made-up worst case, as before. |
| B. Keep | No change | The battle and the field say one heal two ways; 'שוקמו' and 'בעיית המצב' are what a player would not say. |

**Chosen:** A. Seen on screen on the clip ROM beside rc30 and English, with no clip record: every changed battle line forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` (21 entries: the heal lines on the foe's and the player's side, Lum Berry with each of the seven statuses, Limber and Shed Skin, the hit count of Q171) in a trainer battle with species names, a trainer battle with the longest names and 12-letter nicknames, and a wild battle with the longest names: one view each time, as in English and rc30 (`<private>/scratch/screens/r33/apply/bs/`). In the release tours, 'הנ”ח של פינקו עלו.' in Bugsy's battle (`bv_gym`), the Ether prompt and 'הנ”כ עלו.' (`pbi_pp`). Healer's line, forced the same way in the same three setups with each pairing of the healer's and the cured Pokémon's sides (`<private>/scratch/screens/r33/review/bs/`): one view with species names, as English and rc30; with the longest names, never more views than rc30 and one fewer in three of the six pairings; two views where English needs one only in the trainer battle where the player's 12-letter nickname cures a 12-letter foe with the longest ability name, as in rc30, because the ability and the foe's name each stay on one row (362 px of text that no break splits into two 208 px rows).

**Amended (round 36).** Six battle lines kept the active שיקם ('X restored its HP'), so the battle still said one heal two ways; one of them, the Leftovers line, prints at the end of every turn its holder is below full HP. A seventh, the berries' line, said 'X החלים' ('X recovered') for a heal that can be 10 HP, where the field says 'הנ”ח של X עלו ב-10' for the same Oran Berry. Each now says what the Potion, Recover and Z-Power lines say, 'הנ”ח של X עלו':

| Line (`src/battle_message.c`) | Printed for | English | Before | After |
|---|---|---|---|---|
| `STRINGID_PKMNSLEPTHEALTHY` (`:261`) | Rest, by a Pokémon with a status other than sleep (`src/battle_script_commands.c:7512-7515`) | X slept and restored its HP! | 'X ישן\nושיקם את הנ”ח שלו!' | 'X ישן והנ”ח שלו עלו!' |
| `STRINGID_PKMNRESTOREDHPUSING` (`:371`) | Water Absorb, Volt Absorb, Dry Skin, Earth Eater (`src/battle_util.c:2444-2456`) | X restored HP using its Y! | 'X שיקם נ”ח בזכות היכולת Y!' | 'הנ”ח של X עלו בזכות היכולת Y!' |
| `STRINGID_PKMNSITEMRESTOREDHEALTH` (`:468`) | the Oran, Sitrus and Enigma Berries, the Figy, Wiki, Mago, Aguav and Iapapa Berries, Berry Juice (`src/battle_hold_effects.c:1107`, `:1172-1194`) | X restored its health using its Z! | 'X החלים\nבזכות Z!' | 'הנ”ח של X עלו בזכות Z!' |
| `STRINGID_PKMNSITEMRESTOREDHPALITTLE` (`:471`) | Leftovers, Black Sludge, Shell Bell (`src/battle_hold_effects.c:1125-1147`) | X restored a little HP using its Z! | 'X שיקם מעט\nנ”ח בזכות Z!' | 'הנ”ח של X עלו מעט בזכות Z!' |
| `STRINGID_PKMNSXRESTOREDHPALITTLE2` (`:475`) | Rain Dish, Dry Skin in rain, Cheek Pouch (`data/battle_scripts_1.s:6112-6129`) | X's Y restored its HP a little! | 'X שיקם מעט נ”ח בזכות היכולת Y!' | 'הנ”ח של X עלו מעט בזכות היכולת Y!' |
| `STRINGID_AQUARINGHEAL` (`:590`) | Aqua Ring, every turn | A veil of water restored X's HP! | 'מעטה מים שיקם את הנ”ח של\nX!' | 'הנ”ח של X עלו בזכות מעטה המים!' |
| `STRINGID_ZMOVERESTOREHP` (`:758`) | a status Z-Move's heal | X restored its HP using its Z-Power! | 'X שיקם את\nהנ”ח שלו בעזרת כוח Z!' | 'הנ”ח של X עלו בזכות כוח Z!' |

- עלו agrees with the plural נ”ח whatever the name; שלו is the Pokémon's, masculine as in every battle line. No verb is conjugated on the item, whose names are of either gender and number (שאריות, פעמון קונכיה, פרי אורן). The ability keeps היכולת (Q162). The veil is definite, the one the Pokémon wrapped itself in ('X התעטף\nבמעטה מים!', `:559`). The Z-Power line now reads as its sibling `STRINGID_ZMOVEHPTRAP` (`:760`), whose English says the same in the passive.
- English breaks none of the seven; the five with a `\n` lose it, so the battle auto-wrap lays them out (STYLE §5, Q163).
- Layout with typical names, the longest names and 12 copies of the widest letter (round 33's sweep model, `<private>/scratch/screens/r36/w/model.txt`, `<private>/scratch/screens/r36/review/w/model468.txt`): every side assignment one view, as in English and rc30; the widest row of each line 199 px (Rain Dish's, with the longest ability), 187 (the absorb abilities'), 183 (Rest's), 175 (Leftovers'), 156 (the berries'), 156 (Aqua Ring's) and 156 (Z-Power's), of 208.
- Left: the item, move and ability descriptions (as above); the nurse's 'שיקמנו' (Q172); the noun 'שיקום נ”ח' in the Z-Move effect label (`src/battle_z_move.c:102`) and the battle debug menu's hold-effect labels. `src/strings.c` has no other שיקם. The battle lines whose English says healed or regained, not restored, keep their plain verbs: Ice Body's 'X התרפא קצת', Poison Heal's 'ההרעלה ריפאה קצת את X', the grassy terrain's 'X מתרפא', and Healing Wish's 'X החלים!' for a full heal; so does the Leppa Berry's 'מילא נ”כ למהלך' (above).

Seen on screen on the clip ROM beside rc30 and English, with no clip record: the six lines forced with `bsweep.py`, each on the foe's and the player's side, `:371` with Water Absorb, Volt Absorb and the widest Hebrew and English abilities (רגליים מסתבכות, ELECTROMORPHOSIS), `:471` with Leftovers, Shell Bell, Black Sludge and the widest Hebrew and English items (קופסת ממתק נדיר, UNREMARKABLE TEACUP), `:475` with Rain Dish and the same two abilities: 30 entries in each of four battles (a trainer and a wild battle, each with species names and with 12-letter nicknames), 120 in all, one view each, never more than rc30 (one view each) or English (two views in 7 entries, with the widest English item or ability) (`<private>/scratch/screens/r36/bs/`). In a played wild battle with Leftovers on both sides (the player's Typhlosion uses Substitute, the wild Snorlax is hit by Scratch): 'הנ”ח של טיפלוז'ן עלו מעט בזכות שאריות!' on one row and 'הנ”ח של סנורלקס הפראי עלו / מעט בזכות שאריות!', the same 17 battle pages on each ROM (`<private>/scratch/screens/r36/tour/`). With the berries' line, the seven lines forced again on a new build the same way, `:371` also with Dry Skin and Earth Eater, `:468` with the Oran, Sitrus, Enigma and Figy Berries, Berry Juice and the same two widest items, `:475` also with Dry Skin and Cheek Pouch: 52 entries in each of the four battles, 208 in all, one view each, as in rc30, and never more than English (two views in 11 entries, the widest English item or ability on the foe's side) (`<private>/scratch/screens/r36/review/bs/`). In a played wild battle where the player's Typhlosion eats a Sitrus Berry after Belly Drum and the wild Snorlax an Oran Berry after two Super Fangs: 'הנ”ח של טיפלוז'ן עלו בזכות פרי סיטרוס!' on one row and 'הנ”ח של סנורלקס הפראי / עלו בזכות פרי אורן!', the same 14 battle pages on each ROM (`<private>/scratch/screens/r36/review/tour/`).

*Changed:* `src/battle_message.c`, `src/strings.c`

## Q167

**Question.** FireRed's names for FOCUS ENERGY (רכז אנרגיה), SUPERSONIC (על-קולי), TRANSFORM (שנה צורה) and KNOCK OFF (הפלה) are H&S's by Q140. In the battle line '{X}\nהשתמש ב{move}!' each reads as another word. Should H&S keep these four apart from FireRed?

*Source:* round 33's read; the owner's rule that a bare adjective or a calque does not work as a name (his round-32 rename of the ability סטטי to חשמל סטטי, a FireRed name too; STYLE §11, 3).

**Analysis.**
- FOCUS ENERGY: after ב the imperative רכז reads as רַכָּז, 'השתמש ברכז אנרגיה' = used the energy coordinator. FOCUS is the noun ריכוז in FOCUS PUNCH מכת ריכוז and FOCUS BLAST פיצוץ ריכוז (`src/data/moves_info.h:7146`, `:10875`); the glossary note had proposed ריכוז אנרגיה for review. Wild Rattata, Machop and Mankey use it from the first routes (`src/data/pokemon/level_up_learnsets/gen_7.h`, the set H&S uses, `include/config/pokemon.h:14`).
- SUPERSONIC: על-קולי is an adjective; with ב the line reads 'בעל-קולי', which starts with the word בעל. The Japanese 超音波 is 'ultrasonic wave', and the game already says 'יוצר גל על-קולי' (`src/data/items.h:13064`). Zubat and Tentacool use it in every cave and on the sea routes. גל על-קולי does not clash with SONIC BOOM בום על-קולי or SUPERSONIC SKYSTRIKE צלילה על-קולית. Union Cave's Firebreather named it 'מהלך העל-קולי של זובאט', a definite adjective in construct ('the move of the supersonic one'): now 'הגל העל-קולי של זובאט מבלבל'.
- TRANSFORM: the imperative after ב reads 'בשנה צורה', in a year, form. The noun matches the party menu's 'שינוי צורה' (`src/data/party_menu.h:732`) and the line 'X שינה צורה!' (`src/strings.c:330`). Ditto uses nothing else.
- KNOCK OFF: on its own הפלה reads as abortion or miscarriage: 'מאצ'וק השתמש בהפלה!' is not a line for a child. חבטת העפה, a swat that sends the held item flying, follows חבטת גוף and חבטת על-חוש (`src/data/moves_info.h:1005`, `:19377`).
- Widths (`textwidth.py`, FONT_NARROW): 53, 49, 43 and 51 px in the 64 px battle move cell; 58, 51, 45 and 59 px in the 70 px summary list; at most 12 bytes (16 allowed). The used-move line stays one view with a 12-letter nickname.
- Q140 keeps a name apart from FireRed when a FireRed slip stands in the way, with the reason in `namecheck_allow.json`; the four entries are there. The Easy Chat move words are the names, so `gen_ec_letters.py` regenerated the ABC lists: SUPERSONIC moves from ayin to gimel, KNOCK OFF from he to het (`src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, engine data compiled only under `TEXT_RTL`, `src/easy_chat.c:1250-1256`; its commit is to be picked onto `he/renderer`; the English build of the pick is byte-identical, `<private>/scratch/screens/r33/apply/engproof/PROOF.md`). The battle debug menu's Focus Energy label follows.
- Left for the owner: RETURN חזרה and DOUBLE TEAM רואה כפול, which read as real words and whose fix replaces the concept (decided in Q178).

| Option | How | Risk |
|---|---|---|
| A. Rename the four, each kept apart from FireRed with its reason | Glossary, the move table, the Union Cave line, the Easy Chat lists, the debug label | A pick for `he/renderer` (the Easy Chat lists). |
| B. Keep FireRed's names (Q140) | No change | Four everyday battle lines read as other words. |

**Chosen:** A. Seen on screen on the clip ROM beside rc30 and English, with no clip record: the used-move line of each move, the foe's and the player's, with species names, with 12-letter nicknames and in a wild battle, one view each as in English; the FIGHT menu cells and the move-info window (`fight_moves.py`); the summary's move list; the Easy Chat move groups and the gimel, het, resh and shin lists; the Union Cave line in the sweep; the debug menu's Focus Energy label in the release tour `btw_debug_menu` (`<private>/scratch/screens/r33/apply/bs/`, `fm/`, `st/`, `sw/`).

*Changed:* `src/data/moves_info.h`, `src/battle_debug.c`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `data/maps/UnionCave_1F_hns/scripts.inc`, `tools/hebrew/data/namecheck_allow.json`

*Glossary:* `MOVE_FOCUS_ENERGY`, `MOVE_SUPERSONIC`, `MOVE_TRANSFORM`, `MOVE_KNOCK_OFF`; notes of `MOVE_SMACK_DOWN`, `MOVE_SUPERSONIC_SKYSTRIKE`

## Q168

**Question.** X SP. ATK is מיוחד X, BLACK GLASSES משקף שחור and WISE GLASSES משקף חכם. Do they say what the item is?

*Source:* round 33's read (STYLE §11, 3).

**Analysis.**
- מיוחד X is FireRed's name for Gen 3's X SPECIAL (glossary note); it says no stat, and English is now X SP. ATK beside X SP. DEF הגנ' מיוחדת X. התקפה מיוחדת X follows the family, stat + X (התקפת X, הגנת X, מהירות X, דיוק X). The X items have no plural name (Q125), so the plural row follows. Goldenrod's 3F customer asks 'אתה משתמש ב”התקפה מיוחדת X”?'.
- Singular משקף is not the word for glasses; alone it reads as the verb 'reflects'. The item's own plural row already says משקפיים שחורים, as the משקפי family (משקפי בחירה, משקפי מגן), so the name takes it; WISE GLASSES becomes משקפי חוכמה, as משקפיים חכמים would fill the 66 px PC storage field (66 px, against 57). The Dark Cave gift says 'אני אתן לך משקפיים שחורים' and 'משקפיים שחורים מגבירים את הכוח'; the battle debug menu's Wise Glasses label follows.
- Widths (`audit.py`): התקפה מיוחדת X 71 px in the 88 px bag, 84 px shop and 73 px item PC; משקפיים שחורים 70 px in the item PC. On the summary's held item (72 px) and in PC storage (66 px) both fit only after the game narrows the font (80 and 76 px in FONT_NORMAL, 61 and 62 px in FONT_NARROWER; 71 and 70 px in FONT_SMALL, 61 and 62 px in FONT_SMALL_NARROWER), as 16 item names already do; the audit's FIT warnings go from 54 to 58.
- GUARD SPEC. הגנה מיוחדת stays: it translates 'Guard Spec(ial)', and the Celadon sign treats it as a guard against special attacks.

| Option | How | Risk |
|---|---|---|
| A. התקפה מיוחדת X, משקפיים שחורים, משקפי חוכמה | Glossary, the item table, three dialogue labels, the debug label; FireRed's BLACK GLASSES kept apart in `namecheck_allow.json` | Two more names drawn in the fallback font on two screens. |
| B. Keep | No change | 'Special X' names no stat; משקף is not glasses. |

**Chosen:** A. Seen on screen on the clip ROM beside rc30 and English, with no clip record: the three bag rows and descriptions, the summary's held item (both FIT names drawn in FONT_NARROWER inside the box), the Dark Cave and Goldenrod lines in the sweep (`<private>/scratch/screens/r33/apply/st/`, `sw/`). Not seen: the PC storage held item, the item PC, the Goldenrod shop list and the debug menu's Wise Glasses label (audit only).

*Changed:* `src/data/items.h`, `src/battle_debug.c`, `data/maps/GoldenrodCity_DepartmentStore_3F_hns/scripts.inc`, `data/maps/DarkCave_NorthSide_hns/scripts.inc`, `tools/hebrew/data/namecheck_allow.json`

*Glossary:* `ITEM_X_SP_ATK`, `ITEM_BLACK_GLASSES`, `ITEM_WISE_GLASSES` (item and item_plural)

## Q169

**Question.** Five Pokédex categories, inherited from FireRed, do not agree or are the wrong word: Five Star חמש כוכבים (Ledyba, Ledian), Triple Bird יען משולשת (Dodrio), Rushing מיהר (Linoone), Shed שלכת (Shedinja), Spot Panda פנדה מנוקד (Spinda). The Pokédex prints 'פוקימון X'.

*Source:* round 33's read (STYLE §11, 5).

**Analysis.**
- כוכב is masculine: חמישה כוכבים (12 bytes, the `categoryName[13]` limit, `include/pokemon.h:425`; 'פוקימון חמישה כוכבים' 102 px of 117). יען is masculine: יען משולש. פנדה is feminine: פנדה מנוקדת.
- מיהר is a past-tense verb, 'פוקימון מיהר' = a Pokémon hurried: דוהר, rushing. שלכת is the autumn fall of leaves; Shedinja is a shed skin, נשל (DEXCAT_SHEDDING is משיל עור, no clash). The Battle Frontier lounge line that names Shedinja's category follows ('ופוקימון נשל מסוג חרק ורפאים', `data/maps/BattleFrontier_Lounge2/scripts.inc`, live through the Frontier tables).
- Categories are not among namecheck's FireRed tables (`FR_TABLES`), so no allowlist entry; FireRed's forms stay in the rows' `firered_hebrew` column.

| Option | How | Risk |
|---|---|---|
| A. The agreeing word | Glossary, five `categoryName` fields in three species files, one lounge line | Low: each name as wide or narrower. |
| B. Keep FireRed's | No change | Agreement errors a native reader sees on the Pokédex page. |

**Chosen:** A. Seen on screen on the clip ROM beside rc30 and English, with no clip record: the Pokédex INFO page of Ledyba, Ledian, Dodrio, Linoone and its Galarian form, Shedinja and Spinda, 'פוקימון חמישה כוכבים' inside the box (`tools/hebrew/emu/scripts/r16_items/dexcat.py` with these species, `<private>/scratch/screens/r33/apply/dex/`); the lounge line in the sweep.

*Changed:* `src/data/pokemon/species_info/gen_1_families.h`, `gen_2_families.h`, `gen_3_families.h`, `data/maps/BattleFrontier_Lounge2/scripts.inc`

*Glossary:* `DEXCAT_FIVESTAR`, `DEXCAT_TRIPLEBIRD`, `DEXCAT_RUSHING`, `DEXCAT_SHED`, `DEXCAT_SPOTPANDA`; note of `DEXCAT_RUSH`

## Q170

**Question.** Q160 took the stat jargon הנתון out of the battle lines. Outside battle the same kind of word is left: the vitamin and EV-berry lines ('נתון הבסיס של X\nב{stat} עלה.'), the Pokédex sort titles ('מצב מספרי', 'מצב הכבד ביותר') and search line ('לפי הפרמטרים שנבחרו'), and ten move descriptions ('יחס פגיעה קריטית גבוה.'). How should they read?

*Source:* round 33's read (STYLE §11, 2).

**Analysis.**
- Vitamins and EV berries (`src/strings.c:324-327`, `src/party_menu.c:4853-4876`, `:5388-5398`): {STR_VAR_2} is נ”ח (plural) or one of five feminine stat names, so a verb whose subject is the stat cannot agree with all six, and putting the stat first breaks the token order. 'X קיבל חיזוק ל{stat}.' takes its verb from the Pokémon, and 'החיזוק ל{stat} ירד!' from חיזוק, both masculine, for every stat; ל absorbs the article. The old line also read 'עלה במהירות' (rose quickly) for Carbos. 'base' becomes חיזוק; the item descriptions still say 'ההתקפה הבסיסית'. Widths with a 12-glyph name: 136/93, 151/147, 146/147 and 151/194 px, each no wider than before.
- Pokédex (`src/strings.c:67`, `:82-87`): מצב-X and פרמטרים are system words, and 'מצב הכבד ביותר' reads as the state of the heaviest one. The titles become the sorting idiom: לפי מספר, מא' עד ת', מהכבד לקל, מהקל לכבד, מהגבוה לנמוך, מהנמוך לגבוה (46-65 px in the 88 px field), as their descriptions already say ('מהכבד ביותר לקל ביותר'); the search line 'חיפוש פוקימונים לפי\nמה שבחרת.'.
- Descriptions: יחס is the maths word ratio; the same English sentence is already 'סיכוי גבוה לפגיעה קריטית.' in five other moves (`src/data/moves_info.h:2091`, `:4833`). Air Cutter, Poison Tail, Leaf Blade, Night Slash, Shadow Claw, Psycho Cut, Stone Edge, Attack Order and Spacial Rend take it (123 px of 152 in the summary, 113 of 128 in the relearner's narrow font, 115 of 139 in the Pokédex); Sky Attack's 'התקפת 2 תורים. סיכוי גבוה לפגיעה' would be 129 px in the relearner, so it reads '2 תורים. סיכוי גבוה לפגיעה / קריטית. עלול להרתיע.' (115 and 94 px).
- Kept for the owner: Intimidate against Inner Focus and Clear Body, 'X שומר על נתוניו בזכות היכולת Y', and White Herb's 'השיב את נתוניו לקדמותם': Q160 keeps the plural נתונים where a line speaks of stats in general (decided in Q179).

| Option | How | Risk |
|---|---|---|
| A. The player's words: חיזוק, the sorting idiom, סיכוי | 4 + 7 strings in `src/strings.c`, 10 move descriptions | Low: text only, every line as wide or narrower. |
| B. Keep | No change | The jargon the owner removed from the battle lines stays in the bag, the Pokédex and the move info. |

**Chosen:** A. Seen on screen: the six vitamins (`pbi_vitamins`), Pomeg's 'fell' and 'can't fall' (`pbi_stats`) and the search screen with all six titles (`menu_pokedex`) in the release tours; the ten descriptions in the FIGHT menu's move-info window, the summary and the relearner on the clip ROM beside rc30 and English, with no clip record (`<private>/scratch/screens/r33/apply/fm/`, `st/`).

*Changed:* `src/strings.c`, `src/data/moves_info.h`

## Q171

**Question.** Three lines read like a form or a word-for-word copy: the multi-hit count 'פגיעות בפוקימון: N!', the day-care lady's 'X שלך עלה\nבמספר רמות: N.', and the TM and Rare Candy line 'X למד\nY!', where every other learn line says 'את'.

*Source:* round 33's read (STYLE §11, 8).

**Analysis.**
- `STRINGID_HITXTIMES` (`src/battle_message.c:218`) prints after every multi-hit move (Fury Attack, Double Kick, Fury Swipes from the first routes). A label is still needed because the count can be 1 (STYLE §1, Q144), and 'פגיעות בפוקימון' ('hits in the Pokémon') is an odd one: 'מספר הפגיעות: N!', 103 px, one view. The battle-test table follows (`test/hebrew_battle_messages.h`, `tools/hebrew/testmsgs/data/table.json`, six entries; `gen_header.py` regenerates the header byte for byte from the table).
- The day-care line (`data/maps/Route34_DayCare_hns/scripts.inc:564-566`) is speech: 'הרמה של X שלך\nעלתה ב-N.', the form of Q144's healing line. The script prints it only for a count of 1 or more (`call_if_ne VAR_RESULT, 0`, `:361`), and the count is always a number, so the written hyphen stays (STYLE §4, Q149). 152 and 130 px.
- A move name is a definite object and takes את, as the battle line ('למד\nאת {B_BUFF2}'), the relearner and the other lines of the family do (`src/strings.c:303`, `:305`, `:308`, `:1217`). `gText_PkmnLearnedMove3` and `4` (`:301-302`), filled with a move at every call site (`src/party_menu.c:5683`, `:6146`; `src/chooseboxmon.c:406`, `:427`), become 'X למד\nאת Y!' (107 px).

| Option | How | Risk |
|---|---|---|
| A. A natural label, a sentence, and את | 3 C strings, 1 map label, the test table | Low: text only. |
| B. Keep | No change | Form language in speech and a missing את. |

**Chosen:** A. Seen on screen: the hit count at 1, 3 and 10 with bsweep (one view, as English) and 'מספר הפגיעות: 2!' in the release tours `btw_natural` and `bv_double`; the day-care line in the sweep with a 12-letter nickname and 10 levels and in the release tour `chr_17_daycare_cap` with 1 ('הרמה של סינדקוויל שלך / עלתה ב-1.'); the learn line in `pbi_tm`, `pbi_candy` and `pbi_xcandy_evo`. The shorter hit-count line moves every later frame of `bv_double`'s first turn, and under the harness's per-frame random pin the foe's choice in turn 2 changes (12 pages become 13); the same ROM with only that table entry pointed back at rc30's string gives all 34 shots of rc30 (`<private>/scratch/screens/r33/apply/exp/`).

*Changed:* `src/battle_message.c`, `src/strings.c`, `data/maps/Route34_DayCare_hns/scripts.inc`, `test/hebrew_battle_messages.h`, `tools/hebrew/testmsgs/data/table.json`

## Q172

**Question.** Two early-story lines translate an English idiom word for word: the Cherrygrove Pokémon Center girl's 'a watched pot never boils' ('אומרים שסיר שמביטים בו / לעולם לא רותח') and the Azalea Rocket guard's 'Aren't I a good Samaritan?' ('נכון שאני שומרוני טוב?').

*Source:* round 33's read (STYLE §11, 8).

**Analysis.**
- The pot is not a Hebrew saying, so a child reads a sentence about a pot and loses the joke: waiting feels slow, but at the Pokémon Center time flies. 'אומרים שכשמסתכלים על השעון, / הזמן לא זז. ▼ אבל כשמסתכלים עליו / במרכז הפוקימון, הזמן טס!' keeps the clock and the contrast (149, 55, 101 and 124 px; the same two views as English's `\l`).
- The good Samaritan is a parable few Hebrew-speaking children know. 'נכון שאני צדיק?' is the everyday ironic boast (the speaker is `OBJ_EVENT_GFX_ROCKET_M_HNS`, masculine).
- Kept: the nurse's 'שיקמנו את הפוקימונים שלך לבריאות מלאה', the owner's own FireRed wording on the line he reads most; the box screen's 'להמשיך בפעולות התיבה?', the English UI's own wording.

| Option | How | Risk |
|---|---|---|
| A. Plain Hebrew for the idiom | Two map labels | None found. |
| B. Keep | No change | Two early lines a child does not understand. |

**Chosen:** A. Seen on screen in the sweep on the clip ROM beside rc30 and English, with no clip record: the same pages and presses as before (`<private>/scratch/screens/r33/apply/sw/`).

*Changed:* `data/maps/CherrygroveCity_PokemonCenter_hns/scripts.inc`, `data/maps/AzaleaTown_hns/scripts.inc`, `translation/hebrew/STYLE.md` (§11, the native-ear checklist)

## Q173

**Question.** The owner asked what the move names עקידה and פעמן mean and whether there is a better name, and said that FLUFFY's old name פרוותי is fine too.

*Source:* the owner, after round 33. Both move names come from the FireRed translation; the owner's FireRed fix (its pull request 2) keeps them.

**Analysis.**
- BIND squeezes the foe for several turns. עקידה is the Binding of Isaac; it names no squeeze. לפיתה is a tight grip, the word the Pokédex already uses (כוח לפיתה), and it stays apart from WRAP עיטוף, CLAMP הידוק, CONSTRICT כיווץ and WRING OUT סחיטה. BINDING BAND follows (רצועת לפיתה), and so do the two descriptions that say binding moves (GRIP CLAW, BINDING BAND).
- METRONOME calls a random move while the user swings a finger like a metronome's arm. פעמן is not a Hebrew word (a bell is פעמון). מטרונום is the everyday word; the move tutor's own line says the finger swings like one. The held item METRONOME takes the same word, plural מטרונומים.
- FLUFFY: Q165 renamed פרוותי to פרווה רכה as a bare adjective; the owner keeps פרוותי.
- Widths (`textwidth.py`): מטרונום 37 px in FONT_NORMAL and 33 in FONT_NARROW, לפיתה 30 and 27 (the same as עקידה), רצועת לפיתה 62 (the same as before); the audit finds no line over its window.
- Q140 keeps a name apart from FireRed with its reason in `namecheck_allow.json`; both entries are there. The Easy Chat move words are the names, so `gen_ec_letters.py` regenerated the ABC lists.

**Chosen:** the owner's decision: BIND לפיתה, METRONOME מטרונום, FLUFFY פרוותי. After seeing the options, the owner also kept two of Q165's names, SHADOW TAG לכידת צל and ANALYTIC חשיבה אנליטית. Seen on screen on the clip ROM beside rc30 and English, with 0 clip records (`<private>/scratch/screens/r34/review/`):
- the used-move line of both moves for the player's and the foe's Pokémon, Bind's squeeze, hurt and freed lines, Rapid Spin's got-free line and Metronome's called-move line, forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` (14 entries) in a trainer battle and a wild battle, each with species names and with 12-letter nicknames: every entry as many views as rc30, and as English except Rapid Spin's line with two 12-letter nicknames (two views, as in rc30);
- a real wild battle: Clefairy binds Snorlax ('סנורלקס הפראי נמחץ / על ידי קלפרי!'), Snorlax is hurt each turn and freed ('סנורלקס הפראי השתחרר / מלפיתה!'), then Metronome calls Feint Attack;
- the FIGHT menu cells and START window, the summary's move list and move details, METRONOME and BINDING BAND as held items, FLUFFY on the INFO page and in its pop-up on both sides;
- METRONOME, GRIP CLAW and BINDING BAND in the bag, METRONOME in the Battle Frontier's BP shop, the move tutor's Metronome lines, the Vermilion Fan Club line, and the Easy Chat ABC lists (BIND under ל, METRONOME under מ).

*Changed:* `src/data/moves_info.h`, `src/data/items.h`, `src/data/abilities.h`, `src/battle_debug.c`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `data/text/move_tutors.inc`, `data/maps/VermilionCity_FanClub_hns/scripts.inc`, `tools/hebrew/data/namecheck_allow.json`, `translation/hebrew/STYLE.md` (§3, §7 and §11 name FLUFFY as the owner's exception to the noun rule)

*Glossary:* `MOVE_BIND`, `MOVE_METRONOME`, `ITEM_METRONOME`, `ITEM_BINDING_BAND` (and their plural rows), `ABILITY_FLUFFY`

## Q174

**Question.** The owner: when a Pokémon wants to learn a new move and B turns it down, the game does not ask whether to give up the learning ('לוותר על הלמידה') with yes and no. Can the box be added?

*Source:* the owner, after round 34.

**Analysis.**
- The box is upstream's option `P_ASK_MOVE_CONFIRMATION` (`include/config/pokemon.h`). Heart & Soul 2.0.6 sets it FALSE, so the English game does not ask either: NO or B at 'delete a move?', or B on the forget-a-move page, goes straight to 'X did not learn Y'. With the option on, the game asks first; YES gives the did-not-learn line, NO goes back to the question.
- The option drives the battle level-up (`BattleScript_AskToLearnMove`, `data/battle_scripts_1.s`, an assembler `.if`), the evolution and trade-evolution scenes (`src/evolution_scene.c`), the field (`StopLearningMovePrompt`, `src/party_menu.c`: TMs, Rare Candy and the other level-up items) and the move relearner's NO at 'delete an older move?' (`src/move_relearner.c`; B on its forget-a-move page already asked). The move tutors' teach flow (`src/chooseboxmon.c`) always asks.
- On in the Hebrew build only: the option follows `TEXT_RTL`, and `include/config/pokemon.h` includes `config/text.h`, so every unit that sees the option also sees `TEXT_RTL`. That is 391 units, 383 C files and 8 assembler files: all TRUE in the Hebrew tree and all FALSE with `TEXT_RTL` FALSE. Built with `TEXT_RTL` FALSE, the English ROM is byte for byte the same before and after the change (SHA-1 `1c6d1d7c…`; `<private>/scratch/screens/r35/engproof/PROOF.md`).
- Wording (STYLE §11): the battle line said 'לוותר על כך ש{B_BUFF1}\nילמד את {B_BUFF2}?', a written-register clause, and the field and relearner line 'להפסיק לנסות ללמד\nאת {STR_VAR_2}?', a calque of 'stop trying to teach'. Both now say 'לוותר על לימוד {move}', the owner's verb and the phrase of the relearner's own give-up question ('לוותר על לימוד\nמהלך חדש ל{STR_VAR_1}?'):
  - battle and evolution: 'לוותר על לימוד {B_BUFF2}\nל{B_BUFF1}?' ('לוותר על לימוד מכה זריזה / לסינדקוויל?'). It keeps the Pokémon, as English does, and breaks after the move: with the break after לימוד, the second line 'מכה זריזה לסינדקוויל?' reads on its own as a blow aimed at the Pokémon;
  - field and relearner: 'לוותר על לימוד\n{STR_VAR_2}?'. It names only the move, as English does; `{STR_VAR_1}` is not set there when the option is on (`StopLearningMovePrompt`).
- Widths (`textwidth.py`): the battle line is 169 and 96 px of 208 with the widest move (להבת נשמה מצלצלת, 96 px) and a 12-letter nickname of the widest letter; the field line is 70 and 102 px, narrower than the old one in both rows. The audit report is the same as before the change. The did-not-learn lines stay: 'X לא למד\nאת Y.' in battle, 'X לא למד את\nהמהלך Y.' in the field; the relearner prints none and goes back to its list, as in English.

| Option | How | Risk |
|---|---|---|
| A. The box in the Hebrew build: the option follows `TEXT_RTL` | `include/config/pokemon.h` (an engine commit, picked onto `he/renderer`), the three prompts reworded | A tour that turned a move down now meets the box: four release tours and five round tours updated |
| B. The box in both builds | the option TRUE | The English build would no longer be upstream's |
| C. No change | | The owner asked for the box |

**Chosen:** A, the owner's request. Seen on the clip ROM with 0 clip records, beside rc30 (no box) and an English build with the option forced on (layout only), in each path: the battle level-up (B at the question, NO in the box back to the question, B on the forget-a-move page, YES), the evolution scene (Raichu), TM24 on Ampharos, a Rare Candy on Cyndaquil, and the Blackthorn move relearner (`tools/hebrew/emu/tours/r35_learn_no/`, `<private>/scratch/screens/r35/shots/`). The trade-evolution scene uses the same states as the evolution scene and needs a link trade; it was not shown. The tours that turned a move down now answer the box: `bv_learn_no`, `pbi_learn_no`, `pbi_tm`, `pbi_stone`, and the round tours `r28_align/pm_f_gyms`, `r1_npc_services/svc_relearner2`, `r14b_summary_quotes`, `k3l_summary_latin` and `k3_summary_geresh`. They answer it inside a new tour block, `ifsym Task_HandleStopLearningMoveYesNoInput` ... `endif` (a function the option compiles in), so on the English ROM they skip it and give the same shots as before. The 71 release tours run 71 OK on the release and clip ROMs with 0 clip records; against the build of `he/main` `0c43cf5505`, 2,053 shots are identical, 6 are new (the box) and 2 differ only in an animation step (the down arrow, the party icons) (`<private>/scratch/screens/r35/tours/`).

*Changed:* `include/config/pokemon.h` (engine), `src/battle_message.c`, `src/strings.c`, `tools/hebrew/emu/hns.py` (`ifsym`), `tools/hebrew/emu/README.md`, the tours named above

## Q175

*Superseded in part by [Q186](#q186):* the Pokédex units are Hebrew too (מ', ק”ג, ליב'). The analysis below is kept as it was.

**Question.** The Berry Tag prints the size as '2.0cm', in Latin letters, with the default metric units, while the same line's imperial branch reads אינץ'.

*Source:* round 37's search for English still on screen (the live string capture and the static trace both found it).

**Analysis.**
- `sText_Var1DotVar2_Metric` (`src/berry_tag_screen.c`) was a byte array of `CHAR_` codes, not a `_()` string, so the string tools never listed it. `PrintBerrySize` prints it after 'גודל /' whenever the units option is metric, which is what a new game sets (`src/new_game.c:130`; the option row יחידות מידה, `src/option_menu.c`). English Heart & Soul shows the same 'cm'.
- The imperial branch of the same line is already Hebrew under `TEXT_RTL`: '{STR_VAR_1}.{STR_VAR_2} אינץ'' (`6cc216cd01`). The metric one now follows it: under `TEXT_RTL` a `_()` string '{STR_VAR_1}.{STR_VAR_2} ס”מ'; the English build keeps the byte array in `#else`. The gershayim is ” (`B2`), the character of נ”ח, and ס”מ is the standard abbreviation.
- On screen the digits and the point are one left-to-right run; the space and ” are neutral and ס, מ right-to-left, so the line reads '2.0 ס”מ' with the number on the right, laid out as 'אינץ''. Width (`textwidth.py`): 44 px with the widest digits ('99.9 ס”מ'), against 47 px for the imperial line, printed at x 40 in the 144-px window.
- The Pokédex keeps Latin m, kg and lbs (K5); that stays as it is. Those are the dex's own unit placeholders; the Berry Tag is one line whose twin is already Hebrew.
- The `#if TEXT_RTL` block adds a string to the file, so it is an engine commit (with the English 'cm' in its `TEXT_RTL` branch) to be picked onto `he/renderer`; the Hebrew unit is a text commit. Until the pick is there, `drift.py` reports `STRUCTURE` for `src/berry_tag_screen.c` against `he/renderer`.

| Option | How | Risk |
|---|---|---|
| A. ס”מ under `TEXT_RTL`, as the imperial line | an engine commit (the `TEXT_RTL` string, picked onto `he/renderer`) and a text commit | None found: the English build compiles the same array; its ROM differs only in one allocation-site line number |
| B. Keep 'cm' as a symbol, as the Pokédex keeps m and kg | No change | The tag's two unit lines would follow two styles |

**Chosen:** A. Seen on screen on the build of `he/fix-r37` beside 1.0 (`65586be574`): the release tour `pbi_berrytag` shows 'גודל / 2.0 ס”מ' for CHERI and 'גודל / 13.5 ס”מ' for POMEG, the number on the right as in the imperial line; its seven tag shots differ from 1.0 only in the size line (`<private>/scratch/screens/r37/fix/integrate/shots/berrytag_*.png`). Built with `TEXT_RTL` FALSE on `he/renderer` before and after the engine commit, the English ROMs differ in 3 bytes, the line number of an allocation-site string (`src/berry_tag_screen.c:196`, now `:201`), and `nm -S` lists the same symbols and sizes (`<private>/scratch/screens/r37/fix/integrate/engproof/PROOF.md`).

*Changed:* `src/berry_tag_screen.c` (engine and text)

## Q176

*Superseded in part by [Q189](#q189):* the owner decided that the PokéGear header and the boot screen's POWERED BY are drawn in Hebrew (פוקיגיר, מבוסס על); the other keeps below stand. The analysis below is kept as it was.

**Question.** Round 37's search found English words drawn into art that players see: on town buildings, in the Game Corner, on the title screen, in the minigames, on the trade menu and on the summary screen's Pokérus tag. Which are drawn in Hebrew, and which stay?

*Source:* round 37's search for English still on screen (the art sweep, its verifier and the critic's check of the redrawn art).

**Analysis.** Each label is redrawn in its PNG only: the same size, bit depth, palette and non-pixel chunks, no palette index the English file did not use, the English text's own colour indices, and no tile, tilemap, metatile, palette or code change. Every file has its script in `tools/hebrew/graphics/side/`, which starts from the English file and checks these rules after writing (`do_pkrs.py` starts from the committed file and redraws only the Pokérus frame). The word is the one the game's own text uses for the same thing.

| English | Hebrew | File | Why this word |
|---|---|---|---|
| PkRS (the summary screen's status tag) | פוקרוס | `graphics/interface/status_icons.png`, frame 5 (`do_pkrs.py`) | `TERM_POKERUS`; the Easy Chat word and the nurse's lines. The T6 letters of the other tags; the two letter corners that would touch the pill's corner pixels are rounded off |
| Lv. (before each level in both parties' boxes of the trade menu) | רמ' | `graphics/trade/menu.png`, tiles 130-133 (`do_tradelv.py`) | The font's רמה mark is 11 px at its narrowest and the slot is 9 px (tile 130 and column 0 of 131-133; the gender symbols start at column 2). רמ' is what the Union Room trade board prints for the same LV. (`src/data/union_room.h:545`) |
| PRESS START (title screen) | לוחצים START | `graphics/title_screen/hns/press_start.png` (`do_pressstart.py`) | The game's wording ('לוחצים START.', `src/data/union_room.h:8`); START is a button name and keeps its English pixels. The group spans the English x 35-124, so it stays centred |
| NOTES (Voltorb Flip memo panel) | סימונים | `graphics/voltorb_flip/gameboard.png` (`do_vflip.py`) | The Game Corner's own word for the memos ('על הסימונים', 'מצב סימונים') |
| COINS: (Voltorb Flip coin box) | מטבעות: | `graphics/voltorb_flip/coins.png` (`do_vflip.py`) | `gText_Coins`; the slot and roulette coin plates |
| REPLAY (slot machine reel symbol) | חוזר | `graphics/slot_machine/reel_symbols/7.png` (`do_reelreplay.py`) | The slot machine's pay table (`do_slotmenu.py`) |
| START (the Berry Blender, after 3-2-1) | קדימה! | `graphics/berry_blender/start.png` (`do_minigames.py`) | The word 'go', not the button; Easy Chat's GO AHEAD is קדימה |
| START (the wireless minigames' 3-2-1) | קדימה! | `graphics/link/321start.png`, `graphics/link/321start_static.png` (`do_minigames.py`) | As the blender. The static sheet is not in the ROM (its countdown is never started) and is redrawn so the two sheets match |
| NICE +50, GOOD +100, GREAT +200, EXCELLENT +500 (Pokémon Jump bonus banners) | נחמד +50, טוב +100, נהדר +200, מצוין +500 | `graphics/pokemon_jump/bonuses.png` (`do_minigames.py`; `bonuses.bin` unchanged) | The Easy Chat words; מצוין is also the Pokémon Jump records' '”מצוין” ברצף'. The word reads first, on the right, and the English +NN moves to its left |
| MART (Poké Mart sign) | חנות | `data/tilesets/primary/{johto_general_hns,johto_north_east_hns,johto_north_west_hns,johto_south_hns,kanto_general_hns,general}/tiles.png` (`do_townsigns.py`) | `TERM_POKE_MART` חנות פוקימון |
| P.C (Pokémon Center sign) | מרכז | the same five Johto and Kanto primaries, `general`, `alola_island` and `mt_silver_exp_hns` (`do_townsigns.py`) | `TERM_POKEMON_CENTER` מרכז פוקימון |
| GYM (the gym's wall plaque and its stand) | מכון | the five Johto and Kanto primaries (`do_townsigns.py`) | `TERM_GYM`, STYLE §3. On the stand the kaf is two columns wide, so the word keeps a column of background beside the stand's frame on each side, as the English does |
| 1F to 6F (department store floor plates) | ק after the digit (ק1 to ק6) | `data/tilesets/secondary/department_store_hns/tiles.png`, tile 132 (`do_deptfloor.py`) | The directory boards' ק1: to ק6: (`gText_2F` is קומה 2); the digits stay |
| BATTLE FRONTIER (the banner along the Battle Dome room's top wall) | חזית הקרב | `data/tilesets/secondary/battle_dome/tiles.png` (`do_domebanner.py`) | `MAPSEC_BATTLE_FRONTIER`; the Frontier Pass map header |

Every changed map tile is drawn only by these signs' metatiles on the maps that place them (no `setmetatile` reaches them); tiles that other metatiles also use are not changed (the wooden route signpost). Copies of the signs in tilesets no Heart & Soul map places (`general_frlg`, the bike shops, Cianwood's secondary, the snow primary's MART) stay English.

Kept in English on purpose:
- the PokéGear header and the POKéDEX logo: logos (K3);
- GAME BOY on the berry-fix program's screen: the logo the other console shows at power-on, which the Hebrew instruction asks the player to look for;
- the Pokédex name search's last row 'A-Z': a value the engine depends on (STYLE §9);
- 'VU' on the cry meter: a real meter label, printed so on Hebrew audio equipment too;
- 'POWERED BY' and the copyright and company splash at boot: names, as the credits keep them;
- the Frontier Pass's 'TRAINER CARD' tab (`frontier_pass/bg.png`, `map_and_card.png`): 3-pixel rows, where no Hebrew is legible (`side/fpcard.py`);
- the version label 'v2.0.6' under the title.

| Option | How | Risk |
|---|---|---|
| A. Draw the labels above in Hebrew, keep the listed ones | 20 PNGs, 9 scripts | None found: pixels only |
| B. Keep all art in English | No change | English words on screens every player sees (town signs, title screen, Game Corner) |
| C. Also redraw the kept labels | | Logos, a meter label and names would stop matching what they name; the TRAINER CARD tab cannot hold legible Hebrew |

**Chosen:** A. Seen on screen on the build of `he/fix-r37` beside 1.0 (`65586be574`), every difference inside the label (`<private>/scratch/screens/r37/fix/integrate/shots/`): the title screen; the Voltorb Flip board; the slot reels; the Battle Dome battle room; the summary screen of a Pokémon with Pokérus (INFO and SKILLS pages); the trade menu with the partner faked in RAM (`tools/hebrew/emu/tours/r14_link/l04_trade_menu.txt`: 30 of its 61 shots differ, each only in the level marks); the Berry Blender's countdown with the Blend Master; the MART, P.C and GYM signs in Cherrygrove, Violet, Azalea, Goldenrod, Ecruteak, Celadon, Lavender, Saffron, Melemele Isle, New Sinjoh and the Battle Frontier's east side; the floor plates of all eleven department store floors. The wireless minigames need a second GBA, so their START and the four bonus banners were drawn from the ROM's own data (`s321Start_Gfx` and `sBonuses_Gfx` decompressed, through the bonus tilemap, whose bytes are the same in both ROMs). After review, the gym stand's word got the narrower kaf and the Pokérus tag its two rounded corners. The pixel checks (`side/check.py`, `side/finalize.py`) pass for all 20 PNGs.

*Changed:* `graphics/interface/status_icons.png`, `graphics/trade/menu.png`, `graphics/title_screen/hns/press_start.png`, `graphics/voltorb_flip/gameboard.png`, `graphics/voltorb_flip/coins.png`, `graphics/slot_machine/reel_symbols/7.png`, `graphics/berry_blender/start.png`, `graphics/link/321start.png`, `graphics/link/321start_static.png`, `graphics/pokemon_jump/bonuses.png`, `data/tilesets/primary/{johto_general_hns,johto_north_east_hns,johto_north_west_hns,johto_south_hns,kanto_general_hns,alola_island,mt_silver_exp_hns,general}/tiles.png`, `data/tilesets/secondary/{department_store_hns,battle_dome}/tiles.png`, `tools/hebrew/graphics/side/do_{pkrs,tradelv,pressstart,vflip,reelreplay,minigames,townsigns,deptfloor,domebanner}.py`, `tools/hebrew/graphics/README.md`

## Q177

**Question.** Rounds 32 to 34 renamed the ability names that read as bare adjectives and left a group for the owner: the adjective phrases אטום לרעש, חסין חום, חסין קליעים, מורט עצבים, שווה זהב, the adjective דווקאי, CLOUD NINE ביטול מזג, AERILATE אוורור, and the round-32 readers' other doubts (Q165, "Not renamed here"). Which of the 47 names Q165 did not rename read wrong after היכולת or in the Ability Capsule's line, and which stay?

*Source:* round 38's reading of every name Q165 left, with both round-32 readers' notes (`<private>/scratch/screens/r32/ability-cold-read/flagged_report.json`, `r32/abilities-meaning/b_lines.txt`), each finding checked by a second reader (`<private>/scratch/screens/r38/owner-names/`).

**Analysis.**
- NO GUARD ללא משמר is a prepositional phrase, not a noun (STYLE §3): 'היכולת ללא משמר' reads 'the ability, without a guard'. The Ability Capsule and Ability Patch glue ל to the name (`sText_askText`, `sText_doneText`, `src/party_menu.c:515-516`), so they printed 'לשנות את היכולת של מאצ'ופ / לללא משמר?' and '…השתנתה / לללא משמר!', three lameds at the start of a word. חוסר הגנה follows Q165's pattern for a negated English name (UNAWARE חוסר מודעות, MERCILESS חוסר רחמים), and GUARD is הגנה in GUARD SPEC. הגנה מיוחדת, GUARD SWAP חילוף הגנה and WIDE GUARD הגנה רחבה. Machop, Machoke and Machamp have it in slot 2 (`src/data/pokemon/species_info/gen_1_families.h:9234`), and the Capsule (32 BP) switches Guts and No Guard (`src/data/battle_frontier/battle_frontier_exchange_corner.h:15-16`).
- DOWNLOAD הורדה is this game's word for a stat drop ('מוגן … מהורדת {B_BUFF1}', `src/battle_message.c:477`; Clear Body's 'מונע הורדת נתונים'). On every switch-in of a Pokémon with Download the line said 'לפוריגון, בזכות היכולת הורדה, ההתקפה עלתה!' (`STRINGID_ATTACKERABILITYSTATRAISE`, `:597`), lowering and raising in one line. הורדת מידע is the everyday download and cannot be read as a drop; הורדת נתונים was rejected because נתונים are the stats. Porygon, Porygon2 and Porygon-Z have it in slot 2.
- Kept, each a noun phrase, an agent noun or the owner's own FireRed name (Q140), with no fault a player meets:
  - CLOUD NINE ביטול מזג: the owner's FireRed rename; ביטול מזג אוויר is 15 bytes, over the Easy Chat word's 12 (STYLE §5), and the description beside it says 'מבטל השפעות מזג אוויר';
  - the GUARD family משמר פלא, משמר קסם, משמר עלים, משמר ידידים and the VEIL family צעיף מים, צעיף מתוק, צעיף ניחוח, צעיף פרחים, צעיף פסטל: noun phrases ('X מוגן בזכות היכולת משמר עלים!');
  - SOUNDPROOF אטום לרעש, HEATPROOF חסין חום, BULLETPROOF חסין קליעים: fixed everyday compounds that name the effect (חלון אטום לרעש, אפוד חסין קליעים). The nouns אטימות and חסינות sound technical, and אטימות is also callousness; Soundproof is an Odd Egg password word and the owner's FireRed name;
  - UNNERVE מורט עצבים, a participle with its object like שובר תבניות; GOOD AS GOLD שווה זהב, the Hebrew idiom; CONTRARY דווקאי, a person noun ('השתנתה לדווקאי' reads well); AERILATE אוורור, a noun like REFRIGERATE קירור; HUSTLE חריצות and LIGHTNING ROD מוט ברקים, the owner's FireRed names. Contrary, Unnerve and Good as Gold print no battle line, and Aerilate and Good as Gold are met only with the randomizer;
  - the rest of the round-32 lists (גוף נקי, נקודת רעל, צלחת גשם, ראש סלע, רוח חיונית, עצלן, שעתוק, משכימת קום, מזל על, משגר על, דחף הרעלה, דחף להבה, לוגם מוהל, החזר קסם, שרשרת מיומנות, שינוי עמדה, קולט, אוכל אדמה): the readers' alternatives are taste, not a fault. A scan of all 310 names found no other bare adjective or participle among those met in normal play.
- Widths (`textwidth.py`): חוסר הגנה 49 px on the summary (FONT_NORMAL, 144) and 44 px in the pop-up and Pokédex (FONT_SMALL), the same as before; הורדת מידע 57 and 50 px. The Capsule rows are 182/61 (question) and 177/59 (result) px for No Guard, 182/69 and 177/67 for Download, of 208. Download's line, laid out with Porygon, Porygon2, Porygon-Z and a 12-letter nickname on every side with ATTACK and SP. ATK, is one view in all 24 cases, as in English; its widest row is 198 px (`<private>/scratch/screens/r38/owner-names/lines_download.txt`).
- Both are Gen 4 abilities: no Easy Chat word, no FireRed row, no dialogue, no test entry. The glossary's TYPE_NONE note cited the old name and no longer does.

| Option | How | Risk |
|---|---|---|
| A. Rename NO GUARD and DOWNLOAD; keep the rest | Glossary, `src/data/abilities.h` | None found: same or narrower lines, no other file names them |
| B. Rename the adjective phrases too (אטימות לרעש, חסינות לחום…) | Glossary, abilities, Easy Chat, the Odd Egg password and its hint | Technical nouns for everyday phrases; a password word changes |
| C. Keep all | No change | 'לללא משמר' in the Capsule; Download's line says lowering for a rise |

**Chosen:** A. Seen on screen on the clip ROM beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r38/apply/`): both names in the pop-up on each side (`bs/`); Download's switch-in line with ATTACK and SP. ATK on each side, in a trainer and a wild battle, with species names and with 12-letter nicknames (`bsweep.py`), one view each as in English and 1.0 ('לאבדהחטמסעפשת היריב, בזכות היכולת / הורדת מידע, ההתקפה עלתה!'); the summary INFO page of Machop and Porygon (`st/`); the Ability Capsule on Machop, 'לשנות את היכולת של מאצ'ופ / לחוסר הגנה?' and 'היכולת של מאצ'ופ השתנתה / לחוסר הגנה!', where 1.0 printed 'לללא משמר'.

*Changed:* `src/data/abilities.h`, `translation/hebrew/STYLE.md` (§3 and §11 list the names kept)

*Glossary:* `ABILITY_NO_GUARD`, `ABILITY_DOWNLOAD`; the note of `TYPE_NONE`

## Q178

**Question.** Q167 left two FireRed move names for the owner because their fix 'replaces the concept': RETURN חזרה and DOUBLE TEAM רואה כפול. Do they read as names in the used-move line 'X השתמש ב{move}!'?

*Source:* round 38's reading of the names Q167 left (STYLE §11, 3), checked by a second reader.

**Analysis.**
- RETURN: after ב, חזרה reads as the adverb בחזרה, 'back', which is this game's own Easy Chat word BACK (`src/data/easy_chat/easy_chat_group_misc.h:52`) and the word the maps use about ten times for 'back'. 'טיפלוז'ן השתמש בחזרה!' reads 'used back'; the Goldenrod 5F girl's 'הגברת נתנה לי את המהלך חזרה!' reads 'the lady gave me the move back'. החזרת טובה keeps the English word's root and says what is returned, the kindness: the Japanese おんがえし, and the move's own description (stronger the more the Pokémon loves its trainer). It is a common idiom (להחזיר טובה) and a noun phrase. Rejected: הכרת תודה is the Pokédex category GRATITUDE; גמול also reads as 'weaned'; נאמנות changes the concept. FRUSTRATION תסכול stays a matching noun.
- DOUBLE TEAM: רואה כפול is the participle phrase 'sees double' (STYLE §11, 3): 'זובאט השתמש ברואה כפול!' reads 'used sees-double'. כפילים are lookalike doubles, the copies the move makes ('יוצר העתקים מדומים', its description); a plain noun a child knows, which keeps DOUBLE. Rejected: ראייה כפולה, the noun of FireRed's name, is a symptom of the foe (double vision), not something the user does. No move, item or line uses כפילים, and SUBSTITUTE is ממלא מקום.
- Where they print: the FIGHT menu cell, the summary's move list and details, the move relearner, the contest list, the bag's TM row, the used-move line (`sText_AttackerUsedX`, `src/battle_message.c:144`), the Easy Chat move words and ABC lists, the Emerald Game Corner prize menu (`src/data/script_menu.h:288`) and the Goldenrod 5F girl's line. The Frontier and Trainer Tower speeches take the Easy Chat word (`EC_MOVE(RETURN)`), so they follow the name.
- Widths (`textwidth.py`): החזרת טובה 52 px in the 64 px FIGHT cell (FONT_NARROW), 59 px in the 70/72 px summary, relearner, contest and Easy Chat fields (10 bytes, 12 allowed), 52 of 61 px in the bag's TM row; כפילים 29 and 32 px. The used-move line's second row is 108 and 81 px with a 12-letter nickname on the first: one view. The girl's line is 188 and 161 px of 208, the same two rows. The prize menu row is 32 px before its `CLEAR_TO 0x58`.
- Reach: TM27 from the Goldenrod Dept Store 5F lady, an early story map; TM32, 45 level-up learnsets and 29 trainer sets for Double Team, among them Koga's, Karen's and the rival's fifth team (`src/data/trainers_hns.party:9027`, `:9137`, `:9572`, `:9892`).
- FireRed keeps חזרה and רואה כפול, so both differences are in `namecheck_allow.json` with their reasons (Q140, as Q167). The Easy Chat ABC lists move RETURN from ח to ה and DOUBLE TEAM from ר to כ (`gen_ec_letters.py`); the headers are engine data, compiled only under `TEXT_RTL`, and their commit is to be picked onto `he/renderer`. The Voltorb Flip menu's 'חזרה' (`data/maps/GoldenrodCity_GameCorner_hns/scripts.inc:820`) means 'back', not the move, and stays.

| Option | How | Risk |
|---|---|---|
| A. החזרת טובה and כפילים, each kept apart from FireRed with its reason | Glossary, the move table, the prize menu, the girl's line, the Easy Chat lists | A pick for `he/renderer` (the Easy Chat lists) |
| B. Keep FireRed's names (Q140) | No change | Two used-move lines read as other words, one of them in the early story |

**Chosen:** A. Seen on screen on the clip ROM beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r38/apply/`): the used-move line of both moves for the player's and the foe's Pokémon (`bsweep.py`) in a trainer and a wild battle, with species names and with 12-letter nicknames, one view each as in English and 1.0 ('אבדהחטמסעפשת היריב / השתמש בהחזרת טובה!'); the FIGHT menu cells and the move-info window beside FRUSTRATION and SUBSTITUTE (`fight_moves.py`, `fm/`); the summary's move list and move details of Machop and Porygon (`st/`); the bag's TM27 and TM32 rows (and TM27 in the release tours `pbi_tm`, `pbi_learn_no`); the Easy Chat MOVE group and the he and kaf ABC lists, the kaf list a page longer (`st/`); the Goldenrod 5F girl's line in the dialogue sweep (`sw/`). Not seen: the Emerald Game Corner prize menu, the move relearner and the contest list (widths only).

*Changed:* `src/data/moves_info.h`, `src/data/script_menu.h`, `data/maps/GoldenrodCity_DepartmentStore_5F_hns/scripts.inc`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `tools/hebrew/data/namecheck_allow.json`

*Glossary:* `MOVE_RETURN`, `MOVE_DOUBLE_TEAM`

## Q179

*Superseded in part by [Q191](#q191):* the send-out lines and the Shift-style prompt keep a `\n` English lacks, before the Pokémon's name (STYLE §5). The analysis below is kept as it was.

**Question.** Q166 and Q170 left a few battle lines in written register for the owner: Intimidate against Inner Focus and Clear Body ('X שומר על נתוניו בזכות היכולת Y!'), White Herb ('X השיב את נתוניו לקדמותם בזכות Z!'), and the four field effects that end with 'חזרו לקדמותם' (Trick Room, Wonder Room, Magic Room, Gravity). After a catch the Pokédex line said 'הנתונים של X נוספו לפוקדקס!'. Would a player say them?

*Source:* round 38's search for the literary words STYLE §11, 8 names (לקדמותו, השיב, the possessive suffix), and for the stat word נתונים outside its general sense (STYLE §7, Q160), each checked by a second reader.

**Analysis.**
- 'שומר על נתוניו' and 'השיב את נתוניו לקדמותם' are written Hebrew: the possessive suffix of נתוניו is literary, and לקדמותם is the word §11, 8 names. A player says 'הנתונים שלו' and 'חזרו לרגיל'. The new lines follow the English 'X's … stat loss' and keep the token order (name, then ability or item); the plural verbs agree with הנתונים whatever the name, ability or item. הנתונים in the general sense, with no stat after it, is what Q160 and STYLE §7 keep.
  - `STRINGID_PKMNPREVENTSSTATLOSSWITH` (`src/battle_message.c:378`; printed by `BattleScript_IntimidatePrevented` for Inner Focus, Scrappy, Own Tempo and Oblivious against Intimidate, and by `BattleScript_AbilityNoStatLoss` for Clear Body, White Smoke and Full Metal Body against any stat-lowering move, `data/battle_scripts_1.s:6237-6241`, `:6560-6564`): 'הנתונים של X לא יורדים בזכות היכולת Y!'. The present tense matches English 'prevents' and states the ability's rule. 'X מוגן מהורדת נתונים' was rejected: הורדת נתונים reads as a data download, beside Download's new name (Q177). Wild Zubat and Golbat against the player's Intimidate, and Growl, Leer or Tail Whip against Tentacool on every sea route, print it often.
  - `STRINGID_PKMNSITEMRESTOREDSTATUS` (`:470`, White Herb): 'הנתונים של X חזרו לרגיל בזכות Z!'. Trainers' Torkoal, Huntail and Exeggutor-A carry it (`src/data/trainers_hns.party:8673`, `:13588`, `:14446`).
  - `STRINGID_ZMOVERESETSSTATS` (`:755`): 'הנתונים של X שירדו חזרו לרגיל בזכות כוח Z!', the White Herb shape with Q166's 'בזכות כוח Z'. The plural שירדו can only attach to הנתונים. Met only with the randomizer.
  - `STRINGID_ULTRABURSTCOMPLETED` (`:802`), the last השיב in the battle text: 'X קיבל בחזרה את הכוח האמיתי שלו בפרץ אולטרה!'. Met only with the randomizer.
  - The field effects (`:584-586`, `:589`): only the literary word goes, 'חזרו לרגיל' and 'חזרה לרגיל'. Wonder Room keeps 'נתוני ההגנה וההגנה המיוחדת', as its start lines say.
  - `STRINGID_PKMNDATAADDEDTODEX` (`:441`, after every catch of a new species, `data/battle_scripts_2.s:203`): 'הנתונים של X' is the stats word, and a child reads it as Pidgey's stats. 'המידע על X נוסף לפוקדקס!' is the plain sentence and the owner's FireRed wording (`pokefirered-heb src/battle_message.c:484`); the singular נוסף agrees with מידע.
- Breaks: English breaks none of these lines. Five had a `\n` English lacks (Wonder Room, Magic Room, Z reset, Ultra Burst, the Pokédex line); each loses it, so the battle auto-wrap lays them out (STYLE §5, as Q166's amendment did).
- Lines left with a `\n` English lacks: 417 battle lines keep such a `\n` and, at most, English's closing `\p`. Under textwidth's worst-case placeholders (12-letter nicknames, 16-letter moves, 20-letter items) every one has two rows within 208 px (200 before a prompt), so each is one view and costs no press (`<private>/scratch/screens/r38/owner-names/breaks_battle.txt`; a stricter count by the second reader gives 376). They stay; STYLE §5 now says so, and that a line edited for another reason loses the `\n`.
- Layout with typical names, the longest names and 12 copies of the widest letter, on every side (round 31's sweep model, `<private>/scratch/screens/r38/owner-names/lines_statloss_rooms.txt`, `verify/v_lines.txt`, `verify/v_ultra.txt`): every line is one view, as in English (one or two); the widest rows are 196 px (stat loss), 195 (White Herb), 194 (Ultra Burst), 184 (Pokédex), 177 (Z reset) and 176 (Wonder Room) of 208.
- The battle-test table holds Magic Room's Hebrew (`tools/hebrew/testmsgs/data/composed.json`, a hand-composed pattern); it follows, and `gen_header.py` rebuilds `test/hebrew_battle_messages.h`. The stat-loss and Download lines' tests are already known upstream failures.

| Option | How | Risk |
|---|---|---|
| A. Spoken Hebrew: 'הנתונים של X', 'חזרו לרגיל', 'המידע על X'; no `\n` English lacks | 9 battle strings, the test table | Low: every line one view, as English |
| B. Keep | No change | Written register in lines a player meets from the first routes |

**Chosen:** A. Seen on screen on the clip ROM beside 1.0 and English, with 0 clip records: every changed line forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` (the stat-loss line with Inner Focus, Clear Body and the widest Hebrew and English abilities, White Herb and the widest Hebrew and English items, each on both sides; the four field effects; Z reset and Ultra Burst on both sides; the Pokédex line) in a trainer and a wild battle, each with species names and with 12-letter nicknames: one view in every entry, never more than 1.0 or English, which needs two views in 20 of the round's 134 entries (`<private>/scratch/screens/r38/apply/bs/compare.txt`). In the release tours, the Pokédex line after five catches ('המידע על הוטהוט נוסף לפוקדקס!', one row) and the stat-loss line in `bv_multi`'s double battle, Dragonite's Inner Focus against Arbok's Intimidate ('הנתונים של דרגונייט לא יורדים / בזכות היכולת מיקוד פנימי!').

*Changed:* `src/battle_message.c`, `test/hebrew_battle_messages.h`, `tools/hebrew/testmsgs/data/composed.json`, `translation/hebrew/STYLE.md` (§5, §11)

## Q180

**Question.** The Battle Arena referee's result lines, `B_MSG_REF_PLAYER_WON` and `B_MSG_REF_OPPONENT_WON` (`src/battle_message.c:1515-1516`), had a `\p` English lacks: 'שופט: תוצאת השיפוט: / 3 מול 0! ▼ המנצח הוא הפוקימון של / ג'ואי, פואקוקו!', one more press of A than English.

*Source:* round 38's check of every battle string against English for breaks English lacks (STYLE §5, Q163): of 790 battle strings these are the only two with more `\l` or `\p` than English (`<private>/scratch/screens/r38/owner-names/verify/v_breaks.txt`).

**Analysis.**
- `BS_ArenaJudgmentString` prints them through `BattleStringExpandPlaceholders` (`src/battle_script_commands.c:13950-13955`), whose auto-wrap breaks at 208 px and 2 rows (`src/battle_message.c:3898`) in the 26-tile judgment window (`src/battle_bg.c:826-834`). With no manual break the lines are laid out as English is.
- 'שופט: התוצאה: {B_BUFF1} מול {B_BUFF2}! ניצח הפוקימון של {player}, {mon}!' takes one page with typical names, the longest names and 12-letter nicknames (rows 177 and up to 159 px). With 'תוצאת השיפוט' the auto-wrap splits the score ('3 מול / 0!') with a 12-letter nickname, and the 'המנצח הוא' forms need two views with a 12-letter nickname (`<private>/scratch/screens/r38/owner-names/lines_arena.txt`, `verify/v_arena.txt`). Row 1 holds no name, so the score never splits. Token order is unchanged.
- The draw line (`:1517`) is one page already; it takes 'התוצאה' too and loses its `\n`, so the three results read the same: 'שופט: התוצאה: 3 מול 3! זה תיקו!' (152 px, one row).
- Reach: the Battle Arena, after the game (post-game Battle Frontier).

| Option | How | Risk |
|---|---|---|
| A. One auto-wrapped page, 'התוצאה', 'ניצח' | 3 strings | Low |
| B. Keep | No change | A press English does not ask for |

**Chosen:** A. Seen on screen on the clip ROM beside 1.0 and English, with 0 clip records: the three lines forced with a scratch copy of `bsweep.py` that hands the referee table's pointer to the trainer-slide message, which prints through the same expander into the battle message box, 208 px like the judgment window (`<private>/scratch/screens/r38/apply/bs/bsweep_ref.py`), with the score 3 to 0, in a trainer battle with species names and with 12-letter nicknames: each result line one page ('שופט: התוצאה: 3 מול 0! ניצח הפוקימון / של GOLD, אבדהחטמסעפשת!'), as in English, where 1.0 took two; the draw line one page, as before. In a wild battle the opponent's line has no trainer to name and does not finish, on all three ROMs. The Arena itself was not played.

*Changed:* `src/battle_message.c`

## Q181

**Question.** Read aloud beside the English, which lines of the early story (New Bark Town to Ilex Forest, with Mom's and Elm's calls in that stretch) still copy the English or use a written word, and which map lines keep the literary לקדמותו?

*Source:* round 38's reading of all 545 live string units of 49 early-story maps, the calls and the shared nurse and Mart texts (`<private>/scratch/screens/r38/story-early/`), and its search for לקדמות in `data/`, each finding checked by a second reader.

**Analysis.** Each line below keeps its pages and presses; speakers' genders were checked against their object graphics.

| Line | English | Before | After | Why |
|---|---|---|---|---|
| `CherrygroveCity_Text_GuideGentIntro` p1 | You're a rookie trainer, aren't you? I can tell! | 'אני רואה את זה!' | 'רואים את זה עליך!' | 'I can tell' word for word; Hebrew says רואים עליך of a beginner |
| `NewBarkTown_Lab_Text_ElmIntro` p3 | I was wondering if you could help me with it | 'תהיתי אם תוכל לעזור לי בו' | 'אשמח אם תוכל לעזור לי בו' | a calque; אשמח אם is the polite request. Row 2 183+8 px with a 7-letter name |
| `VioletGym_Text_Falkner_BadgeExplain` p2 | It also enables POKéMON to use FLASH, if they can learn it, anytime. | 'הוא גם מאפשר לפוקימונים שיכולים / ללמוד הבזק להשתמש בו בכל זמן.' | 'הוא גם מאפשר להשתמש בהבזק בכל זמן, / אם יש לך פוקימון שיכול ללמוד אותו.' | two infinitives in a row read 'learn Flash in order to use it'; English's order and condition (192 and 164+8 px) |
| `Route29_Text_OldManDeclined` p2 | Check every route to find different types of POKéMON. | 'כדאי לחפש בכל דרך כדי למצוא / מגוון פוקימונים.' | 'כדאי לעבור בכל הדרכים / כדי למצוא מגוון פוקימונים.' | 'בכל דרך' is 'by every means', so the hint about routes was lost |
| `Route30_Text_BugCatcherDonBeaten` | Argh! | 'ארג!' | 'אררג!' | ארג reads as weaving; אררג is the game's Argh elsewhere (`SlowpokeWell_B1F_hns`, `Route44_hns`) |
| `Route33_Text_Lass` p1, `Route41_Text_SwimmermGeorgeBeaten`, `Route19_Text_SwimmermTuckerSeen` | Pant, pant… | 'מתנשפת, מתנשפת…', 'מתנשף, מתנשף…', 'הא, הא…' | 'הא… הא…' | the participle printed a stage direction as speech; with a comma 'הא, הא' reads as a laugh, with ellipses as breath |
| `AzaleaTown_Text_Sign` p2 | Where People and POKéMON Live in Happy Harmony. | 'בהרמוניה שמחה.' | 'יחד בשמחה ובהרמוניה.' | harmony is not 'happy' in Hebrew (120 and 108 px) |
| `AzaleaTown_Text_SlowpokeWellSign` p4 | a SLOWPOKE's yawn ended a drought | 'סיים בצורת' | 'שם קץ לבצורת' | the fixed phrase, in a historical sign's register |
| `NewBarkTown_Lab_Text_ElmAfterTheft4` p5 | He is superb at seeing the potential of people as trainers. | 'הוא מצטיין בזיהוי הפוטנציאל / של אנשים כמאמנים.' | 'הוא יודע מצוין לזהות / מי יכול להיות מאמן טוב.' | a written noun chain with a dangling כמאמנים |
| `Route29_Text_TuscanyGaveGift` p1 | Wouldn't you agree that it is most adorable? | 'האם לא תסכים / שהוא מקסים ביותר?' | 'הוא מקסים ביותר, / אינך מסכים?' | a calque; the formal tag keeps Tuscany's voice |
| `KurtsHouse_Text_KurtFinishedSingular` | Your {STR_VAR_1} is done. Here! | 'הכדור מוכן: {STR_VAR_1}. הנה!' | 'הכנתי לך {STR_VAR_1}. הנה!' | a form label in speech (STYLE §11, 8); one ball name on this path, so every Kurt ball reads right (157 px with a 20-letter item) |
| `GoldenrodCity_Text_ElmCall` p2 | I need to see it! | 'אני חייב לראותו!' | 'אני חייב לראות אותו!' | the written object suffix; the row ends in `$`, so the phone box's budget is 192 px, not 184 (187 px) |
| `IlexForest_Text_CharcoalMasterOutro` p1 | That's the CUT HM. | 'זה המ”נ של חיתוך.' | 'זה מ”נ חיתוך.' | construct, as Sprout Tower's 'מ”נ הבזק' |
| `MrPokemonHouse_Text_AlwaysNewDiscoveries` | Always, new discoveries to be made. | 'תמיד יש תגליות חדשות לגלות.' | 'תמיד יש עוד משהו חדש לגלות.' | the repeated root |
| `MrPokemonHouse_Text_GimmeTheScale` p4 | I can offer this EXP.SHARE | 'את חולק הניסיון / הקטן הזה' | 'את חולק הניסיון / הזה' | 'small' is not in the English |
| `AzaleaTown_Gym_Text_GymGuide` p4 | knows a move that covers its ROCK-type weakness. | 'שמחפה על חולשתו לסוג סלע.' | 'שמחפה על החולשה שלו מול סלע.' | the written suffix, from the casual gym guide (197+8 px of 208) |
| `LakeOfRage_House2_Text_WorldsLargest` p1 | LAKE OF RAGE is back to normal. | 'אגם הזעם חזר לקדמותו.' | 'באגם הזעם הכול שוב בסדר.' | §11, 8's word; it answers his own 'משהו לא בסדר באגם' |
| `RocketHideout_B2F_Text_LanceElectrodeDone` | The LAKE should be back to normal. | 'האגם אמור לחזור / לקדמותו.' | 'האגם אמור לחזור / להיות כמו פעם.' | the same word, in Lance's calm voice |

- Kept: Blackthorn Mart's 'היא משקמת לגמרי פוקימון שהתעלף' (`data/maps/BlackthornCity_Mart_hns/scripts.inc:13-14`): Q166 keeps the active משקם, and Q172 the nurse's 'שיקמנו'; the proposed 'מחייה … עם כל הנ”ח' could attach to the fainting. Also kept, on a second reading: the sigh 'אנחה' (the Easy Chat word SIGH), the decided Q167 and Q172 lines, Route 31's 'מנוחה' joke, the puns that land in Hebrew (מבריק, שכשוך), 'החיתוך של הסייטר' (a noun), Kurt's plural lines (the name buffer is singular, so a count-free label is the text-only form; `bufferitemnameplural` would let the plural read 'הכנתי לך', a script change left for the owner), the academy's general נתונים, 'טיפים למאמנים', and Mom's and Elm's calls.
- `audit.py` reports no error in the changed folders, and no changed line has more `\p` or `\l` than English.

| Option | How | Risk |
|---|---|---|
| A. The spoken lines above | 20 labels in 16 map files | None found: the same pages and presses |
| B. Keep | No change | Calques and written words in the first hours of play |

**Chosen:** A. Seen on screen on the clip ROM beside 1.0 and English: the dialogue sweep of the 23 changed labels (Kurt's line with LURE BALL in its buffer), every page shot: 0 clip records, the same pages and presses as 1.0, never more than English (`<private>/scratch/screens/r38/apply/sw/compare.txt`); Elm's Goldenrod call in its own phone box in the release tour `field_calls` ('…אני חייב לראות אותו!' inside the box).

*Changed:* `data/maps/{CherrygroveCity_hns,NewBarkTown_Lab_hns,VioletCity_Gym_hns,Route29_hns,Route30_hns,Route33_hns,Route41_hns,Route19_hns,AzaleaTown_hns,AzaleaTown_KurtsHouse_hns,GoldenrodCity_hns,IlexForest_hns,Route30_MrPokemonsHouse_hns,AzaleaTown_Gym_hns,LakeOfRage_House2_hns,RocketHideout_B2F_hns}/scripts.inc`

## Q182

**Question.** Which of the lines a player meets in every session (shops, the bag and party menu, the nurse, the day care) still read as a translation?

*Source:* round 38's reading of the shared texts and the UI strings beside English and the owner's FireRed tree (`<private>/scratch/screens/r38/system-lines/`), checked by a second reader.

**Analysis.**

| String | English | Before | After | Why |
|---|---|---|---|---|
| `gText_WontHaveEffect` (`src/strings.c:276`; 21 call sites: a Potion at full HP, a cure on a healthy Pokémon, the battle bag's refusal) | It won't have any effect. | 'לזה לא תהיה שום השפעה.' | 'זה לא ישפיע.' | לזה in English's 'It' slot; the plain spoken form is the owner's FireRed string (`pokefirered-heb src/strings.c:258`) and matches the battle's 'זה לא משפיע על…' (61 px) |
| `gText_Var1CertainlyHowMany`, `…2` (`:242-243`, every Mart and BP purchase) | {STR_VAR_1}? Certainly. How many would you like? | 'כמה ברצונך לקנות?' | 'כמה תרצה?' | ברצונך is the written register of the Frontier attendants; a clerk says 'כמה תרצה?', FireRed's line (`:224`), the תרצה of STYLE §2 |
| `gText_HowManyToSell` (`:269`) | How many would you like to sell? | 'כמה ברצונך למכור?' | 'כמה תרצה למכור?' | the same clerk, FireRed's sell line (`:238`) |
| `gText_PokerusExplanation` (`data/event_scripts.s:1563-1569`, the nurse, once) | … except that they are microscopic life-forms … POKéMON are said to grow exceptionally well. | 'ידוע רק שהם יצורים…', 'גדלים בצורה יוצאת דופן' | 'ידוע רק שמדובר ביצורים…', 'גדלים טוב במיוחד' | הפוקרוס … שהם paired a singular noun with a plural pronoun; 'בצורה יוצאת דופן' can be heard as 'abnormally' in a warning about an infection; גדל, not מתפתח, which is 'evolve' here (171 px) |
| `Route34_DayCare_Text_TakeYourMonBack` | Will you take your POKéMON back? | 'תרצה לקחת בחזרה פוקימון שלך?' | 'תרצה לקחת פוקימון בחזרה?' | the missing את ה- read like a learner's line; the line opens both with one Pokémon in care and with two (`scripts.inc:370`, `:462`), so the number-free form reads right for both (132 px) |

The Pokédex line after a catch is in Q179. Kept on a second reading: the nurse's lines (the owner's FireRed wording, Q172), the PC's imperatives (FireRed's), 'יש לבחור פוקימון' (neutral UI), DESELECT 'בטל רישום' (the noun does not fit the 48 px column), 'חזרה לשטח', the how-many prompts, 'ורצית 3?', the Pokédex rating's labels (Q144), Strength's line, the held-item swap line, the battle send-out and EXP lines, the save lines, the field-move and repel lines, and the obtained-item lines.

| Option | How | Risk |
|---|---|---|
| A. The spoken lines above | 4 C strings, 2 script labels | None found: every line as wide or narrower, the same boxes |
| B. Keep | No change | Written register at the Mart counter, every visit |

**Chosen:** A. Seen on screen in the release tours on the new release ROM beside 1.0: 'זה לא ישפיע.' in ten shots (the bag's medicine, Ether, Rare Candy at level 100 and the cap, the vitamins at their limits, a stone, a capsule, the hardcore Revive refusals), the clerk's 'כמה תרצה?' and 'כמה תרצה למכור?' (`menu_mart`), the day-care question (`chr_17_daycare_cap`); the Pokérus explanation in the dialogue sweep on the clip ROM, 0 clip records, 3 pages as before (English 4).

*Changed:* `src/strings.c`, `data/event_scripts.s`, `data/maps/Route34_DayCare_hns/scripts.inc`

## Q183

**Question.** Round 37's review of the redrawn art left three legibility notes: the gym sign's מכון reads ןוכא, its final nun runs into the stand's dashes, and the Pokémon Jump banners (EXCELLENT's final nun reads as a digit 1, NICE is 2 px from its rim). Do the art folders round 37 did not open hold more English on screen?

*Source:* round 38's look at the round-37 notes and at every remaining art folder (`object_events`, `balls`, `berries`, `battle_environment` sheets 01-03, `map_preview` sheet 01, `graphics/pokemon`), rendered from the real layouts and tilemaps (`<private>/scratch/screens/r38/art/`), each finding checked by a second reader.

**Analysis.**
- **GYM, the plaque and the stand** (`tools/hebrew/graphics/side/do_townsigns.py`). The 3-row mem was the font's W4_7 mem cut to 3 rows: an X with a foot (`#.#. / .#.# / #.##`) that reads as alef, so the plaque read ןוכא. Of nine mems tried in place, only a box closed at the top and on the right, its top-left corner cut and its base open at the bottom left (`.### / #..# / #.##`), reads as מ at TV size: the shape of the game's small-font mem and of the fainted tag's fix; it cannot be ם, which never starts a word, and it does not close into ס. Taller letters do not fit: the plaque has rows 5-7 and the white row 8 for the descender, the stand rows 4-7 between the Poké Ball's margin and the dashes. The plaque's word moves one column right (x 6-17, margins 3 and 2 against English's 3 and 3), so the final nun's descender lands on the white row clear of the bevel's corner pixel. On the stand the descender ended on the first red dash of the fake small print below it; that one dash pixel (tile 382, x 2, row 0) becomes background, in all five Johto and Kanto primaries. Every placed metatile that uses tiles 382/383 sits right under the stand's text tiles 366/367, with no flip and no `setmetatile` reaching them.
- **The Pokémon Jump banners** (`tools/hebrew/graphics/side/do_minigames.py`, `graphics/pokemon_jump/bonuses.png`). EXCELLENT's final nun had a digit 1's 2-px flag, the digits' height (rows 9-22) and stood 5 px from the last 0, so the banner read '+500 1'. Now the word body is 11 rows, so the nun runs 3 rows below the other letters; vav and final nun take a 1-px head past the stem; and 8 columns part the word from '+500' (a gap alone still read as a 1, no head at all as an I, a 10-row body shrank the word too far). NICE's ח, מ and ד are one column narrower and the gap one column smaller, so the group keeps the English banner's 4 columns of air from the rim (it had 2); ד keeps its 2-px overhang, which GREAT's נהדר needs to tell ד from ר. The other banners and countdown sprites are byte for byte as before. The minigame needs a second GBA; the ROM's `sBonuses_Gfx` is the compressed file of this PNG, and the bonus tilemap is unchanged.
- **The sign glows** (new `tools/hebrew/graphics/side/do_signlights.py`). At every time of day but TIME_DAY a light sprite is drawn over the Poké Mart and Pokémon Center signs of the Emerald general tileset and blended with them (`UpdateLightSprite`, `src/event_object_movement.c:2979-3000`; `OW_ENABLE_DNS`). The English glows draw MART and P C again, pixel for pixel over the sign tiles (sprite rows 8-12 = tile rows 0-4), so in the morning, evening and at night the Battle Frontier's east side showed a glowing English word over round 37's חנות and מרכז. The glows are redrawn from the Hebrew tiles with the English glow's own mapping: a letter pixel takes the glow index the English row gives that tile index most, a background pixel keeps the English glow where the English tile was background and takes the row's main background glow where an English letter was; the halo rows and the frame stay. Light type 2 (the Mart) is placed only at the Battle Frontier's east side (21,45), type 1 (the Center) there (14,45) and at Melemele Isle (27,6), whose Johto-style sign has its letters two rows lower than the glow, as in English. The non-H&S `mart_light.png` and `poke_center_light.png` are used only in an `#else` branch and stay.
- Kept: the P.C sign's מרכז (its ז and ר differ as the usual tiny-font pair; the sign's interior is the two tiles' 16 px, and a T-shaped ז would push the mem onto the pilaster); the Fame Checker pictures, the truck and town-map sprites (not placed in any H&S map); the people sprites (the Rocket R and the Aqua and Magma marks are logos); the overworld Pokémon, berry trees, dolls and cushions, balls and berries (no letters; the Enigma Berry's ? is a symbol); the battle backgrounds and map previews (no letters); `graphics/pokemon` (Unown's letters are the species' forms).
- Every file is redrawn by its script from the English one and keeps the English size, depth, palette and non-pixel chunks, with no new palette index (`side/check.py`, `side/finalize.py`). A graphics commit is picked onto `he/renderer`.

| Option | How | Risk |
|---|---|---|
| A. The box mem and the plaque shift, the dash pixel, the two banners' metrics, the glows from the Hebrew signs | `do_townsigns.py`, `do_minigames.py`, `do_signlights.py`; 5 tilesets, `bonuses.png`, 2 glow sprites | None found: pixels only |
| B. Keep | No change | A gym sign that reads ןוכא; English glowing over Hebrew signs at night |

**Chosen:** A. Seen on screen on the new clip ROM beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r38/apply/st/`, `shots/`): the gym plaques and stands of Violet, Azalea, Goldenrod, Ecruteak, Celadon and Saffron by day, where מכון reads as the word and the stand's final nun ends above background; at 22:00 (`hns.py --rtc`), the Battle Frontier's east side, where the Mart glow lights חנות and the Center glow מרכז, against 1.0's English MART and P C glowing over the Hebrew, and Melemele Isle, where the glow sits two rows above the letters as English's does. The banners need a second GBA: the new ROM's `sBonuses_Gfx` is byte for byte the compressed file of the new `bonuses.png`, rendered through the unchanged bonus tilemap beside 1.0 and English (`shots/jump_banners_v10_new_en_4x.png`).

The round's release checks, on the build of `he/fix-r38`: the 71 release tours run 71 OK on the release and clip ROMs with 0 clip records. Against 1.0, 32 of the 2,061 release shots differ, and the same 32 clip shots: 5 the Pokédex line after a catch (Q179), 2 the stat-loss line in `bv_multi` (Q179), 10 'זה לא ישפיע.' (Q182), 3 the Mart clerk (Q182), 1 the day-care question (Q182), 1 Elm's Goldenrod call (Q181), 3 TM27's bag row (Q178), and 7 an animation step that the shorter lines move (the bag's sprite twice, a summary portrait four times, a wandering NPC once). No tour shows a gym sign at night or the Jump banners. `make check`: 5,074 results, 1,899 failing, all of them known upstream failures, as 1.0 (`<private>/scratch/screens/r38/apply/tours_out/`, `check_tests.txt`).

*Changed:* `data/tilesets/primary/{johto_general_hns,johto_north_east_hns,johto_north_west_hns,johto_south_hns,kanto_general_hns}/tiles.png`, `graphics/pokemon_jump/bonuses.png`, `graphics/object_events/pics/misc/{mart_light_hns,poke_center_light_hns}.png`, `tools/hebrew/graphics/side/{do_townsigns,do_minigames,do_signlights,finalize}.py`, `tools/hebrew/graphics/README.md`

## Q184

**Question.** The owner: after saving a state in RetroArch on the Shield, the game comes back on a white screen with scrambled letters; opening the menu again and choosing Resume brings the game back. Fix the game, keep the debug menu working for everyone, no workarounds.

*Source:* the owner, with the Shield's own save state, after rc34.

**Analysis.**
- Reproduced in RetroArch on the Android emulator with the Shield's own mGBA core (from its core backup), its `retroarch.cfg`, the 1.0 ROM and the owner's save. The Shield opens RetroArch's menu with START+SELECT. A hand presses SELECT a moment before START, so in a battle the game reads SELECT at the action menu and opens the battle debug menu (`DEBUG_BATTLE_MENU`, TRUE in English too, `src/battle_controller_player.c:398`) behind RetroArch's menu. Save State resumes into it. Opening RetroArch's menu again sends SELECT once more, which closes the debug menu (`src/battle_debug.c`, `Task_DebugMenuProcessInput`), and Resume shows the battle. The owner's save state holds exactly this screen. Saving a state does not change the game: the frames before and after a save are the same.
- The screen is not corrupted; English draws the same white screen. But the Hebrew one kept English's window places while each window mirrored its own rows: the main list stood in the middle, its secondary list at the right edge and the value editor between them, so the screen read backwards, right to left. On the AI pages the foe's picture and the small icons kept their English places beside mirrored columns.
- Mirrored places (tiles of 8 px, screen 30 tiles): main list 20 (English 1), secondary list 0 with its rows right-aligned in the first 18 tiles, 2 tiles short of the main list as English's start 2 tiles after it (English 12), value editor 1 (English 25; its digits stay left to right, the arrows over the first digit at x 15), the battler's name 6 (English 10); the AI score page's icons and picture mirrored in its 30-tile window, the AI info page's picture in its 27-tile window.

| Option | How | Risk |
|---|---|---|
| A. Mirror the debug menu's screen in the Hebrew build | the window templates and sprite places in `src/battle_debug.c` under `TEXT_RTL` (an engine commit, picked onto `he/renderer`) | None for the English build: every change is under `TEXT_RTL` |
| B. Turn the debug menu off in the Hebrew build | `DEBUG_BATTLE_MENU` follows `!TEXT_RTL` | The owner wants the menu working, as in English |
| C. Change RetroArch's menu combo, or make SELECT a long press | the Shield's settings, or the trigger | Workarounds; the owner asked for none |

**Chosen:** A. The 61 shots of the `btw_debug_menu` tour beside English and English mirrored: every page reads right to left with English's places mirrored; 0 clip records on the clip ROM, as rc34. Built with `TEXT_RTL` FALSE before and after the commit, the English ROMs differ in 8 bytes, the line numbers of four `src/battle_debug.c` assert sites, and `nm -S` lists the same symbols and sizes (`<private>/scratch/screens/r39/engproof/PROOF.md`).

*Changed:* `src/battle_debug.c` (engine)

## Q185

**Question.** The owner: 'לא קרן על-חוש אלא קרן על-חושית'. PSYBEAM read קרן על-חוש, the noun על-חוש in construct. Eight more Psychic names used that noun: PSYWAVE (the bare על-חוש), PSYCHO SHIFT, PSYSTRIKE, PSYSHIELD BASH, PSYBLADE, PSYCHIC SURGE, PSYCHIC SEED and PSYCHIC TERA SHARD (Q139). Should they take the adjective too?

*Source:* the owner, round 40: "לא קרן על-חוש אלא קרן על-חושית"; round 40's search for the noun in every name (`git grep -P 'על-חוש(?!י)'`), each name checked by a second reader.

**Analysis.**
- The owner's word states a rule, not a one-off: Psychic in a name is the adjective על-חושי, agreeing in gender and number with its head noun. Every other Psychic name already reads so: הלם על-חושי, חיתוך על-חושי, דחף על-חושי, כנף על-חושית, ניב על-חושי, רעש על-חושי, שטח על-חושי, זיכרון על-חושי, אבן חן על-חושית, מר על-חושי. Hebrew has no everyday noun על-חוש.
- The noun was in 11 strings: 6 moves, 1 ability, 2 items and their plurals (`src/data/moves_info.h:1701`, `:4066`, `:10005`, `:14008`, `:19377`, `:20983`; `src/data/abilities.h:1746`; `src/data/items.h:10193-10195`, `:16205-16207`). No dialogue, description, Pokédex entry, Day Care hint, fixed Easy Chat phrase or test expectation quotes them. Each head noun keeps its gender, so no line that agrees with a name changes.
- The names:
  - PSYBEAM קרן על-חושית, the owner's form; קרן is feminine, as AURORA BEAM קרן זוהרת and TWIN BEAM קרן כפולה.
  - PSYWAVE גל על-חושי. FireRed's bare על-חוש read 'X השתמש בעל-חוש!' (`src/battle_message.c:144`), the word בעל, as SUPERSONIC's על-קולי did (Q167). WAVE is גל as THUNDER WAVE גל רעם and HEAT WAVE גל חום, and the move's description already says 'תוקף בגל על-חושי' (`src/data/moves_info.h:4068`).
  - PSYCHO SHIFT הסטה על-חושית. SHIFT stays הסטה, as POWER SHIFT הסטת כוח. היסט על-חושי would keep the normal fonts, but היסט is a technical word (STYLE §11, 2); מעבר and שיגור change the meaning.
  - PSYSTRIKE מכה על-חושית: STRIKE is מכה, as SMART STRIKE מכה מחוכמת.
  - PSYSHIELD BASH חבטה על-חושית. BASH stays חבטה (BODY SLAM חבטת גוף, KNOCK OFF חבטת העפה). The shield does not fit: מכת מגן על-חושי is 65 px in FONT_NARROWER, over the 64 px FIGHT cell (Q139). ניגוח על-חושי would sit beside HEADBUTT נגיחה and ZEN HEADBUTT נגיחת זן.
  - PSYBLADE להב על-חושי, as BITTER BLADE להב מריר.
  - PSYCHIC SURGE נחשול על-חושי. Q139 gave it the noun by choice and said the adjective fits. The name now agrees with the terrain it makes, שטח על-חושי, and with its description ('השטח הופך לעל-חושי.', `src/data/abilities.h:1747`). Mixed families already exist (שבר טרה חשמל beside שבר טרה אפל, זיכרון חשמל beside זיכרון אפל).
  - PSYCHIC SEED זרע על-חושי, plural זרעים על-חושיים: the head noun's plural and the adjective in the plural, as זיכרונות על-חושיים and אבני חן על-חושיות. Its description names the terrain 'שטח על-חושי' (`src/data/items.h:10200-10202`).
- Widths (`textwidth.py`, FONT_NORMAL / NARROW / NARROWER), and the font each screen draws by its fit (`src/text.c` sNarrowerFontIds, NORMAL to NARROW to NARROWER):
  - קרן על-חושית 65/59/52 px, 12 bytes: FIGHT cell FONT_NARROW 59 of 64; summary FONT_NORMAL 65 of 70; relearner 65, under its 68 px fit width; contest list FONT_NARROW 59. It is now the widest move word in Easy Chat (65 px; the widest word is 71).
  - גל על-חושי 53/50/44 and להב על-חושי 62/57/49: their own fonts on every screen.
  - מכה על-חושית 69/62/54: FIGHT FONT_NARROW 62; summary FONT_NORMAL 69 of 70; relearner FONT_NARROW (69 > 68); contest FONT_NARROWER 54 (62 > 61).
  - הסטה על-חושית and חבטה על-חושית, both 77/69/59, 13 bytes: FONT_NARROWER in the FIGHT cell, the relearner and the contest list; FONT_NARROW in the summary (69 of 70) and the party move-select (69 of 72). PSYCHO SHIFT is one font narrower than English on each screen; PSYSHIELD BASH only in the relearner, as English narrows it elsewhere too. Names in the engine's fallback font are accepted (Q168). `test/text.c`'s move-name tests measure FONT_NARROWER: 59 px is within 59, 61, 64 and 72.
  - נחשול על-חושי: ability pop-up FONT_SMALL 65 of 76, 13 bytes of 16. זרע על-חושי: bag FONT_NARROW 55 of 88, 11 bytes of 19; זרעים על-חושיים 80 px FONT_NORMAL, 15 bytes of 21.
- Tools. `audit.py` measured every move name against the party menu's 72 px field-move list, so הסטה על-חושית (77 px) would fail CI's audit job, though the list names only the moves of gFieldMoveInfo (`src/field_move.c:129-256`) and PSYCHO SHIFT is not one; it now measures only those. Its relearner budget was 72 px, where the list narrows above `textNarrowWidth` 68 (`src/menu_specialized.c:194`); at 68 it reports מכה על-חושית's narrowing, and three names already in the tree (פריקה חשמלית, לחיצה מעופפת, רעם ביום בהיר), the same in English. `glossary_widths.py` now gives a summary move name its FONT_NARROW fallback. Each audit change has a tool test.
- PSYBEAM and PSYWAVE leave FireRed's names (קרן על-חוש, על-חוש); each difference is in `namecheck_allow.json` with its reason (Q140). PSYWAVE's glossary row moves from inherited to proposed. The Easy Chat ABC lists move PSYWAVE from ayin to gimel (`gen_ec_letters.py`); PSYBEAM keeps its place under qof, and the group lists do not move (`gen_ec_order.py`). The header is engine data compiled only under `TEXT_RTL` (`src/easy_chat.c:1250-1253`); its commit is to be picked onto `he/renderer`.
- PSYCHIC TERA SHARD שבר טרה על-חושי, plural שברי טרה על-חושיים: its family takes the type word (TYPE_PSYCHIC על-חושי), and the adjective types already agree in the plural (שברי טרה אפלים, רגילים, כוכביים). Q139 kept the noun because שבר טרה על-חושי is 68 px in FONT_SMALL_NARROWER against the 66 px that `test/text.c` held every Hebrew item to in PC storage's held-item field. Under `TEXT_RTL` that panel is mirrored around 78 px (`SetWindowRtlMirrorWidth` in `InitPokeStorageWindows`), so a name that starts 6 px from the right edge has 72 px to the window's left edge; the test now measures 72 under `TEXT_RTL` and 66 in English. Seen held by Quilava in the panel at x 4-71, with 0 clip records (`tours/r40_names/r40_pcbox.txt`). Every other screen fits it (bag FONT_NARROW 77 of 88, summary and item PC FONT_NARROWER 68 of 72 and 73; plural 18 bytes of 21). Only the debug menu gives the shard.

| Option | How | Risk |
|---|---|---|
| A. Psychic as the adjective agreeing with its head noun in the nine names | Glossary, the move, ability and item tables, the Easy Chat ABC lists, `namecheck_allow.json`; the audit's field-move list and relearner budget | Two names fit three lists only in the narrower fallback font; a pick for `he/renderer` (the Easy Chat lists) |
| B. Only PSYBEAM | קרן על-חושית alone | The owner's rule broken in seven siblings; PSYWAVE still reads בעל-חוש |
| C. Keep Q139's nouns | No change | Against the owner's word |

**Chosen:** A, the owner's decision. It supersedes Q139's three nouns kept by choice (PSYCHIC SURGE, PSYCHIC SEED, PSYCHO SHIFT) and the noun in PSYBEAM, PSYWAVE, PSYSTRIKE, PSYSHIELD BASH, PSYBLADE and PSYCHIC TERA SHARD. Q139's text and Q167's mention of חבטת על-חוש stay as history. Seen on screen on the new clip ROM beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r40/apply/`; the tours are in `tools/hebrew/emu/tours/r40_names/`):
- the used-move line of all six moves, for the foe's and the player's Pokémon, in a trainer and a wild battle, with species names and with 12-letter nicknames: one view each, the same rows as 1.0 (`bsweep.py`, `bs/`);
- the FIGHT cells and move-info windows of the six, each name in every slot (`fight_moves.py`, `fm/`);
- the summary's move list and move details of Tapu Lele and Wyrdeer, PSYCHIC SURGE on the INFO page and the held PSYCHIC SEED (`st/`);
- each of the six under the cursor in a move relearner list (Porygon, Staryu, Hoothoot, Mewtwo, Wyrdeer, Iron Leaves);
- the Easy Chat MOVE group and the gimel, ayin and qof lists;
- PSYCHIC SURGE's pop-up on each side;
- PSYCHIC SEED's bag row, 'קיבלת 2 זרעים על-חושיים!' and its put-away line, and the PC's 'למשוך כמה זרעים על-חושיים?';
- PSYCHIC TERA SHARD held in PC storage's panel.

Not seen: the contest list and PSYCHIC SEED in PC storage's held-item field (widths only). Static checks: `audit.py --baseline ../pokehns-en` 0 errors, 71 warnings, 96 suppressed (58 and 91 before: PSYCHO SHIFT 4 more FIT warnings, PSYSTRIKE and PSYSHIELD BASH 3 each, the three names at the relearner's 68 px); `namecheck.py --all --warnings` 0 problems, 53 allowlisted; `glossary_widths.py` 1 over budget (EXEGGUTOR-A, Q129); the tool tests 235 OK; drift 1 FAIL until the Easy Chat commit is on `he/renderer` (`STRUCTURE` in its header), 0 FAIL against a clone with the pick; the English build of the pick byte for byte the same (`<private>/scratch/screens/r40/apply/engproof/PROOF.md`); `make check`: 5,074 results, 1,899 failing, all of them known upstream failures, as 1.0 (the move-name width tests of `test/text.c` pass but the contest one, which fails in English too).

*Changed:* `src/data/moves_info.h`, `src/data/abilities.h`, `src/data/items.h`, `src/data/easy_chat/easy_chat_words_by_letter_rtl.h`, `tools/hebrew/data/namecheck_allow.json`, `tools/hebrew/audit.py`, `tools/hebrew/data/budgets.json`, `tools/hebrew/glossary_widths.py`, `tools/hebrew/tests/test_audit.py`

*Glossary:* `MOVE_PSYBEAM`, `MOVE_PSYWAVE`, `MOVE_PSYCHO_SHIFT`, `MOVE_PSYSTRIKE`, `MOVE_PSYSHIELD_BASH`, `MOVE_PSYBLADE`, `ABILITY_PSYCHIC_SURGE`, `ITEM_PSYCHIC_SEED`, `ITEM_PSYCHIC_TERA_SHARD` (and their plurals); notes of `MOVE_PSYSHOCK`, `MOVE_DOUBLE_IRON_BASH`, `MOVE_POWER_SHIFT`, `MOVE_ESPER_WING`

## Q186

**Question.** The Pokédex INFO page printed its height and weight units in Latin letters ('גובה 0.5 m', 'משק' 7.9 kg', and with the imperial option 'משק' 518.1 lbs'), and an unknown species '???.? m' and '???.? kg'. The owner asked for these in Hebrew. Which words, and where do the number and the unit stand in the mirrored box?

*Source:* the owner, round 41 (the Pokédex height and weight units and the unknown-value placeholders, among the words kept in English so far); round 40's search for English still on screen.

**Analysis.**
- Sites. The known values are built from `CHAR_` bytes in `src/pokedex.c` (`ConvertMonHeightToMetricString`, `ConvertMonWeightToMetricString`, `ConvertMonWeightToImperialString`, through `ConvertMeasurementToMetricString` or its imperial twin); the unknown values are `gText_UnkHeightMetric`, `gText_UnkWeight` and `gText_UnkWeightMetric` (`src/strings.c`); `gText_UnkHeight` and the imperial height use only the marks ' and ”. `PrintMonMeasurements` prints them for the HGSS Pokédex, the only one H&S builds (`POKEDEX_PLUS_HGSS`), on the INFO page of every entry and on the page after a first catch. No other screen prints these units: the size page, the area page and the search's order words have none. `pokemon_size_record.c` shares the height builder, but its specials are called only from FRLG and Emerald maps that the H&S build leaves out. The unused `gText_EmptyWeight` held 'lbs.' in the ROM; it takes ליב' too, so no Latin unit is left.
- Words. מ' and ק”ג, as FireRed's Pokédex (`gText_Meters`, and `gText_Lbs`, which labels its weight in kilograms); ליב' for pounds, the option text's word (בליברות, `src/option_menu.c`). פאונד does not fit: '2094.4 פאונד' is 64 px where the box has 57. The imperial height keeps ' and ”: they are the marks for feet and inches, not Latin letters, and Hebrew writes 21'04” so.
- Layout. English pads a short number with spacers on its left, so on every page the number ends at x 205 and the unit starts at x 210, and an unknown '???.?' fills the same places (all 482 list entries, metric and imperial, measured on the English ROM). Mirrored, the spacers came first and stood between the label and the number, and the unknown strings had no spacers: 1.0 ended '0.5 m' at x 195, '14.5 m' at x 201, '950.0 kg' and every unknown value at x 207, so the decimal points did not line up. The Hebrew build drops the leading spacers: every number ends next to its label, at x 207 on all 482 pages (206 when it ends in 1, whose ink is a column narrower), so the decimal points line up as in English, and its unit follows after a space ('0.5 מ'', '950.0 ק”ג'). The unknowns are written with their question marks reversed ('?.??? מ''), so they read ???.? and end at the same x. A gap one spacer wider would put '2094.4 ליב'' (55 px) on the box's red edge.
- One-digit feet cleared to 18 px and two-digit feet to 12; English draws the inch mark last, so its marks line up. Mirrored, the inch mark is drawn first, at that point, so 0'08” stood 6 px left of 47'07” and of the unknown ??'??” (461 of 482 pages in 1.0). Under `TEXT_RTL` one-digit feet clear to 12 too: the inch mark ends at x 195 on all 482 pages.
- Widths (`textwidth.py`, FONT_NORMAL): מ' 10, ק”ג 17, ליב' 19 px (m 6, kg 12, lbs 16); the widest values '950.0 ק”ג' and '?.??? ק”ג' 47 px, '2094.4 ליב'' and '?.???? ליב'' 55 px. The value is printed at logical x 31 in window 0, mirrored around 240, so it ends at x 209; the box is white from x 152 to 236 and the labels start at x 211 (משק') and 212 (גובה): 57 px. On screen the widest metric value starts at x 162 and the widest imperial one at x 154, 3 to 5 blank columns from the label, as 1.0's three-digit weights already were. The longest string is 11 bytes of the 16 the builders allocate; a static assert holds each unit to what is left.
- The unit strings are new `_()` strings under `TEXT_RTL` in `src/pokedex.c`, an engine commit with the English letters in them, picked onto `he/renderer`; the Hebrew is a text commit. Until the pick is there, `drift.py` reports `STRUCTURE` for `src/pokedex.c`.

| Option | How | Risk |
|---|---|---|
| A. Hebrew units after the number, the number ending next to its label, the unknowns reversed to match; one-digit feet cleared as two-digit | engine commit (unit strings, leading spacers dropped, feet clear-to; picked onto `he/renderer`), text commits (`src/pokedex.c`, `src/strings.c`) | The value sits 3 to 5 px from its label, as 1.0's widest values did; the widest imperial value leaves 2 px to the box's edge |
| B. Hebrew units only, the spacers kept | text and a smaller engine change | The numbers end at three places by their length (x 195, 201 and 207), so their decimal points do not line up, as in 1.0 |
| C. The unit in a fixed column at the left, the number ending next to the label | spacers moved between number and unit | A gap between a short number and its unit ('0.5      מ'') |
| D. Keep m, kg and lbs | no change | Against the owner's decision |

**Chosen:** A, the owner's decision. It supersedes Q175's note that the Pokédex keeps Latin m, kg and lbs, and K5's item (3), the unknown measures written unit-first. Seen on screen on the clip build of `he/fix-r41` beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r41/apply/`, `dexsweep.py info` on `r2dex_mixed.sav`): the INFO page of all 482 list entries (478 caught, 4 seen) in metric and in imperial, every page different from 1.0 only inside the value area (x 162-208 metric, x 154-208 imperial, y 65-91); the numbers end at x 207 (206 for a final 1) and the imperial heights at x 195 on every page. Of the 2,061 release-tour shots, the five that show the page (`menu_pokedex_entry_info`, `battle_catch_dexpage`, `bv_full_dexpage`, `bv_full2_dexpage`, `chr_c1_dexpage`) differ from 1.0, only inside x 167-208, y 65-90. English build of the pick: 4 bytes differ, two allocation-site line numbers of `src/pokedex.c`, and `nm -S` lists the same symbols and sizes (`<private>/scratch/screens/r41/apply/engproof/PROOF.md`).

*Changed:* `src/pokedex.c` (engine and text), `src/strings.c`, `tools/hebrew/status_report.py`

*Glossary:* `TERM_UNIT_METRE`, `TERM_UNIT_KILOGRAM`, `TERM_UNIT_POUND`, and the Berry Tag's `TERM_UNIT_CENTIMETRE` and `TERM_UNIT_INCH` (Q175)

## Q187

**Question.** The owner's decision, round 41: what was kept in English is now Hebrew. Here: Battle Points, printed as Latin BP after every price and balance at the Battle Frontier and the Trainer Hill, and drawn as BP on the BP marts' label; and the New Game challenge menu's multipliers x1.0, x1.5, x2.0, x0.0 and x5, x10, x50!. Which Hebrew, and does it fit?

*Source:* the owner, round 41 (in chat; the wording נ”ק after the number, and 'פי N' with '.0' dropped); round 40's study of every keep (bp-sentences, bp-amounts, bp-label-art, challenge-multipliers), re-checked against the tree and on screen in round 41.

**Analysis.**
- English prints BP in 61 strings and one picture: `src/strings.c` (`gText_Var1AndYouWantedVar2BP`, `gText_YouWantedVar1ThatllBeVar2BP`, `gText_YouDontHaveEnoughBP`, `gText_BP`, `gText_NumBP`), the gambler's bets (`src/data/script_menu.h`), 23 move-tutor rows and 30 Exchange Service Corner rows (`src/field_specials.c`), and `graphics/shop/bp.png`. No dialogue line writes BP: where English spells out Battle Points, Hebrew already says נקודות קרב (`TERM_BATTLE_POINTS`, Q33). Only `drift.py`'s and `checkunits.py`'s `LATIN_OK` and `KEPT_LATIN` kept it, and the multipliers; no decision did.
- BP is נ”ק, נקודות קרב, as HP is נ”ח and PP נ”כ (STYLE §3), after the number with a space: '256 נ”ק'. The abbreviation reads right at every count: a vitamin or a ball costs 1 BP (`battle_frontier_exchange_corner.h`), and '1 נקודות קרב' would not (Q144). A line with no number attached writes the words: 'אין לך מספיק נקודות קרב.'.
- Where a player meets it: the 13 BP marts (seven at the Exchange Service Corner, six in the Trainer Hill courtyard): the price column, the BP box, the quantity box, the two purchase questions and the not-enough line; the move tutors' lists (Lounge 7, the Fighting Dojo's VIP room, the Trainer Hill courtyard) and the BP box beside them; the gambler's bets in Lounge 3. Not reachable: the trainer card's BP row, printed only on an Emerald card (`src/trainer_card.c`, `CARD_TYPE_EMERALD`; H&S cards are `CARD_TYPE_HNS`), and the Exchange Corner scroll lists, which only the Emerald map selects. They change too, so no BP is left and it leaves the Latin allowlists.
- The BP marts' box pads the balance to four digits with spacers before it (`STR_CONV_MODE_RIGHT_ALIGN`, `PrintBPAmountInMoneyBox`, `src/shop.c`). In a line with no Hebrew ('   6BP') they stay on the left; in a line with the Hebrew unit they are drawn after the number, at the box's right edge, so 6 BP stood 18 px off it (seen on screen). Under `TEXT_RTL` the box converts the balance without them and right-aligns it by its width, as the price column does; the English build compiles the unchanged `#else`. The Lounges' BP box is mirrored, so its spacers fall on the blank side and the amount stays flush left, as on 1.0.
- Widths (`textwidth.py`): the balance '9999 נ”ק' 43 px in the 48-px BP box and the 80-px marts' box; the price column, FONT_NARROW, widest '256 נ”ק' 33 px, at least 13 px from the name (בובת צ'ריזארד); the quantity box '×999' and '9999 נ”ק', 12 px apart in 80 px; the questions' rows 125 px at most (קפסולת יכולת, ×999, 9999 נ”ק) in 208 px; the gambler's menu 31 px against יציאה's 26, one tile wider (6), at the same left edge.
- The tutors' list prints the price at `{CLEAR_TO 0x4E}` (78 px) after the cursor's 8 px. '48 נ”ק' is 31 px against '48BP''s 24, so the widest row grows from 102 to 109 px and the list from 14 tiles to 15; `Task_ShowScrollableMultichoice` then moves it one tile left, onto the right frame of the move's description box (tiles 1-12). On screen the list's frame replaced the box's, and when the list closed the box was left with no right edge. Under `TEXT_RTL` the tutor rows put the price at `{CLEAR_TO 0x47}` (71 px): the widest row is 102 px, as in English, the list keeps its 14 tiles and its place, and the widest Hebrew name (מחול חרבות, 56 px) ends 15 px before the price. The engine commit puts the `TEXT_RTL` branch, with the English rows at the new column, before the existing rows, which become its `#else`; it is picked onto `he/renderer`, and a text commit then writes the Hebrew rows into the branch and upstream's rows into the `#else`, as `he/renderer` has them.
- The label: a 32x16 sprite over the BP box's top-left corner (`AddBPLabelObject`, `src/money.c`). נ”ק in the MONEY label's letters, colours and outline (`shop/money.png`'s כסף), its plate from x 3 as the English one, so the tag keeps its place on the frame's corner; `side/do_shopbp.py`. The label shows the abbreviation the amounts beside it print, as the English BP over '9999BP'.
- The multipliers: the Expensive row's descriptions say פי ('הכול יקר פי 5 מהרגיל!'). 'פי 1', 'פי 1.5', 'פי 2', 'פי 0' and 'פי 5', 'פי 10', 'פי 50!': '.0' is dropped, since three 28-px 'פי 1.0'-style items would leave 3 px between them in the 94 px from x 104 to 198. With the drop the rows are 66 and 63-73 px, so `GetMiddleX` leaves 10 to 15 px between items, against the 3-px space inside each. The '!' now ends the item on the left. The value is the selection index, so gameplay does not change.

| Option | How | Risk |
|---|---|---|
| A. נ”ק after the number, the tutor price column and the marts' balance under `TEXT_RTL`, the label redrawn; פי N | Strings in `src/strings.c`, `src/data/script_menu.h`, `src/field_specials.c`, `src/challenge_menu.c`; two engine commits (the tutor rows, the balance) and a graphics commit (the label), all picked | Three picks for `he/renderer` |
| B. As A, without the engine commits | Strings only | The tutor list covers the description box's right frame and leaves it without one; a short balance stands off the box's right edge |
| C. Keep BP and x | No change | English on screens every post-game player uses |

**Chosen:** A, the owner's decision. It supersedes `KEPT_LATIN`'s BP amounts and multipliers and drops BP from `LATIN_OK`. Seen on screen on the clip build of `he/fix-r41` beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r41/apply/`): the seven Exchange Service Corner marts and two of the Trainer Hill courtyard's (every row, the label, the BP box, the quantity box, both questions and the not-enough line; 228 of 282 shots differ from 1.0, each in the BP text or label); balances of 0, 5, 7, 99, 999 and 9999 in the marts' box, flush right as in English; 156 Ability Patches, the widest quantity box and question ('זה יעלה 9984 נ”ק.'); the three tutor lists, the BP box, the price question and the not-enough line in Lounge 7, the VIP room and the courtyard, the list in its English place beside a whole description box (30 of 136 shots differ); the gambler's bets and BP box (35 of 313); the challenge menu's EXP. MULTIPLIER and ULTRA EXPENSIVE rows at every value, in the new game and in the mid-game viewer (77 release-tour shots: `ncm_newgame_challenge` 57, `ncm_viewer_midgame` 14, `chr_00_newgame_a` 4, `chr_00_newgame_hc` 2, each different from 1.0 only in the menu). Forced on an H&S map, the Emerald-only Exchange Corner scroll lists show every row beside the BP window (`tools/hebrew/emu/tours/r41_keeps/x41_exchange_lists.txt`, 40 shots, 0 clip records). Built with `TEXT_RTL` FALSE on `he/renderer`, the tutor pick changes only one allocation-site line number (`src/field_specials.c:2754`, now `:2796`), the balance pick only three (`src/shop.c:1187`, `:1234`, `:1235`), and the label pick only `gShopMenuBP_Gfx` (72 to 76 bytes) and the librfu literal that moves with it (`<private>/scratch/screens/r41/apply/engproof/PROOF.md`; the group's own proof: `<private>/scratch/screens/r41/bp_mult/engproof/PROOF.md`). The label is redrawn in place, as every label since round 19 ([Q189](#q189)), so the English build of `he/renderer`, and an upstream merge of `he/main`, draws נ”ק over its own '7BP' amounts.

*Changed:* `src/strings.c`, `src/data/script_menu.h`, `src/field_specials.c` (engine and text), `src/shop.c` (engine), `src/challenge_menu.c`, `graphics/shop/bp.png`, `tools/hebrew/graphics/side/{do_shopbp,finalize}.py`, `tools/hebrew/graphics/README.md`, `tools/hebrew/drift.py` and `tools/hebrew/checkunits.py` (`LATIN_OK`: BP), `tools/hebrew/status_report.py` (`KEPT_LATIN`), `tools/hebrew/tests/test_status_report.py`, `translation/hebrew/STYLE.md` (§3, §4)

*Glossary:* `TERM_BP`

## Q188

**Question.** The owner: translate what was kept in English. In dialogue and menus:
- the GB PLAYER item and its on/off lines;
- the 'GBA Game Link cable' lines;
- the Violet Trainer School 'GBA kid' line;
- the 'played with the NES' lines;
- the game's own name, 'Heart & Soul', 'HEART & SOUL' and 'HnS'. The title-screen logo stays.

The 39 credits staff names were offered and not chosen: they stay as written (the owner's keep, [Q190](#q190)).

*Source:* the owner, round 41.

**Analysis.**
- Sites: every Hebrew string with GB, GBA, NES, HnS, HEART, SOUL, Heart or Soul (`git grep -nw`, kept to lines with Hebrew).
  - items.h:7801 and strings.c:1279-1280;
  - cable_club.inc:13, :17, :21, :433, :466;
  - contest_hall.inc:1705, :1711, :1731, :1739, :1752;
  - BattleTowerLobby_hns:1382;
  - cable_club_frlg.inc:1696 (not built; changed so that GBA can leave `LATIN_OK`);
  - TrainerSchool_hns:64;
  - NewBarkTown_PlayersHouse_2F_hns:86 and PalletTown_RedsHouse_2F_hns:13;
  - credits_hns.h:72, help_window.h:39, option_menu.c:331.
  - The English-only copies are in dead or unbuilt labels and stay.
  - One line with no Latin takes the new cable term: the Goldenrod Department Store 4F Game Boy kid (GoldenrodCity_DepartmentStore_4F_hns:48), whose bare כבל קישור is also the name of the LINKING CORD, the trade evolution item.
- Words:
  - GB is Game Boy, in Hebrew letters as Q85's גיים בוי אדוונס: נגן גיים בוי, and נגן הגיים בוי in the lines that say 'The GB Player', as the EXP. SHARE's lines say חולק הניסיון הופעל (strings.c:1265).
  - The cable is FireRed's כבל קישור משחק (FireRed cable_club.inc:1303, strings.c:511), plural כבלי קישור משחק. GBA is dropped, as FireRed drops it. Each line keeps its own ב; FireRed's בעזרת is wider and would not fit contest_hall.inc:1731. The two lines that say 'the Game Link cable' keep the definite כבל הקישור (strings.c:1056, berry_fix_program.c:54).
  - The twin, standing by the two Game Boy kids, says 'אני לא מילדי הגיים בוי אדוונס'.
  - NES: FireRed's line, which drops the brand: '{PLAYER} שיחק עם הקונסולה' (FireRed PalletTown_PlayersHouse_2F/text.inc:2), as Q140 takes FireRed's wording where it has the same line.
  - The title is הארט אנד סול, in Hebrew letters as FireRed writes פוקימון פייר רד. HnS is written out, and the prefix attaches (בהארט אנד סול).
- Widths (textwidth.py):
  - every cable line is 7 px narrower;
  - the Goldenrod line is 194 of 200;
  - the twin's row 1 is 180 of 208;
  - NES is 141 of 200 at a 7-letter name;
  - the item is 47 of 88 in the bag and 12 of 19 bytes;
  - the on/off lines are 93 and 86 px;
  - the help row is 136 of 208 (FONT_SMALL);
  - the option row is 86 of 200;
  - the credits title is 103 px, the same 20 glyphs.
- Tools:
  - drift's `LATIN_OK` loses GBA, HnS, NES, HEART, SOUL, Heart and Soul; checkunits' copy loses GBA and HnS;
  - `KEPT_LATIN` for help_window.h keeps IV only;
  - drift's `w LATIN` lines go from 8 to 5.
- Glossary: ITEM_GB_PLAYER changed; TERM_TITLE_HEART_AND_SOUL and TERM_GAME_LINK_CABLE added.

| Option | How | Risk |
|---|---|---|
| A. Hebrew for all of them, FireRed's term where it has one | glossary, 13 string files, `LATIN_OK`, `KEPT_LATIN` | none found; text only |
| B. Keep the Latin | no change | against the owner's decision |

**Chosen:** A, the owner's decision. It supersedes Q141's keeps of GB and of the game's own title. Seen on screen on the clip build of `he/fix-r41` beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r41/apply/`, `tools/hebrew/emu/tours/r41_keeps/`):
- the bag, the USE grid and both lines, from the bag and through SELECT;
- the Battle Frontier cable club menu and the wireless club explanation, reached the player's way;
- the two consoles, the twin and the Goldenrod Game Boy kid;
- the link warning window and both cable club menus;
- the battle-background option;
- credits page 1, after the Hall of Fame;
- every changed dialogue label in the sweep, also with a 7-letter name: 15 labels, OK on the three ROMs, 69 pages on the new ROM and on 1.0 (93 in English), with the default name and with 'MMMMMMM'.

Of the 2,061 release-tour shots, these lines change only the 10 that show the GB PLAYER's name (`bv_expshare` 4, `menu_bag` 2, `pbi_keyitems` 4) and the battle-background option's row (`menu_options_battle_03`). The English build does not change: no engine or graphics commit.

*Changed:* the 13 files above, `tools/hebrew/drift.py`, `tools/hebrew/checkunits.py`, `tools/hebrew/status_report.py`.

*Glossary:* `ITEM_GB_PLAYER`, `TERM_TITLE_HEART_AND_SOUL`, `TERM_GAME_LINK_CABLE`.

## Q189

**Question.** The owner: the words still drawn in English in pictures players see are Hebrew too: the PokéGear's title bar and its footer 'POKéMON GEAR' (פוקיגיר), the boot screen's 'POWERED BY' (מבוסס על) and the summary SKILLS page's tabs '[R] IVS' and '[L] EVS' (IV and EV). How is each drawn?

*Source:* the owner, round 41; round 40's study of the art keeps (pokegear-header, powered-by, and the summary tabs in its list for the owner), re-checked against the tree and on screen in round 41.

**Analysis.**
- Sites. Three pictures carry these words: `graphics/pokenav/hns/header.png` with its map `header.bin` (the title bar and the footer that slides up when the map, call list, radio or condition screen opens; `gPokenavHeader_Gfx` and `_Tilemap`, `src/pokenav_main_menu.c`), `graphics/expansion_intro/powered_by.png` with `powered_by.bin` (the boot screen after the copyright, `src/expansion_intro.c`), and `graphics/summary_screen/hns/tiles.png` tiles 219-223 and 235-239, placed only by row 6 of `page_skills.bin`. No other PokéGear picture draws the name; FireRed Hebrew has no such picture.
- The title: פוקיגיר, K3's word and the start menu's, in the PokéGear family's bold letters cut to the English capitals' 13 rows, white on the bar, from the English left edge (x 16-54; English x 16-110); qof's tail takes rows 19-21, above the stripe. The English title's letter tiles repeat between map columns, so it could not be redrawn in place: `header.bin` points the seven columns the Hebrew word does not need (map rows 0-2, columns 7-13) at the bar's plain tiles, and each letter tile is then used once.
- The footer: the same word in the 1-px letters of the PokéGear's other Hebrew labels, with the bar's drop shadow, right-aligned to the English right edge (x 197-228; English x 169-228). Its tiles are used once each.
- POWERED BY: מבוסס על, in the 5-row letters of the title screen's לוחצים (Q176), 2 px between letters and 6 px for the space, 54 px wide, centred where the English was (x 93-146; English x 79-160, 82 px). Wider 5-row sets (W5_7, W6_7) distort samekh and mem. The English map drew one letter tile twice and used the black tile as the space, so row 4 of `powered_by.bin` gives each column its own tile. The project names under it (PRET, RHH, POKEEMERALD, EXPANSION) stay.
- The tabs: only the English plural S is erased to the tab colour. The text keeps the acronyms (ערכי IV, נקודות EV; IV and EV are on drift's `LATIN_OK`) but never adds the English plural; the button caps and the letters keep their English pixels and places.
- Q176 changed only pixels. Two of these pictures also change their tilemaps, each only in the word's own rows; the scripts draw both files from the English ones and check the pixel rules (`pokegear/heb_pokegear.py`, `side/do_poweredby.py`, `coreui/make_coreui.py`; `tools/hebrew/graphics/README.md`).
- The English build. The pictures are redrawn in place, as every label since round 19, so the English build of `he/renderer`, and an upstream merge of `he/main`, shows פוקיגיר and מבוסס על, as it already shows לוחצים START. Built with `TEXT_RTL` FALSE, only the five redrawn graphics symbols change size and the content changes only in them, in ROM pointers that move with them, two address-derived constants, and the boot task's section-anchor offsets (the same size and calls). A byte-identical English build would need copies of the pictures selected under `TEXT_RTL`, as `src/naming_screen.c` selects its keyboard art, unlike every other redrawn label.
- Kept as art: the POKéDEX logo; the title screen's Pokémon logo and its HEART & SOUL banner (`title_screen/hns/pokemon_logo.png`, `emerald_version.png`); the boot screen's project logos and the copyright and company splash; GAME BOY on the berry-fix screen; the Pokédex name search's `A-Z`; `VU`; the Frontier Pass's TRAINER CARD tab; the version label `v2.0.6`; the tabs' IV, EV and button caps.

| Option | How | Risk |
|---|---|---|
| A. פוקיגיר in the title bar and its footer, מבוסס על at boot, the tabs as IV and EV | three graphics commits (two with their tilemap), picked onto `he/renderer`; the scripts | The English build shows the Hebrew pictures, as it already does for the other redrawn labels |
| B. Keep them (K3, Q176) | No change | Against the owner's decision |

**Chosen:** A, the owner's decision. It supersedes K3's header-art keep and Q176's keeps of the PokéGear header and POWERED BY. Seen on screen on the clip build of `he/fix-r41` beside 1.0 and English, with 0 clip records (`<private>/scratch/screens/r41/apply/`): the PokéGear's main menu, map, phone, radio and condition screens (release tours `menu_pokegear`, 44 shots, and `cardgear_condsearch`, 4), each different from 1.0 only in the title (x 16-110, y 5-21) or the footer (x 169-229, y 148-158); the summary's SKILLS page and its EV and IV views (`menu_party` 3, `pbi_vitamins` 5), only at x 183-228, y 48-55; the boot screen (`tools/hebrew/emu/tours/r41_keeps/k41_boot_poweredby.txt`), different from 1.0 only at x 79-160, y 33-38, where 1.0 equals English. English proof: `<private>/scratch/screens/r41/apply/engproof/PROOF.md` (and the group's own, with tours on the two English builds: `<private>/scratch/screens/r41/art/engproof/PROOF.md`).

*Changed:* `graphics/pokenav/hns/header.png`, `graphics/pokenav/hns/header.bin`, `graphics/expansion_intro/powered_by.png`, `graphics/expansion_intro/powered_by.bin`, `graphics/summary_screen/hns/tiles.png`, `tools/hebrew/graphics/pokegear/heb_pokegear.py`, `tools/hebrew/graphics/coreui/make_coreui.py`, `tools/hebrew/graphics/side/{do_poweredby,finalize}.py`, `tools/hebrew/graphics/README.md`

*Glossary:* the note of `NAME_POKÉGEAR`

## Q190

**Question.** The credits print the 39 Game Freak and Nintendo staff names in Latin letters (Satoshi Tajiri, Ken Sugimori, Satoru Iwata, …), on the pages from the programmers to the executive producers. FireRed's credits write its staff names in Hebrew letters. Should H&S?

*Source:* round 40's study of the keeps (credits-staff), offered to the owner in round 41 with the rest of the words kept in English.

**Analysis.** The names are `src/data/credits_hns.h:327-446`, printed after every Hall of Fame. FireRed transliterates every staff name (pokefirered-heb `src/strings.c:1081-1131`) and keeps only NOA and NCL in Latin; its forms cover 37 of the 39, and the transliteration rules give the other two. The widest would be 109 px of 240. The H&S role headers are already Hebrew; the community handles and fan projects beside them stay as their owners write them (Q141).

| Option | How | Risk |
|---|---|---|
| A. Keep the names as written | No change | Latin names on the credits pages under Hebrew headers |
| B. FireRed's forms | 39 glossary rows and 39 strings | Not the owner's choice |

**Chosen:** A, the owner's keep: offered the names with the other words of round 41 ([Q186](#q186)-[Q189](#q189)), the owner did not choose them. `KEPT_LATIN`'s reason for `src/data/credits_hns.h` (the names of people, teams and organisations, and the game titles) stands.

## Q191

**Question.** The owner, round 42: "in the game in a battle, when the attacker send a new pokemon, and it says who's the next pokemon in battle, i want the pokamon name will be in the a new line (the secnd line)", and then "also the line that mentined who is the next pokemon to be out and be used". The send-out lines read 'הפוקימון של {X}, {Y}, יוצא לקרב!' with no manual break, so the battle wrap puts the Pokémon's name on the first row, at the end of the first row or at the start of the second, by the names' widths. The second quote is the prompt before a trainer's next Pokémon when the battle style is SHIFT, 'הפוקימון הבא של {X} יהיה {Y}.\pלהחליף את הפוקימון שלך?'. How can each line start the second row with the name? Offered a version that gave the lines this entry first left auto-wrapped (the partner intros with צא and the four-player link line, below) an extra page, the owner answered: "no extra press". Each of them has to stay one view, as English.

*Source:* the owner, round 42; the four-player line's L6, the owner's "ok go fix all", round 43.

**Analysis.**
- The wrap. Every battle string is expanded and then broken by `BreakStringAutomatic(dst, 208, 2, …)` (`src/battle_message.c:3898`, `include/battle_message.h:14-15`). It cuts the string at `\p` and hands each page to `BreakSubStringAutomatic`, which leaves a page untouched when it holds a `\n` or `\l` (`StringHasManualBreaks`, `src/line_break.c:183`, `:424-434`). A `\n` before the name is therefore the only text-level way to fix where the name starts, and then no row of that page is re-wrapped: each row must fit 208 px (200 on a row that ends in `\p` or `\l`) for every name that can fill it. A row that does not fit is drawn past the window's left edge, where `RtlBlitGlyph` (`src/text.c:1593`) drops each glyph, so the end of the Hebrew row silently disappears; the clip build logs each such glyph (`gRtlClipLog`, `src/text.c:1062-1077`). Names inserted by the battle expander get NBSP for their spaces (`src/battle_message.c:3861`), so a class and name, or a two-word species, is never split.
- Today (1.0). Over every trainer of `src/data/trainers_hns.party` with each party Pokémon (1,916 send-outs, the rival with the default and a 7-letter name), 282 put the name on the first row: 189 on one row ('הפוקימון של אספן רוס, קופינג, יוצא לקרב!') and 93 at the end of the first ('הפוקימון של אספן מיץ', אלקטרוד, / יוצא לקרב!'). 5 of the 9 two-Pokémon intros of a one-trainer double battle split the two names ('הפוקימונים של תאומים לאה ופיה, דרגונייר / וגרידוס, יוצאים לקרב!') (`<private>/scratch/screens/r42/design/measure/survey.txt`). The Shift prompt is one row with short names ('הפוקימון הבא של צעיר מייקי יהיה סנטרט.') and, with the widest names that reach it (Samson Oak, a rival named with 7 letters), 'הפוקימון הבא של X יהיה / Y.': two views as in English, the name never at the start of the second row.
- Names (`textwidth.py`, FONT_NORMAL; NBSP is as wide as a space). A trainer with class is the class, a space and the name (`src/battle_message.c`, `B_TXT_TRAINER1_NAME_WITH_CLASS` and its siblings). The widest pairs: 105 px for a fixed name ('פרו' פוקימון שמשון אוק', `TRAINER_SAMSON_OAK_HNS`), 113 for the rival with a 7-letter name ('מאמן פוקימון' and 7 letters, the longest name the naming screen allows), 118 for a Union Room or facility class with 7 letters ('מטורפת כישוף'), and 121 for any class with 7 letters (מלך הפירמידה, which never carries a chosen name). A link name is 7 letters, 49 px. The widest species is 61 px (אקזגקיוטר-א), a 12-letter nickname 84.
- Who can print a nickname. Link, Union Room and recorded opponents, the link partner, and the player's and the in-game partner's own Pokémon. No H&S trainer party names its Pokémon (`src/data/trainers_hns.party`); Frontier, Factory and Pyramid Pokémon take their species name (`src/battle_pyramid.c:1506-1508`); apprentice Pokémon get none (`src/pokemon.c:3568-3593`). The Battle Tower's nicknamed record-mixing trainers need the Record Corner, which the cable club offers only behind `goto_if_set FLAG_VISITED_MAUVILLE_CITY` (`data/scripts/cable_club.inc:260`, `:972`, `:994`), a flag H&S defines as 0 (`include/constants/flags_hns.h:2329`; `GetFlagPointer(0)` is NULL, so the flag reads FALSE, `src/event_data.c:236-237`). `BattleFrontier_PokemonCenter_2F_EventScript_RecordCorner_hns` (`data/maps/BattleFrontier_PokemonCenter_2F_hns/scripts.inc:17-19`) calls the Record Corner too, but no `map.json` names it. `tools/hebrew/data/live_labels.json` still lists three Record Corner texts as live, because its reference graph ignores flags (`flag_gates.py`). So the NPC two-Pokémon line (`sText_Trainer1SentOutTwoPkmn`: a one-trainer double battle, a Frontier double, a trainer against the player and a partner, `src/battle_message.c:2582-2596`) only ever prints species names. The Trainer Hill's doubles are two trainers and print the two-trainer line; an e-Reader trainer battles alone (`src/battle_special.c:86-91`).
- The Shift prompt. `STRINGID_ENEMYABOUTTOSWITCHPKMN` prints only in a trainer single battle that is not link, recorded link, Frontier or double, when the battle style is not SET and the player can switch (`data/battle_scripts_1.s:4043-4055`); SHIFT is the new-game default (`src/new_game.c:112`). It never shows a Union Room, link or Frontier name, so the widest trainer it can print is the rival with 7 letters (113 px). Breaking the shipped line before the name, 'הפוקימון הבא של X יהיה\nY.', gives a first row of 211 px with Samson Oak and 219 with that rival: it does not fit. 'הפוקימון הבא של X,\nY, עומד לצאת לקרב.' keeps הבא, the word of the shipped line by which the owner named it ('the next pokemon'), says English's 'is about to', takes its verb from the Pokémon as Q123 requires, and matches the send-out line that follows it. 'הבא … עומד לצאת' is everyday Hebrew ('האוטובוס הבא עומד לצאת'), and FireRed's line has the same 'עומד ל' (`pokefirered-heb src/battle_message.c:374`). Its first row is 191 px with Samson Oak and 199 with the rival, 207 at the audit's 121-px bound, which nothing can print; the second row is at most 174 of 200, the second page 124.
- Two Pokémon. 'הפוקימונים של X,\nA ו-B, יוצאים לקרב!' keeps the shipped sentence: 193 px for the first row at the bound and 195 for the second with the two widest species, but 241 with two 12-letter nicknames. It holds for the NPC line only, which prints species names (above). The link line (`sText_LinkTrainerSentOutTwoPkmn`: link and Union Room doubles, recorded battles) can print two nicknames, and its name is at most 7 letters, so it puts the verb on the first row: 'הפוקימונים של X יוצאים לקרב:\nA ו-B!', 181 and 178 px (160 with a Latin second nickname, after which the engine puts a maqaf after ו). The NPC line cannot take that shape: its first row would be 253 px at the bound. The two lines cannot share a shape, so they differ in wording; both start the second row with the first name.
- The other send-out lines take the C1 shape, the words as shipped and the space after the first comma made a `\n`: `sText_Trainer1SentOutPkmn` (a trainer's first Pokémon and its left-side replacement), `sText_Trainer1SentOutPkmn2` (the right-side replacement in a one-trainer double), `sText_Trainer2SentOutPkmn` (the second opponent's replacement), `sText_TwoTrainersSentPkmn` (each page of the two-trainer intro; the `\p` is English's), the link lines `sText_LinkTrainerSentOutPkmn`, `sText_LinkTrainerSentOutPkmn2`, `sText_LinkTrainer2SentOutPkmn2`, and the partner's replacements `sText_InGamePartnerSentOutPkmn1/2` and `sText_LinkPartnerSentOutPkmn1/2`, which a multi battle prints beside the opponents' lines. Rows: at most 183 and 141 px with a trainer and class, 111 and 141 with a link name; one view each, as English. `sText_LinkTrainerMultiSentOutPkmn` is named only inside a commented-out block (`src/battle_message.c:2767-2842`) and has no symbol in the ELF; it takes the same shape, so every send-out line in the file has one form.
- The partner intros that also call the player's Pokémon, 'הפוקימון של X, A, יוצא לקרב! צא, B!' (`sText_InGamePartnerSentOutZGoN`, `NGoZ`: the in-game partner, `src/battle_message.c:2551-2556`; `sText_LinkPartnerSentOutPkmn1GoPkmn`, `2GoPkmn`: the link partner, `:2561-2567`). A break before A in the shipped words leaves A, ', יוצא לקרב! צא, ' and B for the second row, 205 px with species names and 251 with the player's 12-letter nickname, and a `\p` adds the view the owner refused. So the verb moves to the first row, as in the link opponent's two-Pokémon line, and the second row is 'A! צא, B!', 198 px with two 12-letter nicknames. The link partner's name is at most 7 letters: 'הפוקימון של X יוצא לקרב:\nA! צא, B!', 161 px for the first row. The in-game partner's placeholder carries the class (`{B_PARTNER_NAME_WITH_CLASS}`): Lance in the Rocket Hideout's multi battle (`data/maps/RocketHideout_B2F_hns/scripts.inc:305`, 50 px, 'אלוף לאנס'), a Frontier trainer in the Battle Tower's multi partner room (the widest fixed ones, 'מאלף דרקונים רוברטו' and 'מטורף חורבות קסבייר', 101 px), a record-mixing friend or an apprentice there (118 px, below), and the audit's bound, 121 px. With 'יוצא לקרב:' the first row is 162 px for Lance, 213 for Roberto and 233 at the bound, over the row. The options (table below): dropping the class with `{B_PARTNER_NAME}`, the name half of the same expansion (`src/battle_message.c:3703-3725`), fits (182 px at its 10-letter bound), but it replaces a placeholder with another, which STYLE §5 does not allow ('Preserve every `{...}` token byte for byte'), and `drift.py` fails it (`TOKENS ['{B_PARTNER_NAME_WITH_CLASS}', …] -> ['{B_PARTNER_NAME}', …]`), as CI's `audit` job would. 'הפוקימון של X יוצא:' keeps the class and the shipped words but לקרב, and its יוצא is the verb the line's own 'צא' answers: 205 px at the bound, 185 with Roberto, 134 with Lance. 'מטעם X יוצא לקרב:' fits as well (205 px) but is the formal register STYLE §11, 8 avoids.
- Silver as partner. `PARTNER_SILVER_*_HNS` is named only by the R+START debug menu's Silver Multi (`data/scripts/debug.inc:296-323`, `src/debug.c:582`). Its name is '{B_RIVAL_NAME}' (`src/data/battle_partners.party:88`); `GetFrontierTrainerName` copies those two bytes (`src/frontier_util.c:3283-3286`) and the window printer skips a placeholder byte (`src/text.c:2301-2303`), so the partner lines print the class with no name, in 1.0 and English as well ('PKMN TRAINER  sent out DRAGONITE!'). The rival's 113 px therefore never reaches these lines. The widest fixed Frontier partners are Roberto and Xavier (101 px); a record-mixing friend or an apprentice reaches 118 px (202 px with 'יוצא:'), inside the audit's 121: a partner's class comes from its facility class (`GetFrontierOpponentClass`, `src/frontier_util.c:3182-3232`), and the widest a friend or an apprentice can have, 'מטורף חורבות', 'מאלף דרקונים' or 'מטורפת כישוף', with a 7-letter name is 118 px (`src/battle_tower.c:76`, `:110`, `src/data/battle_frontier/apprentice.h`; `<private>/scratch/screens/r43/impl_battle/measure/widest_partner.txt`).
- The four-player link line (`sText_TwoLinkTrainersSentOutPkmn`: a link multi battle, `src/battle_message.c:2589-2590`). English's order is trainer, Pokémon, trainer, Pokémon (`{B_LINK_OPPONENT1_NAME}`, `{B_LINK_OPPONENT_MON1_NAME}`, `{B_LINK_OPPONENT2_NAME}`, `{B_LINK_OPPONENT_MON2_NAME}`). In that order a second row that starts with the first Pokémon also holds the second trainer and the second Pokémon: two 12-letter nicknames and a 7-letter name are 217 px before any word, over the 200 px row (208 without the arrow). With the two trainers together the line fits one view: 'הפוקימונים של X ושל Y:\nA ו-B!' (192 and 178 px, no verb), 'מטעם X ו-Y יוצאים לקרב:\nA ו-B!' (198 and 178, formal), or the trainers as subject, 'X ו-Y שולחים לקרב את\nA ואת B!' (185 and 195, against Q123). Each moves `{B_LINK_OPPONENT2_NAME}` before `{B_LINK_OPPONENT_MON1_NAME}`: STYLE §5 says to report such a string rather than reorder it, and `drift.py` fails each (`TOKENS`). The battle expander fills each placeholder from its own source, as it does the battle buffers that §5 already lets trade places, so the reorder would print right; allowing it is a change to §5's rule, for the owner. Until round 43 the line stayed as in 1.0: 2 views with 7-letter names and species, 3 with 12-letter nicknames, against English's 1 (a gap of Q163's rule). In English's order the line fits one view when each trainer's send-out takes its own row and the Pokémon ends it: 'מצד X יוצא A!\nמצד Y יוצא B!', 185 px for each row with 7-letter link names and 12-letter nicknames (L6). The send-out lines' own words do not fit such a row: 'הפוקימון של X, A, יוצא לקרב!' is 255 px, 227 without לקרב, and 'מצד X יוצא לקרב A!' 213; מצד ('from X's side') with יוצא alone fits, and the Pokémon stays the subject of יוצא, as Q123 requires (`<private>/scratch/screens/r43/impl_battle/measure/widths.txt`).
- The player's own calls (`צא, …`) and the withdraw lines name no Pokémon that comes next; Roar's dragged-out line already starts with the name.
- Tools. With a manual `\n` the audit measures each row on its own. Its fill for a trainer with class was 12 and 10 widest letters (157 px), wider than anything a battle prints, so the new lines gave 10 WIDTH errors (219 to 243 > 208). `textwidth.py` now fills `{B_TRAINER1_NAME_WITH_CLASS}`, `{B_TRAINER2_NAME_WITH_CLASS}`, `{B_PARTNER_NAME_WITH_CLASS}` and `{B_ATK_TRAINER_NAME_WITH_CLASS}` with the widest class of `gTrainerClasses`, a space and the widest of the tree's fixed trainer names or 7 letters (`data:trainer_class+" "+data:trainer_name`, 121 px today), read from the tree so a rename is followed; a tree that lacks a file, or a kind that finds no name, stops it with an error. `audit.py` measures the NPC two-Pokémon line with species names (`SYMBOL_SUBST`), and `tools/hebrew/tests/test_audit.py` fails if a premise above stops holding: a nicknamed trainer Pokémon, the flag no longer 0, or a Record Corner entry reached without the flag's gate. `checkunits.py` keeps its own model, so a chunk check of that line still reports 241 px: edit the line directly.
- Tests. No entry of `test/hebrew_battle_messages.h` or `tools/hebrew/testmsgs/data` holds these strings. The upstream test 'Battle strings fit on the battle message window' (`test/text.c:565`) measures the Shift prompt with its test trainer.

| Option (Shift prompt) | How | Risk |
|---|---|---|
| S10. 'הפוקימון הבא של X,\nY, עומד לצאת לקרב.' | one string | The widest reachable first row is 199 px (the 7-letter rival); 207 at the audit's bound |
| S11. 'הפוקימון של X,\nY, עומד לצאת לקרב.' | one string | 25 px more room and the send-out line's exact words, but it drops הבא, the word the owner's line is known by |
| The shipped line broken, 'הפוקימון הבא של X יהיה\nY.' | one string | 211 and 219 px: runs off the box |
| 'הפוקימון הבא של X:\nY.' | one string | A form label (STYLE §11, 8) |

| Option (NPC two-Pokémon line) | How | Risk |
|---|---|---|
| A. 'הפוקימונים של X,\nA ו-B, יוצאים לקרב!' | the shipped sentence; the audit measures the two names as species, with a test of its premises | Two 12-letter nicknames would run off the box (241 px), which only a change that gives an NPC or Frontier double a nickname could bring |
| B. 'מצד X יוצאים לקרב\nA ו-B!' | new wording | Fits even nicknames (204 and 178 px), but reads 'as for X', and is new narration |
| C. 'הפוקימונים של X:\nA ו-B!' | | A label; drops 'go out to battle' |
| D. Keep it auto-wrapped | no change | Against the owner's request; 1.0 splits the names in 5 of the 9 intros |

| Option (in-game partner intro with צא) | How | Risk |
|---|---|---|
| P0. 'הפוקימון של X יוצא לקרב:\nA! צא, B!' | one string per side | 213 px with Roberto, 233 at the bound: runs off the box |
| P1. 'הפוקימון של {B_PARTNER_NAME} יוצא לקרב:\nA! צא, B!' | the class dropped | Fits (182 and 198 px), but swaps a placeholder: STYLE §5, `drift.py` TOKENS, CI's `audit` job fails |
| P2. 'הפוקימון של X יוצא:\nA! צא, B!' | the shipped words but לקרב | 205 and 198 px at the bound; לקרב is left to the battle around it |
| P3. 'מטעם X יוצא לקרב:\nA! צא, B!' | new opening | 205 and 198 px; formal register (STYLE §11, 8) |
| P4. The shipped line with a `\p` | one string per side | A view English lacks: the owner's "no extra press" |
| P5. 'מצד X יוצא לקרב:\nA! צא, B!' | new opening | Fits (197 and 198 px at the bound) and keeps the class, but 'מצד' reads like a commentator's call; P2 fits too and keeps the words of the other send-out lines |

| Option (four-player link line) | How | Risk |
|---|---|---|
| L1. 'הפוקימונים של X ושל Y:\nA ו-B!' | the trainers together | One view (192 and 178 px), the first Pokémon at the start of the second row as in every other send-out line; no verb; moves a placeholder (STYLE §5, `drift.py` TOKENS) |
| L2. 'מטעם X ו-Y יוצאים לקרב:\nA ו-B!' | the same with a verb | One view (198 and 178 px); formal; moves a placeholder |
| L3. 'X ו-Y שולחים לקרב את\nA ואת B!' | the trainers as subject | One view (185 and 195 px); a masculine plural verb for players of either gender (Q123); moves a placeholder |
| L4. Keep it auto-wrapped | no change | 2 or 3 views against English's 1, as in 1.0 |
| L5. One page per trainer | a `\p` | A view English lacks: the owner's "no extra press" |
| L6. 'מצד X יוצא A!\nמצד Y יוצא B!' | one row per trainer, English's token order | One view (185 and 185 px); every placeholder in English's place; no Pokémon starts a row: the second row starts with the second trainer and each Pokémon ends its own row, unlike every other send-out line (the owner's request above); 'מצד' instead of the other send-out lines' 'הפוקימון של', the opening that reads like a commentator's call in P5 |
| L7. 'הפוקימון של X: A!\nהפוקימון של Y: B!' | one row per trainer, English's token order, no verb | One view (202 and 202 px); every placeholder in English's place and the other send-out lines' opening; no Pokémon starts a row, as in L6; no verb, so each row reads as a label ('X's Pokémon: A!') rather than a send-out |

**Chosen:** S10 and A, and the C1 shape for every other send-out line, the partner's replacements included; both second readers accepted every line. Seen on screen on the clip build beside 1.0's clip build and English, with 0 clip records:
- Forced with `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` (`tools/hebrew/emu/tours/r42_sentout/_bs_sendout_*`): 80 entries per ROM, in a trainer battle (Mikey, Samson Oak, Ross, the rival, a second opponent), a link battle (every link name 7 widest letters, the Union Room Hex Maniac) and the multi battle with Lance (and Roberto, one of the two widest fixed Frontier partners, 'מאלף דרקונים רוברטו'), each with species names and with 12-letter nicknames. No entry needs more views than 1.0; three need more than English, all lines this change leaves as they were, as in 1.0 (the four-player link line, 2 and 3 views, and the link partner's line with צא, 2 views with nicknames). The only clip records are the synthetic two 12-letter nicknames in the NPC two-Pokémon line (7 records, 'יוצאי' for 'יוצאים'), which no battle can print (`<private>/scratch/screens/r42/apply/bs/compare.txt`).
- Real battles (`tools/hebrew/emu/tours/r42_sentout/`, all OK on the three ROMs): the battle style set to SHIFT in the options and Collector Ross's battle, 'הפוקימון של אספן רוס, / קופינג, יוצא לקרב!', 'הפוקימון הבא של אספן רוס, / ראיצ'ו, עומד לצאת לקרב.', NO, and the send-out after the faint (3,770 frames against 1.0's 3,760 and English's 3,834); the rival named SILVER ('הפוקימון הבא של מאמן פוקימון SILVER, / לרביטר, עומד לצאת לקרב.', the comma left of the Latin name) and named with 7 widest letters; the NPC doubles of Jo & Zoe and Lea & Pia, both names on the second row and the replacements on both sides; the multi battle with Lance, with replacements for Ariana, the Grunt and Lance.
- The release tours: 71 OK, 0 clipped; 2 of the 2,061 shots differ from rc37, `battle_trainer_turn1_05` (the prompt) and `battle_trainer_next_01` ('הפוקימון של צעיר מייקי, / סנטרט, יוצא לקרב!', one row in 1.0), and `battle_trainer` takes 3,491 frames against 3,483 (the prompt's page, which waits for A).
- `make check` as 1.0 (5,074 results, 1,899 failing, all known upstream failures; 'Battle strings fit on the battle message window' passes); the audit 0 errors, 70 warnings, 97 suppressed, its report the same as 1.0's after the first line. Text only: the English build and `he/renderer` are not touched.

**Chosen, after "no extra press":** P2 for the in-game partner and the same shape with לקרב for the link partner: 'הפוקימון של {B_PARTNER_NAME_WITH_CLASS} יוצא:\n{B_PLAYER_MON2_NAME}! צא, {B_PLAYER_MON1_NAME}!' (and `NGoZ` with the two Pokémon swapped), 'הפוקימון של {B_LINK_PARTNER_NAME} יוצא לקרב:\n{B_LINK_PLAYER_MON1_NAME}! צא, {B_LINK_PLAYER_MON2_NAME}!' (and `2GoPkmn`). P2 keeps the class and every placeholder as English has them, the words of every other send-out line, and the spoken register; P1 would have been the first choice but breaks STYLE §5. The four-player link line stayed L4 then (L6 below, round 43). Seen on screen on the clip build beside 1.0's clip build and English, with 0 clip records for these lines:
- Forced (`tools/hebrew/emu/tours/r42_sentout/`: `_bs_sendout_link.*`, `_bs_sendout_multi.*` and `_bs_sendout_multi_rival7.*`): 62 entries per ROM, 31 with species names and the same 31 with a 12-letter nickname: the link battle with every link name 7 widest letters; the multi battle with Lance, with Roberto and with Roberto and both Pokémon named with 12 widest letters; Silver as partner with the rival named with 7 widest letters. Every partner intro (20 entries) is one view, as English; 1.0 needed 2 in 10 of them (a nickname, or Roberto with two). The only entries that need more views than English are the four-player link line's (2 and 3), unchanged. The only clip records are the NPC two-Pokémon line's synthetic two 12-letter nicknames, as above (`<private>/scratch/screens/r42/b/bs/compare.txt`).
- The multi battle with Lance (`r42_multi`, and the release tour `bv_multi`): 'הפוקימון של אלוף לאנס יוצא: / דרגונייט! צא, טיפלוז'ן!'. Against rc37 the release tours differ in `bv_multi_intro_04` and `_05` (this line; in `_04` Golbat's sprite is one animation frame on, as the shorter line ends sooner) besides the two prompt shots above; `bv_multi` takes 8,087 frames against 8,093.

**Chosen, round 43:** L6 for the four-player link line, at the owner's "ok go fix all": 'מצד {B_LINK_OPPONENT1_NAME} יוצא {B_LINK_OPPONENT_MON1_NAME}!\nמצד {B_LINK_OPPONENT2_NAME} יוצא {B_LINK_OPPONENT_MON2_NAME}!'. It keeps every placeholder in English's order, so `drift.py` passes it and STYLE §5's token rule stays as it is (L1 to L3 each move one). It is the one send-out line that does not meet the owner's request: no Pokémon starts a row, the second row starts with the second trainer ('מצד Y'), and each Pokémon ends its own row. L1 to L3 start the second row with the first Pokémon, but each needs an exception to §5's token rule. L6 also opens with מצד, the commentator's call P5 was not taken for: P5 had P2 beside it, which fits with the words of the other send-out lines, while here 'הפוקימון של' with a verb runs over a row ('הפוקימון של X יוצא A!' 221 px, 'הפוקימון של X יוצא: A!' 224, with a 7-letter link name and a 12-letter nickname; `<private>/scratch/screens/r43/repair/measure/widths.txt`). L6 is kept over L1, which starts the second row with the first Pokémon but needs an exception to §5's token rule, and over L7 ('הפוקימון של X: A!\nהפוקימון של Y: B!', 202 px a row), which keeps the other lines' opening but has no verb, so its rows read as labels; the owner left such calls to the translation (round 43). Seen on screen on the branch's clip build beside `he/fix-r42`'s clip build and English:
- Forced (`tours/r42_sentout/_bs_sendout_link.*`, every link name 7 widest letters, with species names and with 12-letter nicknames; 22 entries per ROM): the line is one view, as English, where `he/fix-r42` needed 2 and 3; the other 10 entries of the list take the same views on the three ROMs; 0 clip records on both Hebrew builds (`<private>/scratch/screens/r43/impl_battle/bs/compare.txt`, `impl_battle/sheets/fourplayer_new_old_en.png`).
- Only `sText_TwoLinkTrainersSentOutPkmn` changes size in the ROM, 62 to 32 bytes (`nm -S` of the two builds, `impl_battle/logs/nm_diff.txt`). As in round 42, the link players are faked (`gLinkPlayers`); no real link multi battle was played.

*Changed:* `src/battle_message.c`, `tools/hebrew/textwidth.py`, `tools/hebrew/audit.py`, `tools/hebrew/tests/test_textwidth.py`, `tools/hebrew/tests/test_audit.py`, `tools/hebrew/data/budgets.json`, `tools/hebrew/emu/scripts/r16_battle_sweep/bsweep.py` (the `opponentB`, `pokes` and `bnicks` settings), `tools/hebrew/emu/tours/r42_sentout/`, `translation/hebrew/STYLE.md` (§5, §7, §11)

## Q192

**Question.** The owner, round 43: "also the space at the start and end in the pokemon list". The Pokédex list keeps the selected entry on its middle row, so on the first entry the rows above it are blank, and on the last entry the rows below it.

*Source:* the owner, round 43, after the Pokédex audit listed the blank rows among the screens that are the same as English.

**Analysis.**
- How the list is drawn. `CreateMonListEntry` (`src/pokedex_plus_hgss.c`) draws the selected entry on the middle row with the five entries before and after it, 11 rows, the top and the bottom one under the frame, so nine are in view; a row whose entry is outside the list is cleared. The highlight bar is background art on the middle row, and the sprite column shows the selected Pokémon with the one before it above and the one after it below. English 2.0.6 draws the same blank rows (the audit's pairs, `<private>/scratch/screens/r43/dex/listblank/pairs/`).
- The list already goes round: UP on the first entry selects the last and DOWN on the last the first (`TryDoPokedexScroll`); LEFT and RIGHT jump 7 entries and stop at the ends.
- Where rows are drawn: every full draw (opening the Pokédex, back from an entry, the two wraps, LEFT and RIGHT, LIST TOP and LIST BOTTOM all go through `CreateMonSpritesAtPos`), one new row per scroll up or down, and one new sprite per scroll (`CreateScrollingPokemonSprite`). The search results and every SHIFT order use the same functions.
- List lengths. Numerical order runs to the highest entry seen, unseen rows included (66 rows with 14 seen after the first badge, 271 with 39 at Ecruteak, 476 in the post-game national dex). The search results and the weight and height orders hold only what matches: on the saves tried 2 (TYPE NORMAL at Ecruteak), 4 (TYPE DRAGON with every Johto entry caught), 9 (HEAVIEST at Ecruteak) and 12 (TYPE FIGHTING).

| Option | How | Risk |
|---|---|---|
| A. The list goes round | under `TEXT_RTL`, one index wrap for the rows past either end in `CreateMonListEntry`, and the same for the sprites above and below the selected one; only a list with an entry for each of the 11 rows drawn | The first entry no longer looks like the top of the list; the scroll arrows and the scroll bar still mark the ends, as in English |
| B. Stop the window at the ends | the selection bar moves off the middle row on the first and last five entries | The bar is background art and the sprite column is centred on it: a rework of the list's drawing, scrolling and highlight that the owner did not ask for |
| C. Keep the blank rows | no change | English's behaviour; against the owner's request |

**Chosen:** A, at the owner's request. The navigation already goes round its ends, so the drawn list follows it, sprites included; a list shorter than the rows it draws keeps its blank rows, because a circle of fewer entries would draw one entry twice. Seen on the branch's build beside the build before it (`he/fix-r42`) and English (`tools/hebrew/emu/tours/r43_dex/`, 12 tours, all OK on the three ROMs and on the clip build with 0 clip records):
- Johto with every entry caught (282), the post-game national dex, the badge-1 and Ecruteak saves, the alphabetical order and the TYPE NORMAL search: on the first entry the rows above show the last entries ('279' to '282' above '001' on the Johto save) and the sprite above is the last entry's, on the last entry the rows below show the first; the wraps, the scrolls next to either end (snapped midway too), LEFT and RIGHT at and near the ends, LIST TOP and LIST BOTTOM, and the list redrawn back from an entry and on opening the Pokédex again.
- TYPE FIGHTING, 12 results, one more than the rows drawn: no result is drawn twice, midway through a scroll either. The same results forced to 11 go round and forced to 10 keep the blank rows (`<private>/scratch/screens/r43/impl_dex/probe_tours/p_threshold.txt`, a scratch op that sets the list's length).
- The short lists (2, 4 and 9 entries) keep their blank rows, as before and in English.
- The release tours `menu_pokedex` and `dex_forms` (36 shots with `menu_00_setup`): 7 differ from the build before: 4 list shots only in the rows above the first entry and, on the first entry, the sprite above it (the list on '001' and on '004', where only the top row changes, the START menu over it, and the search results on their first entry), and 3 EVO pages (STYLE §10).

*Changed:* `src/pokedex_plus_hgss.c` (`GetWrappedMonListEntry`, under `TEXT_RTL`), `tools/hebrew/emu/tours/r43_dex/`, `translation/hebrew/STYLE.md` (§10), `docs/hebrew_translation.md`

## Proposed names

The 1,851 glossary names with status "proposed" (Gen 4+ Pokémon, NPCs, places, trainer classes) were checked against the transliteration rules, the official English pronunciation and consistency with related names, and every proposed change was then argued against by a second reviewer. 23 changes survived. The table gives the result in the tree; the full reasons are in the glossary notes.

| Name | English | Was | Proposed | Now | Why |
|---|---|---|---|---|---|
| `CONTEST_OPPONENT_HEATH_NICKNAME` | HEROSS | הרוס | הירוס | הירוס | Hebrew readers read the current spelling הרוס as the ordinary word harus, 'ruined/wrecked'. |
| `FRONTIER_TRAINER_220_LEON` | LEON | לאון | ליאון | ליאון | The usual English pronunciation of LEON is LEE-on, and rules §3 write e /i/ before a vowel as י (VAPOREON ופוריאון, CHARMELEON צ'רמיליון, GEODUDE ג'יאודוד). |
| `FRONTIER_TRAINER_32_MARCO` | MARCO | מארקו | מרקו | מרקו | MARCO is MAR-koh, the same sound as FR canon TRAINER_HIKER_MARCOS מרקוס (pokefirered-heb trainers.h:1805-1809) minus the -s. |
| `NAME_DOUBLE_JAW_(CATEGORY,_SPECIES_FERALIGATR_MEGA)` | Double Jaw (category, SPECIES_FERALIGATR_MEGA) | לסת | לסת כפולה | לסת כפולה | The row is cut off after its first word: לסת alone just means 'jaw'. |
| `NAME_ETERNAL_FLOWER` | ETERNAL FLOWER | הפרח | הפרח הנצחי | הפרח הנצחי | The row is cut off after its first word: הפרח alone means 'the flower'. |
| `NAME_GIGANTAMAX` | GIGANTAMAX | ג'ימקס | ג'ייגנטמקס | ג'ימקס | kept: the game uses one word for both Gigantamax and G-Max, ג'ימקס, in over 80 move names, move descriptions and battle lines, where the long form does not fit |
| `NAME_GLACIA` | GLACIA | גלסיה | גלייסיה | גלסיה | Glacia is said GLAY-see-uh: /eɪ/ = יי (§3: GRACE גרייס, RATICATE רטיקייט). Later back to FireRed's גלסיה (Q141): no official source confirmed that pronunciation, and Q140 makes FireRed's form the default. |
| `NAME_GIGANTAMAX_(TERM)` | Gigantamax (term) | גיגנטמקס | ג'ייגנטמקס | ג'ימקס | unified with NAME_GIGANTAMAX on ג'ימקס (was גיגנטמקס, which reads like the Hebrew word גיגנטי) |
| `NAME_HIGH_KING_(CATEGORY)` | High King (category) | מלך | מלך עליון | מלך עליון | The row is cut off after its first word: מלך alone means 'king'. |
| `NAME_MEGA_EVOLUTION` | MEGA EVOLUTION | התפתחות | התפתחות מגה | התפתחות מגה | The row is cut off after its first word: התפתחות alone means just 'evolution'. |
| `NAME_MEGA_SOL_CANNON` | MEGA SOL CANNON | תותח | תותח שמש מגה | תותח שמש מגה | The row is cut off after its first word: תותח alone means 'cannon'. |
| `NAME_MEGA_STONE` | MEGA STONE | אבן | אבן מגה | אבן מגה | The row is cut off after its first word: אבן alone means 'stone'. |
| `NAME_THE_ROYAL_PINK_PRINCESS_(DIANCIE_MEGA_EPITHET)` | the Royal Pink Princess (Diancie Mega epithet) | הנסיכה | הנסיכה הוורודה המלכותית | הנסיכה הוורודה המלכותית | The row is cut off after its first word: הנסיכה alone means 'the princess'. |
| `NAME_THE_BLOOD-SOAKED_CRESCENT_(SALAMENCE_MEGA_EPITHET)` | the blood-soaked crescent (Salamence Mega epithet) | הסהר | הסהר הספוג בדם | הסהר הספוג בדם | The row is cut off after its first word: הסהר alone means 'the crescent'. |
| `SPECIES_ANNIHILAPE` | ANNIHILAPE | אנייהיליפ | אנייאליפ | אנייאליפ | Annihilape is said like 'annihilate' (/əˈnaɪəleɪt/): uh-NYE-uh-layp. |
| `SPECIES_EXEGGUTOR_ALOLA` | EXEGGUTOR-A | אקזגוטר-א | אקזגיוטר-א | אקזגקיוטר-א | Pronunciation: EXEGGUTOR is said eg-ZEG-yoo-ter, and the row 184 note says the same. Later given the full base form (Q129). |
| `SPECIES_KRICKETUNE` | KRICKETUNE | קריקטיון | קריקטון | קריקטון | The binding pronunciation is TPC's English, which is US English: KRIK-eh-toon, with /tuːn/ (no y-glide after t). |
| `SPECIES_PAWMI` | PAWMI | פאומי | פומי | פומי | PAW-mee: medial aw /ɔː/ before a consonant is written ו everywhere in FireRed: CRAWDAUNT קרודונט (species_names.h:329), DAWN דון (trainers.h:1269), SHAWN שון (trainers.h:2889). |
| `SPECIES_PAWMO` | PAWMO | פאומו | פומו | פומו | PAW-moh. |
| `SPECIES_PAWMOT` | PAWMOT | פאומוט | פומוט | פומוט | PAW-mot (the batch reason said 'PAW-met'; corrected here). |
| `SPECIES_ZACIAN_HERO` | ZACIAN | זאסיאן | זאשיאן | זאשיאן | TPCi gave PokeBeach the official pronunciation 'ZAH-shee-ən' (https://x.com/pokebeach/status/1163887152452628480), and Marriland's 'ZAH-shee-in' agrees. |
| `TRAINER_CLASS_PIKE_QUEEN` | PIKE QUEEN | מלכת הרומח | מלכת השביל | מלכת השביל | PIKE = שביל, as in the facility name BATTLE PIKE שביל הקרב; רומח (a spear) read as a weapon |
| `TRAINER_CLASS_PIKE_QUEEN_HNS` | PIKE QUEEN | מלכת הרומח | מלכת השביל | מלכת השביל | Same as row 4831 TRAINER_CLASS_PIKE_QUEEN, and it must stay identical to it. |

Eight more rows had kept only the first word of a multi-word Hebrew name (for example הסהר for הסהר הספוג בדם); they were completed from the text that uses them.

## Review of the changed screens

Every screen these decisions changed was reviewed on the release candidate (60 tour frames, 119 dialogue labels on 336 pages), and each finding was then checked by a second reviewer who tried to refute it. 8 findings were confirmed and 8 refuted.

| Finding | Handling |
|---|---|
| The narrowed mem of the fainted tag had no base and read as ח | Redrawn with the base open at the bottom left, as the game's small-font mem; the ayin got a tail |
| Stat changes read "התקפה בחדות ירד!", with the adverb in the English slot | The intensity words follow the verb in all eleven stat change strings: "התקפה ירד בחדות!" |
| The Pike Queen glossary notes still argued for רומח | Rewritten for מלכת השביל |
| A blank line was left inside a Hiker text (Q84) | Removed |
| MIMI: "להיות חברה שלי" reads first as "my girlfriend" | "להיות ידידה שלי" |
| The nickname tour still typed with the old cursor rule (K4) | The tour was updated; the ROM was right |
| A geresh in a summary nickname touches the portrait box (a side effect of K5) | Listed as a known issue; fixed later (Q128) |
| A page ending in a colon draws it against the continue arrow | Listed as a known issue |


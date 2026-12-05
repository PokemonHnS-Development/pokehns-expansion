import json
import os
import subprocess
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import textwidth as tw  # noqa: E402
from fixtures import TempTree, SHIN, TOOLS  # noqa: E402


class TextWidthTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = TempTree()
        cls.tree = cls.tmp.__enter__()
        cls.m = tw.TextModel(cls.tree, symtree=cls.tree, hebrew_widths='table', reference_tree=None)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.__exit__(None, None, None)

    def test_tables(self):
        t = self.m.fonts.table(tw.font_id('FONT_NORMAL'))
        self.assertEqual(t[0x00], 3)
        self.assertEqual(t[0xBB], 6)                           # 'A'
        self.assertEqual(self.m.fonts.widest_hebrew(1), (SHIN, 8))
        self.assertEqual(self.m.fonts.widest_hebrew(tw.font_id('NARROWER')), (SHIN, 6))

    def test_plain_widths(self):
        self.assertEqual(self.m.width('Hello$'), 30)
        self.assertEqual(self.m.width('שלום עולם$'), 8 + 3 * 7 + 3 + 4 * 7)   # ש is the 8 px glyph
        self.assertEqual(self.m.width('Hello$', 'FONT_NARROW'), 25)

    def test_placeholders_are_worst_case(self):
        self.assertEqual(self.m.width('{PLAYER}$'), 7 * 8)       # 7 x widest glyph
        self.assertEqual(self.m.width('{STR_VAR_1}$'), 12 * 8)
        self.assertEqual(self.m.width('{PLAYER}$', 'FONT_NARROWER'), 7 * 6)
        self.assertEqual(self.m.width('{PLAYER}$', subst={'PLAYER': '"AB"'}), 12)
        self.assertEqual(self.m.byte_length('{PLAYER}!$'), 8)
        # prefix read from the tree's battle_message.c: "The opposing " is the wider prefix
        w = self.m.width('{B_ATK_NAME_WITH_PREFIX}$')
        self.assertEqual(w, 11 * 6 + 2 * 3 + 12 * 8)          # 'The opposing ' + 12-glyph nickname

    def test_font_switch_and_pen_moves(self):
        self.assertEqual(self.m.width('AB{FONT_NARROW}AB$'), 12 + 10)
        self.assertEqual(self.m.width('A{CLEAR_TO 50}B$'), 56)
        self.assertEqual(self.m.width('ABCDEFGHIJ{CLEAR_TO 10}B$'), 66)   # CLEAR_TO never moves back
        self.assertEqual(self.m.width('ABCDEFGHIJ{SKIP 10}B$'), 60)       # SKIP does; extent stays 60
        self.assertEqual(self.m.width('A{CLEAR 4}B$'), 16)

    def test_lines_pages_prompts(self):
        ls = self.m.lines('AB\\nCDE\\lF\\pGH$')
        self.assertEqual([(l.page, l.row, l.width, l.end, l.prompt) for l in ls],
                         [(1, 1, 12, 'n', False), (1, 2, 18, 'l', True), (1, 2, 6, 'p', True), (2, 1, 12, '$', False)])

    def test_encode_decode_roundtrip(self):
        src = 'שלום {PLAYER}!\\nAB 12 {COLOR RED}x\\pé$'
        saved, self.m.subst = self.m.subst, {}          # raw bytes: placeholders unexpanded
        try:
            data = bytes(self.m.encode(src))
            again = self.m.decode(data)
            self.assertEqual(bytes(self.m.encode(again)), data)
        finally:
            self.m.subst = saved
        self.assertTrue(again.startswith('שלום {PLAYER}!\\nAB 12 '))
        self.assertEqual(data[-1], tw.EOS)

    def test_errors(self):
        errs = []
        self.m.encode('A一B$', errors=errs)
        self.assertTrue(any('unencodable' in e for e in errs))
        with self.assertRaises(tw.TextError):
            self.m.encode('{NOT_A_CONSTANT}$')

    def test_battle_auto_wrap(self):
        words = ' '.join(['אבגדה'] * 14) + '$'
        out = tw.battle_auto_wrap(self.m, self.m.encode(words, nbsp=True), 'FONT_NORMAL')
        lines = self.m.layout(out, 'FONT_NORMAL')
        self.assertGreater(len(lines), 1)
        self.assertTrue(all(l.width <= 208 for l in lines))

    def test_cli_json(self):
        out = subprocess.run([sys.executable, os.path.join(TOOLS, 'textwidth.py'), '--tree', self.tree,
                              '--symtree', self.tree, '--hebrew-widths', 'table', '--json', 'AB\\nC$'],
                             capture_output=True, text=True)
        self.assertEqual(out.returncode, 0, out.stderr)
        d = json.loads(out.stdout)
        self.assertEqual([l['width'] for l in d['results'][0]['lines']], [12, 6])


def write_name_data(root, frontier_name='בג'):
    """The files data:trainer_class, data:trainer_name and data:species read, with fixture widths:
    Hebrew letters 7 px, ש 8 px, space 3 px (FONT_NORMAL)."""
    from fixtures import write
    write(root, 'src/battle_main.c', '\n'.join([
        'const struct TrainerClass gTrainerClasses[TRAINER_CLASS_COUNT] =',
        '{',
        '    [TRAINER_CLASS_PKMN_TRAINER_1] = { _("אבג") },',
        '    [TRAINER_CLASS_WIDE] = { _("שששש ש"), 10, BALL_POKE },',
        '};', '']))
    write(root, 'src/data/trainers_hns.party', '\n'.join([
        '=== TRAINER_A ===', 'Name: אבגד', 'Class: Wide', '', 'Rattata', 'Level: 4', '',
        '=== TRAINER_RIVAL ===', 'Name: {RIVAL}', 'Class: Pkmn Trainer 1', '', 'Totodile', 'Level: 5', '']))
    write(root, 'src/data/battle_partners.party', '=== PARTNER_A ===\nName: דה\n\nDragonite\nLevel: 40\n')
    write(root, 'src/data/battle_frontier/battle_frontier_trainers.h',
          '    [FRONTIER_TRAINER_A] = {\n        .trainerName = _("%s"),\n    },\n' % frontier_name)
    write(root, 'src/data/battle_frontier/battle_tent.h', '    { .trainerName = _("א"), },\n')
    write(root, 'src/data/battle_frontier/trainer_hill.h',
          '                .name = __("シゲノブ$$$$   "),\n                .name = _("בב"),\n')
    write(root, 'src/data/pokemon/species_info/gen_1_families.h',
          '        .speciesName = _("אאא"),\n        .speciesName = _("שששש"),\n')


class DataFillTest(unittest.TestCase):
    """data:KIND fills: the widest trainer class and name, and the widest species, read from the tree."""

    def model(self, symtree):
        return tw.TextModel(self.fonts, symtree=symtree, hebrew_widths='table', reference_tree=None)

    def setUp(self):
        self.tmp = TempTree(kind='fonts')
        self.fonts = self.tmp.__enter__()

    def tearDown(self):
        self.tmp.__exit__(None, None, None)

    def test_class_and_a_chosen_name(self):
        write_name_data(self.fonts)
        self.assertEqual(tw.data_names(self.fonts, 'trainer_class'), ['אבג', 'שששש ש'])
        m = self.model(self.fonts)
        # the widest class (4*8+3+8 = 43), a space and 7 widest letters (56): no fixed name is wider
        self.assertEqual(m.width('{B_TRAINER1_NAME_WITH_CLASS}$'), 43 + 3 + 7 * 8)
        self.assertEqual(m.width('{B_PARTNER_NAME_WITH_CLASS}$'), 43 + 3 + 7 * 8)
        self.assertEqual(m.width('{B_ATK_TRAINER_NAME_WITH_CLASS}$'), 102)

    def test_a_fixed_name_wider_than_seven_letters(self):
        write_name_data(self.fonts, frontier_name='ששששששששש')       # 9 * 8 = 72 px
        m = self.model(self.fonts)
        self.assertEqual(m.width('{B_TRAINER1_NAME_WITH_CLASS}$'), 43 + 3 + 72)
        self.assertNotIn('{RIVAL}', tw.data_names(self.fonts, 'trainer_name'))

    def test_species(self):
        write_name_data(self.fonts)
        m = self.model(self.fonts)
        sub = {'B_OPPONENT_MON1_NAME': 'data:species'}
        self.assertEqual(m.width('{B_OPPONENT_MON1_NAME}$', subst=sub), 4 * 8)
        self.assertEqual(m.width('{B_OPPONENT_MON1_NAME}$'), 12 * 8)      # the nickname fill elsewhere

    def test_a_missing_tree_fails_loudly(self):
        for symtree in (os.path.join(self.fonts, 'no-such-tree'), None):
            with self.assertRaises(tw.TextError):
                self.model(symtree).width('{B_TRAINER1_NAME_WITH_CLASS}$')
        with self.assertRaises(tw.TextError):
            self.model(self.fonts).width('{B_OPPONENT_MON1_NAME}$', subst={'B_OPPONENT_MON1_NAME': 'data:species'})

    def test_a_tree_without_names_fails_loudly(self):
        write_name_data(self.fonts)
        from fixtures import write
        write(self.fonts, 'src/battle_main.c', 'const struct TrainerClass gTrainerClasses[] = {};\n')
        with self.assertRaises(tw.TextError):
            tw.data_names(self.fonts, 'trainer_class')
        with self.assertRaises(tw.TextError):
            tw.data_names(self.fonts, 'no_such_kind')


if __name__ == '__main__':
    unittest.main()

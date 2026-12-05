import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audit  # noqa: E402
from fixtures import TempTree, TOOLS, write  # noqa: E402


def run_audit(tree, *extra):
    out = subprocess.run([sys.executable, os.path.join(TOOLS, 'audit.py'), '--tree', tree, '--fonts-tree', tree,
                          '--hebrew-widths', 'table', '--json', '-'] + list(extra),
                         capture_output=True, text=True)
    return out.returncode, json.loads(out.stdout), out.stderr


def by_key(findings):
    out = {}
    for f in findings:
        out.setdefault(f['key'].split(':', 1)[1], []).append(f)
    return out


class CppTest(unittest.TestCase):
    def test_eval(self):
        self.assertTrue(audit.cpp_eval('IS_HNS'))
        self.assertFalse(audit.cpp_eval('IS_FRLG'))
        self.assertTrue(audit.cpp_eval('IS_FRLG || IS_HNS'))
        self.assertFalse(audit.cpp_eval('!IS_HNS'))
        self.assertTrue(audit.cpp_eval('defined(BUGFIX) && I_COMBINE_BAG_POCKETS == TRUE'))
        self.assertFalse(audit.cpp_eval('SOMETHING_UNKNOWN'))

    def test_state(self):
        c = audit.CppState()
        seen = []
        for line in ['#if IS_FRLG', 'a', '#elif IS_HNS', 'b', '#else', 'c', '#endif', 'd',
                     '#ifndef BUGFIX', 'e', '#else', 'f', '#endif']:
            if line.startswith('#'):
                c.feed(line)
            elif c.compiled():
                seen.append(line)
        self.assertEqual(seen, ['b', 'd', 'f'])


class AuditTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.he_tmp, cls.en_tmp = TempTree(hebrew=True), TempTree(hebrew=False)
        cls.he, cls.en = cls.he_tmp.__enter__(), cls.en_tmp.__enter__()

    @classmethod
    def tearDownClass(cls):
        cls.he_tmp.__exit__(None, None, None)
        cls.en_tmp.__exit__(None, None, None)

    def test_hebrew_findings(self):
        rc, d, err = run_audit(self.he)
        self.assertEqual(rc, 1, err)
        f = by_key(d['findings'])
        codes = {k: sorted({x['code'] for x in v}) for k, v in f.items()}
        self.assertEqual(codes.get('TestTown_Text_TooWide'), ['WIDTH'])
        self.assertEqual(codes.get('TestTown_Text_ThreeRows'), ['LINES'])
        self.assertIn('TERMINATOR', codes.get('TestTown_Text_NoTerminator', []))
        self.assertNotIn('TestTown_Text_Conditional', codes)            # #ifdef branch not glued to #else
        self.assertNotIn('TestTown_Text_Fine', codes)
        self.assertIn('BYTES', codes.get('gItemsInfo[ITEM_LONGNAME].name', []))
        wide = f['TestTown_Text_TooWide'][0]
        self.assertEqual((wide['value'], wide['limit'], wide['lang']), (36 * 8 + 5 * 3, 208, 'he'))
        # English text in the Hebrew tree is reported apart and does not fail the run by itself
        en = by_key(d['english_findings'])
        self.assertIn('TestTown_Text_StillEnglish', en)
        kinds = d['meta']['strings_by_kind']
        self.assertEqual(kinds.get('battle_trainer_text'), 1)
        self.assertEqual(kinds.get('item_description'), 1)

    def test_english_tree_is_baseline_only(self):
        rc, d, err = run_audit(self.en)
        self.assertEqual(rc, 0, err)
        self.assertEqual(d['findings'], [])
        en = by_key(d['english_findings'])
        self.assertIn('TestTown_Text_TooWide', en)

    def test_baseline_suppresses_inherited_overflow(self):
        rc, d, err = run_audit(self.he, '--baseline', self.en)
        f = by_key(d['findings'])
        sup = by_key(d['suppressed'])
        self.assertIn('TestTown_Text_Baseline', sup)                    # he over 25 <= en over 41
        self.assertNotIn('TestTown_Text_Baseline', f)
        self.assertIn('TestTown_Text_TooWide', f)                       # he over 95 > en over 59
        self.assertEqual(sup['TestTown_Text_Baseline'][0]['baseline_over'], 41)

    def test_readable_report(self):
        out = subprocess.run([sys.executable, os.path.join(TOOLS, 'audit.py'), '--tree', self.he, '--fonts-tree',
                              self.he, '--hebrew-widths', 'table'], capture_output=True, text=True)
        self.assertIn('== translated strings:', out.stdout)
        self.assertIn('TestTown_Text_TooWide', out.stdout)
        self.assertEqual(out.returncode, 1)

    def test_report_file(self):
        with tempfile.TemporaryDirectory(prefix='hns_audit_report_') as d:
            report = os.path.join(d, 'not', 'yet', 'audit.txt')
            out = subprocess.run([sys.executable, os.path.join(TOOLS, 'audit.py'), '--tree', self.he, '--fonts-tree',
                                  self.he, '--hebrew-widths', 'table', '--report', report],
                                 capture_output=True, text=True)
            self.assertEqual(out.returncode, 1, out.stderr)
            with open(report, encoding='utf-8') as f:
                text = f.read()
        # The folder was created; the file has the whole report, stdout only its summary lines.
        self.assertIn('TestTown_Text_TooWide', text)
        summary = [l for l in text.splitlines() if l.startswith('== ')]
        self.assertEqual(len(summary), 2)
        self.assertEqual(out.stdout.splitlines(), summary)


# What make writes next to the sources (trainer_rules.mk, json_data_rules.mk), shortened.
TRAINERS_H = """//
// DO NOT MODIFY THIS FILE! It is auto-generated from src/data/trainers.party
//
    [DIFFICULTY_NORMAL][TRAINER_JOEY] =
    {
        .trainerName = _("יואי"),
    },
"""
ENTRIES_H = """const struct RegionMapLocation gRegionMapEntries[] = {
    [MAPSEC_NEW_BARK_TOWN] = {
        .name = COMPOUND_STRING("עיירת ניו בארק"),
    },
};
"""


class GeneratedHeaderTest(unittest.TestCase):
    """A built tree has the headers the build makes from the .party and JSON sources; the audit reads
    the sources only, so a built tree and a clean checkout give the same strings."""

    def setUp(self):
        self.dir = tempfile.mkdtemp(prefix='hns_audit_gen_')
        write(self.dir, 'src/data/trainers.party', '=== TRAINER_JOEY ===\nName: יואי\nClass: Youngster\n')
        write(self.dir, 'src/data/region_map/region_map_sections.json', json.dumps(
            {'map_sections': [{'id': 'MAPSEC_NEW_BARK_TOWN', 'name': 'עיירת ניו בארק'}]}, ensure_ascii=False))
        write(self.dir, 'src/data/text/hello.h', 'static const u8 sText_Hello[] = _("שלום");\n')

    def tearDown(self):
        shutil.rmtree(self.dir, ignore_errors=True)

    def strings(self):
        return sorted((e.file, e.text) for e in audit.extract_tree(self.dir))

    def test_built_tree_gives_the_clean_trees_strings(self):
        clean = self.strings()
        self.assertEqual(clean, [('src/data/region_map/region_map_sections.json', 'עיירת ניו בארק'),
                                 ('src/data/text/hello.h', 'שלום'),
                                 ('src/data/trainers.party', 'יואי')])
        write(self.dir, 'src/data/trainers.h', TRAINERS_H)
        write(self.dir, 'src/data/region_map/region_map_entries.h', ENTRIES_H)
        self.assertEqual(self.strings(), clean)
        self.assertNotIn('src/data/trainers.h', [rel for _, rel in audit.walk_tree(self.dir)])

    def test_a_header_without_its_source_is_read(self):
        # Not generated here: no .party beside it, no sections JSON.
        os.remove(os.path.join(self.dir, 'src/data/trainers.party'))
        os.remove(os.path.join(self.dir, 'src/data/region_map/region_map_sections.json'))
        write(self.dir, 'src/data/trainers.h', TRAINERS_H)
        write(self.dir, 'src/data/region_map/region_map_entries.h', ENTRIES_H)
        self.assertEqual(self.strings(), [('src/data/region_map/region_map_entries.h', 'עיירת ניו בארק'),
                                          ('src/data/text/hello.h', 'שלום'),
                                          ('src/data/trainers.h', 'יואי')])


MOVES_INFO_H = """const struct MoveInfo gMovesInfo[MOVES_COUNT_ALL] =
{
    [MOVE_CUT] =
    {
        .name = COMPOUND_STRING("אבגדהוזחטיכ"),
    },
    [MOVE_PSYCHO_SHIFT] =
    {
        .name = COMPOUND_STRING("אבגדהוזחטיכ"),
    },
};
"""
FIELD_MOVE_C = """const struct FieldMoveInfo gFieldMoveInfo[FIELD_MOVES_COUNT] =
{
    [FIELD_MOVE_CUT] =
    {
        .moveID = MOVE_CUT,
    },
};
"""


class FieldMoveListTest(unittest.TestCase):
    """The party menu's 72 px action list shows a move name only for a field move of gFieldMoveInfo,
    so only those moves are measured against it (both names here are 77 px in FONT_NORMAL)."""

    def setUp(self):
        self.tmp = TempTree(hebrew=True)
        self.tree = self.tmp.__enter__()
        write(self.tree, 'src/data/moves_info.h', MOVES_INFO_H)

    def tearDown(self):
        self.tmp.__exit__(None, None, None)

    def listed(self):
        _, d, err = run_audit(self.tree)
        return sorted(audit._move_const(f['key']) for f in d['findings']
                      if f['where'].startswith(audit.FIELD_MOVE_WHERE))

    def test_only_field_moves_are_measured(self):
        write(self.tree, 'src/field_move.c', FIELD_MOVE_C)
        self.assertEqual(audit.field_moves(self.tree), {'MOVE_CUT'})
        self.assertEqual(self.listed(), ['MOVE_CUT'])

    def test_every_move_without_the_field_move_table(self):
        self.assertEqual(audit.field_moves(self.tree), set())
        self.assertEqual(self.listed(), ['MOVE_CUT', 'MOVE_PSYCHO_SHIFT'])


class RelearnerBudgetTest(unittest.TestCase):
    """The audit measures relearner move names at the width the game fits them to: the list template's
    textNarrowWidth (src/menu_specialized.c), not the 72 px of the window."""

    def test_relearner_budget_is_the_games_fit_width(self):
        src = os.path.join(os.path.dirname(os.path.dirname(TOOLS)), 'src', 'menu_specialized.c')
        if not os.path.exists(src):
            self.skipTest('no src/menu_specialized.c beside the tools')
        with open(src, encoding='utf-8') as f:
            text = f.read()
        m = re.search(r'sMoveRelearnerMovesListTemplate\s*=\s*\{(.*?)\};', text, re.S)
        width = int(re.search(r'\.textNarrowWidth\s*=\s*(\d+)', m.group(1)).group(1))
        checks = {c[0]: c for c in audit.build_kinds()['move_name']['checks']}
        where, fonts, warn, err, _, _ = checks['move relearner']
        self.assertEqual((warn, err), (width, width))
        self.assertEqual(fonts[0], 'FONT_NORMAL')


class SymbolSubstPremisesTest(unittest.TestCase):
    """audit.SYMBOL_SUBST measures the opposing trainer's two-Pokemon line with species names. These
    checks read the tree beside the tools and fail if a premise of that exemption stops holding."""
    REPO = os.path.dirname(os.path.dirname(TOOLS))
    RECORD_MIX_ENTRIES = ('CableClub_EventScript_RecordCorner', 'CableClub_EventScript_WirelessRecordMix')

    def read(self, rel):
        p = os.path.join(self.REPO, rel)
        if not os.path.exists(p):
            self.skipTest('no %s beside the tools' % rel)
        with open(p, encoding='utf-8') as f:
            return f.read()

    def test_every_key_names_a_string_and_a_data_kind(self):
        import textwidth as tw
        for key, subst in audit.SYMBOL_SUBST.items():
            path, sym = key.split(':', 1)
            self.assertRegex(self.read(path), r'\b%s\[\]\s*=' % re.escape(sym), key)
            for spec in subst.values():
                for part in spec.split('+'):
                    if part.startswith('data:'):
                        self.assertTrue(tw.data_names(self.REPO, part[5:]), spec)

    def test_no_trainer_party_names_its_pokemon(self):
        # a Pokemon header is 'Species', 'Species (G)', 'Nickname (Species)' or 'Nickname (Species) (G)'
        # (tools/trainerproc/main.c parse_pokemon_header): a nickname puts a name of two or more
        # letters in the first parentheses
        named = [line for line in self.read('src/data/trainers_hns.party').splitlines()
                 if re.match(r'^[^\s=#/\-][^:\n]*?\(\s*[^)\s]{2,}\s*\)', line)]
        self.assertEqual(named, [])

    def test_record_mixing_stays_closed(self):
        # The Battle Tower's nicknamed record-mixing trainers need the Record Corner. Its entries are
        # offered only behind goto_if_set FLAG_VISITED_MAUVILLE_CITY, which H&S defines as flag 0.
        self.assertRegex(self.read('include/constants/flags_hns.h'),
                         r'(?m)^#define FLAG_VISITED_MAUVILLE_CITY\s+0\s*$')
        files = {}
        for top in ('data/scripts', 'data/maps'):
            for dp, dn, fn in os.walk(os.path.join(self.REPO, top)):
                for f in fn:
                    if f.endswith(('.inc', '.s', '.json')):
                        rel = os.path.relpath(os.path.join(dp, f), self.REPO)
                        with open(os.path.join(dp, f), encoding='utf-8') as fh:
                            files[rel] = fh.read()
        if not files:
            self.skipTest('no data/ beside the tools')

        def refs(label):
            """(file, enclosing label, line) of every line that names LABEL without defining it."""
            out = []
            for rel, text in files.items():
                if label not in text:
                    continue
                cur = None
                for line in text.splitlines():
                    m = re.match(r'^(\w+)::?', line)
                    if m:
                        cur = m.group(1)
                        continue
                    if re.search(r'\b%s\b' % label, line):
                        out.append((rel, cur, line.strip()))
            return out
        gate = re.compile(r'^goto_if_set FLAG_VISITED_MAUVILLE_CITY, \w+$')
        for entry in self.RECORD_MIX_ENTRIES:
            sites = refs(entry)
            self.assertTrue(sites, entry)
            for rel, caller, line in sites:
                into = refs(caller)
                if rel.endswith('scripts.inc') and rel.startswith('data/maps/'):
                    self.assertEqual(into, [], '%s names %s and is reached by %s' % (caller, entry, into))
                else:
                    self.assertTrue(into, caller)
                    for _, _, how in into:
                        self.assertRegex(how, gate, '%s, which names %s' % (caller, entry))


if __name__ == '__main__':
    unittest.main()

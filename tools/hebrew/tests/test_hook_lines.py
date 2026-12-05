import glob
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import paths  # noqa: E402


def hook_line_errors(text):
    """(directive's line, its number, the right number) for each `#line` that follows an
    `#if RTL_STRING_REPORT` block and does not number the next line as the file without the
    hooks would. The hook lines are the block and its `#line`, counted from the top of the file."""
    lines = text.split('\n')
    hook, errors, i = 0, [], 0
    while i < len(lines):
        if lines[i].strip() != '#if RTL_STRING_REPORT':
            i += 1
            continue
        depth, j = 0, i
        while True:
            s = lines[j].strip()
            if s.startswith('#if'):
                depth += 1
            elif s.startswith('#endif'):
                depth -= 1
                if depth == 0:
                    break
            j += 1
        k = j + 1
        if k < len(lines) and lines[k].startswith('#line '):
            hook += k - i + 1
            got, right = int(lines[k].split()[1]), k + 2 - hook
            if got != right:
                errors.append((k + 1, got, right))
            i = k + 1
        else:
            hook += j - i + 1
            i = j + 1
    return errors


class HookLinesTest(unittest.TestCase):
    def test_reads_a_right_and_a_wrong_directive(self):
        text = ('a\n#if RTL_STRING_REPORT\n    f();\n#endif\n#line 2\nb\n'
                '#if RTL_STRING_REPORT\n#if X\n    g();\n#endif\n#endif\n#line 9\nc\n')
        self.assertEqual(hook_line_errors(text), [(12, 9, 3)])

    def test_a_block_without_a_directive_still_counts(self):
        text = '#if RTL_STRING_REPORT\nf();\n#endif\nx\n#if RTL_STRING_REPORT\ng();\n#endif\n#line 2\ny\n'
        self.assertEqual(hook_line_errors(text), [])

    @unittest.skipUnless(os.path.isdir(os.path.join(paths.REPO, 'src')), 'no source tree')
    def test_every_hook_directive_in_the_tree(self):
        found = {}
        for path in sorted(glob.glob(os.path.join(paths.REPO, 'src', '**', '*.c'), recursive=True)):
            with open(path, encoding='utf-8', errors='replace') as f:
                errors = hook_line_errors(f.read())
            if errors:
                found[os.path.relpath(path, paths.REPO)] = errors
        self.assertEqual(found, {}, '(line, #line value, right value)')


if __name__ == '__main__':
    unittest.main()

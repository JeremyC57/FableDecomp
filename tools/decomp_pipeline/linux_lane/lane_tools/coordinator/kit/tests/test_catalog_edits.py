#!/usr/bin/env python3
"""catalog_edits.py: change, add and remove a field; retire a library record; every wrong line stops with nothing written."""
import os, sys, tempfile, unittest
sys.dont_write_bytecode = True; sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import catalog_edits as C   # noqa: E402
CAT = "@(\n    [pscustomobject]@{\n        Address = '00cb0c10'\n        Module = '_global'\n        Source = 'a.cpp'\n        Grade = 'toolchain_library'\n    }\n" \
      "    [pscustomobject]@{\n        Address = '00401000'\n        Source = 'b.cpp'\n        CompilerFlags = '/O2'\n        PassPattern = 'x'\n    }\n)\n"
LIB = 'address\tlength\tlib\tmember\tsymbol\n00cb0c10\t6\tw.lib\tW.dll\t_t@20\n00f3fe0a\t6\tw.lib\tW.dll\t_t@20\n'
class T(unittest.TestCase):
    def run_kit(self, cat='', ret=''):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(d + '/rebuild/oracles'); os.mkdir(d + '/k'); W = lambda n, t: open(d + n, 'w', encoding='utf-8', newline='').write(t)
            W('/rebuild/build_candidates.ps1', '\ufeff' + CAT); W('/rebuild/oracles/library_signatures.tsv', LIB)
            if cat: W('/k/CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n' + cat)
            if ret: W('/k/LIBSIG_RETIRE.tsv', 'address\tsymbol\treason\n' + ret)
            R = lambda n: open(d + n, encoding='utf-8', newline='').read()
            try: C.main(d + '/k', d); err = None
            except AssertionError as x: err = str(x)
            return err, R('/rebuild/build_candidates.ps1')[1:], R('/rebuild/oracles/library_signatures.tsv')
    def test_no_files(self): self.assertEqual(self.run_kit(), (None, CAT, LIB))
    def test_change(self): self.assertEqual(self.run_kit('00401000\tCompilerFlags\t/O2\t/O1\n'), (None, CAT.replace('/O2', '/O1'), LIB))
    def test_add(self):
        self.assertEqual(self.run_kit('00401000\tCompiler\t-\trtm\n')[1], CAT.replace("        PassPattern", "        Compiler = 'rtm'\n        PassPattern"))
    def test_remove_grade_and_record(self):
        r = self.run_kit('00cb0c10\tGrade\ttoolchain_library\t-\n', '00CB0C10\t_t@20\ta compiled function\n')
        self.assertEqual(r, (None, CAT.replace("        Grade = 'toolchain_library'\n", ''), LIB.replace('00cb0c10\t6\tw.lib\tW.dll\t_t@20\n', '')))
    def test_library_row_to_compiled(self):   # no PassPattern in the block: Source, TestSource, PassPattern in the order of the lines
        r = self.run_kit('00cb0c10\tSource\ta.cpp\tc.cpp\n00cb0c10\tGrade\ttoolchain_library\t-\n00cb0c10\tTestSource\t-\tt.cpp\n00cb0c10\tPassPattern\t-\tp PASS\n')
        self.assertEqual(r, (None, CAT.replace("Source = 'a.cpp'\n        Grade = 'toolchain_library'\n", "Source = 'c.cpp'\n        TestSource = 't.cpp'\n        PassPattern = 'p PASS'\n"), LIB))
    def test_crlf(self):   # the real catalog has CRLF line ends
        t = CAT.replace('\n', '\r\n'); r = dict(address='00cb0c10', field='Grade', old='toolchain_library', new='-')
        self.assertEqual(C.edit(t, [r]), CAT.replace("        Grade = 'toolchain_library'\n", '').replace('\n', '\r\n'))
        r = dict(address='00401000', field='Compiler', old='-', new='rtm'); self.assertEqual(C.edit(t, [r]), C.edit(CAT, [r]).replace('\n', '\r\n'))
    def stops(self, *a):
        e, c, l = self.run_kit(*a); self.assertTrue(e); self.assertEqual((c, l), (CAT, LIB))
    def test_stop_wrong_old(self): self.stops('00401000\tCompilerFlags\t/O1\t/O2\n')
    def test_stop_remove_other_field(self): self.stops('00401000\tCompilerFlags\t/O2\t-\n')
    def test_stop_record_of_a_library_row(self): self.stops('', '00cb0c10\t_t@20\twhy\n')
    def test_stop_unknown_record(self): self.stops('00cb0c10\tGrade\ttoolchain_library\t-\n', '00cb0c10\t_other@4\twhy\n')
    def test_stop_no_reason(self): self.stops('00cb0c10\tGrade\ttoolchain_library\t-\n', '00cb0c10\t_t@20\t\n')
if __name__ == '__main__': unittest.main()

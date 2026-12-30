import csv,io,subprocess,sys,unittest
from pathlib import Path
BINARY=Path(sys.argv.pop(1)).resolve()
def run(*args,input=None): return subprocess.run([str(BINARY),*args],input=input,text=True,capture_output=True,timeout=5)
BASE=['--initial','1000','--monthly','100','--rate','0','--years','2']
class CliTests(unittest.TestCase):
    def test_zero_rate_csv_preserves_initial_and_deposits(self):
        result=run(*BASE,'--csv'); self.assertEqual(result.returncode,0,result.stderr)
        rows=list(csv.DictReader(io.StringIO(result.stdout))); self.assertEqual(len(rows),4)
        self.assertEqual(rows[-1]['year_end_balance'],'3400.00'); self.assertEqual(rows[1]['year_end_balance'],'1000.00')
    def test_fractional_rate_and_report_labels(self):
        args=BASE.copy();args[5]='6.5';result=run(*args)
        self.assertEqual(result.returncode,0);self.assertIn('Interest this year',result.stdout)
    def test_invalid_numbers_and_years(self):
        for index,value in [(1,'nan'),(1,'-2'),(3,'oops'),(5,'inf'),(7,'1.5'),(7,'0'),(1,'3junk')]:
            args=BASE.copy();args[index]=value
            with self.subTest(value=value): self.assertEqual(run(*args).returncode,2)
    def test_incomplete_and_duplicate_flags(self):
        self.assertEqual(run('--initial','100').returncode,2); self.assertEqual(run(*BASE,'--rate','5').returncode,2)
    def test_overflow_does_not_emit_partial_table(self):
        result=run('--initial','1000000000000','--monthly','0','--rate','1000','--years','1000','--csv')
        self.assertEqual(result.returncode,2);self.assertEqual(result.stdout,'')
    def test_interactive_and_eof(self):
        self.assertEqual(run(input='').returncode,0)
        result=run(input='1000\n100\n0\n2\nn\n'); self.assertEqual(result.returncode,0);self.assertIn('$3400.00',result.stdout)
if __name__=='__main__': unittest.main()

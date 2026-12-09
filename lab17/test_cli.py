"""Запуск: python test_cli.py путь_к_lab17.exe временная_папка."""
from pathlib import Path
import subprocess
import sys
import tempfile

exe = str(Path(sys.argv[1]).resolve())
def run(data):
    p = subprocess.run([exe], input=data, text=True, encoding='utf-8',
                       capture_output=True, timeout=10)
    return p.returncode, p.stdout+p.stderr

with tempfile.TemporaryDirectory(dir=sys.argv[2]) as folder:
    file = str(Path(folder)/'characters.txt')
    add = ('1\n1\nAragorn\n10\n150\n40\n'
           '1\n2\nGandalf\n20\n80\n70\n'
           '1\n3\nLegolas\n15\n100\n50\n')
    data = (add+'2\n4\n1\n4\n2\n4\n3\n5\nGandalf\n6\n3\n7\n10\n15\n'
            '8\n0\n9\n'+file+'\n3\n0\n10\n'+file+'\n2\n0\n')
    code, out = run(data)
    assert code == 0 and out.count('Added') == 3, out
    assert 'Found: 2' in out and out.count('Found: 1') == 2, out
    assert all(s in out for s in ['Aragorn: sword slash', 'Saved', 'Loaded', 'Deleted']), out
    # После загрузки снова доступны все три объекта с исходными полями.
    assert '0: Warrior "Aragorn" level=10 health=150 strength=40' in out.split('Loaded')[-1]
    assert Path(file).read_text().startswith('ROSTER 1\n3\n')
    print('PASS: menu add/show/all sorts/all searches/ability/delete/save/load')
    code, out = run('oops\n99\n2\n3\n0\n8\n0\n0\n')
    assert code == 0 and all(s in out for s in
        ['Expected one integer', 'Value outside', 'Collection is empty', 'index does not exist']), out
    print('PASS: invalid menu input, range, empty collection, missing index')
    code, out = run('1\n1\n\nHero\n0\n10\nx\n-1\n100\n0\n20\n2\n0\n')
    assert code == 0 and 'Added' in out and 'health=100 strength=20' in out, out
    print('PASS: repeated field prompts after invalid values')
    invalid = str(Path(folder)/'missing'/'data.txt')
    code, out = run(add+'10\n'+invalid+'\n9\n'+invalid+'\n'+file+'\n2\n0\n')
    assert code == 0 and all(s in out for s in
        ['Cannot open file for reading', 'Cannot open file for writing',
         'enter another filename', 'Saved', 'Aragorn']), out
    print('PASS: file errors and retry with another save filename')
    Path(file).write_text('ROSTER 1\n1\nMage "bad" -1 0 1\n')
    code, out = run(add+'10\n'+file+'\n2\n0\n')
    assert code == 0 and 'Invalid file data' in out and 'Aragorn' in out.split('Invalid file data')[-1]
    print('PASS: damaged file retains current collection')
for data in ('', '1\n', '9\n'):
    code, out = run(data)
    assert code == 1 and 'Unexpected EOF' in out, out
assert subprocess.run([exe, '--unknown'], capture_output=True, timeout=10).returncode == 1
print('PASS: EOF and invalid arguments\nAll CLI tests passed')

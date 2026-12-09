"""Запуск: python test_cli.py путь_к_lab15.exe."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий проверяет код завершения и значимые фрагменты вывода.
cases = [
    ('mixed case and overlaps', 'aBaBaBA\nAbA\n5 2 5 -1 2 9 -1\n', 0,
     ['Positions (0-based): 0 2 4', 'Unique elements: 4']),
    ('spaces', 'A B a b\na B\n\n', 0, ['Positions (0-based): 0 4', 'Unique elements: 0']),
    ('all empty', '\n\n\n', 0, ['Matches: 0', 'Unique elements: 0']),
    ('absent', 'abc\nx\n1 1 1\n', 0, ['Matches: 0', 'Unique elements: 1']),
    ('long pattern', 'a\nabc\n\n', 0, ['Matches: 0']),
    ('bad integer', 'a\na\n12abc\n', 1, ['Expected integer']),
    ('overflow', 'a\na\n999999999999999999999\n', 1, ['Expected integer']),
    ('EOF', '', 1, ['Unexpected EOF']),
]
# Передаём строки через stdin, включая пустые строки и недопустимые числа.
for name, data, code, fragments in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True,
                       capture_output=True, timeout=10)
    assert p.returncode == code and all(s in p.stdout+p.stderr for s in fragments), (name, p)
    print('PASS:', name)
for args in (['--unknown'], ['--demo', 'extra']):
    assert subprocess.run([exe]+args, capture_output=True, timeout=10).returncode == 1
print('PASS: invalid command line\nAll CLI tests passed')

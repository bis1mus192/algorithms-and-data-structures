"""Запуск: python test_cli.py путь_к_lab14.exe"""
import subprocess
import sys

exe = sys.argv[1]
valid = '4 10\n2 3\n3 4\n4 5\n5 8\nABCBDAB\nBDCABA\n1 2 3\n2 3 4\n'
# Каждый сценарий задаёт ввод, ожидаемый код завершения и фрагмент результата.
cases = [
    ('example', valid, 0, 'Maximum value: 15'),
    ('empty', '0 0\n\n\n\n\n', 0, 'LCS length: 0'),
    ('large values', '2 2\n1 1000000\n1 1000000\n\n\n\n\n', 0, 'Maximum value: 2000000'),
    ('wide capacity', '0 1000\n\n\n\n\n', 0, 'W=1000'),
    ('N negative', '-1 0\n', 1, 'Invalid N W'),
    ('N limit', '101 0\n', 1, 'Invalid N W'),
    ('W negative', '0 -1\n', 1, 'Invalid N W'),
    ('W limit', '0 1001\n', 1, 'Invalid N W'),
    ('zero weight', '1 5\n0 4\n', 1, 'Expected 1<=weight'),
    ('negative value', '1 5\n1 -1\n', 1, 'Expected 1<=weight'),
    ('extra field', '0 0 1\n', 1, 'Invalid N W'),
    ('garbage', '0 q\n', 1, 'Expected integers'),
    ('overflow', '0 999999999999999999999\n', 1, 'Expected integers'),
    ('missing input', '', 1, 'Unexpected EOF'),
    ('long string', '0 0\n'+'a'*101+'\na\n', 1, 'Sequence length'),
    ('long array', '0 0\na\na\n'+'1 '*101+'\n', 1, 'Too many numbers'),
]
# Запускаем программу отдельным процессом и проверяем также сообщения об ошибках.
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True, timeout=10)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    if name in ('large values', 'wide capacity'):
        table = p.stdout.split('DP table (row / column):\n', 1)[1].split('Enter string', 1)[0]
        rows = [list(map(int, row.split())) for row in table.strip().splitlines()]
        width = 3 if name == 'large values' else 1001
        if rows[0] != list(range(width)) or any(len(row) != width+1 for row in rows[1:]):
            raise RuntimeError((name, 'DP table columns are not separated'))
        if name == 'large values' and rows[-1] != [2, 0, 1000000, 2000000]:
            raise RuntimeError((name, 'wrong DP table values'))
    print('PASS:', name)
for args in (['--unknown'], ['--demo', 'extra']):
    p = subprocess.run([exe]+args, capture_output=True, timeout=10)
    if p.returncode != 1:
        raise RuntimeError(args)
print(f'CLI: {len(cases)+2}/{len(cases)+2} PASSED')

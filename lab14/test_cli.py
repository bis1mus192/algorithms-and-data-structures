"""Запуск: python test_cli.py путь_к_lab14.exe"""
import subprocess
import sys

exe = sys.argv[1]
valid = '4 10\n2 3\n3 4\n4 5\n5 8\nABCBDAB\nBDCABA\n1 2 3\n2 3 4\n'
cases = [
    ('example', valid, 0, 'Maximum value: 15'),
    ('empty', '0 0\n\n\n\n\n', 0, 'LCS length: 0'),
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
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True, timeout=10)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    print('PASS:', name)
for args in (['--unknown'], ['--demo', 'extra']):
    p = subprocess.run([exe]+args, capture_output=True, timeout=10)
    if p.returncode != 1:
        raise RuntimeError(args)
print('CLI: 16/16 PASSED')

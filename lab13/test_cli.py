"""Проверка консольного интерфейса: python test_cli.py путь_к_программе."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий задаёт ввод, ожидаемый код завершения и фрагмент результата.
cases = [
    ('empty', '0 0\n', 0, 'Empty network'),
    ('single', '1 0\n0\n', 0, 'Components: 1'),
    ('fractional', '3 2\n0 1 1.25\n1 2 0.75\n2\n', 0, 'weight=2.000'),
    ('disconnected', '3 1\n0 1 2\n0\n', 0, 'Components: 2'),
    ('zero negative', '3 2\n0 1 0\n1 2 -2.5\n0\n', 0, 'weight=-2.500'),
    ('size', '-1 0\n', 1, 'V must be'),
    ('count', '2 -1\n', 1, 'E must be'),
    ('index', '2 1\n0 2 1\n0\n', 1, 'Invalid vertex'),
    ('weight', '2 1\n0 1 1000000001\n0\n', 1, 'Invalid weight'),
    ('nonfinite', '2 1\n0 1 nan\n0\n', 1, 'Error:'),
    ('start', '1 0\n1\n', 1, 'Invalid vertex'),
    ('missing', '2 1\n', 1, 'Unexpected EOF'),
    ('extra field', '2 0 x\n', 1, 'Extra fields'),
]
# Запускаем программу отдельным процессом и проверяем также сообщения об ошибках.
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    print('PASS:', name)
p = subprocess.run([exe, '--unknown'], capture_output=True)
if p.returncode != 1:
    raise RuntimeError('unknown mode')
print('CLI: 14/14 PASSED')

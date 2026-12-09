"""Проверка консольного интерфейса: python test_cli.py путь_к_lab12.exe."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий задаёт ввод, ожидаемый код завершения и фрагмент результата.
cases = [
    ('empty', '0 0\n', 0, 'V=0 E=0'),
    ('single', '1 0\n0\n', 0, '0: 0 | 0'),
    ('zero', '3 2\n0 1 0\n1 2 5\n0\n', 0, '2: 5 | 0->1->2'),
    ('negative', '2 1\n0 1 -2\n0\n', 0, 'Dijkstra requires nonnegative weights'),
    ('cycle', '2 2\n0 1 -2\n1 0 1\n0\n', 0, 'Negative cycle: true'),
    ('large distances', '3 2\n0 1 1000000000\n1 2 1000000000\n0\n', 0, 'Dijkstra vs Floyd: MATCH'),
    ('negative distance', '2 1\n0 1 -1000000000\n0\n', 0, 'Negative cycle: false'),
    ('size', '501 0\n', 1, 'V must be'),
    ('count', '2 5\n', 1, 'E must be'),
    ('index', '2 1\n0 2 1\n0\n', 1, 'Vertex outside'),
    ('weight', '2 1\n0 1 1000000001\n0\n', 1, 'Absolute weight'),
    ('missing', '2 1\n', 1, 'Unexpected end'),
    ('extra field', '2 0 x\n', 1, 'Extra input fields'),
    ('extra row', '1 0\n0\nx\n', 1, 'Extra input rows'),
    ('invalid start', '1 0\n1\n', 1, 'Vertex outside'),
    ('overflow', '99999999999999 0\n', 1, 'Invalid input row'),
]
# Запускаем программу отдельным процессом и проверяем также сообщения об ошибках.
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True, timeout=15)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    if name in ('large distances', 'negative distance'):
        lines = p.stdout.splitlines()
        start = lines.index('FLOYD MATRIX (INF=unreachable; -INF=negative cycle)')+1
        n = 3 if name == 'large distances' else 2
        matrix = [line.split() for line in lines[start:start+n]]
        expected = [['0', '1000000000', '2000000000'], ['INF', '0', '1000000000'],
                    ['INF', 'INF', '0']] if n == 3 else [['0', '-1000000000'], ['INF', '0']]
        if matrix != expected:
            raise RuntimeError((name, 'Matrix columns are not separated', matrix))
    print('PASS:', name)
p = subprocess.run([exe, '--unknown'], capture_output=True, timeout=15)
if p.returncode != 2:
    raise RuntimeError('unknown mode')
print(f'CLI: {len(cases)+1}/{len(cases)+1} PASSED')

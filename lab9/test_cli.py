"""Проверка ввода ключа: python test_cli.py путь_к_lab9.exe."""
import subprocess
import sys

# Путь к проверяемой программе передаётся первым аргументом.
exe = sys.argv[1]
# Случаи задают ввод, код завершения, ожидаемый текст и необходимость повторного запроса.
cases = [
    ('existing key', '6\n', 0, 'remove 6: removed', False),
    ('absent key', '100\n', 0, 'remove 100: not found', False),
    ('spaces', '  6  \n', 0, 'remove 6: removed', False),
    ('text', 'word\n6\n', 0, 'remove 6: removed', True),
    ('suffix', '42junk\n6\n', 0, 'remove 6: removed', True),
    ('fraction', '42.5\n6\n', 0, 'remove 6: removed', True),
    ('extra field', '42 6\n6\n', 0, 'remove 6: removed', True),
    ('overflow', '999999999999999999999\n6\n', 0, 'remove 6: removed', True),
    ('empty input', '', 1, 'No integer key on input', False),
    ('invalid then EOF', 'word\n', 1, 'No integer key on input', True),
]
# Каждый случай запускается в отдельном процессе с ограничением времени.
for name, data, code, fragment, retry in cases:
    p = subprocess.run([exe], input=data, text=True, capture_output=True, timeout=15)
    # Одновременно проверяем код выхода, результат удаления и обработку неверного ввода.
    if (p.returncode != code or fragment not in p.stdout+p.stderr
            or ('Invalid integer. Try again:' in p.stdout) != retry):
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    print('PASS:', name)
print(f'CLI: {len(cases)}/{len(cases)} PASSED')

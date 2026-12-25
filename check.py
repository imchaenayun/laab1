"""Проверки меню ЛР 1. Запуск из любой папки, Python 3.9+."""
from pathlib import Path
import subprocess
import tempfile
import re

root = Path(__file__).resolve().parent
runs = 0


def run(commands, *expected):
    global runs
    r = subprocess.run([root / 'bin' / 'Lab1.exe'], cwd=tmp,
                       input=commands.encode('utf-8'), capture_output=True,
                       check=True, timeout=12)
    out = r.stdout.decode('utf-8').replace('\r', '')
    assert not r.stderr, r.stderr
    for s in expected:
        assert s in out, (s, out[-1200:])
    for cls in ('Keeper', 'Base', 'Student', 'Teacher', 'Admin'):
        lines = re.findall(r'\[' + cls + r' [^]]+\] (\w+)', out)
        assert lines.count('конструктор') == lines.count('деструктор'), (cls, lines)
    runs += 1
    return out


with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    sample = root / 'Examples' / 'people.txt'
    data = sample.read_text(encoding='utf-8')
    (tmp / 'пример.txt').write_text(data, encoding='utf-8')
    run('4\n2\n0\n', 'Список пуст.')
    run('6\nпример.txt\n2\n0\n', 'Никитина', 'Орлов', 'Крылова')
    plus = ('1\n1\n1\nБелов А. В.\n1446\nСвязь "А"\n3\n4,5\n'
            '1\n3\n2\nСмирнова Н. П.\nДекан\n123\nПрактика\n'
            '1\n2\n2\nВолков И. О.\n1445, 1446\nСети, ООП\n')
    out = run(plus+'2\n5\nлюди.txt\n0\n', 'Сохранено записей: 3',
              '1. Студент', '2. Преподаватель', '3. Сотрудник', 'балл = 4.5')
    run('6\nлюди.txt\n2\n0\n', 'Связь "А"', '1445, 1446', 'Смирнова')
    run(plus+'7\n1\n3\n4\nАндреев\n2\nИТ\n1\n3\n4\n2\n2\n0\n',
        '1. Студент, Белов', '2. Сотрудник', '3. Студент, Андреев')
    run(plus+'3\n1\nХ\n2\nИТ\n3\n6\n2\n0\n',
        'Средний балл должен быть от 0 до 5.', '1. Студент, Белов')
    run('5\nлюди.txt\n0\n6\nлюди.txt\n2\n0\n', 'Загружено записей: 3')
    run('5\nempty.txt\n6\nempty.txt\n0\n', 'Загружено записей: 0')
    run(plus+'6\nпример.txt\n0\n2\n0\n', '1. Студент, Белов')
    run('q\n6\nmissing.txt\n5\nmissing_dir/abc\n0\n',
        'целое число', 'открыть файл', 'Не удалось сохранить файл.')
    problems = ['Выберите файл со списком', 'В файле меньше записей',
                'После последней записи', 'Выберите файл со списком',
                'Неизвестный тип записи', 'Средний балл должен быть',
                'Заполните это поле', 'После последней записи']
    for message, bad in zip(problems, ['bad', 'VUZ1 1\n', 'VUZ1 0\nextra', 'VUZ1 -1\n',
                'VUZ1 1\n8 "А"\n', data.replace('4.5', '7'),
                data.replace('Крылова Инна Олеговна', ''), data+'extra']):
        (tmp / 'bad.txt').write_text(bad, encoding='utf-8')
        run(plus+'6\nbad.txt\n1\n2\n0\n', message, '1. Студент, Белов')
    run('1\n1\n1\nИванов\n1446\nСвязь\n0\n0\n', 'Введите целое число больше нуля.')
    run('1\n1\n1\nИванов\n1446\nСвязь\n2\nabc\n0\n', 'Введите средний балл числом, например 4,5.')
    run('1\n1\n1\nТест\n', 'деструктор')
print(f'OK. Проверено сценариев: {runs}')

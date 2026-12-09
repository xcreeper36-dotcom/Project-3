# Практическая работа № 3 — вариант 23
Java 17+. Ассемблер учебной виртуальной машины. CSV без заголовка, одна команда на строку.

- LOAD,B,C — константа B в регистр C.
- READ,B,C — память B в регистр C.
- WRITE,B,C — регистр B в память C.
- SHR,B,C,D,E — регистр D арифметически сдвигается вправо на память[R[B]+E], результат в R[C].

Поля — неотрицательные десятичные числа в пределах разрядности спецификации.
Этап 1: `run.bat assemble examples/spec.csv build/spec.bin --test` выводит поля.
На Linux вместо run.bat используйте `sh run.sh`. Тесты: `test.bat` или `sh test.sh`.

Этап 2: та же команда записывает бинарный файл и выводит его размер и тестовые байты.

Этап 3: `run.bat assemble examples/copy.csv build/copy.bin`

`run.bat interpret build/copy.bin build/copy.json 200 202`

Память данных: 2^23 ячеек int32, 128 регистров int32, код хранится отдельно.
Диапазон дампа включительный, JSON содержит адреса и значения.

Этап 4: `run.bat assemble examples/alu.csv build/alu.bin`

`run.bat interpret build/alu.bin build/alu.json 200 200` — результат 16.
Сдвиг Java int >> сохраняет знак; количество сдвига берётся по модулю 32.

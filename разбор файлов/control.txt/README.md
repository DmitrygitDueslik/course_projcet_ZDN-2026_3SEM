# control.txt

Готовая программа на ZDN, на которой можно проследить прохождение этапов.

[Открыть исходный файл](../../ZDN-2026/Debug/control.txt)

## Функции, процедура и главный блок

### sumdig

Пример с числом 27 показывает цикл. Сначала прибавляется остаток 7, затем после деления остаётся 2, добавляется 2. Сумма 9 возвращается через give.

#### Блок 1. unit digit sumdig : digit value

```text
<unit digit sumdig : digit value>
    <var digit rest = absolute(value)>
    <var digit total = 0>
    <spin rest more 0>
        <set total = total + rest % 10>
        <set rest = rest / 10>
    </spin>
    <give total>
</unit>

```

- Объявляет переменную или массив. Аргументы `digit rest = absolute(value)`. Возвращает модуль числа или специальное значение для INT_MIN.
- Объявляет переменную или массив. Аргументы `digit total = 0`.
- Повторяет тело, пока условие истинно. Аргументы `rest more 0`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `total = total + rest % 10`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `rest = rest / 10`.
- Вычисляет выражение и возвращает результат из функции. Аргументы `total`.
- пустые строки для отделения частей кода.

[Строки 1–10 в исходнике](../../ZDN-2026/Debug/control.txt#L1-L10)

### isbig

Параметр value проверяется двумя сравнениями. При 120 оба условия истинны. Результат имеет тип logic.

#### Блок 1. Завершаем работу функции

```text
<unit logic isbig : digit value>
    <give value moreeq 100 and value noteq 0>
</unit>

```

Вычисляет выражение и возвращает результат из функции. Аргументы `value moreeq 100 and value noteq 0`.

пустые строки для отделения частей кода.

[Строки 11–14 в исходнике](../../ZDN-2026/Debug/control.txt#L11-L14)

### mark

Параметр name имеет тип text. Функция собирает новую строку и возвращает её. Фактическое поведение вызова concat зависит от реализации в ZDNLib.cpp.

#### Блок 1. Завершаем работу функции

```text
<unit text mark : text name>
    <var text result = concat(name, " - ок")>
    <give result>
</unit>

```

- Объявляет переменную или массив. Аргументы `text result = concat(name, " - ок")`. Объединяет строки в буфер до 255 байтов плюс завершающий ноль.
- Вычисляет выражение и возвращает результат из функции. Аргументы `result`.
- пустые строки для отделения частей кода.

[Строки 15–19 в исходнике](../../ZDN-2026/Debug/control.txt#L15-L19)

### report

Процедура принимает текст label и число value. Первый show печатает подпись, showline печатает число и добавляет конец строки.

#### Блок 1. Завершаем работу функции

```text
<act report : text label, digit value>
    <show label>
    <showline value>
</act>

```

- Объявляет процедуру, её имя и параметры. Аргументы `report : text label, digit value`.
- Печатает значение без перевода строки. Аргументы `label`.
- Печатает значение и переводит курсор на новую строку. Аргументы `value`.
- пустые строки для отделения частей кода.

[Строки 20–24 в исходнике](../../ZDN-2026/Debug/control.txt#L20-L24)

### origin

Главный блок управляет примером. В нём есть объявления, чтение имени и числа, использование подпрограмм, массив, циклы и вывод.

#### Блок 1. origin

```text
<origin>
    <var digit number>
    <var digit total>
    <var logic big>
    <var letter first>
    <var text name>
    <var digit squares[5]>
    <var digit i = 0>


    <show "имя: ">
    <ask name>
    <show "число: ">
```

- Объявляет переменную или массив. Аргументы `digit number`.
- Объявляет переменную или массив. Аргументы `digit total`.
- Объявляет переменную или массив. Аргументы `logic big`.
- Объявляет переменную или массив. Аргументы `letter first`.
- Объявляет переменную или массив. Аргументы `text name`.
- Объявляет переменную или массив. Аргументы `digit squares[5]`.
- Объявляет переменную или массив. Аргументы `digit i = 0`.
- Печатает значение без перевода строки. Аргументы `"имя: "`.
- Считывает значение из ввода и записывает его в указанную переменную. Аргументы `name`.
- Печатает значение без перевода строки. Аргументы `"число: "`.

[Строки 25–37 в исходнике](../../ZDN-2026/Debug/control.txt#L25-L37)

#### Блок 2. origin

```text
<ask number>

<set total = sumdig(number)>
<set big = isbig(number)>
<set first = symbolat(name, 0)>

<run report("длина имени: ", length(name))>
<run report("код первой буквы: ", code(first))>
<run report("сумма цифр: ", total)>
<showline big>
<set big = total lesseq 100 or not big>
<showline (number - total) * 2>

```

- Считывает значение из ввода и записывает его в указанную переменную. Аргументы `number`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `total = sumdig(number)`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `big = isbig(number)`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `first = symbolat(name, 0)`. Проверяет индекс и возвращает байт по этому индексу.
- Вызывает процедуру с перечисленными аргументами. Аргументы `report("длина имени: ", length(name))`. Возвращает длину C-строки до нуля.
- Вызывает процедуру с перечисленными аргументами. Аргументы `report("код первой буквы: ", code(first))`. Возвращает беззнаковый числовой код байта letter.
- Вызывает процедуру с перечисленными аргументами. Аргументы `report("сумма цифр: ", total)`.
- Печатает значение и переводит курсор на новую строку. Аргументы `big`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `big = total lesseq 100 or not big`.
- Печатает значение и переводит курсор на новую строку. Аргументы `(number - total) * 2`.

[Строки 38–50 в исходнике](../../ZDN-2026/Debug/control.txt#L38-L50)

#### Блок 3. Готовим данные и выполняем следующий шаг

```text


<spin i less size(squares)>
    <set squares[i] = power(i + 1, 2)>
    <set i = i + 1>
</spin>
<set i = 0>
<spin i less size(squares)>
    <show squares[i]>
    <show ' '>
    <set i = i + 1>
</spin>
<showline ' '>
```

- Повторяет тело, пока условие истинно. Аргументы `i less size(squares)`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `squares[i] = power(i + 1, 2)`. Обрабатывает отрицательную степень отдельно, затем вычисляет целочисленную степень.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `i = i + 1`.
- Вычисляет правую часть и присваивает её переменной или элементу массива. Аргументы `i = 0`.
- Печатает значение без перевода строки. Аргументы `squares[i]`.
- Печатает значение без перевода строки. Аргументы `' '`.
- Печатает значение и переводит курсор на новую строку. Аргументы `' '`.

[Строки 51–63 в исходнике](../../ZDN-2026/Debug/control.txt#L51-L63)

#### Блок 4. Готовим данные и выполняем следующий шаг

```text

<loop i from 1 to 3>
    <show i>   // комментарий
</loop>
<showline ' '>

<choose first>
    <when 'Д'>
        <showline "имя на Д">
    <other>
        <showline "другое имя">
</choose>

```

- Повторяет тело для указанного счётчика между границами. Аргументы `i from 1 to 3`.
- Печатает значение без перевода строки. Аргументы `i`.
- Печатает значение и переводит курсор на новую строку. Аргументы `' '`.
- Вычисляет значение, с которым будут сравниваться ветки when. Аргументы `first`.
- Начинает ветку при совпадении с заданным литералом. Аргументы `'Д'`.
- Печатает значение и переводит курсор на новую строку. Аргументы `"имя на Д"`.
- Печатает значение и переводит курсор на новую строку. Аргументы `"другое имя"`.
- пустые строки для отделения частей кода.

[Строки 64–76 в исходнике](../../ZDN-2026/Debug/control.txt#L64-L76)

#### Блок 5. Завершаем работу функции

```text
    <showline max(total, min(number, 100))>
    <showline random(100)>
    <showline sign(90)>
</origin>
```

- Печатает значение и переводит курсор на новую строку. Аргументы `max(total, min(number, 100))`. Возвращает большее из двух чисел. Возвращает меньшее из двух чисел.
- Печатает значение и переводит курсор на новую строку. Аргументы `random(100)`. Возвращает случайное целое от 0 до n − 1 при положительном n.
- Печатает значение и переводит курсор на новую строку. Аргументы `sign(90)`. Преобразует допустимое число в байт letter.

[Строки 77–80 в исходнике](../../ZDN-2026/Debug/control.txt#L77-L80)

<details>
<summary>Весь исходный файл целиком</summary>

```text
<unit digit sumdig : digit value>
    <var digit rest = absolute(value)>
    <var digit total = 0>
    <spin rest more 0>
        <set total = total + rest % 10>
        <set rest = rest / 10>
    </spin>
    <give total>
</unit>

<unit logic isbig : digit value>
    <give value moreeq 100 and value noteq 0>
</unit>

<unit text mark : text name>
    <var text result = concat(name, " - ок")>
    <give result>
</unit>

<act report : text label, digit value>
    <show label>
    <showline value>
</act>

<origin>
    <var digit number>
    <var digit total>
    <var logic big>
    <var letter first>
    <var text name>
    <var digit squares[5]>
    <var digit i = 0>


    <show "имя: ">
    <ask name>
    <show "число: ">
    <ask number>

    <set total = sumdig(number)>
    <set big = isbig(number)>
    <set first = symbolat(name, 0)>

    <run report("длина имени: ", length(name))>
    <run report("код первой буквы: ", code(first))>
    <run report("сумма цифр: ", total)>
    <showline big>
    <set big = total lesseq 100 or not big>
    <showline (number - total) * 2>



    <spin i less size(squares)>
        <set squares[i] = power(i + 1, 2)>
        <set i = i + 1>
    </spin>
    <set i = 0>
    <spin i less size(squares)>
        <show squares[i]>
        <show ' '>
        <set i = i + 1>
    </spin>
    <showline ' '>

    <loop i from 1 to 3>
        <show i>   // комментарий
    </loop>
    <showline ' '>

    <choose first>
        <when 'Д'>
            <showline "имя на Д">
        <other>
            <showline "другое имя">
    </choose>

    <showline max(total, min(number, 100))>
    <showline random(100)>
    <showline sign(90)>
</origin>
```

</details>

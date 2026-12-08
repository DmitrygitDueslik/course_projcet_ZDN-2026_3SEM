# Parm.cpp

Преобразует аргументы командной строки в параметры транслятора.

[Открыть исходный файл](../../ZDN-2026/Project1/Parm.cpp)

## Функции файла

[`starts`](#starts) · [`takeFile`](#takefile) · [`takeFlag`](#takeflag) · [`argumentKind`](#argumentkind) · [`getparm`](#getparm)

### `starts`

Проверяет, начинается ли аргумент с нужной строки.

**Пример.** У `-in:control.txt` есть начало `-in:`.

#### Что принимает и что возвращает

- **`s`** — проверяемый аргумент.
- **`p`** — ожидаемое начало.
- **Результат.** `true`, если первые символы совпадают с `p`.

**Где используется.** argumentKind распознаёт ключи с путём.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static bool starts ( const wchar_t* s, const wchar_t* p )
{
    return wcsncmp ( s, p, wcslen ( p ) ) == 0;
}
```

wcsncmp возвращает ноль, если начало аргумента совпало с префиксом. Сравнение с 0 превращает это в true, чтобы определить ключ с путём.

[Строки 6–9 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L6-L9)

### `takeFile`

Извлекает путь из аргумента и проверяет повтор ключа.

**Пример.** У `-out:ready.asm` сохраняет только `ready.asm`.

#### Что принимает и что возвращает

- **`arg`** — весь аргумент.
- **`key`** — префикс ключа.
- **`dest`** — буфер для пути.
- **`given`** — флаг, что ключ уже встретился.
- **Результат.** `void`. Записывает путь и ставит флаг. Неправильный аргумент вызывает ошибку.

**Где используется.** getparm использует для `-in:`, `-log:` и `-out:`.

#### Блок 1. Сообщаем, почему обработку нужно остановить

```cpp
static void takeFile ( const wchar_t* arg, const wchar_t* key, wchar_t* dest, bool& given )
{
    if ( given )throw ERROR_THROW ( 103 );
    const wchar_t* value = arg + wcslen ( key );
    if ( wcslen ( value ) == 0 )throw ERROR_THROW ( 104 );
    wcscpy_s ( dest, PARM_MAX_SIZE, value );
    given = true;
}
```

- Когда `given`, транслятор останавливает эту проверку с кодом 103. Повтор ключа оставляет два претендующих значения.
- **`value`** — часть аргумента после префикса ключа.
- Когда `wcslen ( value ) == 0`, транслятор останавливает эту проверку с кодом 104. Префикс ключа есть, но за ним нет пути.
- Копирует широкую строку в буфер назначения.
- После этой строки `given` получает `true`. Дальше `given` читается как отметка, что этот параметр уже был задан.

[Строки 11–18 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L11-L18)

### `takeFlag`

Отмечает, что флаг включён.

**Пример.** `-lex` включает печать таблицы лексем.

#### Что принимает и что возвращает

- **`flag`** — сам флаг.
- **`given`** — признак повторного ключа.
- **Результат.** `void`. Выставляет признаки либо сообщает о повторе.

**Где используется.** getparm включает вывод отдельной таблицы, трассы или ПОЛИЗ.

#### Блок 1. Сообщаем, почему обработку нужно остановить

```cpp
static void takeFlag ( bool& flag, bool& given )
{
    if ( given ) throw ERROR_THROW ( 103 );
    flag = true;
    given = true;
}
```

- Когда `given`, транслятор останавливает эту проверку с кодом 103. Повтор ключа оставляет два претендующих значения.
- Записывает `true` в `flag`.
- После этой строки `given` получает `true`. Дальше `given` читается как отметка, что этот параметр уже был задан.

[Строки 21–26 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L21-L26)

### `argumentKind`

Определяет вид ключа.

**Пример.** `-all` распознаётся как флаг всех выводов.

#### Что принимает и что возвращает

- **`arg`** — один аргумент запуска.
- **Результат.** Код вида ключа или `ARG_UNKNOWN`.

**Где используется.** getparm выбирает ветку обработки по этому коду.

#### Блок 1. Выбираем обработку очередного варианта

```cpp
static ArgumentKind argumentKind ( const wchar_t* arg )
{
    if ( arg[0] != L'-' ) return ARG_UNKNOWN;

    switch ( arg[1] ) {
        case L'i':
            if ( starts ( arg, PARM_IN ) ) return ARG_IN;
            if ( wcscmp ( arg, PARM_ID ) == 0 ) return ARG_ID;
            break;
        case L'l':
            if ( starts ( arg, PARM_LOG ) ) return ARG_LOG;
            if ( wcscmp ( arg, PARM_LEX ) == 0 ) return ARG_LEX;
            break;
```

- Проверяет условие `arg[0] != L'-'`. Завершает функцию, возвращая `ARG_UNKNOWN`. Код ARG_UNKNOWN означает, что аргумент не соответствует поддерживаемому ключу. getparm преобразует его в ошибку 102.
- пустые строки для отделения частей кода.
- Выбирает ветку по значению `arg[1]`. Здесь `arg` — очередной ключ запуска.
- Проверяет условие `starts ( arg, PARM_IN )`. Завершает функцию, возвращая `ARG_IN`. Совпал префикс -in:. Этот код отправляет getparm в ветку takeFile, которая берёт путь после двоеточия.
- Проверяет условие `wcscmp ( arg, PARM_ID ) == 0`. Завершает функцию, возвращая `ARG_ID`. Совпал флаг -id. По этому коду getparm включает вывод таблицы идентификаторов.
- Проверяет условие `starts ( arg, PARM_LOG )`. Завершает функцию, возвращая `ARG_LOG`. Совпал префикс -log:. Этот код отправляет getparm в ветку takeFile, которая берёт путь после двоеточия.
- Проверяет условие `wcscmp ( arg, PARM_LEX ) == 0`. Завершает функцию, возвращая `ARG_LEX`. Совпал флаг -lex. По этому коду getparm включает вывод таблицы лексем.

[Строки 34–46 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L34-L46)

#### Блок 2. Выбираем обработку очередного варианта

```cpp
        case L'o':
            if ( starts ( arg, PARM_OUT ) ) return ARG_OUT;
            break;
        case L't':
            if ( wcscmp ( arg, PARM_TRACE ) == 0 ) return ARG_TRACE;
            break;
        case L'r':
            if ( wcscmp ( arg, PARM_RPN ) == 0 ) return ARG_RPN;
            break;
        case L'a':
            if ( wcscmp ( arg, PARM_ALL ) == 0 ) return ARG_ALL;
            break;
    }
    return ARG_UNKNOWN;
}
```

- Проверяет условие `starts ( arg, PARM_OUT )`. Завершает функцию, возвращая `ARG_OUT`. Совпал префикс -out:. Этот код отправляет getparm в ветку takeFile, которая берёт путь после двоеточия.
- Проверяет условие `wcscmp ( arg, PARM_TRACE ) == 0`. Завершает функцию, возвращая `ARG_TRACE`. Совпал флаг -trace. По этому коду getparm включает вывод трассы синтаксиса.
- Проверяет условие `wcscmp ( arg, PARM_RPN ) == 0`. Завершает функцию, возвращая `ARG_RPN`. Совпал флаг -rpn. По этому коду getparm включает вывод польской записи.
- Проверяет условие `wcscmp ( arg, PARM_ALL ) == 0`. Завершает функцию, возвращая `ARG_ALL`. Совпал флаг -all. getparm по этому коду включает сразу четыре вида подробного протокола.
- Код ARG_UNKNOWN означает, что аргумент не соответствует поддерживаемому ключу. getparm преобразует его в ошибку 102.

[Строки 47–61 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L47-L61)

### `getparm`

Разбирает ключи, проверяет обязательный путь и строит имена файлов по умолчанию.

**Пример.** При `-in:control.txt -all` входом становится `control.txt`, флаги вывода включаются вместе.

#### Что принимает и что возвращает

- **`argc`** — количество аргументов.
- **`argv`** — массив строк аргументов. Первый элемент — имя программы.
- **Результат.** Возвращает `PARM` с путями и флагами. При неверном аргументе передаёт ошибку.

**Где используется.** `wmain` использует эти пути для чтения, записи протокола и генерации ASM.

#### Блок 1. Выбираем обработку очередного варианта

```cpp
PARM getparm ( int argc, wchar_t* argv[] )
{
    PARM parm;
    parm.in[0] = parm.out[0] = parm.log[0] = L'\0';
    parm.lex = parm.id = parm.trace = parm.rpn = false;

    bool gIn = false, gOut = false, gLog = false;
    bool gLex = false, gId = false, gTrace = false, gRpn = false, gAll = false;

    for ( int i = 1; i < argc; i++ ) {
        const wchar_t* arg = argv[i];
        if ( wcslen ( arg ) >= PARM_MAX_SIZE )throw ERROR_THROW ( 101 );
        switch ( argumentKind ( arg ) ) {
            case ARG_IN:    takeFile ( arg, PARM_IN, parm.in, gIn ); break;
```

- Объявляет `parm` типа `PARM`. `parm` — параметры запуска.
- Записывает `parm.out[0] = parm.log[0] = L'\0'` в `parm.in[0]`.
- Записывает `parm.id = parm.trace = parm.rpn = false` в `parm.lex`.
- Объявляет `gIn` типа `bool`. `gIn` — признак заданного пути исходника.
- Объявляет `gLex` типа `bool`. `gLex` — признак явной передачи -lex.
- Цикл начинает с `int i = 1`, проверяет `i < argc` и выполняет после итерации `i++`. Здесь `i` — индекс прохода, `argc` — количество аргументов запуска вместе с именем программы.
- **`arg`** — один ключ из командной строки.
- Когда `wcslen ( arg ) >= PARM_MAX_SIZE`, транслятор останавливает эту проверку с кодом 101. Путь не поместится в буфер параметра.
- Выбирает ветку по значению `argumentKind ( arg )`. Здесь `arg` — очередной ключ запуска.

[Строки 63–76 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L63-L76)

#### Блок 2. Ветка `ARG_OUT`

```cpp
case ARG_OUT:   takeFile ( arg, PARM_OUT, parm.out, gOut ); break;
case ARG_LOG:   takeFile ( arg, PARM_LOG, parm.log, gLog ); break;
case ARG_LEX:   takeFlag ( parm.lex, gLex ); break;
case ARG_ID:    takeFlag ( parm.id, gId ); break;
case ARG_TRACE: takeFlag ( parm.trace, gTrace ); break;
case ARG_RPN:   takeFlag ( parm.rpn, gRpn ); break;
case ARG_ALL:
    if ( gAll ) throw ERROR_THROW ( 103 );
    gAll = true;
    parm.lex = parm.id = parm.trace = parm.rpn = true;
    break;
```

- Когда `gAll`, транслятор останавливает эту проверку с кодом 103. Повтор ключа оставляет два претендующих значения.
- Записывает `true` в `gAll`.
- Записывает `parm.id = parm.trace = parm.rpn = true` в `parm.lex`.

[Строки 77–87 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L77-L87)

#### Блок 3. Сообщаем, почему обработку нужно остановить

```cpp
        default:
            throw ERROR_THROW ( 102 );
    }
}
if ( !gIn )throw ERROR_THROW ( 100 );

size_t len = wcslen ( parm.in );
if ( len + wcslen ( PARM_OUT_DEFAULT_EXT ) >= PARM_MAX_SIZE ||
    len + wcslen ( PARM_LOG_DEFAULT_EXT ) >= PARM_MAX_SIZE )
    throw ERROR_THROW ( 101 );

```

- Передаёт исключение обработчику. Объект создаёт `ERROR_THROW ( 102 )`.
- Когда `!gIn`, транслятор останавливает эту проверку с кодом 100. Без пути невозможно открыть исходник.
- Объявляет `len` типа `size_t`. `len` — длина цепочки.
- Проверяет условие `len + wcslen ( PARM_OUT_DEFAULT_EXT ) >= PARM_MAX_SIZE ||`. Здесь `len` — длина цепочки.
- Передаёт исключение обработчику. Объект создаёт `ERROR_THROW ( 101 )`.
- Код 102 объясняет причину остановки. Такого ключа нет в списке параметров программы.
- Код 101 объясняет причину остановки. Путь не поместится в буфер параметра.

[Строки 88–98 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L88-L98)

#### Блок 4. Передаём вызывающему коду результат проверки

```cpp
    if ( !gOut ) {
        wcscpy_s ( parm.out, parm.in );
        wcscat_s ( parm.out, PARM_OUT_DEFAULT_EXT );
    }
    if ( !gLog ) {
        wcscpy_s ( parm.log, parm.in );
        wcscat_s ( parm.log, PARM_LOG_DEFAULT_EXT );
    }
    return parm;
}
```

- Проверяет условие `!gOut`. Здесь `gOut` — признак явно заданного пути ASM.
- Копирует широкую строку в буфер назначения.
- Приписывает широкую строку к концу заполненного буфера.
- Проверяет условие `!gLog`. Здесь `gLog` — признак явно заданного пути протокола.
- wmain получает сразу входной путь, выбранные имена выходных файлов и флаги протокола.

[Строки 99–108 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L99-L108)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#include "Header.h"

namespace Parm
{
    // начинается ли строка s с префикса p
```

Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.

пустые строки для отделения частей кода.

[Строки 1–5 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L1-L5)

#### Блок 2. Готовим данные и выполняем следующий шаг

```cpp

// разобрать флаг вида -lex
```

пустые строки для отделения частей кода.

[Строки 19–20 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L19-L20)

#### Блок 3. Задаём поля для следующих этапов

```cpp

enum ArgumentKind
{
    ARG_IN, ARG_OUT, ARG_LOG, ARG_LEX, ARG_ID,
    ARG_TRACE, ARG_RPN, ARG_ALL, ARG_UNKNOWN
};

```

Объявляет тип, набор полей или псевдоним `enum ArgumentKind`.

[Строки 27–33 в исходнике](../../ZDN-2026/Project1/Parm.cpp#L27-L33)

## Имена и переменные

- **`arg`** — очередной ключ запуска.
- **`parm`** — параметры запуска.
- **`given`** — признак того, что ключ уже встретился.
- **`in`** — прочитанный вход.
- **`log`** — протокол текущего запуска.
- **`gAll`** — признак передачи -all.
- **`gIn`** — признак заданного пути исходника.
- **`gLog`** — признак явно заданного пути протокола.
- **`gOut`** — признак явно заданного пути ASM.
- **`len`** — длина цепочки.
- **`lex`** — код текущей лексемы.
- **`trace`** — поток трассировки.
- **`value`** — значение, с которым работает текущий участок.
- **`argc`** — количество аргументов запуска вместе с именем программы.
- **`argv`** — массив строк аргументов запуска.
- **`dest`** — место для записи результата.
- **`gId`** — признак явной передачи -id.
- **`gLex`** — признак явной передачи -lex.
- **`gRpn`** — признак явной передачи -rpn.
- **`gTrace`** — признак явной передачи -trace.
- **`i`** — индекс прохода.
- **`key`** — ключ аргумента, литерал ветки или искомое значение.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"

namespace Parm
{
    // начинается ли строка s с префикса p
    static bool starts ( const wchar_t* s, const wchar_t* p )
    {
        return wcsncmp ( s, p, wcslen ( p ) ) == 0;
    }

    static void takeFile ( const wchar_t* arg, const wchar_t* key, wchar_t* dest, bool& given )
    {
        if ( given )throw ERROR_THROW ( 103 );
        const wchar_t* value = arg + wcslen ( key );
        if ( wcslen ( value ) == 0 )throw ERROR_THROW ( 104 );
        wcscpy_s ( dest, PARM_MAX_SIZE, value );
        given = true;
    }

    // разобрать флаг вида -lex
    static void takeFlag ( bool& flag, bool& given )
    {
        if ( given ) throw ERROR_THROW ( 103 );
        flag = true;
        given = true;
    }

    enum ArgumentKind
    {
        ARG_IN, ARG_OUT, ARG_LOG, ARG_LEX, ARG_ID,
        ARG_TRACE, ARG_RPN, ARG_ALL, ARG_UNKNOWN
    };

    static ArgumentKind argumentKind ( const wchar_t* arg )
    {
        if ( arg[0] != L'-' ) return ARG_UNKNOWN;

        switch ( arg[1] ) {
            case L'i':
                if ( starts ( arg, PARM_IN ) ) return ARG_IN;
                if ( wcscmp ( arg, PARM_ID ) == 0 ) return ARG_ID;
                break;
            case L'l':
                if ( starts ( arg, PARM_LOG ) ) return ARG_LOG;
                if ( wcscmp ( arg, PARM_LEX ) == 0 ) return ARG_LEX;
                break;
            case L'o':
                if ( starts ( arg, PARM_OUT ) ) return ARG_OUT;
                break;
            case L't':
                if ( wcscmp ( arg, PARM_TRACE ) == 0 ) return ARG_TRACE;
                break;
            case L'r':
                if ( wcscmp ( arg, PARM_RPN ) == 0 ) return ARG_RPN;
                break;
            case L'a':
                if ( wcscmp ( arg, PARM_ALL ) == 0 ) return ARG_ALL;
                break;
        }
        return ARG_UNKNOWN;
    }

    PARM getparm ( int argc, wchar_t* argv[] )
    {
        PARM parm;
        parm.in[0] = parm.out[0] = parm.log[0] = L'\0';
        parm.lex = parm.id = parm.trace = parm.rpn = false;

        bool gIn = false, gOut = false, gLog = false;
        bool gLex = false, gId = false, gTrace = false, gRpn = false, gAll = false;

        for ( int i = 1; i < argc; i++ ) {
            const wchar_t* arg = argv[i];
            if ( wcslen ( arg ) >= PARM_MAX_SIZE )throw ERROR_THROW ( 101 );
            switch ( argumentKind ( arg ) ) {
                case ARG_IN:    takeFile ( arg, PARM_IN, parm.in, gIn ); break;
                case ARG_OUT:   takeFile ( arg, PARM_OUT, parm.out, gOut ); break;
                case ARG_LOG:   takeFile ( arg, PARM_LOG, parm.log, gLog ); break;
                case ARG_LEX:   takeFlag ( parm.lex, gLex ); break;
                case ARG_ID:    takeFlag ( parm.id, gId ); break;
                case ARG_TRACE: takeFlag ( parm.trace, gTrace ); break;
                case ARG_RPN:   takeFlag ( parm.rpn, gRpn ); break;
                case ARG_ALL:
                    if ( gAll ) throw ERROR_THROW ( 103 );
                    gAll = true;
                    parm.lex = parm.id = parm.trace = parm.rpn = true;
                    break;
                default:
                    throw ERROR_THROW ( 102 );
            }
        }
        if ( !gIn )throw ERROR_THROW ( 100 );

        size_t len = wcslen ( parm.in );
        if ( len + wcslen ( PARM_OUT_DEFAULT_EXT ) >= PARM_MAX_SIZE ||
            len + wcslen ( PARM_LOG_DEFAULT_EXT ) >= PARM_MAX_SIZE )
            throw ERROR_THROW ( 101 );

        if ( !gOut ) {
            wcscpy_s ( parm.out, parm.in );
            wcscat_s ( parm.out, PARM_OUT_DEFAULT_EXT );
        }
        if ( !gLog ) {
            wcscpy_s ( parm.log, parm.in );
            wcscat_s ( parm.log, PARM_LOG_DEFAULT_EXT );
        }
        return parm;
    }
}
```

</details>

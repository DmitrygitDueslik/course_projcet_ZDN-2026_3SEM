# Parm.h

Объявляет известные ключи и форму параметров запуска.

[Открыть исходный файл](../../ZDN-2026/Project1/Parm.h)

## Что объявляет этот файл

### PARM и PARM_*

- **Что делает.** `PARM` хранит пути и флаги. Константы описывают известные ключи.
- **Главные поля или параметры.** Пути `in`, `out`, `log`. Флаги `lex`, `id`, `trace`, `rpn`.
- **Что получается.** `getparm` возвращает заполненный `PARM`.
- **Где используют.** Содержимое `PARM` использует `wmain`. Например `parm.out` передаётся генератору.

## Функции файла

[`getparm`](#getparm)

### `getparm`

Разбирает ключи, проверяет обязательный путь и строит имена файлов по умолчанию.

**Пример.** При `-in:control.txt -all` входом становится `control.txt`, флаги вывода включаются вместе.

#### Что принимает и что возвращает

- **`argc`** — количество аргументов.
- **`argv`** — массив строк аргументов. Первый элемент — имя программы.
- **Результат.** Возвращает `PARM` с путями и флагами. При неверном аргументе передаёт ошибку.

**Где используется.** `wmain` использует эти пути для чтения, записи протокола и генерации ASM.

#### Объявление

```cpp
PARM getparm ( int argc, wchar_t* argv[] );
```

[Полный разбор реализации](../Parm.cpp/README.md#getparm) · [Строка 28 в исходнике](../../ZDN-2026/Project1/Parm.h#L28)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#pragma once

#define PARM_IN     L"-in:"
#define PARM_OUT    L"-out:"
#define PARM_LOG    L"-log:"
#define PARM_LEX    L"-lex"
#define PARM_ID     L"-id"
#define PARM_TRACE  L"-trace"
#define PARM_RPN    L"-rpn"
#define PARM_ALL    L"-all"
#define PARM_MAX_SIZE 300
#define PARM_OUT_DEFAULT_EXT L".asm"
#define PARM_LOG_DEFAULT_EXT L".log"
```

Ограничивает включение заголовка одним разом в пределах одного компилируемого файла.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Parm.h#L1-L13)

#### Блок 2. Задаём поля для следующих этапов

```cpp

namespace Parm
{
    struct PARM
    {
        wchar_t in[PARM_MAX_SIZE];
        wchar_t out[PARM_MAX_SIZE];
        wchar_t log[PARM_MAX_SIZE];
        bool lex;
        bool id;
        bool trace;
        bool rpn;
    };

```

- Объявляет тип, набор полей или псевдоним `struct PARM`.
- Объявляет массив `in[PARM_MAX_SIZE]` с элементами типа `wchar_t`. `in` — прочитанный вход.
- Объявляет массив `out[PARM_MAX_SIZE]` с элементами типа `wchar_t`.
- Объявляет массив `log[PARM_MAX_SIZE]` с элементами типа `wchar_t`. `log` — протокол текущего запуска.
- Объявляет `lex` типа `bool`. `lex` — код текущей лексемы.
- Объявляет `id` типа `bool`.
- Объявляет `trace` типа `bool`. `trace` — поток трассировки.
- Объявляет `rpn` типа `bool`.
- пустые строки для отделения частей кода.

[Строки 14–27 в исходнике](../../ZDN-2026/Project1/Parm.h#L14-L27)

## Имена и переменные

- **`argc`** — количество аргументов запуска вместе с именем программы.
- **`argv`** — массив строк аргументов запуска.
- **`in`** — прочитанный вход.
- **`lex`** — код текущей лексемы.
- **`log`** — протокол текущего запуска.
- **`trace`** — поток трассировки.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#pragma once

#define PARM_IN     L"-in:"
#define PARM_OUT    L"-out:"
#define PARM_LOG    L"-log:"
#define PARM_LEX    L"-lex"
#define PARM_ID     L"-id"
#define PARM_TRACE  L"-trace"
#define PARM_RPN    L"-rpn"
#define PARM_ALL    L"-all"
#define PARM_MAX_SIZE 300
#define PARM_OUT_DEFAULT_EXT L".asm"
#define PARM_LOG_DEFAULT_EXT L".log"

namespace Parm
{
    struct PARM
    {
        wchar_t in[PARM_MAX_SIZE];
        wchar_t out[PARM_MAX_SIZE];
        wchar_t log[PARM_MAX_SIZE];
        bool lex;
        bool id;
        bool trace;
        bool rpn;
    };

    PARM getparm ( int argc, wchar_t* argv[] );
}
```

</details>

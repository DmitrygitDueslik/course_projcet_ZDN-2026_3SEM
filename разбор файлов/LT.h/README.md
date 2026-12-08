# LT.h

Описывает форму таблицы лексем и обозначения её кодов.

[Открыть исходный файл](../../ZDN-2026/Project1/LT.h)

## Что объявляет этот файл

### Entry, LexTable и LEX_*

- **Что делает.** `Entry` описывает одну лексему, `LexTable` хранит строки, коды `LEX_*` обозначают конструкции языка.
- **Главные поля или параметры.** В строке важны `lexema`, `sn`, `pos`, `idxTI` и `sub`. В таблице — текущий размер, предел и хранилище.
- **Что получается.** `Create` строит таблицу из таких строк, остальные функции получают её по ссылке.
- **Где используют.** У имени код `LEX_ID`. По `idxTI` семантика и генератор находят сведения об имени.

## Функции файла

[`Create`](#create) · [`Add`](#add) · [`GetEntry`](#getentry) · [`Delete`](#delete)

### `Create`

Готовит таблицу, куда лексер будет добавлять лексемы.

**Пример.** При вместимости 4096 первая лексема всё равно занимает строку 0.

#### Что принимает и что возвращает

- **`size`** — сколько строк может вместить таблица.
- **Результат.** Пустую `LexTable` с выделенным массивом и нулевым счётчиком.

**Где используется.** wmain передаёт её в Scan.

#### Объявление

```cpp
LexTable Create ( int size );                  // создать таблицу лексем
```

[Полный разбор реализации](../LT.cpp/README.md#create) · [Строка 74 в исходнике](../../ZDN-2026/Project1/LT.h#L74)

### `Add`

Дописывает одну лексему в конец.

**Пример.** После записи лексемы `>` следующая лексема попадёт в новую строку.

#### Что принимает и что возвращает

- **`lextable`** — таблица.
- **`entry`** — готовая строка с кодом и координатами.
- **Результат.** `void`. Сохраняет строку и увеличивает счётчик. Если места нет, сообщает об ошибке.

**Где используется.** Lexer::addLexema сначала готовит строку, затем вызывает Add.

#### Объявление

```cpp
void Add ( LexTable& lextable, Entry entry );  // добавить строку
```

[Полный разбор реализации](../LT.cpp/README.md#add) · [Строка 75 в исходнике](../../ZDN-2026/Project1/LT.h#L75)

### `GetEntry`

Читает строку ТЛ по номеру.

**Пример.** По номеру лексемы имени можно узнать её код и ссылку на ТИ.

#### Что принимает и что возвращает

- **`lextable`** — таблица.
- **`n`** — номер строки.
- **Результат.** Копию строки `LT::Entry`.

**Где используется.** Это способ получить одну лексему через интерфейс таблицы. В основном проходе модули часто читают массив напрямую.

#### Объявление

```cpp
Entry GetEntry ( LexTable& lextable, int n );  // получить строку
```

[Полный разбор реализации](../LT.cpp/README.md#getentry) · [Строка 76 в исходнике](../../ZDN-2026/Project1/LT.h#L76)

### `Delete`

Освобождает массив лексем после работы.

**Пример.** Освобождение удаляет рабочую память ТЛ, а протокол остаётся в файле.

#### Что принимает и что возвращает

- **`lextable`** — таблица, которую больше не нужно читать.
- **Результат.** `void`. Указатель очищается, счётчики сбрасываются.

**Где используется.** wmain вызывает после обработки исходника.

#### Объявление

```cpp
void Delete ( LexTable& lextable );            // удалить таблицу лексем
```

[Полный разбор реализации](../LT.cpp/README.md#delete) · [Строка 77 в исходнике](../../ZDN-2026/Project1/LT.h#L77)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#pragma once
#define LEXEMA_FIXSIZE   1            // фиксированный размер лексемы
#define LT_MAXSIZE       4096         // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX    0xffffffff   // нет элемента таблицы идентификаторов

//  лексемы ZDN-2026
#define LEX_TYPE        't'   // digit, letter, logic, text
#define LEX_ID          'i'   // идентификатор
#define LEX_LITERAL     'l'   // литерал
#define LEX_UNIT        'f'   // unit   (функция)
#define LEX_ACT         'a'   // act    (процедура)
#define LEX_ORIGIN      'm'   // origin (главный блок)
#define LEX_VAR         'd'   // var
```

- Ограничивает включение заголовка одним разом в пределах одного компилируемого файла.
- пустые строки для отделения частей кода.
- Задаёт код лексемы «тип данных». Значение `'t'`.
- Задаёт код лексемы «идентификатор». Значение `'i'`.
- Задаёт код лексемы «литерал». Значение `'l'`.
- Задаёт код лексемы «функция unit». Значение `'f'`.
- Задаёт код лексемы «процедура act». Значение `'a'`.
- Задаёт код лексемы «главный блок origin». Значение `'m'`.
- Задаёт код лексемы «объявление var». Значение `'d'`.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/LT.h#L1-L13)

#### Блок 2. Подключаем объявления и правила для файла

```cpp
#define LEX_SET         's'   // set
#define LEX_RUN         'x'   // run
#define LEX_SPIN        'w'   // spin
#define LEX_CHECK       'k'   // check
#define LEX_OTHER       'o'   // other
#define LEX_GIVE        'r'   // give
#define LEX_ASK         'g'   // ask
#define LEX_SHOW        'p'   // show
#define LEX_SHOWLINE    'e'   // showline
#define LEX_LOOP        'q'   // loop
#define LEX_FROM        'h'   // from
#define LEX_TO          'j'   // to
#define LEX_CHOOSE      'z'   // choose
```

- Задаёт код лексемы «присваивание set». Значение `'s'`.
- Задаёт код лексемы «вызов процедуры run». Значение `'x'`.
- Задаёт код лексемы «цикл spin». Значение `'w'`.
- Задаёт код лексемы «условие check». Значение `'k'`.
- Задаёт код лексемы «ветка other». Значение `'o'`.
- Задаёт код лексемы «возврат give». Значение `'r'`.
- Задаёт код лексемы «ввод ask». Значение `'g'`.
- Задаёт код лексемы «вывод show». Значение `'p'`.
- Задаёт код лексемы «вывод showline». Значение `'e'`.
- Задаёт код лексемы «цикл loop». Значение `'q'`.
- Задаёт код лексемы «слово from». Значение `'h'`.
- Задаёт код лексемы «слово to». Значение `'j'`.
- Задаёт код лексемы «оператор choose». Значение `'z'`.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/LT.h#L14-L26)

#### Блок 3. Подключаем объявления и правила для файла

```cpp
#define LEX_WHEN        'v'   // when
#define LEX_COMPARE     'c'   // equal, noteq, less, more, lesseq, moreeq
#define LEX_LOGICOP     'b'   // and, or
#define LEX_NOT         'n'   // not
#define LEX_END_UNIT    'U'   // </unit>
#define LEX_END_ACT     'A'   // </act>
#define LEX_END_ORIGIN  'M'   // </origin>
#define LEX_END_SPIN    'W'   // </spin>
#define LEX_END_CHECK   'K'   // </check>
#define LEX_END_LOOP    'Q'   // </loop>
#define LEX_END_CHOOSE  'Z'   // </choose>
#define LEX_TAGOPEN     '<'
#define LEX_TAGCLOSE    '>'
```

- Задаёт код лексемы «ветка when». Значение `'v'`.
- Задаёт код лексемы «операция сравнения». Значение `'c'`.
- Задаёт код лексемы «операция and/or». Значение `'b'`.
- Задаёт код лексемы «отрицание not». Значение `'n'`.
- Задаёт код лексемы «конец функции». Значение `'U'`.
- Задаёт код лексемы «конец процедуры». Значение `'A'`.
- Задаёт код лексемы «конец главного блока». Значение `'M'`.
- Задаёт код лексемы «конец цикла spin». Значение `'W'`.
- Задаёт код лексемы «конец check». Значение `'K'`.
- Задаёт код лексемы «конец loop». Значение `'Q'`.
- Задаёт код лексемы «конец choose». Значение `'Z'`.
- Задаёт код лексемы «знак <». Значение `'<'`.
- Задаёт код лексемы «знак >». Значение `'>'`.

[Строки 27–39 в исходнике](../../ZDN-2026/Project1/LT.h#L27-L39)

#### Блок 4. Подключаем объявления и правила для файла

```cpp
#define LEX_LBRACKET    '['
#define LEX_RBRACKET    ']'
#define LEX_ASSIGN      '='
#define LEX_COLON       ':'
#define LEX_COMMA       ','
#define LEX_LEFTHESIS   '('
#define LEX_RIGHTHESIS  ')'
#define LEX_PLUS        '+'
#define LEX_MINUS       '-'
#define LEX_STAR        '*'
#define LEX_DIRSLASH    '/'
#define LEX_REMAINDER   '%'

```

- Задаёт код лексемы «открывающая квадратная скобка». Значение `'['`.
- Задаёт код лексемы «закрывающая квадратная скобка». Значение `']'`.
- Задаёт код лексемы «присваивание». Значение `'='`.
- Задаёт код лексемы «двоеточие». Значение `':'`.
- Задаёт код лексемы «запятая». Значение `','`.
- Задаёт код лексемы «открывающая круглая скобка». Значение `'('`.
- Задаёт код лексемы «закрывающая круглая скобка». Значение `')'`.
- Задаёт код лексемы «сложение». Значение `'+'`.
- Задаёт код лексемы «вычитание». Значение `'-'`.
- Задаёт код лексемы «умножение». Значение `'*'`.
- Задаёт код лексемы «деление». Значение `'/'`.
- Задаёт код лексемы «остаток от деления». Значение `'%'`.

[Строки 40–52 в исходнике](../../ZDN-2026/Project1/LT.h#L40-L52)

#### Блок 5. Задаём поля для следующих этапов

```cpp
namespace LT                       // таблица лексем
{
    // уточнение для лексем c и b (поле sub)
    enum OPCODE { OP_NONE = 0, OP_EQUAL, OP_NOTEQ, OP_LESS, OP_MORE, OP_LESSEQ, OP_MOREEQ, OP_AND, OP_OR };

    struct Entry                   // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];   // лексема
        int  sn;                       // номер строки в исходном тексте
        int  pos;                      // позиция в строке
        int  idxTI;                    // индекс в таблице идентификаторов или LT_TI_NULLIDX
        int  sub;                      // для t – тип данных (IT::IDDATATYPE), для c и b – OPCODE
    };
```

- Объявляет тип, набор полей или псевдоним `enum OPCODE { OP_NONE = 0, OP_EQUAL, OP_NOTEQ, OP_LESS, OP_MORE, OP_LESSEQ, OP_MOREEQ, OP_AND, OP_OR }`.
- Объявляет тип, набор полей или псевдоним `struct Entry`. строка таблицы лексем
- Объявляет массив `lexema[LEXEMA_FIXSIZE]` с элементами типа `char`. `lexema` — код лексемы. О назначении в исходнике: лексема
- Объявляет `sn` типа `int`. `sn` — строка в исходнике. О назначении в исходнике: номер строки в исходном тексте
- Объявляет `pos` типа `int`. `pos` — текущая позиция. О назначении в исходнике: позиция в строке
- Объявляет `idxTI` типа `int`. `idxTI` — индекс записи в ТИ. О назначении в исходнике: индекс в таблице идентификаторов или LT_TI_NULLIDX
- Объявляет `sub` типа `int`. `sub` — уточняющий код лексемы. О назначении в исходнике: для t – тип данных (IT::IDDATATYPE), для c и b – OPCODE

[Строки 53–65 в исходнике](../../ZDN-2026/Project1/LT.h#L53-L65)

#### Блок 6. Задаём поля для следующих этапов

```cpp

struct LexTable                // экземпляр таблицы лексем
{
    int    maxsize;
    int    size;
    Entry* table;
};

```

- Объявляет тип, набор полей или псевдоним `struct LexTable`. экземпляр таблицы лексем
- Объявляет `maxsize` типа `int`. `maxsize` — максимальное число элементов.
- Объявляет `table` типа `Entry`. `table` — указатель на массив записей.
- пустые строки для отделения частей кода.

[Строки 66–73 в исходнике](../../ZDN-2026/Project1/LT.h#L66-L73)

## Имена и переменные

- **`lextable`** — таблица лексем.

- **`idxTI`** — индекс записи в ТИ.
- **`lexema`** — код лексемы.
- **`maxsize`** — максимальное число элементов.

- **`pos`** — текущая позиция.
- **`sn`** — строка в исходнике.
- **`sub`** — уточняющий код лексемы.
- **`table`** — указатель на массив записей.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#pragma once
#define LEXEMA_FIXSIZE   1            // фиксированный размер лексемы
#define LT_MAXSIZE       4096         // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX    0xffffffff   // нет элемента таблицы идентификаторов

//  лексемы ZDN-2026
#define LEX_TYPE        't'   // digit, letter, logic, text
#define LEX_ID          'i'   // идентификатор
#define LEX_LITERAL     'l'   // литерал
#define LEX_UNIT        'f'   // unit   (функция)
#define LEX_ACT         'a'   // act    (процедура)
#define LEX_ORIGIN      'm'   // origin (главный блок)
#define LEX_VAR         'd'   // var
#define LEX_SET         's'   // set
#define LEX_RUN         'x'   // run
#define LEX_SPIN        'w'   // spin
#define LEX_CHECK       'k'   // check
#define LEX_OTHER       'o'   // other
#define LEX_GIVE        'r'   // give
#define LEX_ASK         'g'   // ask
#define LEX_SHOW        'p'   // show
#define LEX_SHOWLINE    'e'   // showline
#define LEX_LOOP        'q'   // loop
#define LEX_FROM        'h'   // from
#define LEX_TO          'j'   // to
#define LEX_CHOOSE      'z'   // choose
#define LEX_WHEN        'v'   // when
#define LEX_COMPARE     'c'   // equal, noteq, less, more, lesseq, moreeq
#define LEX_LOGICOP     'b'   // and, or
#define LEX_NOT         'n'   // not
#define LEX_END_UNIT    'U'   // </unit>
#define LEX_END_ACT     'A'   // </act>
#define LEX_END_ORIGIN  'M'   // </origin>
#define LEX_END_SPIN    'W'   // </spin>
#define LEX_END_CHECK   'K'   // </check>
#define LEX_END_LOOP    'Q'   // </loop>
#define LEX_END_CHOOSE  'Z'   // </choose>
#define LEX_TAGOPEN     '<'
#define LEX_TAGCLOSE    '>'
#define LEX_LBRACKET    '['
#define LEX_RBRACKET    ']'
#define LEX_ASSIGN      '='
#define LEX_COLON       ':'
#define LEX_COMMA       ','
#define LEX_LEFTHESIS   '('
#define LEX_RIGHTHESIS  ')'
#define LEX_PLUS        '+'
#define LEX_MINUS       '-'
#define LEX_STAR        '*'
#define LEX_DIRSLASH    '/'
#define LEX_REMAINDER   '%'

namespace LT                       // таблица лексем
{
    // уточнение для лексем c и b (поле sub)
    enum OPCODE { OP_NONE = 0, OP_EQUAL, OP_NOTEQ, OP_LESS, OP_MORE, OP_LESSEQ, OP_MOREEQ, OP_AND, OP_OR };

    struct Entry                   // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];   // лексема
        int  sn;                       // номер строки в исходном тексте
        int  pos;                      // позиция в строке
        int  idxTI;                    // индекс в таблице идентификаторов или LT_TI_NULLIDX
        int  sub;                      // для t – тип данных (IT::IDDATATYPE), для c и b – OPCODE
    };

    struct LexTable                // экземпляр таблицы лексем
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    LexTable Create ( int size );                  // создать таблицу лексем
    void Add ( LexTable& lextable, Entry entry );  // добавить строку
    Entry GetEntry ( LexTable& lextable, int n );  // получить строку
    void Delete ( LexTable& lextable );            // удалить таблицу лексем
}
```

</details>

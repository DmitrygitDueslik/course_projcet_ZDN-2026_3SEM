# Log.cpp

Отвечает за содержимое протокола трансляции.

[Открыть исходный файл](../../ZDN-2026/Project1/Log.cpp)

## Функции файла

[`getlog`](#getlog) · [`WriteLine` — обычные строки](#writeline--обычные-строки) · [`WriteLine` — широкие строки](#writeline--широкие-строки) · [`WriteLog`](#writelog) · [`WriteParm`](#writeparm) · [`WriteIn`](#writein) · [`WriteError`](#writeerror) · [`Close`](#close) · [`WriteLT`](#writelt) · [`WriteIT`](#writeit)

### `getlog`

Открывает файл протокола.

**Пример.** Для `control.txt` путь по умолчанию обычно `control.txt.log`.

#### Что принимает и что возвращает

- **`logfile`** — путь, куда писать.
- **Результат.** Объект `LOG` с открытым потоком либо ошибку открытия.

**Где используется.** wmain использует один и тот же протокол на всех этапах.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
LOG getlog ( wchar_t* logfile )
{
    LOG log;

    // Конвертируем wchar_t* в char*
    char filename[1024];
    size_t converted = 0;
    wcstombs_s ( &converted, filename, 1024, logfile, _TRUNCATE );

    log.stream.open ( filename, std::ios::out | std::ios::trunc );
```

- Объявляет `log` типа `LOG`. `log` — протокол текущего запуска.
- Объявляет массив `filename[1024]` с элементами типа `char`.
- Объявляет `converted` типа `size_t`.
- Выполняет вызов `wcstombs_s` с аргументами `&converted, filename, 1024, logfile, _TRUNCATE`.

[Строки 5–14 в исходнике](../../ZDN-2026/Project1/Log.cpp#L5-L14)

#### Блок 2. Сообщаем, почему обработку нужно остановить

```cpp
    if ( !log.stream.is_open ( ) ) {
        throw ERROR_THROW ( 112 );
    }
    log.isOpen = true;
    return log;
}
```

- Проверяет условие `!log.stream.is_open ( )`. Здесь `log` — протокол текущего запуска.
- Передаёт исключение обработчику. Объект создаёт `ERROR_THROW ( 112 )`.
- Записывает `true` в `log.isOpen`.
- Главная функция получает поток вместе с признаком открытия и может передавать их всем функциям протокола одним аргументом.
- Код 112 объясняет причину остановки. Поток протокола не удалось открыть.

[Строки 15–20 в исходнике](../../ZDN-2026/Project1/Log.cpp#L15-L20)

### `WriteLine` — обычные строки

Собирает строку протокола из узких строк.

**Пример.** Строка `Семантический анализ выполнен без ошибок` попадает в один ряд протокола.

#### Что принимает и что возвращает

- **`log`** — протокол.
- **`str`** — первый фрагмент.
- **`...`** — последующие фрагменты до пустой строки.
- **Результат.** `void`. Записывает собранную строку в поток.

**Где используется.** wmain использует при сообщении об окончании этапа.

#### Блок 1. Продвигаем чтение до границы участка

```cpp
void WriteLine ( LOG& log, const char* str, ... )
{
    if ( log.isOpen ) {
        va_list args;
        va_start ( args, str );
        const char* part = str;
        while ( part != nullptr && part[0] != '\0' ) {
            log.stream << part;
            part = va_arg ( args, const char* );
        }
        va_end ( args );
        log.stream << std::endl;
    }
}
```

- Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.
- Объявляет `args` типа `va_list`. `args` — в списке переменных аргументов — указатель обхода. при вызове в ПОЛИЗ — число запятых.
- Начинает обход переменных аргументов после последнего именованного.
- **`part`** — текущий текстовый фрагмент для добавления в строку протокола.
- Повторяет действия при условии `part != nullptr && part[0] != '\0'`.
- Передаёт данные в поток `log.stream`.
- После этой строки `part` получает `va_arg ( args, const char* )`. Дальше `part` читается как текущий текстовый фрагмент для добавления в строку протокола.
- Завершает обход переменных аргументов.

[Строки 22–35 в исходнике](../../ZDN-2026/Project1/Log.cpp#L22-L35)

### `WriteLine` — широкие строки

Собирает строку протокола из широких строк.

**Пример.** Узкая и широкая перегрузки различаются типом первого текстового аргумента.

#### Что принимает и что возвращает

- **`log`** — протокол.
- **`str`** — первый широкий фрагмент.
- **`...`** — следующие широкие фрагменты до пустой строки.
- **Результат.** `void`. Записывает преобразованный текст в поток.

**Где используется.** Эта перегрузка доступна вызывающим местам с `wchar_t`.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
void WriteLine ( LOG& log, const wchar_t* str, ... )
{
    if ( log.isOpen ) {
        va_list args;
        va_start ( args, str );
        char buffer[1024];
        const wchar_t* part = str;
```

- Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.
- Объявляет `args` типа `va_list`. `args` — в списке переменных аргументов — указатель обхода. при вызове в ПОЛИЗ — число запятых.
- Начинает обход переменных аргументов после последнего именованного.
- Объявляет массив `buffer[1024]` с элементами типа `char`. `buffer` — буфер результата.
- **`part`** — текущий текстовый фрагмент для добавления в строку протокола.

[Строки 37–43 в исходнике](../../ZDN-2026/Project1/Log.cpp#L37-L43)

#### Блок 2. Продвигаем чтение до границы участка

```cpp
        while ( part != nullptr && part[0] != L'\0' ) {
            size_t converted = 0;
            wcstombs_s ( &converted, buffer, 1024, part, _TRUNCATE );
            log.stream << buffer;
            part = va_arg ( args, const wchar_t* );
        }
        va_end ( args );
        log.stream << std::endl;
    }
}
```

- Повторяет действия при условии `part != nullptr && part[0] != L'\0'`.
- Объявляет `converted` типа `size_t`.
- Выполняет вызов `wcstombs_s` с аргументами `&converted, buffer, 1024, part, _TRUNCATE`.
- Передаёт данные в поток `log.stream`.
- После этой строки `part` получает `va_arg ( args, const wchar_t* )`. Дальше `part` читается как текущий текстовый фрагмент для добавления в строку протокола.
- Завершает обход переменных аргументов.

[Строки 44–53 в исходнике](../../ZDN-2026/Project1/Log.cpp#L44-L53)

### `WriteLog`

Добавляет заголовок с датой и временем.

**Пример.** Повторный запуск оставит заголовок с текущим временем.

#### Что принимает и что возвращает

- **`log`** — открытый протокол.
- **Результат.** `void`. В начале протокола появляется строка с временем.

**Где используется.** wmain вызывает сразу после открытия протокола.

#### Блок 1. Задаём поля для следующих этапов

```cpp
void WriteLog ( LOG& log )
{
    if ( log.isOpen ) {
        time_t now = time ( 0 );
        struct tm tstruct;
        localtime_s ( &tstruct, &now );
        char buf[80];
        strftime ( buf, sizeof ( buf ), "Протокол от %Y-%m-%d %X", &tstruct );
        log.stream << buf << std::endl;
    }
}
```

- Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.
- Объявляет `now` типа `time_t`.
- Объявляет тип, набор полей или псевдоним `struct tm tstruct`.
- Выполняет вызов `localtime_s` с аргументами `&tstruct, &now`.
- Объявляет массив `buf[80]` с элементами типа `char`. `buf` — временный буфер.
- Выполняет вызов `strftime` с аргументами `buf, sizeof ( buf ), "Протокол от %Y-%m-%d %X", &tstruct`.
- Передаёт данные в поток `log.stream`.

[Строки 55–65 в исходнике](../../ZDN-2026/Project1/Log.cpp#L55-L65)

### `WriteParm`

Записывает все полученные при запуске параметры.

**Пример.** При `-all` по протоколу видно, что включились вывод таблиц, трасса и ПОЛИЗ.

#### Что принимает и что возвращает

- **`log`** — куда писать.
- **`parm`** — пути и флаги, которые разобрал getparm.
- **Результат.** `void`. В протоколе видны пути и включённые флаги.

**Где используется.** wmain вызывает перед чтением входного файла.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
void WriteParm ( LOG& log, Parm::PARM& parm )
{
    if ( !log.isOpen )return;
    char in[PARM_MAX_SIZE], out[PARM_MAX_SIZE], lg[PARM_MAX_SIZE];
    size_t conv = 0;
    wcstombs_s ( &conv, in, PARM_MAX_SIZE, parm.in, _TRUNCATE );
    wcstombs_s ( &conv, out, PARM_MAX_SIZE, parm.out, _TRUNCATE );
    wcstombs_s ( &conv, lg, PARM_MAX_SIZE, parm.log, _TRUNCATE );
    log.stream << "---- Параметры ----" << std::endl;
    log.stream << "-in:    " << in << std::endl;
    log.stream << "-out:   " << out << std::endl;
    log.stream << "-log:   " << lg << std::endl;
    log.stream << "-lex:   " << (parm.lex ? "да" : "нет") << std::endl;
```

- Проверяет условие `!log.isOpen`. Завершает функцию. Протокол закрыт или ещё не открыт. Функция возвращаемого значения не имеет и прекращает работу до обращения к потоку.
- Объявляет массив `in[PARM_MAX_SIZE]` с элементами типа `char`. `in` — прочитанный вход.
- Объявляет `conv` типа `size_t`.
- Выполняет вызов `wcstombs_s` с аргументами `&conv, in, PARM_MAX_SIZE, parm.in, _TRUNCATE`.
- Выполняет вызов `wcstombs_s` с аргументами `&conv, out, PARM_MAX_SIZE, parm.out, _TRUNCATE`.
- Выполняет вызов `wcstombs_s` с аргументами `&conv, lg, PARM_MAX_SIZE, parm.log, _TRUNCATE`.
- Передаёт данные в поток `log.stream`.

[Строки 67–79 в исходнике](../../ZDN-2026/Project1/Log.cpp#L67-L79)

#### Блок 2. Завершаем работу функции

```cpp
    log.stream << "-id:    " << (parm.id ? "да" : "нет") << std::endl;
    log.stream << "-trace: " << (parm.trace ? "да" : "нет") << std::endl;
    log.stream << "-rpn:   " << (parm.rpn ? "да" : "нет") << std::endl;
}
```

Передаёт данные в поток `log.stream`.

[Строки 80–83 в исходнике](../../ZDN-2026/Project1/Log.cpp#L80-L83)

### `WriteIn`

Записывает статистику входного файла.

**Пример.** После чтения видны сведения о количестве строк исходника.

#### Что принимает и что возвращает

- **`log`** — протокол.
- **`in`** — прочитанный текст и счётчики.
- **Результат.** `void`. Печатает размер, число строк и пропусков.

**Где используется.** wmain вызывает после getin.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
void WriteIn ( LOG& log, In::IN& in )
{
    if ( log.isOpen ) {
        log.stream << "Входные данные:" << std::endl;
        log.stream << "  Размер: " << in.size << std::endl;
        log.stream << "  Строк: " << in.lines << std::endl;
        log.stream << "  Пропущено: " << in.ignor << std::endl;
    }
}
```

Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.

Передаёт данные в поток `log.stream`.

[Строки 85–93 в исходнике](../../ZDN-2026/Project1/Log.cpp#L85-L93)

### `WriteError`

Записывает подготовленное сообщение.

**Пример.** При ошибке 304 записывает сообщение о неизвестном имени и, если этап передал их, номер строки и позицию.

#### Что принимает и что возвращает

- **`log`** — открытый протокол.
- **`err`** — код, сообщение и при наличии координаты ошибки.
- **Результат.** `void`. Записывает в протокол то, что получил от этапа проверки.

**Где используется.** `wmain` вызывает из обработчика ошибки.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
void WriteError ( LOG& log, Error::ERROR& err )
{
    if ( log.isOpen ) {
        log.stream << "Ошибка " << err.id << ": " << err.message;
        if ( err.inext.line >= 0 ) {
            log.stream << " (строка " << err.inext.line
                << ", позиция " << err.inext.col << ")";
        }
        log.stream << std::endl;
    }
    else {
        std::cout << "Ошибка " << err.id << ": " << err.message << std::endl;
```

- Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.
- Передаёт данные в поток `log.stream`.
- Проверяет условие `err.inext.line >= 0`. Здесь `err` — структура ошибки, `inext` — дополнительные координаты ошибки в исходнике, `line` — номер строки.
- Передаёт данные в поток ``.
- Выполняет ветку при ложности предыдущего условия.
- Передаёт данные в поток `std::cout`.

[Строки 95–106 в исходнике](../../ZDN-2026/Project1/Log.cpp#L95-L106)

#### Блок 2. Проверяем условие перед следующим действием

```cpp
        if ( err.inext.line >= 0 ) {
            std::cout << "Строка: " << err.inext.line
                << ", Позиция: " << err.inext.col << std::endl;
        }
    }
}
```

- Проверяет условие `err.inext.line >= 0`. Здесь `err` — структура ошибки, `inext` — дополнительные координаты ошибки в исходнике, `line` — номер строки.
- Передаёт данные в поток `std::cout`.
- Передаёт данные в поток ``.

[Строки 107–112 в исходнике](../../ZDN-2026/Project1/Log.cpp#L107-L112)

### `Close`

Закрывает протокол, если он открыт.

**Пример.** Закрытие завершает запись данных в файл.

#### Что принимает и что возвращает

- **`log`** — объект открытого или уже закрытого протокола.
- **Результат.** `void`. Закрывает поток и обновляет признак открытия.

**Где используется.** wmain закрывает протокол после выполнения и в обработчике ошибки.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
void Close ( LOG& log )
{
    if ( log.isOpen ) {
        log.stream.close ( );
        log.isOpen = false;
    }
}
```

Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.

Записывает `false` в `log.isOpen`.

[Строки 114–120 в исходнике](../../ZDN-2026/Project1/Log.cpp#L114-L120)

### `WriteLT`

Выводит лексемы по строкам исходника.

**Пример.** После ПОЛИЗ в последовательности видны служебные `@` и `#`.

#### Что принимает и что возвращает

- **`log`** — протокол.
- **`lt`** — таблица лексем.
- **Результат.** `void`. Записывает последовательность кодов лексем.

**Где используется.** wmain может вызывать до и после польской записи.

#### Блок 1. Продвигаем чтение до границы участка

```cpp
void WriteLT ( LOG& log, LT::LexTable& lt )
{
    if ( !log.isOpen ) return;

    log.stream << "Таблица лексем:" << std::endl;

    int i = 0;
    while ( i < lt.size ) {
        int currentLine = lt.table[i].sn;

        if ( currentLine < 10 ) log.stream << "0";
        log.stream << currentLine << " ";

```

- Проверяет условие `!log.isOpen`. Завершает функцию. Протокол закрыт или ещё не открыт. Функция возвращаемого значения не имеет и прекращает работу до обращения к потоку.
- Передаёт данные в поток `log.stream`.
- **`i`** — номер строки таблицы, которую сейчас печатаем.
- Повторяет действия при условии `i < lt.size`.
- Объявляет `currentLine` типа `int`.
- Проверяет условие `currentLine < 10`. Передаёт данные в поток `log.stream`.

[Строки 121–133 в исходнике](../../ZDN-2026/Project1/Log.cpp#L121-L133)

#### Блок 2. Продвигаем чтение до границы участка

```cpp
        while ( i < lt.size && lt.table[i].sn == currentLine ) {
            log.stream << lt.table[i].lexema[0];
            i++;
        }

        log.stream << std::endl;
    }
}
```

- Повторяет действия при условии `i < lt.size && lt.table[i].sn == currentLine`.
- Передаёт данные в поток `log.stream`.
- Увеличивает `i` на 1.

[Строки 134–141 в исходнике](../../ZDN-2026/Project1/Log.cpp#L134-L141)

### `WriteIT`

Печатает имена, виды, типы и значения.

**Пример.** У массива `a` можно увидеть тип элемента и число элементов.

#### Что принимает и что возвращает

- **`log`** — протокол.
- **`it`** — таблица идентификаторов.
- **Результат.** `void`. Добавляет читаемую таблицу в лог.

**Где используется.** writeTables вызывает при `-id` или `-all`.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
void WriteIT ( LOG& log, IT::IdTable& it )
{
    if ( !log.isOpen ) return;
    static const char* types[] = { "-", "digit", "letter", "logic", "text" };
    static const char* kinds[] = { "-", "переменная", "функция", "параметр", "литерал",
                                   "массив", "процедура", "не объявлен" };
    log.stream << "---- Таблица идентификаторов ----" << std::endl;
    log.stream << std::left
        << std::setw ( 5 ) << "№" << std::setw ( 10 ) << "Имя" << std::setw ( 10 ) << "Область"
        << std::setw ( 13 ) << "Вид" << std::setw ( 8 ) << "Тип" << std::setw ( 8 ) << "Лексема"
        << "Значение" << std::endl;
```

- Проверяет условие `!log.isOpen`. Завершает функцию. Протокол закрыт или ещё не открыт. Функция возвращаемого значения не имеет и прекращает работу до обращения к потоку.
- Объявляет массив `types[]` с элементами типа `char`.
- Объявляет массив `kinds[]` с элементами типа `char`.
- Продолжает строковый литерал. В C++ соседние строковые литералы соединяются.
- Передаёт данные в поток `log.stream`.
- Передаёт данные в поток ``.

[Строки 143–153 в исходнике](../../ZDN-2026/Project1/Log.cpp#L143-L153)

#### Блок 2. Выбираем обработку очередного варианта

```cpp
for ( int i = 0; i < it.size; i++ ) {
    IT::Entry& e = it.table[i];
    log.stream << std::setw ( 5 ) << i
        << std::setw ( 10 ) << (e.idtype == IT::L ? "-" : e.id)
        << std::setw ( 10 ) << (e.scope[0] ? e.scope : "-")
        << std::setw ( 13 ) << kinds[e.idtype]
        << std::setw ( 8 ) << types[e.iddatatype]
        << std::setw ( 8 ) << e.idxfirstLE;
    switch ( e.idtype ) {
        case IT::L:
            switch ( e.iddatatype ) {
                case IT::DIGIT:
                    log.stream << e.value.vint;
                    break;
```

- Цикл начинает с `int i = 0`, проверяет `i < it.size` и выполняет после итерации `i++`.
- **`e`** — печатаемая запись с типом или координатами.
- Передаёт данные в поток `log.stream`.
- Передаёт данные в поток ``.
- Выбирает ветку по значению `e.idtype`.
- Выбирает ветку по значению `e.iddatatype`.

[Строки 154–167 в исходнике](../../ZDN-2026/Project1/Log.cpp#L154-L167)

#### Блок 3. Ветка `IT`

```cpp
        case IT::LOGIC:
            log.stream << (e.value.vint ? "true" : "false");
            break;
        case IT::LETTER:
            log.stream << "'" << e.value.vstr.str << "'";
            break;
        default:
            log.stream << "\"" << e.value.vstr.str << "\"";
            break;
    }
    break;
case IT::A:
    log.stream << "размер " << e.arrsize;
    break;
```

Передаёт данные в поток `log.stream`.

[Строки 168–181 в исходнике](../../ZDN-2026/Project1/Log.cpp#L168-L181)

#### Блок 4. Ветка `IT`

```cpp
            case IT::F:
            case IT::R:
                log.stream << "параметров " << e.nparams;
                if ( e.lib ) log.stream << ", библиотека";
                break;
            default:
                break;
        }
        log.stream << std::endl;
    }
    log.stream << std::right << "Всего строк: " << it.size << std::endl;
}
```

Передаёт данные в поток `log.stream`.

Проверяет условие `e.lib`. Передаёт данные в поток `log.stream`.

[Строки 182–193 в исходнике](../../ZDN-2026/Project1/Log.cpp#L182-L193)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#include "Header.h"

namespace Log
{
```

Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.

пустые строки для отделения частей кода.

[Строки 1–4 в исходнике](../../ZDN-2026/Project1/Log.cpp#L1-L4)

## Имена и переменные

- **`log`** — протокол текущего запуска.

- **`isOpen`** — признак открытого протокола.
- **`err`** — структура ошибки.
- **`i`** — индекс прохода.
- **`args`** — в списке переменных аргументов — указатель обхода. при вызове в ПОЛИЗ — число запятых.
- **`parm`** — параметры запуска.
- **`in`** — прочитанный вход.
- **`inext`** — дополнительные координаты ошибки в исходнике.
- **`lt`** — таблица лексем.

- **`it`** — таблица идентификаторов.
- **`line`** — номер строки.
- **`table`** — указатель на массив записей.
- **`value`** — значение, с которым работает текущий участок.
- **`buf`** — временный буфер.
- **`buffer`** — буфер результата.
- **`idtype`** — вид записи ТИ.
- **`col`** — номер столбца.
- **`iddatatype`** — тип значения.
- **`logfile`** — путь к файлу протокола.
- **`message`** — текст сообщения.
- **`sn`** — строка в исходнике.
- **`vint`** — числовое значение литерала.
- **`vstr`** — поле строкового или символьного значения.
- **`arrsize`** — размер массива в элементах.
- **`idxfirstLE`** — позиция первого вхождения в ТЛ.
- **`ignor`** — число проигнорированных байтов.
- **`left`** — левый операнд.
- **`lex`** — код текущей лексемы.
- **`lexema`** — код лексемы.
- **`lines`** — число строк.
- **`nparams`** — число параметров.
- **`right`** — правый операнд.
- **`scope`** — область видимости имени.
- **`trace`** — поток трассировки.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"

namespace Log
{
    LOG getlog ( wchar_t* logfile )
    {
        LOG log;

        // Конвертируем wchar_t* в char*
        char filename[1024];
        size_t converted = 0;
        wcstombs_s ( &converted, filename, 1024, logfile, _TRUNCATE );

        log.stream.open ( filename, std::ios::out | std::ios::trunc );
        if ( !log.stream.is_open ( ) ) {
            throw ERROR_THROW ( 112 );
        }
        log.isOpen = true;
        return log;
    }

    void WriteLine ( LOG& log, const char* str, ... )
    {
        if ( log.isOpen ) {
            va_list args;
            va_start ( args, str );
            const char* part = str;
            while ( part != nullptr && part[0] != '\0' ) {
                log.stream << part;
                part = va_arg ( args, const char* );
            }
            va_end ( args );
            log.stream << std::endl;
        }
    }

    void WriteLine ( LOG& log, const wchar_t* str, ... )
    {
        if ( log.isOpen ) {
            va_list args;
            va_start ( args, str );
            char buffer[1024];
            const wchar_t* part = str;
            while ( part != nullptr && part[0] != L'\0' ) {
                size_t converted = 0;
                wcstombs_s ( &converted, buffer, 1024, part, _TRUNCATE );
                log.stream << buffer;
                part = va_arg ( args, const wchar_t* );
            }
            va_end ( args );
            log.stream << std::endl;
        }
    }

    void WriteLog ( LOG& log )
    {
        if ( log.isOpen ) {
            time_t now = time ( 0 );
            struct tm tstruct;
            localtime_s ( &tstruct, &now );
            char buf[80];
            strftime ( buf, sizeof ( buf ), "Протокол от %Y-%m-%d %X", &tstruct );
            log.stream << buf << std::endl;
        }
    }

    void WriteParm ( LOG& log, Parm::PARM& parm )
    {
        if ( !log.isOpen )return;
        char in[PARM_MAX_SIZE], out[PARM_MAX_SIZE], lg[PARM_MAX_SIZE];
        size_t conv = 0;
        wcstombs_s ( &conv, in, PARM_MAX_SIZE, parm.in, _TRUNCATE );
        wcstombs_s ( &conv, out, PARM_MAX_SIZE, parm.out, _TRUNCATE );
        wcstombs_s ( &conv, lg, PARM_MAX_SIZE, parm.log, _TRUNCATE );
        log.stream << "---- Параметры ----" << std::endl;
        log.stream << "-in:    " << in << std::endl;
        log.stream << "-out:   " << out << std::endl;
        log.stream << "-log:   " << lg << std::endl;
        log.stream << "-lex:   " << (parm.lex ? "да" : "нет") << std::endl;
        log.stream << "-id:    " << (parm.id ? "да" : "нет") << std::endl;
        log.stream << "-trace: " << (parm.trace ? "да" : "нет") << std::endl;
        log.stream << "-rpn:   " << (parm.rpn ? "да" : "нет") << std::endl;
    }

    void WriteIn ( LOG& log, In::IN& in )
    {
        if ( log.isOpen ) {
            log.stream << "Входные данные:" << std::endl;
            log.stream << "  Размер: " << in.size << std::endl;
            log.stream << "  Строк: " << in.lines << std::endl;
            log.stream << "  Пропущено: " << in.ignor << std::endl;
        }
    }

    void WriteError ( LOG& log, Error::ERROR& err )
    {
        if ( log.isOpen ) {
            log.stream << "Ошибка " << err.id << ": " << err.message;
            if ( err.inext.line >= 0 ) {
                log.stream << " (строка " << err.inext.line
                    << ", позиция " << err.inext.col << ")";
            }
            log.stream << std::endl;
        }
        else {
            std::cout << "Ошибка " << err.id << ": " << err.message << std::endl;
            if ( err.inext.line >= 0 ) {
                std::cout << "Строка: " << err.inext.line
                    << ", Позиция: " << err.inext.col << std::endl;
            }
        }
    }

    void Close ( LOG& log )
    {
        if ( log.isOpen ) {
            log.stream.close ( );
            log.isOpen = false;
        }
    }
    void WriteLT ( LOG& log, LT::LexTable& lt )
    {
        if ( !log.isOpen ) return;

        log.stream << "Таблица лексем:" << std::endl;

        int i = 0;
        while ( i < lt.size ) {
            int currentLine = lt.table[i].sn;

            if ( currentLine < 10 ) log.stream << "0";
            log.stream << currentLine << " ";

            while ( i < lt.size && lt.table[i].sn == currentLine ) {
                log.stream << lt.table[i].lexema[0];
                i++;
            }

            log.stream << std::endl;
        }
    }

    void WriteIT ( LOG& log, IT::IdTable& it )
    {
        if ( !log.isOpen ) return;
        static const char* types[] = { "-", "digit", "letter", "logic", "text" };
        static const char* kinds[] = { "-", "переменная", "функция", "параметр", "литерал",
                                       "массив", "процедура", "не объявлен" };
        log.stream << "---- Таблица идентификаторов ----" << std::endl;
        log.stream << std::left
            << std::setw ( 5 ) << "№" << std::setw ( 10 ) << "Имя" << std::setw ( 10 ) << "Область"
            << std::setw ( 13 ) << "Вид" << std::setw ( 8 ) << "Тип" << std::setw ( 8 ) << "Лексема"
            << "Значение" << std::endl;
        for ( int i = 0; i < it.size; i++ ) {
            IT::Entry& e = it.table[i];
            log.stream << std::setw ( 5 ) << i
                << std::setw ( 10 ) << (e.idtype == IT::L ? "-" : e.id)
                << std::setw ( 10 ) << (e.scope[0] ? e.scope : "-")
                << std::setw ( 13 ) << kinds[e.idtype]
                << std::setw ( 8 ) << types[e.iddatatype]
                << std::setw ( 8 ) << e.idxfirstLE;
            switch ( e.idtype ) {
                case IT::L:
                    switch ( e.iddatatype ) {
                        case IT::DIGIT:
                            log.stream << e.value.vint;
                            break;
                        case IT::LOGIC:
                            log.stream << (e.value.vint ? "true" : "false");
                            break;
                        case IT::LETTER:
                            log.stream << "'" << e.value.vstr.str << "'";
                            break;
                        default:
                            log.stream << "\"" << e.value.vstr.str << "\"";
                            break;
                    }
                    break;
                case IT::A:
                    log.stream << "размер " << e.arrsize;
                    break;
                case IT::F:
                case IT::R:
                    log.stream << "параметров " << e.nparams;
                    if ( e.lib ) log.stream << ", библиотека";
                    break;
                default:
                    break;
            }
            log.stream << std::endl;
        }
        log.stream << std::right << "Всего строк: " << it.size << std::endl;
    }
}
```

</details>

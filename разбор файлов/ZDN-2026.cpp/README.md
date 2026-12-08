# ZDN-2026.cpp

Главная программа запускает все этапы и решает, когда можно переходить к следующему.

[Открыть исходный файл](../../ZDN-2026/Project1/ZDN-2026.cpp)

## Функции файла

[`writeTables`](#writetables) · [`wmain`](#wmain)

### `writeTables`

Записывает таблицы по выбранным флагам.

**Пример.** `-all` включает оба флага.

#### Что принимает и что возвращает

- **`log`** — открытый протокол.
- **`parm`** — флаги запуска. lt и it — таблицы лексем и имён.
- **Результат.** `void`. При `-lex` добавляет ТЛ в протокол, при `-id` добавляет ТИ.

**Где используется.** `wmain` вызывает после семантики или для диагностики при ошибке.

#### Блок 1. Завершаем работу функции

```cpp
static void writeTables ( Log::LOG& log, const Parm::PARM& parm, LT::LexTable& lt, IT::IdTable& it )
{
    if ( parm.lex ) Log::WriteLT ( log, lt );
    if ( parm.id ) Log::WriteIT ( log, it );
}
```

- Записывает переданные таблицы в открытый протокол с учётом флагов запуска.
- При включённом флаге -lex записывает таблицу лексем.
- При включённом флаге -id записывает таблицу идентификаторов.

[Строки 3–7 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L3-L7)

### `wmain`

Запускает транслятор.

**Пример.** Если синтаксис не прошёл, `wmain` записывает сообщение. До генератора дело не доходит.

#### Что принимает и что возвращает

- **`argc`** — сколько аргументов запуска.
- **`argv`** — сами аргументы, например `-in:control.txt` и `-all`.
- **Результат.** Код `0` при успехе или `1` при ошибке. По пути создаёт протокол и, если этапы прошли успешно, файл ASM.

**Где используется.** Операционная система получает код завершения. Протокол читает пользователь, а ASM можно собрать MASM.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
int wmain ( int argc, wchar_t* argv[] )
{
    setlocale ( LC_ALL, "Russian" );
    system ( "chcp 1251 > nul" );

    Log::LOG log;
    log.isOpen = false;
    Parm::PARM parm;
    parm.in[0] = L'\0';
    parm.out[0] = L'\0';
    parm.log[0] = L'\0';

    int result = 0;                                    // код возврата: 0 – успех, 1 – ошибка
```

- Выполняет вызов `setlocale` с аргументами `LC_ALL, "Russian"`.
- Выполняет вызов `system` с аргументами `"chcp 1251 > nul"`.
- Объявляет `log` типа `Log::LOG`. `log` — протокол текущего запуска.
- Записывает `false` в `log.isOpen`.
- Объявляет `parm` типа `Parm::PARM`. `parm` — параметры запуска.
- Записывает `L'\0'` в `parm.in[0]`.
- Записывает `L'\0'` в `parm.out[0]`.
- Записывает `L'\0'` в `parm.log[0]`.
- **`result`** — код завершения транслятора, который получит командная строка.

[Строки 9–21 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L9-L21)

#### Блок 2. Готовим данные и выполняем следующий шаг

```cpp

try {
    // 1. Обработка параметров
    parm = Parm::getparm ( argc, argv );

    // 2. Создание протокола
    log = Log::getlog ( parm.log );
    Log::WriteLog ( log );
    Log::WriteParm ( log, parm );

    // 3. Ввод исходного кода
```

- Записывает `Parm::getparm ( argc, argv )` в `parm`.
- Записывает `Log::getlog ( parm.log )` в `log`.
- Объявляет `WriteLog`. Записывает заголовок с датой и временем. Аргументы `log`.
- Объявляет `WriteParm`. Записывает имена файлов и активность флагов. Аргументы `log, parm`.

[Строки 22–32 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L22-L32)

#### Блок 3. Читаем исходник и заполняем таблицы

```cpp
In::IN in = In::getin ( parm.in );
Log::WriteIn ( log, in );

// 4. Лексический анализ
LT::LexTable lt = LT::Create ( LT_MAXSIZE );
IT::IdTable it = IT::Create ( TI_MAXSIZE );

Lexer::Scan ( in, lt, it );

std::cout << "Лексический анализ выполнен без ошибок" << std::endl;

```

Сначала `getin` возвращает буфер. `LT::Create` и `IT::Create` готовят две таблицы. `Scan` получает все три объекта и заполняет таблицы. Само чтение ещё не проверяет порядок лексем.

[Строки 33–43 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L33-L43)

#### Блок 4. Готовим данные и выполняем следующий шаг

```cpp
// 5. Синтаксический анализ
LEX::LEX lex;
lex.lextable = lt;
lex.idtable = it;

if ( parm.trace ) {
    MFST::trace = &log.stream;
    MFST_TRACE_START
}
MFST::Mfst mfst ( lex, GRB::getGreibach ( ) );
```

- Объявляет `lex` типа `LEX::LEX`. `lex` — код текущей лексемы.
- Записывает `lt` в `lex.lextable`.
- Записывает `it` в `lex.idtable`.
- Проверяет условие `parm.trace`. Здесь `parm` — параметры запуска, `trace` — поток трассировки.
- Записывает `&log.stream` в `MFST::trace`.

[Строки 44–53 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L44-L53)

#### Блок 5. Дальше идём только после синтаксиса

```cpp
bool syntaxOk = mfst.start ( );

if ( syntaxOk ) {
    Log::WriteLine ( log, "Синтаксический анализ выполнен без ошибок", "" );

    // 6. Семантический анализ (при ошибке бросает исключение, его ловит catch ниже)
    try {
        Semantic::Analyze ( lt, it );
    }
```

`mfst.start` сообщает, подходит ли последовательность лексем грамматике. При успехе семантика связывает имена и проверяет типы. Если она сообщает ошибку, внутренний обработчик успевает записать таблицы и снова выбрасывает ту же ошибку.

[Строки 54–62 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L54-L62)

#### Блок 6. Семантика и вывод таблиц

```cpp
catch ( const Error::ERROR& ) {
    writeTables ( log, parm, lt, it );
    throw;
}
writeTables ( log, parm, lt, it );
std::cout << "Лексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;
Log::WriteLine ( log, "Семантический анализ выполнен без ошибок", "" );
std::cout << "Семантический анализ выполнен без ошибок" << std::endl;

//// 7. Преобразование выражений в польскую запись (после семантики: таблица лексем изменяется)
if ( parm.rpn ) {
    Log::WriteLine ( log, "Выражения и польская запись:", "" );
    Polish::out = &log.stream;
}
```

- Перехватывает ошибку семантики, чтобы таблицы можно было посмотреть даже после неудачной проверки.
- Передаёт текущие ТЛ и ТИ в протокол. После семантики в них уже обновлены ссылки на имена.
- Передаёт ту же ошибку наружу, где будут записаны её код и координаты.
- Показывает число лексем и число строк ТИ после обработки временных записей.
- Объявляет `WriteLine`. Записывает строки в протокол. Пустая строка обозначает конец списка аргументов. Аргументы `log, "Семантический анализ выполнен без ошибок", ""`.
- Передаёт данные в поток `std::cout`.
- Проверяет условие `parm.rpn`. Здесь `parm` — параметры запуска.
- Объявляет `WriteLine`. Записывает строки в протокол. Пустая строка обозначает конец списка аргументов. Аргументы `log, "Выражения и польская запись:", ""`.
- Записывает `&log.stream` в `Polish::out`.

[Строки 63–76 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L63-L76)

#### Блок 7. Преобразуем выражения и запускаем генератор

```cpp
int exprCount = PolishAll ( lt, it );
if ( parm.lex ) {
    Log::WriteLine ( log, "После преобразования в ПОЛИЗ", "" );
    Log::WriteLT ( log, lt );
}
std::cout << "Выражений преобразовано в польскую запись: " << exprCount << std::endl;
const Generator::Result generated = Generator::Generate ( lt, it, parm.out );
```

До вызова `PolishAll` в протокол записана исходная таблица лексем, если включён её вывод. Преобразование меняет `lt`. При `-lex` или `-all` изменённая таблица тоже записывается в протокол. Генератор читает её и пишет MASM по адресу из `parm.out`.

[Строки 77–83 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L77-L83)

#### Блок 8. Проверяем условие перед следующим действием

```cpp
    if ( generated != Generator::Result::Success ) {
        const char* message = generated == Generator::Result::CannotWrite
            ? "Could not write -out file"
            : "The MASM generator does not support this program yet";
        Log::WriteLine ( log, message, "" );
        std::cerr << message << std::endl;
        result = 1;
    }
}
else {
    writeTables ( log, parm, lt, it );
    Log::WriteLine ( log, "Синтаксический анализ: обнаружены ошибки", "" );
    result = 1;
    char diag[MFST_DIAGN_MAXSIZE];
```

- Проверяет условие `generated != Generator::Result::Success`. Здесь `generated` — код результата генерации MASM.
- Объявляет `message` типа `char`. `message` — текст сообщения.
- Продолжает предыдущее условие, вывод или вычисление частью `? "Could not write -out file"`.
- Продолжает предыдущее условие, вывод или вычисление частью `: "The MASM generator does not support this program yet"`.
- Объявляет `WriteLine`. Записывает строки в протокол. Пустая строка обозначает конец списка аргументов. Аргументы `log, message, ""`.
- Передаёт данные в поток `std::cerr`.
- После этой строки `result` получает `1`. Дальше `result` читается как код завершения транслятора, который получит командная строка.
- Выполняет ветку при ложности предыдущего условия.
- Сохраняет таблицы лексера для диагностики, когда синтаксический разбор не прошёл.
- Объявляет `WriteLine`. Записывает строки в протокол. Пустая строка обозначает конец списка аргументов. Аргументы `log, "Синтаксический анализ: обнаружены ошибки", ""`.
- Объявляет массив `diag[MFST_DIAGN_MAXSIZE]` с элементами типа `char`.

[Строки 84–97 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L84-L97)

#### Блок 9. Перебираем исходные записи в порядке индексов

```cpp
    for ( short k = 0; k < MFST_DIAGN_NUMBER; k++ ) {
        mfst.getDiagnosis ( k, diag );
        if ( diag[0] != 0x00 )
            Log::WriteLine ( log, diag, "" );
    }
}

LT::Delete ( lt );
IT::Delete ( it );

delete[] in.text;

Log::Close ( log );
```

- Цикл начинает с `short k = 0`, проверяет `k < MFST_DIAGN_NUMBER` и выполняет после итерации `k++`.
- Вызывает `mfst.getDiagnosis`. Переводит сохранённый результат в сообщение со строкой и столбцом лексемы.
- Проверяет условие `diag[0] != 0x00`.
- Объявляет `WriteLine`. Записывает строки в протокол. Пустая строка обозначает конец списка аргументов. Аргументы `log, diag, ""`.
- Объявляет `Delete`. Освобождает массив и сбрасывает поля таблицы. Аргументы `lt`.
- Объявляет `Delete`. Освобождает массив и сбрасывает поля таблицы. Аргументы `it`.
- Освобождает память по указателю `in.text`.
- Объявляет `Close`. Закрывает ранее открытый поток. Аргументы `log`.

[Строки 98–110 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L98-L110)

#### Блок 10. Готовим данные и выполняем следующий шаг

```cpp
}
catch ( Error::ERROR e ) {
    result = 1;
    Log::WriteError ( log, e );
    if ( log.isOpen ) {
        std::cout << "Ошибка " << e.id << ": " << e.message;
        if ( e.inext.line >= 0 )
            std::cout << " (строка " << e.inext.line << ", позиция " << e.inext.col << ")";
        std::cout << std::endl;
    }
    Log::Close ( log );
}

```

- Принимает исключение типа `Error::ERROR e`.
- После этой строки `result` получает `1`. Дальше `result` читается как код завершения транслятора, который получит командная строка.
- Объявляет `WriteError`. Записывает код и описание ошибки, при наличии добавляет строку и столбец. Аргументы `log, e`.
- Проверяет условие `log.isOpen`. Здесь `log` — протокол текущего запуска, `isOpen` — признак открытого протокола.
- Передаёт данные в поток `std::cout`.
- Проверяет условие `e.inext.line >= 0`.
- Объявляет `Close`. Закрывает ранее открытый поток. Аргументы `log`.

[Строки 111–123 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L111-L123)

#### Блок 11. Передаём вызывающему коду результат проверки

```cpp
    if ( argc == 1 ) system ( "pause" );                // пауза только при запуске без параметров

    return result;
}
```

Проверяет условие `argc == 1`. Выполняет вызов `system` с аргументами `"pause"`.

Код процесса читает командная строка или скрипт тестов. В этой программе 0 означает успех, 1 означает ошибку разбора, генерации или другое обработанное исключение.

[Строки 124–127 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L124-L127)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#include "Header.h"

```

Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.

[Строки 1–2 в исходнике](../../ZDN-2026/Project1/ZDN-2026.cpp#L1-L2)

## Имена и переменные

- **`log`** — протокол текущего запуска.
- **`parm`** — параметры запуска.
- **`it`** — таблица идентификаторов.
- **`lt`** — таблица лексем.

- **`in`** — прочитанный вход.
- **`lex`** — код текущей лексемы.
- **`result`** — результат функции или код завершения.
- **`message`** — текст сообщения.
- **`argc`** — количество аргументов запуска вместе с именем программы.
- **`generated`** — код результата генерации MASM.
- **`argv`** — массив строк аргументов запуска.
- **`exprCount`** — число выражений, преобразованных в ПОЛИЗ.
- **`inext`** — дополнительные координаты ошибки в исходнике.
- **`isOpen`** — признак открытого протокола.

- **`line`** — номер строки.
- **`syntaxOk`** — признак успешного синтаксического разбора.
- **`trace`** — поток трассировки.
- **`col`** — номер столбца.
- **`idtable`** — таблица идентификаторов.
- **`lextable`** — таблица лексем.


<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"

static void writeTables ( Log::LOG& log, const Parm::PARM& parm, LT::LexTable& lt, IT::IdTable& it )
{
    if ( parm.lex ) Log::WriteLT ( log, lt );
    if ( parm.id ) Log::WriteIT ( log, it );
}

int wmain ( int argc, wchar_t* argv[] )
{
    setlocale ( LC_ALL, "Russian" );
    system ( "chcp 1251 > nul" );

    Log::LOG log;
    log.isOpen = false;
    Parm::PARM parm;
    parm.in[0] = L'\0';
    parm.out[0] = L'\0';
    parm.log[0] = L'\0';

    int result = 0;                                    // код возврата: 0 – успех, 1 – ошибка

    try {
        // 1. Обработка параметров
        parm = Parm::getparm ( argc, argv );

        // 2. Создание протокола
        log = Log::getlog ( parm.log );
        Log::WriteLog ( log );
        Log::WriteParm ( log, parm );

        // 3. Ввод исходного кода
        In::IN in = In::getin ( parm.in );
        Log::WriteIn ( log, in );

        // 4. Лексический анализ
        LT::LexTable lt = LT::Create ( LT_MAXSIZE );
        IT::IdTable it = IT::Create ( TI_MAXSIZE );

        Lexer::Scan ( in, lt, it );

        std::cout << "Лексический анализ выполнен без ошибок" << std::endl;

        // 5. Синтаксический анализ
        LEX::LEX lex;
        lex.lextable = lt;
        lex.idtable = it;

        if ( parm.trace ) {
            MFST::trace = &log.stream;
            MFST_TRACE_START
        }
        MFST::Mfst mfst ( lex, GRB::getGreibach ( ) );
        bool syntaxOk = mfst.start ( );

        if ( syntaxOk ) {
            Log::WriteLine ( log, "Синтаксический анализ выполнен без ошибок", "" );

            // 6. Семантический анализ (при ошибке бросает исключение, его ловит catch ниже)
            try {
                Semantic::Analyze ( lt, it );
            }
            catch ( const Error::ERROR& ) {
                writeTables ( log, parm, lt, it );
                throw;
            }
            writeTables ( log, parm, lt, it );
            std::cout << "Лексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;
            Log::WriteLine ( log, "Семантический анализ выполнен без ошибок", "" );
            std::cout << "Семантический анализ выполнен без ошибок" << std::endl;

            //// 7. Преобразование выражений в польскую запись (после семантики: таблица лексем изменяется)
            if ( parm.rpn ) {
                Log::WriteLine ( log, "Выражения и польская запись:", "" );
                Polish::out = &log.stream;
            }
            int exprCount = PolishAll ( lt, it );
            if ( parm.lex ) {
                Log::WriteLine ( log, "После преобразования в ПОЛИЗ", "" );
                Log::WriteLT ( log, lt );
            }
            std::cout << "Выражений преобразовано в польскую запись: " << exprCount << std::endl;
            const Generator::Result generated = Generator::Generate ( lt, it, parm.out );
            if ( generated != Generator::Result::Success ) {
                const char* message = generated == Generator::Result::CannotWrite
                    ? "Could not write -out file"
                    : "The MASM generator does not support this program yet";
                Log::WriteLine ( log, message, "" );
                std::cerr << message << std::endl;
                result = 1;
            }
        }
        else {
            writeTables ( log, parm, lt, it );
            Log::WriteLine ( log, "Синтаксический анализ: обнаружены ошибки", "" );
            result = 1;
            char diag[MFST_DIAGN_MAXSIZE];
            for ( short k = 0; k < MFST_DIAGN_NUMBER; k++ ) {
                mfst.getDiagnosis ( k, diag );
                if ( diag[0] != 0x00 )
                    Log::WriteLine ( log, diag, "" );
            }
        }

        LT::Delete ( lt );
        IT::Delete ( it );

        delete[] in.text;

        Log::Close ( log );
    }
    catch ( Error::ERROR e ) {
        result = 1;
        Log::WriteError ( log, e );
        if ( log.isOpen ) {
            std::cout << "Ошибка " << e.id << ": " << e.message;
            if ( e.inext.line >= 0 )
                std::cout << " (строка " << e.inext.line << ", позиция " << e.inext.col << ")";
            std::cout << std::endl;
        }
        Log::Close ( log );
    }

    if ( argc == 1 ) system ( "pause" );                // пауза только при запуске без параметров

    return result;
}
```

</details>

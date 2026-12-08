# In.cpp

Читает байты исходника и готовит текст для лексера.

[Открыть исходный файл](../../ZDN-2026/Project1/In.cpp)

Для примера строка с табуляцией и переносом CRLF превращается в буфере в строку с пробелом вместо табуляции и внутренней отметкой конца строки вместо LF. Байт CR пропускается.

[Посмотреть общий пример с массивом и функцией](../README.md#один-пример-для-всех-этапов)

## Функции файла

[`getin`](#getin)

### `getin`

Открывает файл, проверяет каждый байт по таблице IN_CODE_TABLE и собирает буфер.

**Пример.** После чтения строки лексер видит внутренний разделитель строк. По нему он увеличивает номер строки и начинает заново считать позиции.

#### Что принимает и что возвращает

- **`infile`** — путь к исходнику. Для пути используется `wchar_t`, чтобы поддерживать имена с кириллицей.
- **Результат.** Структуру `IN`. В `text` лежит буфер, в `size` его длина, в `lines` число строк, в `ignor` число пропущенных байтов. При ошибке выбрасывает сообщение с кодом.

**Где используется.** `wmain` передаёт структуру в `Lexer::Scan`. `Log::WriteIn` берёт из неё статистику.

#### Блок 1. Готовим результат чтения и таблицу правил для байтов

```cpp
IN getin ( wchar_t* infile )
{
    IN in;
    in.size = 0;
    in.lines = 0;
    in.ignor = 0;

    int codeTable[] = IN_CODE_TABLE;
    for ( int i = 0; i < 256; i++ ) {
        in.code[i] = codeTable[i];
    }

    std::ifstream file ( infile, std::ios::binary );
```

`in` — результат, который получит лексер. `size` будет длиной подготовленного текста, `lines` — числом строк, `ignor` — числом отброшенных байтов. В 256 ячеек `in.code` копируются правила для всех возможных байтов. Режим `binary` нужен, чтобы поток отдал CR и LF как отдельные байты, а код сам решил, что с ними делать.

[Строки 5–17 в исходнике](../../ZDN-2026/Project1/In.cpp#L5-L17)

#### Блок 2. Открываем файл и готовим место для текста

```cpp
if ( !file.is_open ( ) ) {
    throw ERROR_THROW ( 110 );
}

in.text = new unsigned char[IN_MAX_LEN_TEXT];
memset ( in.text, 0, IN_MAX_LEN_TEXT );

int line = 1, col = 1;
bool lastWasEndl = false;
bool sawAnyChar = false;
char ch;

```

При неверном пути обработка заканчивается с кодом 110 до выделения буфера. При успехе `in.text` получает память. Координаты `line` и `col` начинаются с 1, чтобы диагностика называла строку и столбец как в редакторе. `sawAnyChar` помогает отличить пустой файл от файла без последнего переноса, а `lastWasEndl` показывает, нужно ли учитывать последнюю строку отдельно.

[Строки 18–29 в исходнике](../../ZDN-2026/Project1/In.cpp#L18-L29)

#### Блок 3. Читаем очередной исходный байт

```cpp
while ( file.get ( ch ) ) {
    unsigned char uch = (unsigned char)ch;
    int code = in.code[uch];
    sawAnyChar = true;

    int disp = code;
```

`ch` получает байт из файла. Приведение к `unsigned char` даёт номер от 0 до 255 даже для кириллицы. По этому номеру берётся решение из `in.code`. Таким образом, значение байта используется как индекс, а не как символ для сравнения с каждым разрешённым знаком.

[Строки 30–35 в исходнике](../../ZDN-2026/Project1/In.cpp#L30-L35)

#### Блок 4. Решаем, что делать с байтом

```cpp
switch ( code ) {
    case IN::F:
        delete[] in.text;
        throw ERROR_THROW_IN ( 111, line, col );
    case IN::I:
        in.ignor++;
        break;
    case IN::T:
        disp = uch;
        [[fallthrough]];
    default:
        if ( in.size >= IN_MAX_LEN_TEXT - 1 ) {
            delete[] in.text;
            throw ERROR_THROW ( 1 );
```

Таблица `in.code` отвечает по номеру байта. `F` даёт ошибку 111 с координатами, `I` увеличивает число пропущенных, `T` копирует байт. В остальных случаях в буфер записывается байт-замена. Например, табуляция становится пробелом.

[Строки 36–49 в исходнике](../../ZDN-2026/Project1/In.cpp#L36-L49)

#### Блок 5. Что делать с прочитанным байтом

```cpp
        }
        in.text[in.size++] = (unsigned char)disp;
        break;
}

if ( uch == IN_CODE_ENDL ) {
    in.lines++;
    line++;
    col = 1;
    lastWasEndl = true;
}
else {
```

- Записывает байт в текущую позицию и только затем увеличивает in.size.
- пустые строки для отделения частей кода.
- Проверяет исходный байт LF, независимо от его внутренней замены.
- Добавляет одну полностью прочитанную строку в статистику.
- Переходит к следующей строке для диагностики.
- Возвращает столбец к единице.
- Помечает, что последним байтом был LF.
- Выполняет ветку при ложности предыдущего условия.

[Строки 50–61 в исходнике](../../ZDN-2026/Project1/In.cpp#L50-L61)

#### Блок 6. Проверяем условие перед следующим действием

```cpp
        if ( code != IN::I )col++;
        lastWasEndl = false;
    }
}
if ( sawAnyChar && !lastWasEndl ) {
    in.lines++;
}

in.text[in.size] = '\0';
file.close ( );
```

- Сдвигает координату для обычного байта и замены, пропущенный CR оставляет столбец прежним.
- Сбрасывает признак LF на текущем байте.
- Проверяет, есть ли непустой вход без завершающего LF.
- Учитывает последнюю строку без LF в счётчике.
- пустые строки для отделения частей кода.
- Ставит нулевой байт сразу после записанного текста.

[Строки 62–71 в исходнике](../../ZDN-2026/Project1/In.cpp#L62-L71)

#### Блок 7. Передаём готовый текст

```cpp
    return in;
}
```

`in` содержит указатель на текст и числа для протокола. Поэтому `wmain` может передать одну структуру и в лог, и в лексер. После трансляции он освобождает память текста.

[Строки 72–73 в исходнике](../../ZDN-2026/Project1/In.cpp#L72-L73)

## Данные, типы и макросы файла

#### Блок 1. Подключения

```cpp
#include "Header.h"

namespace In
{
```

Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.

пустые строки для отделения частей кода.

[Строки 1–4 в исходнике](../../ZDN-2026/Project1/In.cpp#L1-L4)

## Имена и переменные

- **`in`** — прочитанный вход.
- **`code`** — код классификации или код ошибки.
- **`col`** — номер столбца.
- **`lastWasEndl`** — признак LF в конце прочитанной части.

- **`uch`** — код прочитанного байта от 0 до 255.
- **`ch`** — прочитанный символ.
- **`disp`** — байт, который отправится в результирующий буфер.
- **`line`** — номер строки.
- **`lines`** — число строк.
- **`sawAnyChar`** — признак того, что прочитан хотя бы один байт.
- **`i`** — индекс прохода.
- **`ignor`** — число проигнорированных байтов.
- **`infile`** — имя входного файла.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"

namespace In
{
    IN getin ( wchar_t* infile )
    {
        IN in;
        in.size = 0;
        in.lines = 0;
        in.ignor = 0;

        int codeTable[] = IN_CODE_TABLE;
        for ( int i = 0; i < 256; i++ ) {
            in.code[i] = codeTable[i];
        }

        std::ifstream file ( infile, std::ios::binary );
        if ( !file.is_open ( ) ) {
            throw ERROR_THROW ( 110 );
        }

        in.text = new unsigned char[IN_MAX_LEN_TEXT];
        memset ( in.text, 0, IN_MAX_LEN_TEXT );

        int line = 1, col = 1;
        bool lastWasEndl = false;
        bool sawAnyChar = false;
        char ch;

        while ( file.get ( ch ) ) {
            unsigned char uch = (unsigned char)ch;
            int code = in.code[uch];
            sawAnyChar = true;

            int disp = code;
            switch ( code ) {
                case IN::F:
                    delete[] in.text;
                    throw ERROR_THROW_IN ( 111, line, col );
                case IN::I:
                    in.ignor++;
                    break;
                case IN::T:
                    disp = uch;
                    [[fallthrough]];
                default:
                    if ( in.size >= IN_MAX_LEN_TEXT - 1 ) {
                        delete[] in.text;
                        throw ERROR_THROW ( 1 );
                    }
                    in.text[in.size++] = (unsigned char)disp;
                    break;
            }

            if ( uch == IN_CODE_ENDL ) {
                in.lines++;
                line++;
                col = 1;
                lastWasEndl = true;
            }
            else {
                if ( code != IN::I )col++;
                lastWasEndl = false;
            }
        }
        if ( sawAnyChar && !lastWasEndl ) {
            in.lines++;
        }

        in.text[in.size] = '\0';
        file.close ( );
        return in;
    }
}
```

</details>

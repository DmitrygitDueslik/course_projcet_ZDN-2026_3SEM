# ZDNLib.cpp

Библиотека выполняет операции, которые готовая программа вызывает при запуске. Здесь удобно различать код транслятора и код полученного приложения.

[Открыть исходный файл](../../ZDN-2026/ZDNLib/ZDNLib.cpp)

Функция `twice` из учебного примера находится в самой программе. Библиотека нужна этому примеру на шаге вывода. Имя `size` обрабатывает сам генератор, который берёт размер из записи массива в ТИ.

[Посмотреть общий пример с массивом и функцией](../README.md#один-пример-для-всех-этапов)

## Функции файла

[`WriteAll`](#writeall) · [`ReadLine`](#readline) · [`RuntimeError`](#runtimeerror) · [`random`](#random) · [`absolute`](#absolute) · [`min`](#min) · [`max`](#max) · [`power`](#power) · [`code`](#code) · [`sign`](#sign) · [`length`](#length) · [`symbolat`](#symbolat) · [`concat`](#concat) · [`OutDigit`](#outdigit) · [`OutLetter`](#outletter) · [`OutLogic`](#outlogic) · [`OutText`](#outtext) · [`OutLine`](#outline) · [`InDigit`](#indigit) · [`InLetter`](#inletter) · [`InText`](#intext) · [`EqualText`](#equaltext) · [`ZDNDivideByZero`](#zdndividebyzero) · [`ZDNRuntimeIndexError`](#zdnruntimeindexerror)

### `WriteAll`

Пишет готовые байты в стандартный поток Windows.

**Пример.** При обычном выводе текущий аргумент по умолчанию `STD_INPUT_HANDLE` может оставить консоль пустой. В RuntimeError поток ошибок передаётся явно.

#### Что принимает и что возвращает

- **`text`** — текст.
- **`stream`** — номер потока Windows.
- **Результат.** `void`. Пытается записать весь текст через консоль или файл.

**Где используется.** На неё опираются функции Out* и RuntimeError.

#### Блок 1. Продвигаем чтение до границы участка

```cpp
void WriteAll ( const char* text, DWORD stream = STD_INPUT_HANDLE )
{
    if ( !text || !*text )return;
    HANDLE output = GetStdHandle ( stream );
    if ( !output || output == INVALID_HANDLE_VALUE )return;

    DWORD mode = 0;
    bool console = GetConsoleMode ( output, &mode ) != 0;
    size_t remaining = std::strlen ( text );
    while ( remaining > 0 ) {
        wchar_t wide[TEXT_CAPACITY];
        DWORD length = remaining < TEXT_CAPACITY ? (DWORD)remaining : TEXT_CAPACITY;
        DWORD written = 0;

```

- Объявляет общий вывод. В этой рабочей копии по умолчанию ошибочно указан стандартный вход STD_INPUT_HANDLE. В проверенной версии используется STD_OUTPUT_HANDLE.
- Проверяет условие `!text || !*text`. Завершает функцию. Пустой указатель и строку длины ноль выводить некуда и нечего. WriteAll имеет тип void, поэтому здесь просто заканчивает работу, не сообщая числовой статус.
- **`output`** — дескриптор выбранного стандартного потока Windows.
- Проверяет условие `!output || output == INVALID_HANDLE_VALUE`. Завершает функцию. Без действительного дескриптора Windows-функции записи не смогут вывести текст. Выходим до вызова записи, а вызывающая Out-функция просто завершится.
- Объявляет `mode` типа `DWORD`.
- Объявляет `console` типа `bool`. `console` — признак работы с настоящей консолью.
- **`remaining`** — число байтов до завершающего нуля.
- Повторяет действия при условии `remaining > 0`. Здесь `remaining` — число байтов, которые осталось вывести.
- Объявляет массив `wide[TEXT_CAPACITY]` с элементами типа `wchar_t`. `wide` — значение или буфер Unicode для консоли.
- Объявляет `length` типа `DWORD`. `length` — длина или число записываемых байтов.
- Объявляет `written` типа `DWORD`. `written` — фактическое число записанных элементов.

[Строки 17–30 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L17-L30)

#### Блок 2. Передаём вызывающему коду результат проверки

```cpp
        if ( console ) {
            int count = MultiByteToWideChar ( TEXT_CODE_PAGE, 0, text, length, wide, TEXT_CAPACITY );
            if ( !count || !WriteConsoleW ( output, wide, count, &written, nullptr ) )return;
        }
        else if ( !WriteFile ( output, text, length, &written, nullptr ) )return;

        if ( written == 0 )return;
        text += written;
        remaining -= written;
    }
}
```

- Проверяет условие `console`. Здесь `console` — признак работы с настоящей консолью.
- **`count`** — число уже скопированных байтов строки.
- Проверяет условие `!count || !WriteConsoleW ( output, wide, count, &written, nullptr )`. Завершает функцию. Если строку не удалось перекодировать или записать в консоль, очередная часть не выведена. Повторять ту же запись без продвижения смысла нет.
- При отказе предыдущей ветки проверяет условие `!WriteFile ( output, text, length, &written, nullptr )`. Завершает функцию. WriteFile сообщила о сбое в перенаправленном потоке. У функции нет интерфейса повторной попытки, поэтому она прекращает запись.
- Проверяет условие `written == 0`. Завершает функцию. Ноль означает, что поток ничего не принял. Выход предотвращает повтор одного и того же куска при неизменном remaining.
- Прибавляет `written` и сохраняет итог в `text`.
- Вычитает `written` и сохраняет итог в `remaining`.

[Строки 31–41 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L31-L41)

### `ReadLine`

Читает байты до конца строки и записывает их в буфер.

**Пример.** При чтении одного символа буфер из двух байтов содержит символ и завершающий ноль.

#### Что принимает и что возвращает

- **`buffer`** — куда писать.
- **`capacity`** — сколько места есть.
- **`allowTruncation`** — можно ли укоротить слишком длинный ввод.
- **Результат.** `bool` и записанный текст с завершающим нулём.

**Где используется.** Её вызывают InDigit, InLetter и InText.

#### Блок 1. Проверяем место для строки и источник ввода

```cpp
bool ReadLine ( char* buffer, int capacity, bool allowTruncation = true )
{
    if ( !buffer || capacity <= 0 )return false;
    buffer[0] = '\0';
    HANDLE input = GetStdHandle ( STD_INPUT_HANDLE );
    if ( !input || input == INVALID_HANDLE_VALUE )return FALSE;

    DWORD mode = 0;
    bool console = GetConsoleMode ( input, &mode ) != 0;
    int length = 0;
    bool hasInput = false;
    bool truncated = false;

```

`capacity` включает место для завершающего нуля. Сначала проверяется, можно ли записать результат в буфер, затем берётся стандартный ввод. От вида потока зависит, как Windows прочитает байты.

[Строки 43–55 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L43-L55)

#### Блок 2. Читаем байт и обрабатываем конец строки

```cpp
for ( ;; ) {
    char character;
    if ( console ) {
        wchar_t wide;
        DWORD read = 0;
        if ( !ReadFile ( input, &character, 1, &read, nullptr ) || !read )break;
        if ( !WideCharToMultiByte ( TEXT_CODE_PAGE, WC_NO_BEST_FIT_CHARS,
            &wide, 1, &character, 1, nullptr, nullptr ) )break;
    }
    else {
        DWORD read = 0;
        if ( !ReadFile ( input, &character, 1, &read, nullptr ) || !read )  break;
    }
    hasInput = true;
```

`console` определяет ветку получения одного символа. В потоке из файла `ReadFile` пишет байт сразу в `character`. В текущей консольной ветке `ReadFile` тоже пишет в `character`, а `WideCharToMultiByte` затем читает `wide`, которому значение не присваивалось. Поэтому именно этот путь может испортить ввод. После успешного чтения `hasInput` отмечает, что вход содержал хотя бы один байт.

[Строки 56–69 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L56-L69)

#### Блок 3. Завершаем строку и решаем, считать ли ввод успешным

```cpp
        switch ( character ) {
            case '\n':
                buffer[length] = '\0';
                return allowTruncation || !truncated;
            case '\r':
                break;
            default:
                if ( length < capacity - 1 )buffer[length++] = character;
                else truncated = true;
                break;
        }
    }
    buffer[length] = '\0';
    return hasInput && (allowTruncation || !truncated);
}
```

В буфере должен остаться завершающий ноль. Если ввод был длиннее места, смысл результата зависит от `allowTruncation`. Чтение `letter` может взять первый символ, а чтение числа требует целого корректного ввода.

[Строки 70–84 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L70-L84)

### `RuntimeError`

Пишет сообщение об ошибке выполнения и завершает процесс.

**Пример.** Выход за границу массива прекращает работу с сообщением об индексе.

#### Что принимает и что возвращает

- **`message`** — широкая строка с сообщением.
- **Результат.** Вызывает ExitProcess с кодом 1.

**Где используется.** ZDNDivideByZero и ZDNRuntimeIndexError вызывают её с разными сообщениями.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
void RuntimeError ( const wchar_t* message )
{
    char text[80];
    if ( WideCharToMultiByte ( TEXT_CODE_PAGE, 0, message, -1,
        text, sizeof text, nullptr, nullptr ) )
        WriteAll ( text, STD_ERROR_HANDLE );
    ExitProcess ( 1 );
}
```

- Объявляет массив `text[80]` с элементами типа `char`.
- Проверяет условие `WideCharToMultiByte ( TEXT_CODE_PAGE, 0, message, -1,`. Здесь `message` — текст сообщения.
- Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.
- Завершает процесс с указанным статусом.

[Строки 86–93 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L86-L93)

### `random`

Выбирает случайное целое.

**Пример.** `random(3)` может дать 0, 1 или 2.

#### Что принимает и что возвращает

- **`n`** — верхняя граница, которая не включается в диапазон.
- **Результат.** При `n > 0` число от 0 до `n - 1`. При `n <= 0` возвращает 0.

**Где используется.** Результат подставляется в выражение с вызовом `random`.

#### Блок 1. Выбираем число в нужном диапазоне

```cpp
int __stdcall random ( int n )
{
    if ( n <= 0 )return 0;
    static std::mt19937 engine ( GetTickCount ( ) );
    std::uniform_int_distribution<int> distribution ( 0, n - 1 );
    return distribution ( engine );
}
```

Если `n <= 0`, допустимого диапазона нет, поэтому сразу возвращается 0. `engine` статический, чтобы последовательность не начиналась заново при каждом вызове. `distribution` выбирает целое от 0 до `n - 1`. Например, при `n = 3` верхнее возможное число равно 2.

[Строки 96–102 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L96-L102)

### `absolute`

Возвращает модуль числа.

**Пример.** `absolute(-7)` даёт 7.

#### Что принимает и что возвращает

- **`value`** — целое число.
- **Результат.** Модуль. Исключение `INT_MIN` остаётся прежним из-за предела типа `int`.

**Где используется.** Готовая программа вызывает при выражении absolute.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall absolute ( int value )
{
    if ( value == INT_MIN )return INT_MIN;
    return value < 0 ? -value : value;
}
```

Проверяет условие `value == INT_MIN`. Завершает функцию, возвращая `INT_MIN`. Положительное значение 2147483648 не помещается в int. Текущая реализация в этом особом случае сохраняет INT_MIN, чтобы избежать переполнения при смене знака.

При отрицательном value возвращает число с обратным знаком. Для нуля и положительного числа модуль совпадает с исходным значением.

[Строки 104–108 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L104-L108)

### `min`

Выбирает меньшее из двух чисел.

**Пример.** `min(4, 9)` даёт 4.

#### Что принимает и что возвращает

- **`a`** — первое число.
- **`b`** — второе число.
- **Результат.** Меньшее значение.

**Где используется.** Готовая программа использует результат в выражении min.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall min ( int a, int b )
{
    return a < b ? a : b;
}
```

Условие a < b выбирает a только когда оно меньше. В остальных случаях возвращается b, которое не больше a.

[Строки 110–113 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L110-L113)

### `max`

Выбирает большее из двух чисел.

**Пример.** `max(4, 9)` даёт 9.

#### Что принимает и что возвращает

- **`a`** — первое число.
- **`b`** — второе число.
- **Результат.** Большее значение.

**Где используется.** Готовая программа использует результат в выражении max.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall max ( int a, int b )
{
    return a > b ? a : b;
}
```

Условие a > b выбирает a только когда оно больше. В остальных случаях возвращается b, которое не меньше a.

[Строки 114–117 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L114-L117)

### `power`

Должна возвращать целую степень. В текущем коде при переходе к следующему шагу множитель удваивается.

**Пример.** При `power(3, 2)` текущий код возвращает 6. В блоке ниже видно, почему множитель удваивается. Для отрицательного показателя ищем результат отдельно.

#### Что принимает и что возвращает

- **`base`** — основание.
- **`exponent`** — показатель степени.
- **Результат.** `int`. При показателе 0 возвращает 1. При отрицательном показателе есть специальные ветки для оснований 0, 1 и −1.

**Где используется.** Если в исходнике вызвали `power`, сгенерированный ASM вызывает эту библиотечную функцию.

#### Блок 1. Определяем, в какой ветке искать степень

```cpp
int __stdcall power ( int base, int exponent )
{
```

`base` — число, которое возводят в степень. `exponent` — показатель. При отрицательном показателе заранее учитываются случаи с 0, 1 и −1. Для остальных целых оснований дробное значение здесь заменяется нулём по выбранному правилу функции.

[Строки 118–119 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L118-L119)

#### Блок 2. Разбираем отрицательный показатель

```cpp
if ( exponent < 0 ) {
    switch ( base ) {
        case 0:ZDNDivideByZero ( );
            break;
        case 1: return 1;
        case -1:return exponent % 2 == 0 ? 1 : -1;
        default:
            break;
    }
    return 0;
}
```

Для основания 0 вызывается ошибка деления на ноль. Для 1 сразу возвращается 1. Для −1 знак зависит от чётности. Остальные основания дают 0 в целочисленном результате по выбранному правилу функции.

[Строки 120–130 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L120-L130)

#### Блок 3. Накапливаем результат

```cpp
    unsigned int factor = (unsigned int)base;
    unsigned int result = 1;
    while ( exponent > 0 ) {
        if ( exponent % 2 )result *= factor;
        exponent /= 2;
        if ( exponent > 0 )factor += factor;
    }
    return (int)result;
}
```

`result` начинает с 1. При нечётном показателе умножается на `factor`, после чего показатель делится на два. В текущем исходнике `factor += factor` удваивает множитель. Например, при `power(3, 2)` множитель станет 6, и функция вернёт 6. Для возведения в степень на этом шаге множитель должен возводиться в квадрат.

[Строки 131–139 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L131-L139)

### `code`

Возвращает номер байта символа.

**Пример.** `code('A')` даёт 65.

#### Что принимает и что возвращает

- **`character`** — один символ.
- **Результат.** Число 0–255. Приведение к unsigned char сохраняет именно номер байта.

**Где используется.** Выражение code получает результат типа digit.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall code ( char character )
{
    return (unsigned char)character;
}
```

Беззнаковое приведение нужно для байтов с кодом больше 127. Например, буква Д имеет код 196, хотя обычный знаковый char может представить этот байт отрицательным числом.

[Строки 141–144 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L141-L144)

### `sign`

Преобразует номер байта в символ.

**Пример.** `sign(65)` даёт `'A'`.

#### Что принимает и что возвращает

- **`value`** — целое число с кодом символа.
- **Результат.** Символ, если код от 0 до 255. Иначе нулевой байт.

**Где используется.** Выражение sign получает результат типа letter.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
char __stdcall sign ( int value )
{
    if ( value < 0 || value > UCHAR_MAX )return '\0';
    return (char)(unsigned char)value;
}
```

Проверяет условие `value < 0 || value > UCHAR_MAX`. Завершает функцию, возвращая `'\0'`. Код вне диапазона 0–255 нельзя представить одним байтом. Реализация возвращает нулевой символ, который отличается по смыслу от символа цифры 0.

Возвращает char с тем же байтом, который был задан числом. Генератор может передать этот байт в OutLetter.

[Строки 145–149 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L145-L149)

### `length`

Считает байты текста до завершающего нуля.

**Пример.** `length("кот")` даёт 3 в Windows-1251.

#### Что принимает и что возвращает

- **`text`** — указатель на строку.
- **Результат.** Число байтов. Пустой указатель даёт 0.

**Где используется.** Выражение length и проверка индекса в symbolat используют длину.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall length ( const char* text )
{
    return text ? (int)std::strlen ( text ) : 0;
}
```

strlen считает содержимое до первого нулевого байта. При пустом указателе длина считается нулевой, и чтение по этому адресу не выполняется.

[Строки 151–154 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L151-L154)

### `symbolat`

Берёт символ с нужным номером в строке.

**Пример.** `symbolat("кот", 1)` даёт `'о'`.

#### Что принимает и что возвращает

- **`text`** — строка.
- **`index`** — индекс с нуля.
- **Результат.** Символ либо вызов ошибки за границей.

**Где используется.** Готовый ASM вызывает при symbolat.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
char __stdcall symbolat ( const char* text, int index )
{
    if ( index < 0 || index >= length ( text ) ) {
        ZDNRuntimeIndexError ( );
        return '\0';
    }
    return text[index];
}
```

- Проверяет условие `index < 0 || index >= length ( text )`. Здесь `length` — длина или число записываемых байтов.
- Вызывает `ZDNRuntimeIndexError`. Выдаёт ошибку времени выполнения при выходе индекса за границы.
- Строка нужна функции с возвращаемым типом char, но штатная ветка сюда не дойдёт. До неё ZDNRuntimeIndexError завершает процесс.
- Нулевой индекс означает первый байт. После проверки адреса можно вернуть байт непосредственно из строки.

[Строки 155–162 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L155-L162)

### `concat`

Соединяет две строки в ограниченном буфере.

**Пример.** В текущем коде `right` не сдвигается. При `concat("a", "bc")` повторяется `b`. Это поведение исходника, поэтому пример правильного склеивания здесь не обещается.

#### Что принимает и что возвращает

- **`left`** — левая строка.
- **`right`** — правая строка.
- **Результат.** Адрес статического буфера с результатом.

**Где используется.** Генератор копирует результат в отдельное место после вызова.

#### Блок 1. Готовим данные и выполняем следующий шаг

```cpp
char* __stdcall concat ( const char* left, const char* right )
{
    static char result[TEXT_CAPACITY];
    char joined[TEXT_CAPACITY];
    int count = 0;

```

- Объявляет массив `result[TEXT_CAPACITY]` с элементами типа `char`. `result` — результат функции или код завершения.
- Объявляет массив `joined[TEXT_CAPACITY]` с элементами типа `char`. `joined` — рабочий буфер соединения строк.
- **`count`** — число уже скопированных байтов строки.

[Строки 164–169 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L164-L169)

#### Блок 2. Читаем левую и правую строки

```cpp
if ( left )
    while ( count < TEXT_CAPACITY - 1 && *left ) joined[count++] = *left++;
if ( right )
    while ( count < TEXT_CAPACITY - 1 && *right )joined[count++] = *right;

joined[count] = '\0';
std::memcpy ( result, joined, count + 1 );
```

Слева `*left++` берёт символ и двигается к следующему. Справа текущее `*right` берёт один и тот же байт. Например, вместо чтения всех букв `"bc"` цикл повторяет `b` до предела буфера. В конце ставится нулевой байт, а возвращается адрес `result`.

[Строки 170–176 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L170-L176)

#### Блок 3. Передаём вызывающему коду результат проверки

```cpp
    return result;
}
```

Возвращает адрес статического буфера, который остаётся доступен после завершения concat. Следующий вызов перезаписывает этот буфер, поэтому генератор при необходимости сохраняет копию.

[Строки 177–178 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L177-L178)

### `OutDigit`

Готовит десятичный текст для целого.

**Пример.** Число 27 становится двумя символами `"27"`.

#### Что принимает и что возвращает

- **`value`** — целое число.
- **Результат.** `void`. Передаёт текст в WriteAll.

**Где используется.** Генератор выбирает для вывода типа digit.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall OutDigit ( int value )
{
    char text[16];
    sprintf_s ( text, sizeof text, "%d", value );
    WriteAll ( text );
}
```

- Объявляет массив `text[16]` с элементами типа `char`.
- Форматирует значение по шаблону и пишет результат в буфер заданной ёмкости.
- Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.

[Строки 179–184 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L179-L184)

### `OutLetter`

Готовит строку из одного символа.

**Пример.** Буква `A` выдаётся как один символ.

#### Что принимает и что возвращает

- **`value`** — печатаемый символ.
- **Результат.** `void`. Передаёт строку из символа и нулевого байта в WriteAll.

**Где используется.** Генератор выбирает для типа letter.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall OutLetter ( char value )
{
    char text[] = { value, '\0' };
    WriteAll ( text );
}
```

Объявляет массив `text[]` с элементами типа `char`.

Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.

[Строки 186–190 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L186-L190)

### `OutLogic`

Выбирает подпись логического значения.

**Пример.** Для 0 используется строка `false`.

#### Что принимает и что возвращает

- **`value`** — число, представляющее логику.
- **Результат.** `void`. Передаёт `true` или `false` в WriteAll.

**Где используется.** Генератор выбирает для типа logic.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall OutLogic ( int value )
{
    WriteAll ( value ? "true" : "false" );
}
```

Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.

[Строки 192–195 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L192-L195)

### `OutText`

Передаёт готовую строку на вывод.

**Пример.** `"имя: "` уже является строкой и не требует преобразования числа.

#### Что принимает и что возвращает

- **`text`** — адрес строки.
- **Результат.** `void`. Вызывает WriteAll с исходным текстом.

**Где используется.** Генератор выбирает для типа text.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall OutText ( const char* text )
{
    WriteAll ( text );
}
```

Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.

[Строки 197–200 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L197-L200)

### `OutLine`

Добавляет перевод строки.

**Пример.** Два showline предназначены для двух строк.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** `void`. Передаёт пару CRLF в WriteAll.

**Где используется.** Генератор добавляет после значения у showline.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall OutLine ( )
{
    WriteAll ( "\r\n" );
}
```

Вызывает `WriteAll`. Передаёт текст в поток, выбирая консольную или файловую запись.

[Строки 202–205 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L202-L205)

### `InDigit`

Читает строку и проверяет, что в ней целое число.

**Пример.** `27` даёт число 27. `27abc` даёт 0.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Целое `int`. При невозможности прочитать допустимое значение даёт 0.

**Где используется.** Генератор вызывает для ask с целью типа digit.

#### Блок 1. Продвигаем чтение до границы участка

```cpp
int __stdcall InDigit ( )
{
    char text[TEXT_CAPACITY];
    if ( !ReadLine ( text, TEXT_CAPACITY, false ) ) return 0;

    char* end;
    errno = 0;
    long value = std::strtol ( text, &end, 10 );
    if ( end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX ) return 0;
    while ( std::isspace ( (unsigned char)*end ) ) end++;
    return *end == '\0' ? (int)value : 0;
}
```

- Объявляет массив `text[TEXT_CAPACITY]` с элементами типа `char`.
- Проверяет условие `!ReadLine ( text, TEXT_CAPACITY, false )`. Завершает функцию, возвращая `0`. ReadLine сообщает, что строку нельзя принять. InDigit возвращает резервный 0, который при таком интерфейсе совпадает с результатом корректного ввода нуля.
- Объявляет `end` типа `char`. `end` — завершающая позиция или разделитель.
- Записывает `0` в `errno`.
- **`value`** — переданное значение, которое нужно преобразовать, вывести или вернуть.
- Проверяет условие `end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX`. Завершает функцию, возвращая `0`. Здесь проверяются отсутствие цифр и переполнение. Возврат 0 даёт вызывающему коду резервное число вместо непредставимого результата.
- Повторяет действия при условии `std::isspace ( (unsigned char)*end )`. Увеличивает `end` на 1.
- Если осталась только граница строки, число разобрано целиком. Если после цифр есть другой символ, прежнее частичное значение отбрасывается и выходом становится 0.

[Строки 206–217 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L206-L217)

### `InLetter`

Читает один символ.

**Пример.** При вводе `A` получаем `'A'`.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Первый байт или нулевой байт при неудаче.

**Где используется.** Генератор вызывает для ask с типом letter.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
char __stdcall InLetter ( )
{
    char text[2];
    return ReadLine ( text, sizeof text ) ? text[0] : '\0';
}
```

Объявляет массив `text[2]` с элементами типа `char`.

Объявляет `ReadLine`. Читает одну строку, пропускает CR, завершает результат нулём и обрабатывает усечение. Аргументы `text, sizeof text`. Первый байт уже лежит в text[0]. Если строку получить не удалось, нулевой символ обозначает отсутствие прочитанного значения.

[Строки 219–223 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L219-L223)

### `InText`

Читает строку в буфер переменной.

**Пример.** После ввода `"кот"` переменная содержит три байта текста и завершающий ноль.

#### Что принимает и что возвращает

- **`buffer`** — адрес места, подготовленного для текста.
- **Результат.** `void`. Записывает введённый текст в буфер.

**Где используется.** Генератор передаёт адрес переменной для ask типа text.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall InText ( char* buffer )
{
    ReadLine ( buffer, TEXT_CAPACITY );
}
```

Вызывает `ReadLine`. Читает одну строку, пропускает CR, завершает результат нулём и обрабатывает усечение.

[Строки 225–228 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L225-L228)

### `EqualText`

Сравнивает содержимое двух строк.

**Пример.** Две строки `"abc"` дают 1, даже если находятся по разным адресам.

#### Что принимает и что возвращает

- **`left`** — левая строка.
- **`right`** — правая строка.
- **Результат.** 1 при одинаковом содержимом, иначе 0. Пустой указатель используется как пустая строка.

**Где используется.** Генератор вызывает для сравнения строк.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
int __stdcall EqualText ( const char* left, const char* right )
{
    return std::strcmp ( left ? left : "", right ? right : "" ) == 0;
}
```

strcmp выдаёт 0 при равенстве. Сравнение с нулём переводит этот результат в 1 для равных строк и 0 для различных, что подходит для logic.

[Строки 230–233 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L230-L233)

### `ZDNDivideByZero`

Сообщает о делении на ноль в запущенной программе.

**Пример.** Если переменная-делитель стала нулём только при запуске, сообщение появится именно здесь.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Передаёт сообщение в RuntimeError, которая завершает процесс.

**Где используется.** Сюда переходит сгенерированный код при нулевом делителе. Её также вызывает power для нуля с отрицательной степенью.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall ZDNDivideByZero ( )
{
    RuntimeError ( L"Деление на ноль\r\n" );
}
```

Вызывает `RuntimeError`. Пишет сообщение в стандартный поток ошибок и завершает выполнение.

[Строки 235–238 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L235-L238)

### `ZDNRuntimeIndexError`

Сообщает о недопустимом индексе при запуске.

**Пример.** У массива из трёх элементов переменная с индексом 3 приводит сюда.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Передаёт сообщение в RuntimeError, после чего процесс завершается.

**Где используется.** Её вызывают проверка массива в ASM и symbolat.

#### Блок 1. Завершаем работу функции

```cpp
void __stdcall ZDNRuntimeIndexError ( )
{
    RuntimeError ( L"Индекс вне границ\r\n" );
}
```

Вызывает `RuntimeError`. Пишет сообщение в стандартный поток ошибок и завершает выполнение.

[Строки 240–243 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L240-L243)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#include "ZDNLib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "Windows.h"
#include <cerrno>
#include <cctype>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

namespace
```

- Подключает `ZDNLib.h`. Объявляет интерфейс статической библиотеки, который согласован с MASM x86.
- Подключает `Windows.h`. Предоставляет дескрипторы потоков и функции консоли Windows.
- Подключает `cerrno`. Предоставляет код ошибки преобразования числа.
- Подключает `cctype`. Предоставляет проверки символов.
- Подключает `climits`. Предоставляет границы целочисленных типов.
- Подключает `cstdio`. Предоставляет форматирование C-строк.
- Подключает `cstdlib`. Предоставляет функции преобразования и управления процессом.
- Подключает `cstring`. Предоставляет операции с C-строками и блоками памяти.
- Подключает `random`. Предоставляет генератор и распределение случайных чисел.
- Объявляет безымянное пространство имён. Имена из него видны в этом файле.

[Строки 1–13 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L1-L13)

#### Блок 2. Готовим данные и выполняем следующий шаг

```cpp
{
    constexpr UINT TEXT_CODE_PAGE = 1251;
    constexpr int TEXT_CAPACITY = 256;
```

Объявляет `TEXT_CODE_PAGE` типа `UINT`.

Объявляет `TEXT_CAPACITY` типа `int`.

[Строки 14–16 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.cpp#L14-L16)

## Имена и переменные

- **`value`** — значение, с которым работает текущий участок.
- **`length`** — длина или число записываемых байтов.
- **`buffer`** — буфер результата.
- **`character`** — байт текущего символа.
- **`count`** — число уже скопированных байтов строки.
- **`exponent`** — показатель степени.
- **`result`** — результат функции или код завершения.
- **`written`** — фактическое число записанных элементов.
- **`end`** — завершающая позиция или разделитель.
- **`input`** — дескриптор потока ввода.
- **`joined`** — рабочий буфер соединения строк.
- **`left`** — левый операнд.
- **`output`** — дескриптор потока вывода.
- **`right`** — правый операнд.
- **`wide`** — значение или буфер Unicode для консоли.
- **`console`** — признак работы с настоящей консолью.
- **`remaining`** — число байтов, которые осталось вывести.
- **`truncated`** — признак отброшенной части строки.
- **`allowTruncation`** — разрешение взять начало слишком длинной строки.
- **`base`** — основание степени.
- **`capacity`** — вместимость буфера с учётом нуля.
- **`factor`** — текущее основание при возведении в степень.
- **`hasInput`** — признак того, что в строке уже что-то считано.

- **`distribution`** — диапазон выдаваемых генератором значений.
- **`engine`** — сохраняемый генератор псевдослучайных чисел.
- **`message`** — текст сообщения.
- **`code`** — код классификации или код ошибки.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "ZDNLib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "Windows.h"
#include <cerrno>
#include <cctype>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

namespace
{
    constexpr UINT TEXT_CODE_PAGE = 1251;
    constexpr int TEXT_CAPACITY = 256;
    void WriteAll ( const char* text, DWORD stream = STD_INPUT_HANDLE )
    {
        if ( !text || !*text )return;
        HANDLE output = GetStdHandle ( stream );
        if ( !output || output == INVALID_HANDLE_VALUE )return;

        DWORD mode = 0;
        bool console = GetConsoleMode ( output, &mode ) != 0;
        size_t remaining = std::strlen ( text );
        while ( remaining > 0 ) {
            wchar_t wide[TEXT_CAPACITY];
            DWORD length = remaining < TEXT_CAPACITY ? (DWORD)remaining : TEXT_CAPACITY;
            DWORD written = 0;

            if ( console ) {
                int count = MultiByteToWideChar ( TEXT_CODE_PAGE, 0, text, length, wide, TEXT_CAPACITY );
                if ( !count || !WriteConsoleW ( output, wide, count, &written, nullptr ) )return;
            }
            else if ( !WriteFile ( output, text, length, &written, nullptr ) )return;

            if ( written == 0 )return;
            text += written;
            remaining -= written;
        }
    }

    bool ReadLine ( char* buffer, int capacity, bool allowTruncation = true )
    {
        if ( !buffer || capacity <= 0 )return false;
        buffer[0] = '\0';
        HANDLE input = GetStdHandle ( STD_INPUT_HANDLE );
        if ( !input || input == INVALID_HANDLE_VALUE )return FALSE;

        DWORD mode = 0;
        bool console = GetConsoleMode ( input, &mode ) != 0;
        int length = 0;
        bool hasInput = false;
        bool truncated = false;

        for ( ;; ) {
            char character;
            if ( console ) {
                wchar_t wide;
                DWORD read = 0;
                if ( !ReadFile ( input, &character, 1, &read, nullptr ) || !read )break;
                if ( !WideCharToMultiByte ( TEXT_CODE_PAGE, WC_NO_BEST_FIT_CHARS,
                    &wide, 1, &character, 1, nullptr, nullptr ) )break;
            }
            else {
                DWORD read = 0;
                if ( !ReadFile ( input, &character, 1, &read, nullptr ) || !read )  break;
            }
            hasInput = true;
            switch ( character ) {
                case '\n':
                    buffer[length] = '\0';
                    return allowTruncation || !truncated;
                case '\r':
                    break;
                default:
                    if ( length < capacity - 1 )buffer[length++] = character;
                    else truncated = true;
                    break;
            }
        }
        buffer[length] = '\0';
        return hasInput && (allowTruncation || !truncated);
    }

    void RuntimeError ( const wchar_t* message )
    {
        char text[80];
        if ( WideCharToMultiByte ( TEXT_CODE_PAGE, 0, message, -1,
            text, sizeof text, nullptr, nullptr ) )
            WriteAll ( text, STD_ERROR_HANDLE );
        ExitProcess ( 1 );
    }
}

int __stdcall random ( int n )
{
    if ( n <= 0 )return 0;
    static std::mt19937 engine ( GetTickCount ( ) );
    std::uniform_int_distribution<int> distribution ( 0, n - 1 );
    return distribution ( engine );
}

int __stdcall absolute ( int value )
{
    if ( value == INT_MIN )return INT_MIN;
    return value < 0 ? -value : value;
}

int __stdcall min ( int a, int b )
{
    return a < b ? a : b;
}
int __stdcall max ( int a, int b )
{
    return a > b ? a : b;
}
int __stdcall power ( int base, int exponent )
{
    if ( exponent < 0 ) {
        switch ( base ) {
            case 0:ZDNDivideByZero ( );
                break;
            case 1: return 1;
            case -1:return exponent % 2 == 0 ? 1 : -1;
            default:
                break;
        }
        return 0;
    }
    unsigned int factor = (unsigned int)base;
    unsigned int result = 1;
    while ( exponent > 0 ) {
        if ( exponent % 2 )result *= factor;
        exponent /= 2;
        if ( exponent > 0 )factor += factor;
    }
    return (int)result;
}

int __stdcall code ( char character )
{
    return (unsigned char)character;
}
char __stdcall sign ( int value )
{
    if ( value < 0 || value > UCHAR_MAX )return '\0';
    return (char)(unsigned char)value;
}

int __stdcall length ( const char* text )
{
    return text ? (int)std::strlen ( text ) : 0;
}
char __stdcall symbolat ( const char* text, int index )
{
    if ( index < 0 || index >= length ( text ) ) {
        ZDNRuntimeIndexError ( );
        return '\0';
    }
    return text[index];
}

char* __stdcall concat ( const char* left, const char* right )
{
    static char result[TEXT_CAPACITY];
    char joined[TEXT_CAPACITY];
    int count = 0;

    if ( left )
        while ( count < TEXT_CAPACITY - 1 && *left ) joined[count++] = *left++;
    if ( right )
        while ( count < TEXT_CAPACITY - 1 && *right )joined[count++] = *right;

    joined[count] = '\0';
    std::memcpy ( result, joined, count + 1 );
    return result;
}
void __stdcall OutDigit ( int value )
{
    char text[16];
    sprintf_s ( text, sizeof text, "%d", value );
    WriteAll ( text );
}

void __stdcall OutLetter ( char value )
{
    char text[] = { value, '\0' };
    WriteAll ( text );
}

void __stdcall OutLogic ( int value )
{
    WriteAll ( value ? "true" : "false" );
}

void __stdcall OutText ( const char* text )
{
    WriteAll ( text );
}

void __stdcall OutLine ( )
{
    WriteAll ( "\r\n" );
}
int __stdcall InDigit ( )
{
    char text[TEXT_CAPACITY];
    if ( !ReadLine ( text, TEXT_CAPACITY, false ) ) return 0;

    char* end;
    errno = 0;
    long value = std::strtol ( text, &end, 10 );
    if ( end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX ) return 0;
    while ( std::isspace ( (unsigned char)*end ) ) end++;
    return *end == '\0' ? (int)value : 0;
}

char __stdcall InLetter ( )
{
    char text[2];
    return ReadLine ( text, sizeof text ) ? text[0] : '\0';
}

void __stdcall InText ( char* buffer )
{
    ReadLine ( buffer, TEXT_CAPACITY );
}

int __stdcall EqualText ( const char* left, const char* right )
{
    return std::strcmp ( left ? left : "", right ? right : "" ) == 0;
}

void __stdcall ZDNDivideByZero ( )
{
    RuntimeError ( L"Деление на ноль\r\n" );
}

void __stdcall ZDNRuntimeIndexError ( )
{
    RuntimeError ( L"Индекс вне границ\r\n" );
}
```

</details>

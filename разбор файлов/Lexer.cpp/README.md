# Lexer.cpp

Лексер режет исходник на слова, числа и знаки. Результат он записывает в две таблицы.

[Открыть исходный файл](../../ZDN-2026/Project1/Lexer.cpp)

ТЛ отвечает на вопрос «что встретилось в исходнике и где?». ТИ отвечает на вопрос «что известно об имени или литерале?». В строке ТЛ для имени есть номер строки ТИ.

[Посмотреть общий пример с массивом и функцией](../README.md#один-пример-для-всех-этапов)

## Функции файла

[`literalNode`](#literalnode) · [`check`](#check) · [`find`](#find) · [`copyStr`](#copystr) · [`isLetter`](#isletter) · [`isDigit`](#isdigit) · [`tokenKind`](#tokenkind) · [`findLiteral`](#findliteral) · [`addLexema`](#addlexema) · [`Scan`](#scan)

### `literalNode`

Создаёт узел поверх уже готового массива переходов.

**Пример.** У узла текста есть переходы по допустимым символам и по закрывающей кавычке.

#### Что принимает и что возвращает

- **`count`** — сколько переходов в массиве.
- **`transitions`** — адрес первого перехода.
- **Результат.** Узел `FST::NODE` с числом переходов и ссылкой на массив.

**Где используется.** Используется при создании автоматов для `letter` и `text`.

#### Блок 1. Переходы внутри кавычек

```cpp
static FST::NODE literalNode ( short count, FST::RELATION* transitions )
{
    FST::NODE node;
    node.n_relation = count;
    node.relations = transitions;
    return node;
}
```

- Объявляет `node` типа `FST::NODE`. `node` — текущий узел конечного автомата.
- Записывает `count` в `node.n_relation`.
- Записывает `transitions` в `node.relations`.
- Возвращает готовый узел, чтобы конструктор автомата мог добавить его в список состояний. Указатель внутри узла смотрит на заранее подготовленные переходы.

[Строки 16–22 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L16-L22)

### `check`

Проверяет одну цепочку одним автоматом.

**Пример.** Автомат слова `var` примет именно `var`.

#### Что принимает и что возвращает

- **`fst`** — готовый автомат.
- **`str`** — цепочка для проверки.
- **Результат.** `true`, если всю цепочку удалось довести до последнего состояния.

**Где используется.** find пробует правила, а Scan проверяет литералы и имена.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static bool check ( FST::FST& fst, char* str )
{
    fst.string = str;
    return FST::execute ( fst );
}
```

Записывает `str` в `fst.string`.

Объявляет `execute`. Проверяет входную цепочку по переходам и сообщает, активен ли конечный узел после последнего байта. Аргументы `fst`. Результат автомата передаётся наружу без изменения. find по этому bool решает, подходит ли проверяемое правило.

[Строки 107–111 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L107-L111)

### `find`

Ищет правило, которое принимает цепочку.

**Пример.** Для `digit` среди ключевых слов находится правило типа.

#### Что принимает и что возвращает

- **`rules`** — набор правил.
- **`count`** — сколько их.
- **`str`** — проверяемое слово или знак.
- **Результат.** Указатель на первое подошедшее правило или `nullptr`.

**Где используется.** Scan берёт из найденного правила код лексемы и уточнение `sub`.

#### Блок 1. Перебираем исходные записи в порядке индексов

```cpp
static const Rule* find ( Rule* rules, int count, char* str )
{
    for ( int k = 0; k < count; k++ )
        if ( check ( *rules[k].fst, str ) ) return &rules[k];
    return nullptr;
}
```

- Цикл начинает с `int k = 0`, проверяет `k < count` и выполняет после итерации `k++`.
- Проверяет условие `check ( *rules[k].fst, str )`. Завершает функцию, возвращая `&rules[k]`. Вызывающему нужны код лексемы и значение sub из сработавшего правила. Поэтому возвращается его адрес, а не только факт совпадения.
- nullptr означает, что весь набор правил перебран без совпадения. Scan может проверить следующую категорию токена или сообщить ошибку 122.

[Строки 113–118 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L113-L118)

### `copyStr`

Копирует цепочку и её завершающий нулевой байт.

**Пример.** Если в `buf` лежит `a`, в `e.id` появится имя из одного символа.

#### Что принимает и что возвращает

- **`dst`** — куда копировать.
- **`src`** — откуда копировать.
- **Результат.** `void`. Записывает текст в буфер `dst`.

**Где используется.** Scan переносит имена и области в строки ТИ.

#### Блок 1. Продвигаем чтение до границы участка

```cpp
static void copyStr ( char* dst, const char* src )
{
    int k = 0;
    while ( k < ID_MAXSIZE && src[k] != '\0' ) { dst[k] = src[k]; k++; }
    dst[k] = '\0';
}
```

- **`k`** — номер очередного правила в проверяемом наборе.
- Повторяет действия при условии `k < ID_MAXSIZE && src[k] != '\0'`. Записывает `src[k]. k++. }` в `dst[k]`.
- Записывает `'\0'` в `dst[k]`.

[Строки 121–126 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L121-L126)

### `isLetter`

Проверяет, является ли байт латинской буквой.

**Пример.** Для `A` вернёт `true`. Цифра `7` и кириллическая `А` дадут `false`. Буквы внутри кавычек проверяет другой код.

#### Что принимает и что возвращает

- `c` — байт из строки исходника.
- **Результат.** `true` для латинской буквы. Иначе `false`.

**Где используется.** `tokenKind` проверяет начало слова. `Scan` читает буквы внутри имени.

#### Блок 1. Проверяем два диапазона букв

```cpp
static bool isLetter ( unsigned char c ) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
```

Условие проверяет два диапазона. Первая пара сравнений принимает строчные латинские буквы, вторая — прописные. Для успеха достаточно одной подходящей пары.

[Строка 128 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L128)

### `isDigit`

Проверяет, является ли байт десятичной цифрой.

**Пример.** Символ `7` проходит проверку. Знак `-` обрабатывается отдельно.

#### Что принимает и что возвращает

- `c` — очередной байт входного текста.
- **Результат.** `true` для символов от 0 до 9. Иначе `false`.

**Где используется.** `tokenKind` распознаёт начало целого числа. `Scan` использует проверку при чтении последовательности.

#### Блок 1. Сравниваем с границами цифр

```cpp
static bool isDigit ( unsigned char c ) { return c >= '0' && c <= '9'; }
```

Сравниваем байт с границами `'0'` и `'9'` включительно. На этом шаге `'7'` ещё является символом. Число 7 появится при разборе литерала.

[Строка 129 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L129)

### `tokenKind`

Выбирает, как читать следующий кусок текста.

**Пример.** Для первого символа `"` выбирается обработка литерала в кавычках.

#### Что принимает и что возвращает

- **`c`** — текущий байт.
- **`next`** — следующий байт. Он нужен, например, чтобы отличить `<` от начала `</...>`.
- **Результат.** Вид кусочка, например `WORD`, `INTEGER` или `QUOTED_LITERAL`.

**Где используется.** `Scan` использует результат в `switch`.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static TokenKind tokenKind ( unsigned char c, unsigned char next )
{
    if ( c == '<' && next == '/' ) return END_TAG;
    if ( isLetter ( c ) ) return WORD;
    if ( isDigit ( c ) ) return INTEGER;
    if ( c == '\'' || c == '"' ) return QUOTED_LITERAL;
    return SYMBOL;
}
```

- Проверяет условие `c == '<' && next == '/'`. Завершает функцию, возвращая `END_TAG`. END_TAG отправляет Scan в ветку, которая читает закрывающий тег целиком. Если бы вернулся SYMBOL, символы < и / обрабатывались бы по одному.
- Проверяет условие `isLetter ( c )`. Завершает функцию, возвращая `WORD`. По начальной латинской букве Scan должен прочитать слово целиком, а затем отличить ключевое слово от имени.
- Проверяет условие `isDigit ( c )`. Завершает функцию, возвращая `INTEGER`. По начальной цифре Scan запускает отдельную проверку целого литерала.
- Проверяет условие `c == '\'' || c == '"'`. Завершает функцию, возвращая `QUOTED_LITERAL`. Тип токена общий для одинарной и двойной кавычки. Конкретный тип letter или text определяется позже по виду кавычки.
- Оставшийся байт передаётся на проверку как одиночный знак. Там найдётся его лексема либо будет выдана ошибка 122.

[Строки 133–140 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L133-L140)

### `findLiteral`

Ищет литерал, который уже занесли в таблицу, чтобы повторно использовать его запись.

**Пример.** Два одинаковых литерала `7` могут ссылаться на одну запись.

#### Что принимает и что возвращает

- **`it`** — таблица.
- **`type`** — тип литерала.
- **`vint`** — значение числа или логики. str и len — байты и длина текста или символа.
- **Результат.** Номер готовой строки ТИ или `TI_NULLIDX`, если такой строки ещё нет.

**Где используется.** `Scan` либо использует номер, либо добавляет новую строку. Номер уходит в `addLexema`.

#### Блок 1. Поиск литерала в ТИ

```cpp
static int findLiteral ( IT::IdTable& it, IT::IDDATATYPE type, int vint, const char* str, int len )
{
    for ( int i = 0; i < it.size; i++ ) {
        IT::Entry& e = it.table[i];
        if ( e.idtype != IT::L || e.iddatatype != type ) continue;
        switch ( type ) {
            case IT::DIGIT:
            case IT::LOGIC:
                if ( e.value.vint == vint ) return i;
                break;
```

- Цикл начинает с `int i = 0`, проверяет `i < it.size` и выполняет после итерации `i++`.
- **`e`** — строка ТИ для текущего имени или литерала.
- Проверяет условие `e.idtype != IT::L || e.iddatatype != type`. Переходит к следующей итерации цикла.
- Выбирает ветку по значению `type`. Здесь `type` — тип данных.
- Проверяет условие `e.value.vint == vint`. Завершает функцию, возвращая `i`. Совпавшее числовое значение уже есть в ТИ. Возвращаемый индекс позволяет сразу связать новую лексему с прежней записью.

[Строки 143–152 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L143-L152)

#### Блок 2. Поиск литерала в ТИ

```cpp
            default:
                if ( e.value.vstr.len == len && memcmp ( e.value.vstr.str, str, len ) == 0 )
                    return i;
                break;
        }
    }
    return (int)TI_NULLIDX;
}
```

- Проверяет условие `e.value.vstr.len == len && memcmp ( e.value.vstr.str, str, len ) == 0`.
- Строка или символ уже сохранены с тем же типом и содержимым. Лексер переиспользует индекс вместо создания дубликата.
- Специальное отсутствующее значение сообщает Scan, что нужно создать новую запись литерала. Нулевой индекс для этого не годится, потому что он может быть действительным.

[Строки 153–160 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L153-L160)

### `addLexema`

Собирает одну строку ТЛ и добавляет её через `LT::Add`.

**Пример.** У имени есть `idx`, а у знака `>` ссылка на ТИ обычно отсутствует.

#### Что принимает и что возвращает

- **`lt`** — таблица.
- **`lexema`** — код. line и pos — место в тексте.
- **`idx`** — ссылка в ТИ.
- **`sub`** — уточнение, например вид операции.
- **Результат.** `void`. В ТЛ появляется новая строка.

**Где используется.** Синтаксис читает код лексемы. Семантика берёт позицию для ошибки и ссылку для поиска типа.

#### Блок 1. Добавление лексемы

```cpp
static void addLexema ( LT::LexTable& lt, char lexema, int line, int pos, int idx = (int)LT_TI_NULLIDX, int sub = 0 )
{
    LT::Entry e;
    e.lexema[0] = lexema;
    e.sn = line;
    e.pos = pos;
    e.idxTI = idx;
    e.sub = sub;
    LT::Add ( lt, e );
}
```

- **`e`** — строка ТИ для текущего имени или литерала.
- Записывает `lexema` в `e.lexema[0]`.
- Записывает `line` в `e.sn`.
- Записывает `pos` в `e.pos`.
- Записывает `idx` в `e.idxTI`.
- Записывает `sub` в `e.sub`.
- Объявляет `Add`. Добавляет запись на первое свободное место таблицы, предварительно проверив ёмкость. Аргументы `lt, e`.

[Строки 162–171 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L162-L171)

### `Scan`

Читает буфер слева направо. По `switch` выбирает обработку слова, числа, кавычек, знака или закрывающего тега.

**Пример.** В `<var digit a[3]>` лексер распознаёт тип, имя и размер массива. В `<showline a[i]>` выделяет имена `a` и `i`. Пока они записаны как использованные имена, а их объявления найдёт семантика.

#### Что принимает и что возвращает

- **`in`** — подготовленный текст.
- **`lt`** — куда складывать лексемы.
- **`it`** — куда складывать сведения об именах и литералах.
- **Результат.** `void`. Заполняет `lt` и `it`. В ТЛ у лексемы есть код и место в тексте. В ТИ у имени или литерала есть тип и другие сведения. При использовании имени создаётся временная запись `N`.

**Где используется.** `wmain` передаёт ТЛ синтаксису. После синтаксиса `Semantic::Analyze` связывает записи `N` с объявлениями.

#### Блок 1. Готовим буфер и состояние чтения

```cpp
void Scan ( In::IN& in, LT::LexTable& lt, IT::IdTable& it )
{
    unsigned char* text = in.text;
    int size = in.size;
    char buf[TI_STR_MAXSIZE + 64];

    char scope[ID_MAXSIZE + 1] = "";   // текущая область видимости
    int  curSub = -1;                  // строка ТИ текущей подпрограммы
    bool inHeader = false;             // внутри заголовка unit/act (до >)
    int  pendingVar = -1;              // только что объявленная переменная (может стать массивом)
    int  pendingSize = -1;             // массив, для которого ждем размер

    int i = 0, line = 1, lineStart = 0;
```

`text` и `size` описывают входные байты, `buf` временно хранит очередное слово или литерал. `scope` задаёт область нового имени, `curSub` хранит номер записи подпрограммы для её параметров. `pendingVar` и `pendingSize` связывают объявление `a` с квадратной скобкой и её размером.

[Строки 174–186 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L174-L186)

#### Блок 2. Считаем строку и столбец

```cpp
while ( i < size ) {
    unsigned char c = text[i];
    int pos = i - lineStart + 1;

    if ( c == IN_CODE_SEP ) { line++; i++; lineStart = i; continue; }   // конец строки
    if ( c == ' ' ) { i++; continue; }                                    // пробел

    // комментарий // до конца строки
    if ( c == '/' && i + 1 < size && text[i + 1] == '/' ) {
```

`i` — номер байта во всём буфере, а `lineStart` — номер первого байта текущей строки. Разность плюс один даёт столбец `pos`. Разделитель строки увеличивает `line` и начинает новый счёт столбцов. Пробел лишь передвигает `i`, поскольку сам лексемой не является.

[Строки 187–195 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L187-L195)

#### Блок 3. Пропускаем комментарий и смотрим следующий байт

```cpp
    while ( i < size && text[i] != IN_CODE_SEP ) i++;
    continue;
}

int lexBefore = lt.size;

unsigned char next = i + 1 < size ? text[i + 1] : 0;
```

Когда уже увидели `//`, идём до внутренней метки конца строки. Её обработает начало следующей итерации. Для обычной цепочки `next` даёт байт после `c` или ноль за концом. Так можно отличить одиночный `<` от начала `</...>`.

[Строки 196–202 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L196-L202)

#### Блок 4. Выбираем обработчик по виду текста

```cpp
switch ( tokenKind ( c, next ) ) {
```

В месте `i` лексер смотрит текущий байт `c` и следующий `next`. `tokenKind` возвращает вид фрагмента. Дальше `switch` выбирает обработку слова, числа, кавычек, знака или закрывающего тега.

[Строка 203 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L203)

#### Блок 5. Собираем закрывающий тег целиком

```cpp
//  закрывающая инструкция </имя>
case END_TAG: {
        int j = i + 2, len = 2;
        buf[0] = '<'; buf[1] = '/';
        while ( j < size && isLetter ( text[j] ) && len < 60 ) buf[len++] = (char)text[j++];
        if ( j < size && text[j] == '>' ) { buf[len++] = '>'; j++; }
        buf[len] = '\0';
        const Rule* r = find ( ENDS, sizeof ( ENDS ) / sizeof ( Rule ), buf );
        if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );
        addLexema ( lt, r->lexema, line, pos );
```

`j` начинает чтение после `</`, а `len` уже равно 2, потому что эти два байта скопированы. Дальше добавляются буквы и `>`. Нулевой байт завершает C-строку, чтобы `find` проверил всю цепочку. Например, `</origin>` даёт одну закрывающую лексему. Незнакомый тег даёт 122.

[Строки 204–213 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L204-L213)

#### Блок 6. Закрываем область и продолжаем чтение

```cpp
    if ( r->lexema == LEX_END_UNIT || r->lexema == LEX_END_ACT || r->lexema == LEX_END_ORIGIN ) {
        scope[0] = '\0';
        curSub = -1;
    }
    i = j;
    break;
}
        //  слово ключевое слово или идентификатор
```

При `</unit>`, `</act>` или `</origin>` очищается имя области и сбрасывается номер подпрограммы. Закрытие вложенной инструкции вроде `</spin>` оставляет область прежней. `i = j` ставит чтение после всего тега, а не только после `<`.

[Строки 214–221 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L214-L221)

#### Блок 7. Читаем слово и ищем ключевой код

```cpp
case WORD: {
        int j = i, len = 0;
        while ( j < size && (isLetter ( text[j] ) || isDigit ( text[j] )) ) {
            if ( len < 60 ) buf[len] = (char)text[j];
            len++; j++;
        }
        buf[len < 60 ? len : 60] = '\0';
        i = j;

        const Rule* r = find ( WORDS, sizeof ( WORDS ) / sizeof ( Rule ), buf );
        if ( r ) {
            addLexema ( lt, r->lexema, line, pos, (int)LT_TI_NULLIDX, r->sub );
```

`j` идёт по буквам и цифрам, `len` считает полную длину, а копирование останавливается после 60 байтов, чтобы не выйти за рабочий буфер. `find` проверяет список ключевых слов. Для `digit` в ТЛ записывается код типа и уточнение `sub`, которое покажет, что это именно `digit`.

[Строки 222–233 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L222-L233)

#### Блок 8. Открываем origin или находим логический литерал

```cpp
    if ( r->lexema == LEX_ORIGIN && lt.size >= 2 && lt.table[lt.size - 2].lexema[0] == LEX_TAGOPEN ) {
        copyStr ( scope, TI_SCOPE_ORIGIN );
        curSub = -1;
    }
    break;
}
bool isTrue = check ( fTrue, buf );
if ( isTrue || check ( fFalse, buf ) ) {
    int v = isTrue ? 1 : 0;
    int idx = findLiteral ( it, IT::LOGIC, v, nullptr, 0 );
```

При заголовке `<origin>` имя области становится `origin`. Если слово не было ключевым, проверяются `true` и `false`. `v` получает 1 или 0, а `findLiteral` ищет уже сохранённое значение такого типа. Поэтому два `true` могут указывать на одну строку ТИ.

[Строки 234–243 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L234-L243)

#### Блок 9. Повторно используем логическую константу

```cpp
    if ( idx == (int)TI_NULLIDX ) {
        IT::Entry e = IT::NewEntry ( );
        e.idtype = IT::L;
        e.iddatatype = IT::LOGIC;
        e.value.vint = v;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
    }
    addLexema ( lt, LEX_LITERAL, line, pos, idx );
    break;
}
if ( !check ( fId, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );
```

При отсутствии совпадения создаётся строка вида `L` и типа `LOGIC`. Поле `vint` хранит 1 или 0. `idxfirstLE` запоминает номер первого появления. Затем `addLexema` ставит в ТЛ код литерала и ссылку на найденную или только что добавленную запись.

[Строки 244–255 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L244-L255)

#### Блок 10. Смотрим контекст перед именем

```cpp
if ( len > ID_MAXSIZE ) throw ERROR_THROW_IN ( 123, line, pos );

int n = lt.size;
char l1 = n >= 1 ? lt.table[n - 1].lexema[0] : 0;
char l2 = n >= 2 ? lt.table[n - 2].lexema[0] : 0;
IT::IDDATATYPE type = (l1 == LEX_TYPE) ? (IT::IDDATATYPE)lt.table[n - 1].sub : IT::NODEF;
int idx;

char declaration = 0;
switch ( l1 ) {
    case LEX_ACT:
        declaration = LEX_ACT;
        break;
```

`n` равно числу уже записанных лексем. `l1` и `l2` — два предыдущих кода. Для `<var digit a>` это `digit` и `var`. Тип берётся из поля `sub` лексемы `digit`. Дальше `declaration` выбирает, есть ли для данного имени специальный вид объявления.

[Строки 256–268 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L256-L268)

#### Блок 11. Отличаем имя функции, параметр и переменную

```cpp
    case LEX_TYPE:
        if ( l2 == LEX_UNIT ) declaration = LEX_UNIT;
        if ( declaration == 0 && inHeader ) declaration = LEX_TYPE;
        if ( declaration == 0 && l2 == LEX_VAR ) declaration = LEX_VAR;
        break;
}

switch ( declaration ) {
```

Перед именем функции видны `unit` и тип, перед именем переменной — `var` и тип. Внутри заголовка подпрограммы после типа может идти имя параметра. Условие `declaration == 0` сохраняет уже выбранный вариант и не даёт следующей проверке его затереть.

[Строки 269–276 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L269-L276)

#### Блок 12. Создаём запись функции и открываем её область

```cpp
case LEX_UNIT: {                                  // <unit тип ИМЯ
        IT::Entry e = IT::NewEntry ( );
        copyStr ( e.id, buf );
        e.idtype = IT::F;
        e.iddatatype = type;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
        copyStr ( scope, buf );
        curSub = idx;
        inHeader = true;
        break;
    }
```

В `<unit digit twice : digit n>` `buf` содержит `twice`, а `type` уже равен `DIGIT`. В ТИ сохраняются имя, вид `F` и тип результата. Номер записи запоминается в `curSub`, чтобы параметры можно было добавить к этой функции. Копия имени в `scope` пригодится для локальных имён.

[Строки 277–288 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L277-L288)

#### Блок 13. Создаём запись процедуры

```cpp
case LEX_ACT: {                                   // <act ИМЯ
        IT::Entry e = IT::NewEntry ( );
        copyStr ( e.id, buf );
        e.idtype = IT::R;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
        copyStr ( scope, buf );
        curSub = idx;
        inHeader = true;
        break;
    }
```

В `<act report : text label>` `report` получает вид `R`. Область и номер текущей подпрограммы сохраняются так же, как у функции, поэтому параметры можно привязать к `report`. Тип результата в этой ветке не записывается, поскольку процедура выполняет действия без возвращаемого значения.

[Строки 289–299 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L289-L299)

#### Блок 14. Сохраняем параметр в своей области

```cpp
case LEX_TYPE: {                                  // параметр тип ИМЯ
        IT::Entry e = IT::NewEntry ( );
        copyStr ( e.id, buf );
        copyStr ( e.scope, scope );
        e.idtype = IT::P;
        e.iddatatype = type;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
        if ( curSub >= 0 ) {
            IT::Entry& f = it.table[curSub];
```

У `n` из заголовка `twice` вид `P`, тип `digit`, область `twice`. Поэтому `n` из другой функции может иметь то же написание. `curSub` хранит строку самой функции, в которой нужно сохранить типы её параметров для поздней проверки вызова.

[Строки 300–309 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L300-L309)

#### Блок 15. Записываем тип параметра в сигнатуру

```cpp
        if ( f.nparams < TI_MAX_PARAMS ) f.ptype[f.nparams] = type;
        f.nparams++;
    }
    break;
}
```

`f.nparams` до увеличения является индексом нового параметра. Массив `ptype` заполняется только пока в нём есть место. Общий счётчик увеличивается всё равно, чтобы семантика могла обнаружить заголовок с превышением допустимого числа параметров.

[Строки 310–314 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L310-L314)

#### Блок 16. Сохраняем объявление обычной переменной

```cpp
case LEX_VAR: {                                   // <var тип ИМЯ
        IT::Entry e = IT::NewEntry ( );
        copyStr ( e.id, buf );
        copyStr ( e.scope, scope );
        e.idtype = IT::V;
        e.iddatatype = type;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
        pendingVar = idx;
        break;
    }
```

У `<var digit a[3]>` на этом шаге `a` получает вид `V`. `pendingVar` хранит номер именно этой строки ТИ. Как только встретится следующая значимая лексема, можно будет отличить `a[3]` от обычного объявления `a`.

[Строки 315–325 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L315-L325)

#### Блок 17. Создаём временную строку для использованного имени

```cpp
default: {                                   // имя используется в выражении или инструкции
        IT::Entry e = IT::NewEntry ( );
        copyStr ( e.id, buf );
        copyStr ( e.scope, scope );
        e.idtype = IT::N;
        e.idxfirstLE = lt.size;
        idx = IT::Add ( it, e );
        break;
```

У `a` из `<showline a[i]>` нет контекста объявления. Лексер записывает написание, область и номер лексемы с видом `N`. Позже `resolveNames` найдёт объявление в нужной области и обновит ссылку.

[Строки 326–333 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L326-L333)

#### Блок 18. Связываем лексему имени со строкой ТИ

```cpp
            }
    }
    addLexema ( lt, LEX_ID, line, pos, idx );
    break;
}
     //  целочисленный литерал
```

У каждого варианта выше уже получен `idx`. Один вызов `addLexema` записывает код `LEX_ID`, координаты и этот номер. Синтаксис использует код имени, а семантика через номер получит саму запись.

[Строки 334–339 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L334-L339)

#### Блок 19. Проверяем форму десятичного целого

```cpp
case INTEGER: {
        int j = i, len = 0;
        bool onlyDigits = true;
        while ( j < size && (isDigit ( text[j] ) || isLetter ( text[j] )) ) {
            if ( !isDigit ( text[j] ) ) onlyDigits = false;
            if ( len < 60 ) buf[len] = (char)text[j];
            len++; j++;
        }
        buf[len < 60 ? len : 60] = '\0';
        if ( !onlyDigits ) throw ERROR_THROW_IN ( 122, line, pos );
        if ( len > 1 && buf[0] == '0' ) throw ERROR_THROW_IN ( 129, line, pos );
        if ( len > 10 || (len == 10 && strcmp ( buf, "2147483647" ) > 0) ) throw ERROR_THROW_IN ( 128, line, pos );
```

`j` идёт по всей цепочке букв и цифр, чтобы `12abc` не превратилось молча в число и имя. `onlyDigits` отмечает наличие букв. Для `01` выдаётся 129, а значение больше 2147483647 проверяется по длине и сравнению десятичных строк до преобразования в число.

[Строки 340–351 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L340-L351)

#### Блок 20. Преобразуем число после проверок

```cpp
if ( !check ( fIntLit, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );

int v = atoi ( buf );
int idx = findLiteral ( it, IT::DIGIT, v, nullptr, 0 );
if ( idx == (int)TI_NULLIDX ) {
    IT::Entry e = IT::NewEntry ( );
    e.idtype = IT::L;
    e.iddatatype = IT::DIGIT;
    e.value.vint = v;
    e.idxfirstLE = lt.size;
    idx = IT::Add ( it, e );
}
```

Конечный автомат подтверждает форму литерала. Только потом `atoi` превращает байты `'7'` в число 7. Такую запись ищем в ТИ по типу и значению. Если её ещё нет, записываем `L`, `DIGIT` и само число в `vint`.

[Строки 352–363 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L352-L363)

#### Блок 21. Записываем размер массива, когда его ждут

```cpp
    if ( pendingSize >= 0 )                                  // <var тип имя [РАЗМЕР]
    {
        it.table[pendingSize].arrsize = v;
        pendingSize = -1;
    }
    addLexema ( lt, LEX_LITERAL, line, pos, idx );
    i = j;
    break;
}
        //  символьный литерал 'x' и строковый литерал "..."
```

После `[` в объявлении `pendingSize` хранит номер массива. Тогда число `v` заполняет `arrsize` именно этого массива, а ожидание снимается. Лексема числа всё равно добавляется в ТЛ, чтобы синтаксический анализатор видел размер между скобками.

[Строки 364–373 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L364-L373)

#### Блок 22. Находим закрывающую кавычку и проверяем длину

```cpp
case QUOTED_LITERAL: {
        IT::IDDATATYPE type = (c == '\'') ? IT::LETTER : IT::TEXT;
        int j = i + 1;
        while ( j < size && text[j] != c && text[j] != IN_CODE_SEP ) j++;
        if ( j >= size || text[j] != c )                         // нет закрывающей кавычки в строке
            throw ERROR_THROW_IN ( type == IT::LETTER ? 124 : 125, line, pos );
        int len = j - i - 1;                                   // длина без кавычек
        if ( type == IT::LETTER && len != 1 ) throw ERROR_THROW_IN ( 126, line, pos );
        if ( type == IT::TEXT && len > TI_STR_MAXSIZE ) throw ERROR_THROW_IN ( 127, line, pos );

        memcpy ( buf, text + i, len + 2 );
        buf[len + 2] = '\0';
```

`c` — открывающая кавычка, а `j` идёт по содержимому до такой же кавычки или конца строки. Без закрытия получаем 124 для `letter` или 125 для `text`. `len = j - i - 1` исключает обе кавычки. Для `letter` нужен один байт, для `text` допускается до 255 байтов.

[Строки 374–385 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L374-L385)

#### Блок 23. Проверяем допустимые байты содержимого

```cpp
if ( !check ( type == IT::LETTER ? fLetterLiteral : fTextLiteral, buf ) )
    throw ERROR_THROW_IN ( 122, line, pos );

const char* body = (const char*)(text + i + 1);
int idx = findLiteral ( it, type, 0, body, len );
```

Автомат получает полную цепочку с открывающей и закрывающей кавычками из `buf`. Он проверяет допустимые переходы для нужного типа. Для поиска значения в ТИ `body` показывает только текст после открывающей кавычки, а `len` ограничивает его до закрытия.

[Строки 386–390 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L386-L390)

#### Блок 24. Копируем само значение в ТИ

```cpp
if ( idx == (int)TI_NULLIDX ) {
    IT::Entry e = IT::NewEntry ( );
    e.idtype = IT::L;
    e.iddatatype = type;
    e.value.vstr.len = (unsigned char)len;
    memcpy ( e.value.vstr.str, body, len );
    e.value.vstr.str[len] = '\0';
    e.idxfirstLE = lt.size;
    idx = IT::Add ( it, e );
}
addLexema ( lt, LEX_LITERAL, line, pos, idx );
i = j + 1;
break;
```

Если прежней записи нет, сохраняем вид `L`, нужный тип, длину и байты содержимого. Нулевой байт добавляется после текста, чтобы его можно было использовать как C-строку. После `addLexema` индекс `i` ставится на байт за закрывающей кавычкой.

[Строки 391–403 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L391-L403)

#### Блок 25. Распознаём одиночный знак

```cpp
    }
                   //  односимвольные лексемы
case SYMBOL: {
        buf[0] = (char)c; buf[1] = '\0';
        const Rule* r = find ( SYMBOLS, sizeof ( SYMBOLS ) / sizeof ( Rule ), buf );
        if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );          // например, русская буква вне литерала
        addLexema ( lt, r->lexema, line, pos );
        switch ( r->lexema ) {
            case LEX_TAGCLOSE:
                inHeader = false;
                break;
```

Для символа вроде `=` в `buf` кладётся один байт и ноль. `find` ищет его в списке знаков. У `>` есть дополнительное действие: оно закрывает заголовок, поэтому следующий идентификатор уже не считается новым параметром.

[Строки 404–414 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L404-L414)

#### Блок 26. Отмечаем массив при объявлении

```cpp
case LEX_LBRACKET:
    if ( pendingVar >= 0 && lt.size >= 2 &&
        lt.table[lt.size - 2].idxTI == pendingVar ) {
        it.table[pendingVar].idtype = IT::A;
        pendingSize = pendingVar;
    }
    break;
default:
    break;
```

Если перед `[` стоит та самая переменная, которую хранит `pendingVar`, её вид меняется на `A`. `pendingSize` запоминает её номер до чтения размера. Когда `[` встретится в `<showline a[i]>`, нового объявления перед ней не будет, поэтому вид записи здесь не меняется.

[Строки 415–423 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L415-L423)

#### Блок 27. Сбрасываем признаки, которые больше не нужны

```cpp
                    }
                    i++;
                    break;
                }
        }

        // «ожидания» живут ровно одну лексему:
        // после имени в <var тип имя ждем [, после [ ждем размер
        if ( lt.size > lexBefore ) {
            char last = lt.table[lt.size - 1].lexema[0];
            if ( last != LEX_ID && last != LEX_LBRACKET ) pendingVar = -1;
            if ( last != LEX_LBRACKET ) pendingSize = -1;
        }
    }
}
```

После одиночного знака идём к следующему байту. Если добавилась новая лексема, её код в `last` решает, нужно ли помнить только что объявленное имя и ждать размер. Это ограничивает ожидание ближайшей лексемой. Старая переменная не превратится в массив от скобки в другой инструкции.

[Строки 424–438 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L424-L438)

## Данные, типы и макросы файла

#### Блок 1. Переходы внутри кавычек

```cpp
#include "Header.h"
#include "Graphs.h"

namespace Lexer
{
    static char EMPTY[] = "";

    // Готовые переходы хранятся статически и передаются узлу по указателю.
    static FST::RELATION letterTransitions[] = { CHRCHARS ( 2 ) };
    static FST::RELATION textTransitions[] = {
        STRCHARS ( 1 ), FST::RELATION ( '"', 2 )
    };
    static_assert (sizeof letterTransitions / sizeof letterTransitions[0] == 220);
    static_assert (sizeof textTransitions / sizeof textTransitions[0] == 221);

```

- Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.
- Подключает `Graphs.h`. Содержит таблицы переходов конечных автоматов лексера.
- Объявляет массив `EMPTY[]` с элементами типа `char`.
- Разворачивает разрешённые байты letter в переходы из узла 1 в состояние 2.
- Объявляет массив `textTransitions[]` с элементами типа `FST::RELATION`.
- Переходы по входным байтам `'"'` → `2`.
- На этапе компиляции проверяет 220 переходов для содержания letter.
- На этапе компиляции проверяет 221 переход text, включая закрывающую двойную кавычку.

[Строки 1–15 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L1-L15)

#### Блок 2. Переходы внутри кавычек

```cpp

static FST::FST fLetterLiteral ( EMPTY, 4,
    FST::NODE ( 1, FST::RELATION ( '\'', 1 ) ),
    literalNode ( 220, letterTransitions ),
    FST::NODE ( 1, FST::RELATION ( '\'', 3 ) ),
    FST::NODE ( )
);

static FST::FST fTextLiteral ( EMPTY, 3,
    FST::NODE ( 1, FST::RELATION ( '"', 1 ) ),
    literalNode ( 221, textTransitions ),
    FST::NODE ( )
);
```

- Создаёт автомат символьного литерала из четырёх состояний. EMPTY временно служит входом до вызова check.
- Переходы по входным байтам `'\''` → `1`.
- Привязывает 220 байтов допустимых символов к узлу, который читает содержимое letter.
- Переходы по входным байтам `'\''` → `3`.
- Задаёт конечный узел автомата без исходящих переходов.
- Заканчивает текущий блок либо список аргументов.
- Создаёт автомат строкового литерала из трёх состояний. Допустимый байт возвращает автомат к чтению содержимого.
- Переходы по входным байтам `'"'` → `1`.
- Подключает узел с 220 байтами содержимого и одним отдельным переходом для закрывающей кавычки.

[Строки 23–35 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L23-L35)

#### Блок 3. Автоматы letter и text

```cpp

//  конечные автоматы
static FST::FST fDigit ( EMPTY, FST_DIGIT ), fLetter ( EMPTY, FST_LETTER ),
    fLogic ( EMPTY, FST_LOGIC ), fText ( EMPTY, FST_TEXT ),
    fUnit ( EMPTY, FST_UNIT ), fAct ( EMPTY, FST_ACT ),
    fOrigin ( EMPTY, FST_ORIGIN ), fVar ( EMPTY, FST_VAR ),
    fSet ( EMPTY, FST_SET ), fRun ( EMPTY, FST_RUN ),
    fSpin ( EMPTY, FST_SPIN ), fCheck ( EMPTY, FST_CHECK ),
    fOther ( EMPTY, FST_OTHER ), fGive ( EMPTY, FST_GIVE ),
    fAsk ( EMPTY, FST_ASK ), fShow ( EMPTY, FST_SHOW ),
    fShowline ( EMPTY, FST_SHOWLINE ), fLoop ( EMPTY, FST_LOOP ),
    fFrom ( EMPTY, FST_FROM ), fTo ( EMPTY, FST_TO ),
    fChoose ( EMPTY, FST_CHOOSE ), fWhen ( EMPTY, FST_WHEN ),
```

- Создаёт автоматы `fDigit` по переходам `FST_DIGIT`, `fLetter` по переходам `FST_LETTER`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fLogic` по переходам `FST_LOGIC`, `fText` по переходам `FST_TEXT`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fUnit` по переходам `FST_UNIT`, `fAct` по переходам `FST_ACT`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fOrigin` по переходам `FST_ORIGIN`, `fVar` по переходам `FST_VAR`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fSet` по переходам `FST_SET`, `fRun` по переходам `FST_RUN`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fSpin` по переходам `FST_SPIN`, `fCheck` по переходам `FST_CHECK`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fOther` по переходам `FST_OTHER`, `fGive` по переходам `FST_GIVE`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fAsk` по переходам `FST_ASK`, `fShow` по переходам `FST_SHOW`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fShowline` по переходам `FST_SHOWLINE`, `fLoop` по переходам `FST_LOOP`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fFrom` по переходам `FST_FROM`, `fTo` по переходам `FST_TO`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fChoose` по переходам `FST_CHOOSE`, `fWhen` по переходам `FST_WHEN`. EMPTY заменится входной строкой перед проверкой.

[Строки 36–48 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L36-L48)

#### Блок 4. Автоматы слов и знаков

```cpp
fTrue ( EMPTY, FST_TRUE ), fFalse ( EMPTY, FST_FALSE ),
fEqual ( EMPTY, FST_EQUAL ), fNoteq ( EMPTY, FST_NOTEQ ),
fLess ( EMPTY, FST_LESS ), fMore ( EMPTY, FST_MORE ),
fLesseq ( EMPTY, FST_LESSEQ ), fMoreeq ( EMPTY, FST_MOREEQ ),
fAnd ( EMPTY, FST_AND ), fOr ( EMPTY, FST_OR ),
fNot ( EMPTY, FST_NOT ),
fEndUnit ( EMPTY, FST_ENDUNIT ), fEndAct ( EMPTY, FST_ENDACT ),
fEndOrigin ( EMPTY, FST_ENDORIGIN ), fEndSpin ( EMPTY, FST_ENDSPIN ),
fEndCheck ( EMPTY, FST_ENDCHECK ), fEndLoop ( EMPTY, FST_ENDLOOP ),
fEndChoose ( EMPTY, FST_ENDCHOOSE ),
fId ( EMPTY, FST_ID ), fIntLit ( EMPTY, FST_INTLIT ),
fTagOpen ( EMPTY, FST_TAGOPEN ), fTagClose ( EMPTY, FST_TAGCLOSE ),
fAssign ( EMPTY, FST_ASSIGN ), fColon ( EMPTY, FST_COLON ),
```

- Создаёт автоматы `fTrue` по переходам `FST_TRUE`, `fFalse` по переходам `FST_FALSE`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fEqual` по переходам `FST_EQUAL`, `fNoteq` по переходам `FST_NOTEQ`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fLess` по переходам `FST_LESS`, `fMore` по переходам `FST_MORE`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fLesseq` по переходам `FST_LESSEQ`, `fMoreeq` по переходам `FST_MOREEQ`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fAnd` по переходам `FST_AND`, `fOr` по переходам `FST_OR`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fNot` по переходам `FST_NOT`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fEndUnit` по переходам `FST_ENDUNIT`, `fEndAct` по переходам `FST_ENDACT`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fEndOrigin` по переходам `FST_ENDORIGIN`, `fEndSpin` по переходам `FST_ENDSPIN`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fEndCheck` по переходам `FST_ENDCHECK`, `fEndLoop` по переходам `FST_ENDLOOP`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fEndChoose` по переходам `FST_ENDCHOOSE`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fId` по переходам `FST_ID`, `fIntLit` по переходам `FST_INTLIT`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fTagOpen` по переходам `FST_TAGOPEN`, `fTagClose` по переходам `FST_TAGCLOSE`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fAssign` по переходам `FST_ASSIGN`, `fColon` по переходам `FST_COLON`. EMPTY заменится входной строкой перед проверкой.

[Строки 49–61 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L49-L61)

#### Блок 5. Задаём поля для следующих этапов

```cpp
    fComma ( EMPTY, FST_COMMA ), fLeftHesis ( EMPTY, FST_LEFTHESIS ),
    fRightHesis ( EMPTY, FST_RIGHTHESIS ), fLBracket ( EMPTY, FST_LBRACKET ),
    fRBracket ( EMPTY, FST_RBRACKET ), fPlus ( EMPTY, FST_PLUS ),
    fMinus ( EMPTY, FST_MINUS ), fStar ( EMPTY, FST_STAR ),
    fDirSlash ( EMPTY, FST_DIRSLASH ), fRemainder ( EMPTY, FST_REMAINDER );

struct Rule { FST::FST* fst; char lexema; int sub; };

// ключевые слова
static Rule WORDS[] = {
    { &fDigit, LEX_TYPE, IT::DIGIT },   { &fLetter, LEX_TYPE, IT::LETTER },
    { &fLogic, LEX_TYPE, IT::LOGIC },   { &fText, LEX_TYPE, IT::TEXT },
    { &fUnit, LEX_UNIT, 0 },            { &fAct, LEX_ACT, 0 },
```

- Создаёт автоматы `fComma` по переходам `FST_COMMA`, `fLeftHesis` по переходам `FST_LEFTHESIS`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fRightHesis` по переходам `FST_RIGHTHESIS`, `fLBracket` по переходам `FST_LBRACKET`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fRBracket` по переходам `FST_RBRACKET`, `fPlus` по переходам `FST_PLUS`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fMinus` по переходам `FST_MINUS`, `fStar` по переходам `FST_STAR`. EMPTY заменится входной строкой перед проверкой.
- Создаёт автоматы `fDirSlash` по переходам `FST_DIRSLASH`, `fRemainder` по переходам `FST_REMAINDER`. EMPTY заменится входной строкой перед проверкой.
- Объявляет описание лексического правила. fst — автомат, lexema — выходной код, sub — уточняющее значение.
- Начинает таблицу автоматов ключевых слов и операторов, записанных словами.
- Связывает автоматы с выходными лексемами. `fDigit` даёт `LEX_TYPE` («тип данных») и записывает `IT::DIGIT` в sub. `fLetter` даёт `LEX_TYPE` («тип данных») и записывает `IT::LETTER` в sub.
- Связывает автоматы с выходными лексемами. `fLogic` даёт `LEX_TYPE` («тип данных») и записывает `IT::LOGIC` в sub. `fText` даёт `LEX_TYPE` («тип данных») и записывает `IT::TEXT` в sub.
- Связывает автоматы с выходными лексемами. `fUnit` даёт `LEX_UNIT` («функция unit»), поле sub оставляет нулевым. `fAct` даёт `LEX_ACT` («процедура act»), поле sub оставляет нулевым.

[Строки 62–74 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L62-L74)

#### Блок 6. Правила распознавания

```cpp
{ &fOrigin, LEX_ORIGIN, 0 },        { &fVar, LEX_VAR, 0 },
{ &fSet, LEX_SET, 0 },              { &fRun, LEX_RUN, 0 },
{ &fSpin, LEX_SPIN, 0 },            { &fCheck, LEX_CHECK, 0 },
{ &fOther, LEX_OTHER, 0 },          { &fGive, LEX_GIVE, 0 },
{ &fAsk, LEX_ASK, 0 },              { &fShow, LEX_SHOW, 0 },
{ &fShowline, LEX_SHOWLINE, 0 },    { &fLoop, LEX_LOOP, 0 },
{ &fFrom, LEX_FROM, 0 },            { &fTo, LEX_TO, 0 },
{ &fChoose, LEX_CHOOSE, 0 },        { &fWhen, LEX_WHEN, 0 },
{ &fEqual, LEX_COMPARE, LT::OP_EQUAL },   { &fNoteq, LEX_COMPARE, LT::OP_NOTEQ },
{ &fLess, LEX_COMPARE, LT::OP_LESS },     { &fMore, LEX_COMPARE, LT::OP_MORE },
{ &fLesseq, LEX_COMPARE, LT::OP_LESSEQ }, { &fMoreeq, LEX_COMPARE, LT::OP_MOREEQ },
{ &fAnd, LEX_LOGICOP, LT::OP_AND },       { &fOr, LEX_LOGICOP, LT::OP_OR },
{ &fNot, LEX_NOT, 0 }
```

- Связывает автоматы с выходными лексемами. `fOrigin` даёт `LEX_ORIGIN` («главный блок origin»), поле sub оставляет нулевым. `fVar` даёт `LEX_VAR` («объявление var»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fSet` даёт `LEX_SET` («присваивание set»), поле sub оставляет нулевым. `fRun` даёт `LEX_RUN` («вызов процедуры run»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fSpin` даёт `LEX_SPIN` («цикл spin»), поле sub оставляет нулевым. `fCheck` даёт `LEX_CHECK` («условие check»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fOther` даёт `LEX_OTHER` («ветка other»), поле sub оставляет нулевым. `fGive` даёт `LEX_GIVE` («возврат give»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fAsk` даёт `LEX_ASK` («ввод ask»), поле sub оставляет нулевым. `fShow` даёт `LEX_SHOW` («вывод show»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fShowline` даёт `LEX_SHOWLINE` («вывод showline»), поле sub оставляет нулевым. `fLoop` даёт `LEX_LOOP` («цикл loop»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fFrom` даёт `LEX_FROM` («слово from»), поле sub оставляет нулевым. `fTo` даёт `LEX_TO` («слово to»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fChoose` даёт `LEX_CHOOSE` («оператор choose»), поле sub оставляет нулевым. `fWhen` даёт `LEX_WHEN` («ветка when»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fEqual` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_EQUAL` в sub. `fNoteq` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_NOTEQ` в sub.
- Связывает автоматы с выходными лексемами. `fLess` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_LESS` в sub. `fMore` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_MORE` в sub.
- Связывает автоматы с выходными лексемами. `fLesseq` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_LESSEQ` в sub. `fMoreeq` даёт `LEX_COMPARE` («операция сравнения») и записывает `LT::OP_MOREEQ` в sub.
- Связывает автоматы с выходными лексемами. `fAnd` даёт `LEX_LOGICOP` («операция and/or») и записывает `LT::OP_AND` в sub. `fOr` даёт `LEX_LOGICOP` («операция and/or») и записывает `LT::OP_OR` в sub.
- Связывает автоматы с выходными лексемами. `fNot` даёт `LEX_NOT` («отрицание not»), поле sub оставляет нулевым.

[Строки 75–87 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L75-L87)

#### Блок 7. Правила распознавания

```cpp
};
// закрывающие инструкции
static Rule ENDS[] = {
    { &fEndUnit, LEX_END_UNIT, 0 },     { &fEndAct, LEX_END_ACT, 0 },
    { &fEndOrigin, LEX_END_ORIGIN, 0 }, { &fEndSpin, LEX_END_SPIN, 0 },
    { &fEndCheck, LEX_END_CHECK, 0 },   { &fEndLoop, LEX_END_LOOP, 0 },
    { &fEndChoose, LEX_END_CHOOSE, 0 }
};
// односимвольные лексемы: лексема совпадает с символом
static Rule SYMBOLS[] = {
    { &fTagOpen, LEX_TAGOPEN, 0 },      { &fTagClose, LEX_TAGCLOSE, 0 },
    { &fAssign, LEX_ASSIGN, 0 },        { &fColon, LEX_COLON, 0 },
    { &fComma, LEX_COMMA, 0 },          { &fLeftHesis, LEX_LEFTHESIS, 0 },
```

- Начинает таблицу автоматов закрывающих тегов.
- Связывает автоматы с выходными лексемами. `fEndUnit` даёт `LEX_END_UNIT` («конец функции»), поле sub оставляет нулевым. `fEndAct` даёт `LEX_END_ACT` («конец процедуры»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fEndOrigin` даёт `LEX_END_ORIGIN` («конец главного блока»), поле sub оставляет нулевым. `fEndSpin` даёт `LEX_END_SPIN` («конец цикла spin»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fEndCheck` даёт `LEX_END_CHECK` («конец check»), поле sub оставляет нулевым. `fEndLoop` даёт `LEX_END_LOOP` («конец loop»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fEndChoose` даёт `LEX_END_CHOOSE` («конец choose»), поле sub оставляет нулевым.
- Начинает таблицу распознавания одиночных знаков.
- Связывает автоматы с выходными лексемами. `fTagOpen` даёт `LEX_TAGOPEN` («знак <»), поле sub оставляет нулевым. `fTagClose` даёт `LEX_TAGCLOSE` («знак >»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fAssign` даёт `LEX_ASSIGN` («присваивание»), поле sub оставляет нулевым. `fColon` даёт `LEX_COLON` («двоеточие»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fComma` даёт `LEX_COMMA` («запятая»), поле sub оставляет нулевым. `fLeftHesis` даёт `LEX_LEFTHESIS` («открывающая круглая скобка»), поле sub оставляет нулевым.

[Строки 88–100 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L88-L100)

#### Блок 8. Закрывающие теги и одиночные знаки

```cpp
    { &fRightHesis, LEX_RIGHTHESIS, 0 },{ &fLBracket, LEX_LBRACKET, 0 },
    { &fRBracket, LEX_RBRACKET, 0 },    { &fPlus, LEX_PLUS, 0 },
    { &fMinus, LEX_MINUS, 0 },          { &fStar, LEX_STAR, 0 },
    { &fDirSlash, LEX_DIRSLASH, 0 },    { &fRemainder, LEX_REMAINDER, 0 }
};

```

- Связывает автоматы с выходными лексемами. `fRightHesis` даёт `LEX_RIGHTHESIS` («закрывающая круглая скобка»), поле sub оставляет нулевым. `fLBracket` даёт `LEX_LBRACKET` («открывающая квадратная скобка»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fRBracket` даёт `LEX_RBRACKET` («закрывающая квадратная скобка»), поле sub оставляет нулевым. `fPlus` даёт `LEX_PLUS` («сложение»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fMinus` даёт `LEX_MINUS` («вычитание»), поле sub оставляет нулевым. `fStar` даёт `LEX_STAR` («умножение»), поле sub оставляет нулевым.
- Связывает автоматы с выходными лексемами. `fDirSlash` даёт `LEX_DIRSLASH` («деление»), поле sub оставляет нулевым. `fRemainder` даёт `LEX_REMAINDER` («остаток от деления»), поле sub оставляет нулевым.

[Строки 101–106 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L101-L106)

#### Блок 9. Запуск автомата и выбор правила

```cpp

// копирование имени длиной не больше ID_MAXSIZE
```

После перебора правил управление переходит к следующим вспомогательным функциям. Доступ к слову получили через указатель на найденное правило или через метку отсутствия.

[Строки 119–120 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L119-L120)

#### Блок 10. Задаём поля для следующих этапов

```cpp

enum TokenKind { END_TAG, WORD, INTEGER, QUOTED_LITERAL, SYMBOL };

```

Объявляет тип, набор полей или псевдоним `enum TokenKind { END_TAG, WORD, INTEGER, QUOTED_LITERAL, SYMBOL }`.

[Строки 130–132 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L130-L132)

#### Блок 11. Готовим данные и выполняем следующий шаг

```cpp

// одинаковые литералы хранятся один раз
```

Здесь заканчиваются вспомогательные определения для определения вида лексемы. Следующая функция сможет читать готовые строки ТИ и искать одинаковые значения.

[Строки 141–142 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L141-L142)

#### Блок 12. Добавление лексемы

```cpp

//  лексический анализ
```

Дальше начинается основной проход по исходнику. До него код умеет классифицировать символы, проверить автоматы и записать отдельную лексему.

[Строки 172–173 в исходнике](../../ZDN-2026/Project1/Lexer.cpp#L172-L173)

## Имена и переменные


- **`buf`** — временный буфер.
- **`idx`** — индекс найденной или новой записи.
- **`lt`** — таблица лексем.
- **`size`** — число байтов входного буфера.
- **`len`** — длина цепочки.
- **`i`** — индекс прохода.
- **`line`** — номер строки.
- **`pos`** — текущая позиция.
- **`it`** — таблица идентификаторов.
- **`j`** — позиция, которой лексер ищет конец текущей цепочки.
- **`type`** — тип данных.
- **`c`** — код текущего символа.
- **`lexema`** — код лексемы.
- **`r`** — найденное правило, из которого берётся код лексемы.
- **`idtype`** — вид записи ТИ.
- **`table`** — указатель на массив записей.
- **`scope`** — область видимости имени.

- **`iddatatype`** — тип значения.
- **`idxfirstLE`** — позиция первого вхождения в ТЛ.
- **`pendingVar`** — индекс только что объявленной переменной.
- **`v`** — значение распознанного литерала.
- **`value`** — значение, с которым работает текущий участок.
- **`pendingSize`** — индекс массива, для которого ожидается размер.
- **`inHeader`** — признак чтения заголовка подпрограммы.
- **`k`** — номер очередного правила в проверяемом наборе.
- **`result`** — результат функции или код завершения.
- **`sub`** — уточняющий код лексемы.
- **`n`** — число уже записанных лексем, когда лексер смотрит предыдущие коды.

- **`node`** — текущий узел конечного автомата.
- **`vint`** — числовое значение литерала.
- **`vstr`** — поле строкового или символьного значения.
- **`body`** — тело литерала либо буфер ассемблерных команд тела.
- **`in`** — прочитанный вход.
- **`nparams`** — число параметров.
- **`idxTI`** — индекс записи в ТИ.
- **`ptype`** — типы параметров.
- **`src`** — источник копирования.
- **`arrsize`** — размер массива в элементах.
- **`n_relation`** — число исходящих переходов.
- **`relations`** — массив исходящих переходов.
- **`sn`** — строка в исходнике.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"
#include "Graphs.h"

namespace Lexer
{
    static char EMPTY[] = "";

    // Готовые переходы хранятся статически и передаются узлу по указателю.
    static FST::RELATION letterTransitions[] = { CHRCHARS ( 2 ) };
    static FST::RELATION textTransitions[] = {
        STRCHARS ( 1 ), FST::RELATION ( '"', 2 )
    };
    static_assert (sizeof letterTransitions / sizeof letterTransitions[0] == 220);
    static_assert (sizeof textTransitions / sizeof textTransitions[0] == 221);

    static FST::NODE literalNode ( short count, FST::RELATION* transitions )
    {
        FST::NODE node;
        node.n_relation = count;
        node.relations = transitions;
        return node;
    }

    static FST::FST fLetterLiteral ( EMPTY, 4,
        FST::NODE ( 1, FST::RELATION ( '\'', 1 ) ),
        literalNode ( 220, letterTransitions ),
        FST::NODE ( 1, FST::RELATION ( '\'', 3 ) ),
        FST::NODE ( )
    );

    static FST::FST fTextLiteral ( EMPTY, 3,
        FST::NODE ( 1, FST::RELATION ( '"', 1 ) ),
        literalNode ( 221, textTransitions ),
        FST::NODE ( )
    );

    //  конечные автоматы
    static FST::FST fDigit ( EMPTY, FST_DIGIT ), fLetter ( EMPTY, FST_LETTER ),
        fLogic ( EMPTY, FST_LOGIC ), fText ( EMPTY, FST_TEXT ),
        fUnit ( EMPTY, FST_UNIT ), fAct ( EMPTY, FST_ACT ),
        fOrigin ( EMPTY, FST_ORIGIN ), fVar ( EMPTY, FST_VAR ),
        fSet ( EMPTY, FST_SET ), fRun ( EMPTY, FST_RUN ),
        fSpin ( EMPTY, FST_SPIN ), fCheck ( EMPTY, FST_CHECK ),
        fOther ( EMPTY, FST_OTHER ), fGive ( EMPTY, FST_GIVE ),
        fAsk ( EMPTY, FST_ASK ), fShow ( EMPTY, FST_SHOW ),
        fShowline ( EMPTY, FST_SHOWLINE ), fLoop ( EMPTY, FST_LOOP ),
        fFrom ( EMPTY, FST_FROM ), fTo ( EMPTY, FST_TO ),
        fChoose ( EMPTY, FST_CHOOSE ), fWhen ( EMPTY, FST_WHEN ),
        fTrue ( EMPTY, FST_TRUE ), fFalse ( EMPTY, FST_FALSE ),
        fEqual ( EMPTY, FST_EQUAL ), fNoteq ( EMPTY, FST_NOTEQ ),
        fLess ( EMPTY, FST_LESS ), fMore ( EMPTY, FST_MORE ),
        fLesseq ( EMPTY, FST_LESSEQ ), fMoreeq ( EMPTY, FST_MOREEQ ),
        fAnd ( EMPTY, FST_AND ), fOr ( EMPTY, FST_OR ),
        fNot ( EMPTY, FST_NOT ),
        fEndUnit ( EMPTY, FST_ENDUNIT ), fEndAct ( EMPTY, FST_ENDACT ),
        fEndOrigin ( EMPTY, FST_ENDORIGIN ), fEndSpin ( EMPTY, FST_ENDSPIN ),
        fEndCheck ( EMPTY, FST_ENDCHECK ), fEndLoop ( EMPTY, FST_ENDLOOP ),
        fEndChoose ( EMPTY, FST_ENDCHOOSE ),
        fId ( EMPTY, FST_ID ), fIntLit ( EMPTY, FST_INTLIT ),
        fTagOpen ( EMPTY, FST_TAGOPEN ), fTagClose ( EMPTY, FST_TAGCLOSE ),
        fAssign ( EMPTY, FST_ASSIGN ), fColon ( EMPTY, FST_COLON ),
        fComma ( EMPTY, FST_COMMA ), fLeftHesis ( EMPTY, FST_LEFTHESIS ),
        fRightHesis ( EMPTY, FST_RIGHTHESIS ), fLBracket ( EMPTY, FST_LBRACKET ),
        fRBracket ( EMPTY, FST_RBRACKET ), fPlus ( EMPTY, FST_PLUS ),
        fMinus ( EMPTY, FST_MINUS ), fStar ( EMPTY, FST_STAR ),
        fDirSlash ( EMPTY, FST_DIRSLASH ), fRemainder ( EMPTY, FST_REMAINDER );

    struct Rule { FST::FST* fst; char lexema; int sub; };

    // ключевые слова
    static Rule WORDS[] = {
        { &fDigit, LEX_TYPE, IT::DIGIT },   { &fLetter, LEX_TYPE, IT::LETTER },
        { &fLogic, LEX_TYPE, IT::LOGIC },   { &fText, LEX_TYPE, IT::TEXT },
        { &fUnit, LEX_UNIT, 0 },            { &fAct, LEX_ACT, 0 },
        { &fOrigin, LEX_ORIGIN, 0 },        { &fVar, LEX_VAR, 0 },
        { &fSet, LEX_SET, 0 },              { &fRun, LEX_RUN, 0 },
        { &fSpin, LEX_SPIN, 0 },            { &fCheck, LEX_CHECK, 0 },
        { &fOther, LEX_OTHER, 0 },          { &fGive, LEX_GIVE, 0 },
        { &fAsk, LEX_ASK, 0 },              { &fShow, LEX_SHOW, 0 },
        { &fShowline, LEX_SHOWLINE, 0 },    { &fLoop, LEX_LOOP, 0 },
        { &fFrom, LEX_FROM, 0 },            { &fTo, LEX_TO, 0 },
        { &fChoose, LEX_CHOOSE, 0 },        { &fWhen, LEX_WHEN, 0 },
        { &fEqual, LEX_COMPARE, LT::OP_EQUAL },   { &fNoteq, LEX_COMPARE, LT::OP_NOTEQ },
        { &fLess, LEX_COMPARE, LT::OP_LESS },     { &fMore, LEX_COMPARE, LT::OP_MORE },
        { &fLesseq, LEX_COMPARE, LT::OP_LESSEQ }, { &fMoreeq, LEX_COMPARE, LT::OP_MOREEQ },
        { &fAnd, LEX_LOGICOP, LT::OP_AND },       { &fOr, LEX_LOGICOP, LT::OP_OR },
        { &fNot, LEX_NOT, 0 }
    };
    // закрывающие инструкции
    static Rule ENDS[] = {
        { &fEndUnit, LEX_END_UNIT, 0 },     { &fEndAct, LEX_END_ACT, 0 },
        { &fEndOrigin, LEX_END_ORIGIN, 0 }, { &fEndSpin, LEX_END_SPIN, 0 },
        { &fEndCheck, LEX_END_CHECK, 0 },   { &fEndLoop, LEX_END_LOOP, 0 },
        { &fEndChoose, LEX_END_CHOOSE, 0 }
    };
    // односимвольные лексемы: лексема совпадает с символом
    static Rule SYMBOLS[] = {
        { &fTagOpen, LEX_TAGOPEN, 0 },      { &fTagClose, LEX_TAGCLOSE, 0 },
        { &fAssign, LEX_ASSIGN, 0 },        { &fColon, LEX_COLON, 0 },
        { &fComma, LEX_COMMA, 0 },          { &fLeftHesis, LEX_LEFTHESIS, 0 },
        { &fRightHesis, LEX_RIGHTHESIS, 0 },{ &fLBracket, LEX_LBRACKET, 0 },
        { &fRBracket, LEX_RBRACKET, 0 },    { &fPlus, LEX_PLUS, 0 },
        { &fMinus, LEX_MINUS, 0 },          { &fStar, LEX_STAR, 0 },
        { &fDirSlash, LEX_DIRSLASH, 0 },    { &fRemainder, LEX_REMAINDER, 0 }
    };

    static bool check ( FST::FST& fst, char* str )
    {
        fst.string = str;
        return FST::execute ( fst );
    }

    static const Rule* find ( Rule* rules, int count, char* str )
    {
        for ( int k = 0; k < count; k++ )
            if ( check ( *rules[k].fst, str ) ) return &rules[k];
        return nullptr;
    }

    // копирование имени длиной не больше ID_MAXSIZE
    static void copyStr ( char* dst, const char* src )
    {
        int k = 0;
        while ( k < ID_MAXSIZE && src[k] != '\0' ) { dst[k] = src[k]; k++; }
        dst[k] = '\0';
    }

    static bool isLetter ( unsigned char c ) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
    static bool isDigit ( unsigned char c ) { return c >= '0' && c <= '9'; }

    enum TokenKind { END_TAG, WORD, INTEGER, QUOTED_LITERAL, SYMBOL };

    static TokenKind tokenKind ( unsigned char c, unsigned char next )
    {
        if ( c == '<' && next == '/' ) return END_TAG;
        if ( isLetter ( c ) ) return WORD;
        if ( isDigit ( c ) ) return INTEGER;
        if ( c == '\'' || c == '"' ) return QUOTED_LITERAL;
        return SYMBOL;
    }

    // одинаковые литералы хранятся один раз
    static int findLiteral ( IT::IdTable& it, IT::IDDATATYPE type, int vint, const char* str, int len )
    {
        for ( int i = 0; i < it.size; i++ ) {
            IT::Entry& e = it.table[i];
            if ( e.idtype != IT::L || e.iddatatype != type ) continue;
            switch ( type ) {
                case IT::DIGIT:
                case IT::LOGIC:
                    if ( e.value.vint == vint ) return i;
                    break;
                default:
                    if ( e.value.vstr.len == len && memcmp ( e.value.vstr.str, str, len ) == 0 )
                        return i;
                    break;
            }
        }
        return (int)TI_NULLIDX;
    }

    static void addLexema ( LT::LexTable& lt, char lexema, int line, int pos, int idx = (int)LT_TI_NULLIDX, int sub = 0 )
    {
        LT::Entry e;
        e.lexema[0] = lexema;
        e.sn = line;
        e.pos = pos;
        e.idxTI = idx;
        e.sub = sub;
        LT::Add ( lt, e );
    }

    //  лексический анализ
    void Scan ( In::IN& in, LT::LexTable& lt, IT::IdTable& it )
    {
        unsigned char* text = in.text;
        int size = in.size;
        char buf[TI_STR_MAXSIZE + 64];

        char scope[ID_MAXSIZE + 1] = "";   // текущая область видимости
        int  curSub = -1;                  // строка ТИ текущей подпрограммы
        bool inHeader = false;             // внутри заголовка unit/act (до >)
        int  pendingVar = -1;              // только что объявленная переменная (может стать массивом)
        int  pendingSize = -1;             // массив, для которого ждем размер

        int i = 0, line = 1, lineStart = 0;
        while ( i < size ) {
            unsigned char c = text[i];
            int pos = i - lineStart + 1;

            if ( c == IN_CODE_SEP ) { line++; i++; lineStart = i; continue; }   // конец строки
            if ( c == ' ' ) { i++; continue; }                                    // пробел

            // комментарий // до конца строки
            if ( c == '/' && i + 1 < size && text[i + 1] == '/' ) {
                while ( i < size && text[i] != IN_CODE_SEP ) i++;
                continue;
            }

            int lexBefore = lt.size;

            unsigned char next = i + 1 < size ? text[i + 1] : 0;
            switch ( tokenKind ( c, next ) ) {
                //  закрывающая инструкция </имя>
                case END_TAG: {
                        int j = i + 2, len = 2;
                        buf[0] = '<'; buf[1] = '/';
                        while ( j < size && isLetter ( text[j] ) && len < 60 ) buf[len++] = (char)text[j++];
                        if ( j < size && text[j] == '>' ) { buf[len++] = '>'; j++; }
                        buf[len] = '\0';
                        const Rule* r = find ( ENDS, sizeof ( ENDS ) / sizeof ( Rule ), buf );
                        if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );
                        addLexema ( lt, r->lexema, line, pos );
                        if ( r->lexema == LEX_END_UNIT || r->lexema == LEX_END_ACT || r->lexema == LEX_END_ORIGIN ) {
                            scope[0] = '\0';
                            curSub = -1;
                        }
                        i = j;
                        break;
                    }
                            //  слово ключевое слово или идентификатор
                case WORD: {
                        int j = i, len = 0;
                        while ( j < size && (isLetter ( text[j] ) || isDigit ( text[j] )) ) {
                            if ( len < 60 ) buf[len] = (char)text[j];
                            len++; j++;
                        }
                        buf[len < 60 ? len : 60] = '\0';
                        i = j;

                        const Rule* r = find ( WORDS, sizeof ( WORDS ) / sizeof ( Rule ), buf );
                        if ( r ) {
                            addLexema ( lt, r->lexema, line, pos, (int)LT_TI_NULLIDX, r->sub );
                            if ( r->lexema == LEX_ORIGIN && lt.size >= 2 && lt.table[lt.size - 2].lexema[0] == LEX_TAGOPEN ) {
                                copyStr ( scope, TI_SCOPE_ORIGIN );
                                curSub = -1;
                            }
                            break;
                        }
                        bool isTrue = check ( fTrue, buf );
                        if ( isTrue || check ( fFalse, buf ) ) {
                            int v = isTrue ? 1 : 0;
                            int idx = findLiteral ( it, IT::LOGIC, v, nullptr, 0 );
                            if ( idx == (int)TI_NULLIDX ) {
                                IT::Entry e = IT::NewEntry ( );
                                e.idtype = IT::L;
                                e.iddatatype = IT::LOGIC;
                                e.value.vint = v;
                                e.idxfirstLE = lt.size;
                                idx = IT::Add ( it, e );
                            }
                            addLexema ( lt, LEX_LITERAL, line, pos, idx );
                            break;
                        }
                        if ( !check ( fId, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );
                        if ( len > ID_MAXSIZE ) throw ERROR_THROW_IN ( 123, line, pos );

                        int n = lt.size;
                        char l1 = n >= 1 ? lt.table[n - 1].lexema[0] : 0;
                        char l2 = n >= 2 ? lt.table[n - 2].lexema[0] : 0;
                        IT::IDDATATYPE type = (l1 == LEX_TYPE) ? (IT::IDDATATYPE)lt.table[n - 1].sub : IT::NODEF;
                        int idx;

                        char declaration = 0;
                        switch ( l1 ) {
                            case LEX_ACT:
                                declaration = LEX_ACT;
                                break;
                            case LEX_TYPE:
                                if ( l2 == LEX_UNIT ) declaration = LEX_UNIT;
                                if ( declaration == 0 && inHeader ) declaration = LEX_TYPE;
                                if ( declaration == 0 && l2 == LEX_VAR ) declaration = LEX_VAR;
                                break;
                        }

                        switch ( declaration ) {
                            case LEX_UNIT: {                                  // <unit тип ИМЯ
                                    IT::Entry e = IT::NewEntry ( );
                                    copyStr ( e.id, buf );
                                    e.idtype = IT::F;
                                    e.iddatatype = type;
                                    e.idxfirstLE = lt.size;
                                    idx = IT::Add ( it, e );
                                    copyStr ( scope, buf );
                                    curSub = idx;
                                    inHeader = true;
                                    break;
                                }
                            case LEX_ACT: {                                   // <act ИМЯ
                                    IT::Entry e = IT::NewEntry ( );
                                    copyStr ( e.id, buf );
                                    e.idtype = IT::R;
                                    e.idxfirstLE = lt.size;
                                    idx = IT::Add ( it, e );
                                    copyStr ( scope, buf );
                                    curSub = idx;
                                    inHeader = true;
                                    break;
                                }
                            case LEX_TYPE: {                                  // параметр тип ИМЯ
                                    IT::Entry e = IT::NewEntry ( );
                                    copyStr ( e.id, buf );
                                    copyStr ( e.scope, scope );
                                    e.idtype = IT::P;
                                    e.iddatatype = type;
                                    e.idxfirstLE = lt.size;
                                    idx = IT::Add ( it, e );
                                    if ( curSub >= 0 ) {
                                        IT::Entry& f = it.table[curSub];
                                        if ( f.nparams < TI_MAX_PARAMS ) f.ptype[f.nparams] = type;
                                        f.nparams++;
                                    }
                                    break;
                                }
                            case LEX_VAR: {                                   // <var тип ИМЯ
                                    IT::Entry e = IT::NewEntry ( );
                                    copyStr ( e.id, buf );
                                    copyStr ( e.scope, scope );
                                    e.idtype = IT::V;
                                    e.iddatatype = type;
                                    e.idxfirstLE = lt.size;
                                    idx = IT::Add ( it, e );
                                    pendingVar = idx;
                                    break;
                                }
                            default: {                                   // имя используется в выражении или инструкции
                                    IT::Entry e = IT::NewEntry ( );
                                    copyStr ( e.id, buf );
                                    copyStr ( e.scope, scope );
                                    e.idtype = IT::N;
                                    e.idxfirstLE = lt.size;
                                    idx = IT::Add ( it, e );
                                    break;
                                }
                        }
                        addLexema ( lt, LEX_ID, line, pos, idx );
                        break;
                    }
                         //  целочисленный литерал
                case INTEGER: {
                        int j = i, len = 0;
                        bool onlyDigits = true;
                        while ( j < size && (isDigit ( text[j] ) || isLetter ( text[j] )) ) {
                            if ( !isDigit ( text[j] ) ) onlyDigits = false;
                            if ( len < 60 ) buf[len] = (char)text[j];
                            len++; j++;
                        }
                        buf[len < 60 ? len : 60] = '\0';
                        if ( !onlyDigits ) throw ERROR_THROW_IN ( 122, line, pos );
                        if ( len > 1 && buf[0] == '0' ) throw ERROR_THROW_IN ( 129, line, pos );
                        if ( len > 10 || (len == 10 && strcmp ( buf, "2147483647" ) > 0) ) throw ERROR_THROW_IN ( 128, line, pos );
                        if ( !check ( fIntLit, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );

                        int v = atoi ( buf );
                        int idx = findLiteral ( it, IT::DIGIT, v, nullptr, 0 );
                        if ( idx == (int)TI_NULLIDX ) {
                            IT::Entry e = IT::NewEntry ( );
                            e.idtype = IT::L;
                            e.iddatatype = IT::DIGIT;
                            e.value.vint = v;
                            e.idxfirstLE = lt.size;
                            idx = IT::Add ( it, e );
                        }
                        if ( pendingSize >= 0 )                                  // <var тип имя [РАЗМЕР]
                        {
                            it.table[pendingSize].arrsize = v;
                            pendingSize = -1;
                        }
                        addLexema ( lt, LEX_LITERAL, line, pos, idx );
                        i = j;
                        break;
                    }
                            //  символьный литерал 'x' и строковый литерал "..."
                case QUOTED_LITERAL: {
                        IT::IDDATATYPE type = (c == '\'') ? IT::LETTER : IT::TEXT;
                        int j = i + 1;
                        while ( j < size && text[j] != c && text[j] != IN_CODE_SEP ) j++;
                        if ( j >= size || text[j] != c )                         // нет закрывающей кавычки в строке
                            throw ERROR_THROW_IN ( type == IT::LETTER ? 124 : 125, line, pos );
                        int len = j - i - 1;                                   // длина без кавычек
                        if ( type == IT::LETTER && len != 1 ) throw ERROR_THROW_IN ( 126, line, pos );
                        if ( type == IT::TEXT && len > TI_STR_MAXSIZE ) throw ERROR_THROW_IN ( 127, line, pos );

                        memcpy ( buf, text + i, len + 2 );
                        buf[len + 2] = '\0';
                        if ( !check ( type == IT::LETTER ? fLetterLiteral : fTextLiteral, buf ) )
                            throw ERROR_THROW_IN ( 122, line, pos );

                        const char* body = (const char*)(text + i + 1);
                        int idx = findLiteral ( it, type, 0, body, len );
                        if ( idx == (int)TI_NULLIDX ) {
                            IT::Entry e = IT::NewEntry ( );
                            e.idtype = IT::L;
                            e.iddatatype = type;
                            e.value.vstr.len = (unsigned char)len;
                            memcpy ( e.value.vstr.str, body, len );
                            e.value.vstr.str[len] = '\0';
                            e.idxfirstLE = lt.size;
                            idx = IT::Add ( it, e );
                        }
                        addLexema ( lt, LEX_LITERAL, line, pos, idx );
                        i = j + 1;
                        break;
                    }
                                   //  односимвольные лексемы
                case SYMBOL: {
                        buf[0] = (char)c; buf[1] = '\0';
                        const Rule* r = find ( SYMBOLS, sizeof ( SYMBOLS ) / sizeof ( Rule ), buf );
                        if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );          // например, русская буква вне литерала
                        addLexema ( lt, r->lexema, line, pos );
                        switch ( r->lexema ) {
                            case LEX_TAGCLOSE:
                                inHeader = false;
                                break;
                            case LEX_LBRACKET:
                                if ( pendingVar >= 0 && lt.size >= 2 &&
                                    lt.table[lt.size - 2].idxTI == pendingVar ) {
                                    it.table[pendingVar].idtype = IT::A;
                                    pendingSize = pendingVar;
                                }
                                break;
                            default:
                                break;
                        }
                        i++;
                        break;
                    }
            }

            // «ожидания» живут ровно одну лексему:
            // после имени в <var тип имя ждем [, после [ ждем размер
            if ( lt.size > lexBefore ) {
                char last = lt.table[lt.size - 1].lexema[0];
                if ( last != LEX_ID && last != LEX_LBRACKET ) pendingVar = -1;
                if ( last != LEX_LBRACKET ) pendingSize = -1;
            }
        }
    }
}
```

</details>

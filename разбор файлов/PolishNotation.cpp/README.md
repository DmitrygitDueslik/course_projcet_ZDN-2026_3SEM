# PolishNotation.cpp

Переставляет элементы выражения. Сначала идут данные, затем действие над ними. Так генератор может читать результат слева направо.

[Открыть исходный файл](../../ZDN-2026/Project1/PolishNotation.cpp)

У `<set a[i] = twice(4)>` слева сохраняется конструкция `a[...]` для записи по адресу. Преобразование правой части даёт `4 twice @1`. У `<showline a[i]>` обращение к элементу уже само является выражением, поэтому получается `a i @1`.

[Посмотреть общий пример с массивом и функцией](../README.md#один-пример-для-всех-этапов)

## Функции файла

[`OpPrio`](#opprio) · [`emit`](#emit) · [`emitMark`](#emitmark) · [`push`](#push) · [`popOps`](#popops) · [`PolishEnd`](#polishend) · [`LexToStr`](#lextostr) · [`InfixToStr`](#infixtostr) · [`PolishNotation`](#polishnotation) · [`convert`](#convert) · [`PolishAll`](#polishall)

### `OpPrio`

Превращает код операции в число приоритета.

**Пример.** У `*` приоритет 6, у `+` приоритет 5, поэтому умножение попадёт в результат раньше плюса.

#### Что принимает и что возвращает

- **`e`** — лексема операции, вместе с уточняющим полем sub.
- **Результат.** Приоритет. Для лексемы, которая не является операцией, даёт −1.

**Где используется.** PolishNotation сравнивает приоритет новой операции и операции на стеке.

#### Блок 1. Даём каждой операции место в порядке вычислений

```cpp
static int OpPrio ( const LT::Entry& e )
{
    switch ( e.lexema[0] ) {
        case LEX_LOGICOP: return e.sub == LT::OP_OR ? 2 : 3;
        case LEX_COMPARE: return 4;
        case LEX_PLUS:
        case LEX_MINUS:return 5;
        case LEX_STAR:
        case LEX_DIRSLASH:
        case LEX_REMAINDER:return 6;
        case LEX_NOT:return 7;
        default: return -1;
    }
}
```

`e.lexema[0]` отличает знак умножения от плюса. Для общего кода логических операций поле `sub` отделяет `or` от `and`. Чем больше номер, тем раньше операция должна попасть в готовый ПОЛИЗ. `-1` означает, что текущая лексема не является операцией.

[Строки 12–25 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L12-L25)

### `emit`

Добавляет лексему в готовую часть польской записи.

**Пример.** Для второго числа в `2+3` функция дописывает `3` за `2`.

#### Что принимает и что возвращает

- **`e`** — лексема, которую надо дописать.
- **Результат.** `true` после записи. `false`, если буфер заполнен.

**Где используется.** PolishNotation отправляет туда операнды и готовые операции.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static bool emit ( const LT::Entry& e )
{
    if ( rn >= POLISH_MAXSIZE ) return false;
    res[rn++] = e;
    return true;
}
```

- Проверяет условие `rn >= POLISH_MAXSIZE`. Возвращает `false` как признак отказа. Буфер res полон. false сообщает вызывающему преобразованию, что оно не может сохранить ещё одну лексему.
- Записывает `e` в `res[rn++]`.
- Лексема уже добавлена, поэтому вызывающая ветка может продолжать формировать результат.

[Строки 40–45 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L40-L45)

### `emitMark`

Записывает служебную отметку `@n`.

**Пример.** `twice(4)` получает отметку `@1` после имени `twice`.

#### Что принимает и что возвращает

- **`at`** — лексема, из которой берутся исходные поля.
- **`n`** — число в поле sub.
- **Результат.** Возвращает результат emit. В ТЛ появляется код маркера с числом в `sub`.

**Где используется.** PolishNotation добавляет отметку после закрывающей скобки функции или индекса.

#### Блок 1. Добавление лексемы и маркера

```cpp
static bool emitMark ( const LT::Entry& at, int n ) //@n
{
    LT::Entry m = at;
    m.lexema[0] = LEX_CALLMARK;
    m.idxTI = (int)LT_TI_NULLIDX;
    m.sub = n;
    return emit ( m );
}
```

- Объявляет `m` типа `LT::Entry`.
- Записывает `LEX_CALLMARK` в `m.lexema[0]`.
- Записывает `(int)LT_TI_NULLIDX` в `m.idxTI`.
- Записывает `n` в `m.sub`.
- Объявляет `emit`. Добавляет запись ТЛ во временный результат, проверяя ёмкость. Аргументы `m`. Возвращает результат emit. Маркер готов только тогда, когда для него действительно нашлось место в res.

[Строки 47–54 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L47-L54)

### `push`

Кладёт ожидающую операцию или скобку в стек.

**Пример.** После чтения `+` операция ждёт завершения правого операнда.

#### Что принимает и что возвращает

- **`e`** — лексема.
- **`kind`** — роль элемента.
- **`lpos`** — место открывающей скобки, когда оно нужно.
- **Результат.** `true` при успехе, `false` при заполненном стеке.

**Где используется.** PolishNotation сохраняет так операции, группировку, вызовы и индекс.

#### Блок 1. Работа со стеком

```cpp
static bool push ( const LT::Entry& e, int kind, int lpos )
{
    if ( top >= POLISH_MAXSIZE )return false;
    st[top].e = e;
    st[top].kind = kind;
    st[top].args = 0;
    st[top].lpos = lpos;
    top++;
    return true;
}
```

- Проверяет условие `top >= POLISH_MAXSIZE`. Возвращает `false` как признак отказа. Стек заполнен. false останавливает преобразование вместо записи за границей массива.
- Записывает `e` в `st[top].e`.
- Записывает `kind` в `st[top].kind`.
- Записывает `0` в `st[top].args`.
- Записывает `lpos` в `st[top].lpos`.
- Увеличивает `top` на 1.
- Запись положена в стек, top обновлён, и вызвавший код может продолжать чтение.

[Строки 56–65 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L56-L65)

### `popOps`

Переносит операции из стека в результат до ближайшей скобки или служебного элемента.

**Пример.** Перед запятой в `power(i+1, 2)` операция `+` должна успеть выйти в результат.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** `true`, если под операциями остался ограничитель. Иначе `false`.

**Где используется.** PolishNotation вызывает при закрытии скобки или запятой.

#### Блок 1. Работа со стеком

```cpp
static bool popOps ( )
{
    while ( top > 0 && st[top - 1].kind == ST_OP ) {
        if ( !emit ( st[--top].e ) )return false;
    }
    return top > 0;
}
```

- Повторяет действия при условии `top > 0 && st[top - 1].kind == ST_OP`. Здесь `top` — число элементов в стеке ПОЛИЗ или метод получения вершины, `st` — рабочий стек, `kind` — роль записи стека или категория текущего токена.
- Проверяет условие `!emit ( st[--top].e )`. Возвращает `false` как признак отказа. Ожидающие операции должны попасть в результат. При переполнении res вернуть успех было бы неверно.
- После снятия операций в стеке должна остаться метка скобок или вызова. Ненулевой top разрешает следующей строке обращаться к вершине.

[Строки 67–73 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L67-L73)

### `PolishEnd`

Ищет правую границу одного выражения. Учитывает вложенные круглые и квадратные скобки.

**Пример.** Запятая внутри `power(i + 1, 2)` разделяет аргументы. Она не завершает всё выражение вызова.

#### Что принимает и что возвращает

- **`pos`** — номер первой лексемы выражения.
- **`lt`** — где искать.
- **Результат.** Номер первой лексемы за выражением. `-1`, если границу не удалось найти.

**Где используется.** `PolishNotation` и `convert` получают диапазон.

#### Блок 1. Поиск границы выражения

```cpp
int PolishEnd ( int pos, LT::LexTable& lt )
{
    int depth = 0;
    for ( int i = pos; i < lt.size; i++ ) {
        char c = lt.table[i].lexema[0];
        switch ( c ) {
            case LEX_LEFTHESIS:
            case LEX_LBRACKET:
                depth++;
                break;
            case LEX_RIGHTHESIS:
```

- Объявляет `depth` типа `int`. `depth` — текущий уровень вложенности.
- Цикл начинает с `int i = pos`, проверяет `i < lt.size` и выполняет после итерации `i++`.
- Объявляет `c` типа `char`. `c` — код текущего символа.
- Выбирает ветку по значению `c`. Здесь `c` — код текущего символа.
- Увеличивает `depth` на 1.

[Строки 75–85 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L75-L85)

#### Блок 2. Ветка `LEX_RBRACKET`

```cpp
case LEX_RBRACKET:
    if ( depth == 0 )return i;
    depth--;
    break;

case LEX_TAGCLOSE:
case LEX_TO:
case LEX_COMMA:
    if ( depth == 0 )return i;
    break;
```

- Проверяет условие `depth == 0`. Завершает функцию, возвращая `i`. Скобка на нулевой вложенности относится к окружающей инструкции. Поэтому возвращается её позиция как граница текущего выражения.
- Уменьшает `depth` на 1.
- пустые строки для отделения частей кода.
- Проверяет условие `depth == 0`. Завершает функцию, возвращая `i`. Текущая запятая, знак > или to завершает внешнее выражение. Возвращается её индекс, чтобы вызывающий код мог читать разделитель отдельно.

[Строки 86–95 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L86-L95)

#### Блок 3. Передаём вызывающему коду результат проверки

```cpp
            default:
                break;
        }
    }
    return -1;
}
```

−1 сообщает convert, что граница выражения не найдена. Индекс ноль мог бы быть действительной позицией, поэтому используется отрицательное значение.

[Строки 96–101 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L96-L101)

### `LexToStr`

Показывает одну лексему понятным текстом.

**Пример.** У лексемы вызова с `sub = 2` печатает `@2`.

#### Что принимает и что возвращает

- **`e`** — лексема.
- **`it`** — таблица имён и значений.
- **Результат.** Строку с именем, литералом, знаком или отметкой.

**Где используется.** InfixToStr и польский протокол печатают результат.

#### Блок 1. Лексема в протоколе

```cpp
static std::string LexToStr ( const LT::Entry& e, IT::IdTable& it )
{
    char buf[64];
    switch ( e.lexema[0] ) {
        case LEX_ID:
            if ( e.idxTI >= 0 && e.idxTI < it.size ) return std::string ( it.table[e.idxTI].id );
            return "?";
        case LEX_LITERAL:
            {
                if ( e.idxTI < 0 || e.idxTI >= it.size ) return "?";
                IT::Entry& v = it.table[e.idxTI];
                switch ( v.iddatatype ) {
```

- Объявляет массив `buf[64]` с элементами типа `char`. `buf` — временный буфер.
- Выбирает ветку по значению `e.lexema[0]`.
- Проверяет условие `e.idxTI >= 0 && e.idxTI < it.size`. Завершает функцию, возвращая `std::string ( it.table[e.idxTI].id )`. Берёт исходное имя из ТИ, чтобы строка протокола показывала переменную или функцию привычным человеку именем.
- Знак вопроса позволяет напечатать неполную запись, если для имени нет подходящего индекса ТИ.
- Проверяет условие `e.idxTI < 0 || e.idxTI >= it.size`. Завершает функцию, возвращая `"?"`. Без корректной записи ТИ значение литерала недоступно. Знак вопроса сохраняет место токена в читаемой строке протокола.
- Выбирает ветку по значению `v.iddatatype`.

[Строки 103–114 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L103-L114)

#### Блок 2. Ветка `IT`

```cpp
            case IT::DIGIT:
                snprintf ( buf, sizeof ( buf ), "%d", v.value.vint );
                return buf;
            case IT::LOGIC:
                return v.value.vint ? "true" : "false";
            case IT::LETTER:
                return std::string ( "'" ) + v.value.vstr.str + "'";
            default:
                return std::string ( "\"" ) + v.value.vstr.str + "\"";
        }
    }
case LEX_COMPARE:
    switch ( e.sub ) {
        case LT::OP_EQUAL: return "equal"; case LT::OP_NOTEQ: return "noteq";
```

- Форматирует строку с ограничением длины буфера.
- Возвращает десятичное представление, уже записанное в buf, чтобы протокол показывал число.
- Значение logic хранится числом. В журнале отображается слово, которое соответствует этому значению.
- Восстанавливает одинарные кавычки вокруг байта, чтобы в протоколе было понятно, что это letter.
- Восстанавливает двойные кавычки вокруг значения, чтобы в протоколе была видна граница текста.
- Выбирает ветку по значению `e.sub`.

[Строки 115–128 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L115-L128)

#### Блок 3. Ветка `LT`

```cpp
                case LT::OP_LESS: return"less"; case LT::OP_MORE: return "more";
                case LT::OP_LESSEQ: return "lesseq"; case LT::OP_MOREEQ: return "moreeq";
                default: return "?";
            }

        case LEX_LOGICOP: return e.sub == LT::OP_OR ? "or" : "and";
        case LEX_NOT: return "not";
        case LEX_CALLMARK: snprintf ( buf, sizeof ( buf ), "@%d", e.sub ); return buf;
        default: return std::string ( 1, e.lexema[0] );
    }
}
```

Здесь вызывающий код получает результат. Строку с именем, литералом, знаком или отметкой.

[Строки 129–139 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L129-L139)

### `InfixToStr`

Печатает кусок исходного выражения в обычной записи.

**Пример.** Из лексем имени, скобок и индекса собирается строка `a[i]`.

#### Что принимает и что возвращает

- **`lt`** — таблица лексем.
- **`it`** — таблица идентификаторов.
- **`from`** — первый индекс.
- **`to`** — граница участка.
- **Результат.** Строку исходного вида, с пробелами там, где они нужны.

**Где используется.** PolishNotation пишет её перед строкой ПОЛИЗ.

#### Блок 1. Текст исходного выражения

```cpp
static std::string InfixToStr ( LT::LexTable& lt, IT::IdTable& it, int from, int to )
{
    std::string s;
    for ( int i = from; i < to; i++ ) {
        char c = lt.table[i].lexema[0];
        char prev = i > from ? lt.table[i - 1].lexema[0] : 0;
        bool noSpace = s.empty ( ) || c == LEX_RIGHTHESIS || c == LEX_RBRACKET || c == LEX_COMMA ||
            prev == LEX_LEFTHESIS || prev == LEX_LBRACKET ||
            ((c == LEX_LEFTHESIS || c == LEX_LBRACKET) && prev == LEX_ID);
        if ( !noSpace ) s += ' ';
        s += LexToStr ( lt.table[i], it );
    }
    return s;
}
```

- Объявляет `s` типа `std::string`.
- Цикл начинает с `int i = from`, проверяет `i < to` и выполняет после итерации `i++`. Здесь `i` — индекс прохода.
- Объявляет `c` типа `char`. `c` — код текущего символа.
- Объявляет `prev` типа `char`.
- Объявляет `noSpace` типа `bool`.
- Проверяет условие `!noSpace`. Прибавляет `' '` и сохраняет итог в `s`.
- Прибавляет `LexToStr ( lt.table[i], it )` и сохраняет итог в `s`.
- Возвращает целое отформатированное выражение для строки «Выражение» перед печатью ПОЛИЗ.

[Строки 141–154 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L141-L154)

### `PolishNotation`

Обрабатывает выражение с помощью стека операций. Потом записывает результат на место исходных лексем.

**Пример.** `a[i]` превращается в `a i @1`. `twice(4)` превращается в `4 twice @1`. В обоих случаях маркер `@1` содержит число 1, а действие генератор различает по собранной цепочке и виду имени.

#### Что принимает и что возвращает

- **`pos`** — начало выражения.
- **`lt`** — откуда читать и куда писать.
- **`it`** — откуда брать имена и значения для протокола.
- **Результат.** `true`, если цепочка готова. `false`, если преобразование не удалось. Освободившиеся места заполняет `LEX_FILLER`.

**Где используется.** `convert` проверяет ответ. `Generator::Expression` позднее читает цепочку и пропускает заполнители.

#### Блок 1. Определяем границу и готовим два рабочих списка

```cpp
bool PolishNotation ( int pos, LT::LexTable& lt, IT::IdTable& it )
{
    if ( pos < 0 || pos >= lt.size ) return false;
    int end = PolishEnd ( pos, lt );
    if ( end < 0 || end == pos ) return false;

    top = rn = 0;
    bool needOperand = true;          // ожидается операнд, ( , not или вызов

    for ( int i = pos; i < end; i++ ) {
        LT::Entry e = lt.table[i];
        char c = e.lexema[0];

        switch ( c ) {
```

`pos` — первая лексема выражения, а `end` — первая лексема после него. `top` и `rn` обнуляют число элементов стека операций и результата. `needOperand` говорит, что в начале сначала должны встретиться число, имя, скобка или `not`.

[Строки 156–169 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L156-L169)

#### Блок 2. Проверяем, можно ли сейчас прочитать значение

```cpp
case LEX_ID:
case LEX_LITERAL: {
        if ( !needOperand ) return false;
```

У имени сначала смотрим следующий код, чтобы отличить вызов, индекс и обычное значение. Литерал не открывает вызов сам по себе. Если `needOperand` ложно и тут снова пришло значение, функция возвращает `false`, потому что между двумя операндами пропущена операция.

[Строки 170–172 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L170-L172)

#### Блок 3. Различаем вызов и обращение по индексу

```cpp
char next = (c == LEX_ID && i + 1 < end) ? lt.table[i + 1].lexema[0] : 0;
switch ( next ) {
    case LEX_LEFTHESIS:
        if ( !push ( e, ST_CALL, i + 1 ) ) return false;
        i++;
        break;
    case LEX_LBRACKET:
        if ( !emit ( e ) || !push ( lt.table[i + 1], ST_INDEX, i + 1 ) ) return false;
        i++;
        break;
    default:
        if ( !emit ( e ) ) return false;
        needOperand = false;
        break;
}
break;
```

Если после имени идёт `(`, сохраняем имя функции в состоянии `ST_CALL` до конца аргументов. Для `[` сразу записываем имя массива и запоминаем скобку как `ST_INDEX`. При обычном имени просто дописываем операнд.

[Строки 173–188 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L173-L188)

#### Блок 4. Откладываем not и открывающую скобку

```cpp
    }
case LEX_NOT:
    if ( !needOperand || !push ( e, ST_OP, 0 ) ) return false;
    break;
case LEX_LEFTHESIS:
    if ( !needOperand || !push ( e, ST_GROUP, 0 ) ) return false;
    break;
```

Открывающая скобка отмечает начало группы, а `not` остаётся в стеке до появления своего операнда. Обе ветки разрешены, когда ожидается значение. Например, у `not (a equal b)` отрицание выходит в результат после сравнения.

[Строки 189–195 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L189-L195)

#### Блок 5. Закрываем скобки и выпускаем имя функции

```cpp
case LEX_RIGHTHESIS: {
        if ( !popOps ( ) ) return false;
        Item& t = st[top - 1];
        switch ( t.kind ) {
            case ST_GROUP:
                if ( needOperand ) return false;
                top--;
                break;
            case ST_CALL: {
                    int n = (i == t.lpos + 1) ? 0 : t.args + 1;
                    if ( n > 0 && needOperand ) return false;
                    LT::Entry func = t.e;
                    top--;
                    if ( !emit ( func ) || !emitMark ( e, n ) ) return false;
                    break;
                }
            default:
                return false;
        }
        needOperand = false;
        break;
    }
```

`popOps` сначала заканчивает операции внутри скобок. Для `ST_GROUP` скобки служат только группировкой. Для `ST_CALL` поле `args` считает запятые, а `lpos` показывает, где была открывающая скобка. Вызов `twice(4)` заканчивается маркером `4 twice @1`. Пустая пара скобок получила бы число аргументов 0.

[Строки 196–217 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L196-L217)

#### Блок 6. Заканчиваем аргумент или индекс

```cpp
case LEX_COMMA:
    if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_CALL ) return false;
    st[top - 1].args++;
    needOperand = true;
    break;
case LEX_RBRACKET:
    if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_INDEX ) return false;
    top--;
    if ( !emitMark ( e, 1 ) ) return false;                // a i @1
    needOperand = false;
    break;
```

Запятая заканчивает очередной аргумент и увеличивает счётчик вызова. Квадратная скобка завершает индекс и снимает `ST_INDEX`. Тогда в готовой цепочке `a i @1` единица отмечает один индекс.

[Строки 218–228 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L218-L228)

#### Блок 7. Разрешаем бинарную операцию после значения

```cpp
case LEX_LOGICOP:
case LEX_COMPARE:
case LEX_PLUS:
case LEX_MINUS:
case LEX_STAR:
case LEX_DIRSLASH:
```

Коды `and`, сравнений и арифметики обрабатываются общей веткой. Такое действие должно стоять между значениями. Поэтому после числа в `2 + 3` допустим `+`, а после уже прочитанного `+` ещё один бинарный знак даст ошибку преобразования.

[Строки 229–234 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L229-L234)

#### Блок 8. Снимаем операции с более высоким приоритетом

```cpp
case LEX_REMAINDER: {
        if ( needOperand ) return false;
        int p = OpPrio ( e );
        while ( top > 0 && st[top - 1].kind == ST_OP && OpPrio ( st[top - 1].e ) >= p ) {
            if ( p == 4 && OpPrio ( st[top - 1].e ) == 4 ) return false;   // сравнения неассоциативны
            if ( !emit ( st[--top].e ) ) return false;
        }
        if ( !push ( e, ST_OP, 0 ) ) return false;
        needOperand = true;
        break;
    }
```

`p` — приоритет текущего оператора. Пока наверху стека есть операция не меньшего приоритета, она должна выйти раньше новой. Равный приоритет даёт порядок слева направо, а два сравнения подряд проверяются отдельно. После записи новой операции `needOperand` требует значение справа.

[Строки 235–245 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L235-L245)

#### Блок 9. Проверяем, что выражение закончилось корректно

```cpp
        default:
            return false;
    }
}

if ( needOperand ) return false;
while ( top > 0 ) {                                            // остаток стека
    if ( st[top - 1].kind != ST_OP ) return false;             // незакрытая скобка
    if ( !emit ( st[--top].e ) ) return false;
}
```

Неизвестный код завершает преобразование с `false`. Если в конце всё ещё нужен операнд, выражение оборвалось после знака. После этого оставшиеся операции переносятся в результат. Если в стеке осталась скобка или отметка вызова, значит она не была закрыта.

[Строки 246–255 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L246-L255)

#### Блок 10. Пишем протокол и заменяем старое выражение

```cpp
    if ( rn > end - pos ) return false;                            // ПОЛИЗ не длиннее исходного выражения

    if ( Polish::out ) {                                           // протокол: выражение / ПОЛИЗ
        std::string post;
        for ( int k = 0; k < rn; k++ ) { if ( k ) post += ' '; post += LexToStr ( res[k], it ); }
        *Polish::out << "Выражение: " << InfixToStr ( lt, it, pos, end ) << std::endl
            << "ПОЛИЗ:     " << post << std::endl;
    }

    for ( int k = 0; k < end - pos; k++ ) {
        if ( k < rn ) { res[k].sn = lt.table[pos + k].sn; res[k].pos = lt.table[pos + k].pos; lt.table[pos + k] = res[k]; }
        else {                                                     // заполнитель
            LT::Entry f = lt.table[pos + k];
            f.lexema[0] = LEX_FILLER; f.idxTI = (int)LT_TI_NULLIDX; f.sub = 0;
            lt.table[pos + k] = f;
        }
    }
    return true;
}
```

Сначала проверяем, помещается ли готовый результат. Затем в лог печатается исходное выражение и ПОЛИЗ без заполнителей. В самой ТЛ `res` записывается поверх прежних лексем. Если остались свободные места, они получают `#`, чтобы длина таблицы не изменилась и места других инструкций не сдвинулись.

[Строки 256–274 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L256-L274)

### `convert`

Подготавливает одно выражение и ведёт счётчик.

**Пример.** У присваивания элементу отдельно вызывается для индекса и для правой стороны.

#### Что принимает и что возвращает

- **`pos`** — начало.
- **`lt`** — куда записывается ПОЛИЗ.
- **`it`** — таблица имён.
- **`count`** — счётчик.
- **`end`** — граница выражения.
- **Результат.** `void`. Записывает границу, увеличивает счётчик при успехе. Ошибка преобразования даёт 700.

**Где используется.** PolishAll вызывает в ветках разных инструкций.

#### Блок 1. Преобразование с диагностикой

```cpp
static void convert ( int pos, LT::LexTable& lt, IT::IdTable& it, int& count, int& end )
{
    end = PolishEnd ( pos, lt );
    if ( end < 0 || !PolishNotation ( pos, lt, it ) ) {
        int k = (pos >= 0 && pos < lt.size) ? pos : lt.size - 1;
        throw ERROR_THROW_IN ( 700, lt.table[k].sn, lt.table[k].pos );
    }
    count++;
}
```

- После этой строки `end` получает `PolishEnd ( pos, lt )`. Дальше `end` читается как номер первой лексемы после выражения.
- Проверяет условие `end < 0 || !PolishNotation ( pos, lt, it )`. Здесь `end` — завершающая позиция или разделитель, `pos` — текущая позиция, `lt` — таблица лексем, `it` — таблица идентификаторов.
- **`k`** — число записанных лексем в этот момент.
- Передаёт исключение обработчику. Объект создаёт `ERROR_THROW_IN ( 700, lt.table[k].sn, lt.table[k].pos )`.
- Увеличивает `count` на 1.
- Код 700 объясняет причину остановки. Выражение не удалось перестроить в ПОЛИЗ.

[Строки 276–284 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L276-L284)

### `PolishAll`

Находит выражения в инструкциях и запускает преобразование каждого.

**Пример.** В `<set a[i] = twice(4)>` преобразуются отдельно индекс слева и выражение справа.

#### Что принимает и что возвращает

- **`lt`** — таблица с выражениями.
- **`it`** — таблица имён и значений для пояснений в протоколе.
- **Результат.** Число преобразованных выражений. Сами новые цепочки остаются в `lt`.

**Где используется.** `wmain` печатает число. Генератор дальше читает ПОЛИЗ из изменённой `lt`.

#### Блок 1. Поиск выражений по инструкциям

```cpp
int PolishAll ( LT::LexTable& lt, IT::IdTable& it )
{
    int count = 0, end = 0;
    for ( int k = 0; k < lt.size; k++ ) {
        char c = lt.table[k].lexema[0];
        switch ( c ) {
            case LEX_SPIN: case LEX_CHECK: case LEX_GIVE: case LEX_SHOW:
            case LEX_SHOWLINE: case LEX_CHOOSE:                    // <w E>  <k E>  <r E>  <p E>  <e E>  <z E>
                convert ( k + 1, lt, it, count, end );
                break;
```

- Цикл начинает с `int k = 0`, проверяет `k < lt.size` и выполняет после итерации `k++`.
- Объявляет `c` типа `char`. `c` — код текущего символа.
- Выбирает ветку по значению `c`. Здесь `c` — код текущего символа.
- Вызывает `convert`. Находит конец выражения, вызывает преобразование и при отказе сообщает 700.

[Строки 286–295 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L286-L295)

#### Блок 2. Разбираем левую и правую части присваивания

```cpp
case LEX_SET:                                          // <s i = E>  <s i [ E ] = E>
    if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) {
        convert ( k + 3, lt, it, count, end );         // индекс, end указывает на ]
        convert ( end + 2, lt, it, count, end );       // после ] стоит =
    }
    else convert ( k + 3, lt, it, count, end );
    break;
```

Для `<set a[i] = twice(4)>` индекс `i` преобразуется отдельно в пределах квадратных скобок. Сами `a[ ]` слева остаются, чтобы генератор нашёл место записи. Справа `twice(4)` целиком превращается в `4 twice @1`.

[Строки 296–302 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L296-L302)

#### Блок 3. Проверяем или создаём переменную

```cpp
case LEX_VAR:                                          // <d t i = E>
    if ( lt.table[k + 3].lexema[0] == LEX_ASSIGN ) convert ( k + 4, lt, it, count, end );
    break;
case LEX_LOOP:                                         // <q i h E j E>
    convert ( k + 3, lt, it, count, end );
    convert ( end + 1, lt, it, count, end );
    break;
case LEX_ASK:                                          // <g i>  <g i [ E ]>
    if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) convert ( k + 3, lt, it, count, end );
    break;
```

- Проверяет условие `lt.table[k + 3].lexema[0] == LEX_ASSIGN`. Вызывает `convert`. Находит конец выражения, вызывает преобразование и при отказе сообщает 700.
- Вызывает `convert`. Находит конец выражения, вызывает преобразование и при отказе сообщает 700.
- Проверяет условие `lt.table[k + 2].lexema[0] == LEX_LBRACKET`. Вызывает `convert`. Находит конец выражения, вызывает преобразование и при отказе сообщает 700.

[Строки 303–312 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L303-L312)

#### Блок 4. Обрабатываем вызов процедуры

```cpp
            case LEX_RUN: {                                        // <x i ( E , E ... )>
                    int p = k + 3;
                    if ( lt.table[p].lexema[0] == LEX_RIGHTHESIS ) break;   // без аргументов
                    while ( true ) {
                        convert ( p, lt, it, count, end );
                        if ( lt.table[end].lexema[0] != LEX_COMMA ) break;
                        p = end + 1;
                    }
                    break;
                }
            default: break;
        }
    }
    return count;
}
```

- Объявляет `p` типа `int`.
- Проверяет условие `lt.table[p].lexema[0] == LEX_RIGHTHESIS`. Выходит из ближайшего switch или цикла.
- Повторяет действия при условии `true`.
- Вызывает `convert`. Находит конец выражения, вызывает преобразование и при отказе сообщает 700.
- Проверяет условие `lt.table[end].lexema[0] != LEX_COMMA`. Выходит из ближайшего switch или цикла.
- Записывает `end + 1` в `p`.
- Возвращает число успешно преобразованных выражений. wmain печатает это число после вызова PolishAll.

[Строки 313–327 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L313-L327)

## Данные, типы и макросы файла

#### Блок 1. Подключения и приоритет операций

```cpp
#include "Header.h"
#include "PolishNotation.h"
#include <string>

namespace Polish
{
    std::ostream* out = nullptr;
}

// 0: ( )    1: ,    2: or    3: and    4: сравнения    5: + -    6: * / %    7: not

```

- Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.
- Подключает `PolishNotation.h`. Описывает входные функции преобразования и специальные лексемы ПОЛИЗ.
- Подключает `string`. Предоставляет объявления этого заголовка.
- Объявляет `out` типа `std::ostream`.

[Строки 1–11 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L1-L11)

#### Блок 2. Стек и временный результат

```cpp
enum { ST_OP, ST_GROUP, ST_CALL, ST_INDEX }; // операция, ( , имя функции + ( , имя массива + [

struct Item
{
    LT::Entry e;
    int kind;
    int args;// для вызова: число запятых
    int lpos;         // для вызова: позиция ( в таблице лексем
};

static Item st[POLISH_MAXSIZE];
static LT::Entry res[POLISH_MAXSIZE];
static int top, rn;

```

- Объявляет тип, набор полей или псевдоним `enum { ST_OP, ST_GROUP, ST_CALL, ST_INDEX }`. операция, ( , имя функции + ( , имя массива + [
- Объявляет тип, набор полей или псевдоним `struct Item`.
- **`e`** — лексема, отправляемая в стек или в готовый ПОЛИЗ.
- Объявляет `kind` типа `int`. `kind` — роль записи стека или категория текущего токена.
- Объявляет `args` типа `int`. `args` — в списке переменных аргументов — указатель обхода. при вызове в ПОЛИЗ — число запятых. О назначении в исходнике: для вызова: число запятых
- Объявляет `lpos` типа `int`. `lpos` — позиция открывающей скобки в ТЛ. О назначении в исходнике: для вызова: позиция ( в таблице лексем
- Объявляет массив `st[POLISH_MAXSIZE]` с элементами типа `Item`. `st` — рабочий стек.
- Объявляет массив `res[POLISH_MAXSIZE]` с элементами типа `LT::Entry`. `res` — временный результат ПОЛИЗ.
- **`top`** — число ожидающих элементов в стеке операций.

[Строки 26–39 в исходнике](../../ZDN-2026/Project1/PolishNotation.cpp#L26-L39)

## Имена и переменные

- **`lt`** — таблица лексем.

- **`top`** — число элементов в стеке ПОЛИЗ или метод получения вершины.
- **`end`** — завершающая позиция или разделитель.
- **`it`** — таблица идентификаторов.
- **`table`** — указатель на массив записей.
- **`pos`** — текущая позиция.

- **`i`** — индекс прохода.
- **`lexema`** — код лексемы.
- **`st`** — рабочий стек.
- **`needOperand`** — признак ожидания следующего операнда.

- **`c`** — код текущего символа.
- **`kind`** — роль записи стека или категория текущего токена.
- **`rn`** — число лексем, записанных в результат ПОЛИЗ.

- **`sub`** — уточняющий код лексемы.

- **`depth`** — текущий уровень вложенности.
- **`idxTI`** — индекс записи в ТИ.
- **`n`** — число, которое добавляется к маркеру вызова.
- **`args`** — в списке переменных аргументов — указатель обхода. при вызове в ПОЛИЗ — число запятых.
- **`buf`** — временный буфер.
- **`lpos`** — позиция открывающей скобки в ТЛ.
- **`res`** — временный результат ПОЛИЗ.
- **`value`** — значение, с которым работает текущий участок.
- **`func`** — номер текущей функции.

- **`sn`** — строка в исходнике.
- **`vint`** — числовое значение литерала.
- **`vstr`** — поле строкового или символьного значения.
- **`iddatatype`** — тип значения.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"
#include "PolishNotation.h"
#include <string>

namespace Polish
{
    std::ostream* out = nullptr;
}

// 0: ( )    1: ,    2: or    3: and    4: сравнения    5: + -    6: * / %    7: not

static int OpPrio ( const LT::Entry& e )
{
    switch ( e.lexema[0] ) {
        case LEX_LOGICOP: return e.sub == LT::OP_OR ? 2 : 3;
        case LEX_COMPARE: return 4;
        case LEX_PLUS:
        case LEX_MINUS:return 5;
        case LEX_STAR:
        case LEX_DIRSLASH:
        case LEX_REMAINDER:return 6;
        case LEX_NOT:return 7;
        default: return -1;
    }
}
enum { ST_OP, ST_GROUP, ST_CALL, ST_INDEX }; // операция, ( , имя функции + ( , имя массива + [

struct Item
{
    LT::Entry e;
    int kind;
    int args;// для вызова: число запятых
    int lpos;         // для вызова: позиция ( в таблице лексем
};

static Item st[POLISH_MAXSIZE];
static LT::Entry res[POLISH_MAXSIZE];
static int top, rn;

static bool emit ( const LT::Entry& e )
{
    if ( rn >= POLISH_MAXSIZE ) return false;
    res[rn++] = e;
    return true;
}

static bool emitMark ( const LT::Entry& at, int n ) //@n
{
    LT::Entry m = at;
    m.lexema[0] = LEX_CALLMARK;
    m.idxTI = (int)LT_TI_NULLIDX;
    m.sub = n;
    return emit ( m );
}

static bool push ( const LT::Entry& e, int kind, int lpos )
{
    if ( top >= POLISH_MAXSIZE )return false;
    st[top].e = e;
    st[top].kind = kind;
    st[top].args = 0;
    st[top].lpos = lpos;
    top++;
    return true;
}

static bool popOps ( )
{
    while ( top > 0 && st[top - 1].kind == ST_OP ) {
        if ( !emit ( st[--top].e ) )return false;
    }
    return top > 0;
}

int PolishEnd ( int pos, LT::LexTable& lt )
{
    int depth = 0;
    for ( int i = pos; i < lt.size; i++ ) {
        char c = lt.table[i].lexema[0];
        switch ( c ) {
            case LEX_LEFTHESIS:
            case LEX_LBRACKET:
                depth++;
                break;
            case LEX_RIGHTHESIS:
            case LEX_RBRACKET:
                if ( depth == 0 )return i;
                depth--;
                break;

            case LEX_TAGCLOSE:
            case LEX_TO:
            case LEX_COMMA:
                if ( depth == 0 )return i;
                break;
            default:
                break;
        }
    }
    return -1;
}

static std::string LexToStr ( const LT::Entry& e, IT::IdTable& it )
{
    char buf[64];
    switch ( e.lexema[0] ) {
        case LEX_ID:
            if ( e.idxTI >= 0 && e.idxTI < it.size ) return std::string ( it.table[e.idxTI].id );
            return "?";
        case LEX_LITERAL:
            {
                if ( e.idxTI < 0 || e.idxTI >= it.size ) return "?";
                IT::Entry& v = it.table[e.idxTI];
                switch ( v.iddatatype ) {
                    case IT::DIGIT:
                        snprintf ( buf, sizeof ( buf ), "%d", v.value.vint );
                        return buf;
                    case IT::LOGIC:
                        return v.value.vint ? "true" : "false";
                    case IT::LETTER:
                        return std::string ( "'" ) + v.value.vstr.str + "'";
                    default:
                        return std::string ( "\"" ) + v.value.vstr.str + "\"";
                }
            }
        case LEX_COMPARE:
            switch ( e.sub ) {
                case LT::OP_EQUAL: return "equal"; case LT::OP_NOTEQ: return "noteq";
                case LT::OP_LESS: return"less"; case LT::OP_MORE: return "more";
                case LT::OP_LESSEQ: return "lesseq"; case LT::OP_MOREEQ: return "moreeq";
                default: return "?";
            }

        case LEX_LOGICOP: return e.sub == LT::OP_OR ? "or" : "and";
        case LEX_NOT: return "not";
        case LEX_CALLMARK: snprintf ( buf, sizeof ( buf ), "@%d", e.sub ); return buf;
        default: return std::string ( 1, e.lexema[0] );
    }
}

static std::string InfixToStr ( LT::LexTable& lt, IT::IdTable& it, int from, int to )
{
    std::string s;
    for ( int i = from; i < to; i++ ) {
        char c = lt.table[i].lexema[0];
        char prev = i > from ? lt.table[i - 1].lexema[0] : 0;
        bool noSpace = s.empty ( ) || c == LEX_RIGHTHESIS || c == LEX_RBRACKET || c == LEX_COMMA ||
            prev == LEX_LEFTHESIS || prev == LEX_LBRACKET ||
            ((c == LEX_LEFTHESIS || c == LEX_LBRACKET) && prev == LEX_ID);
        if ( !noSpace ) s += ' ';
        s += LexToStr ( lt.table[i], it );
    }
    return s;
}

bool PolishNotation ( int pos, LT::LexTable& lt, IT::IdTable& it )
{
    if ( pos < 0 || pos >= lt.size ) return false;
    int end = PolishEnd ( pos, lt );
    if ( end < 0 || end == pos ) return false;

    top = rn = 0;
    bool needOperand = true;          // ожидается операнд, ( , not или вызов

    for ( int i = pos; i < end; i++ ) {
        LT::Entry e = lt.table[i];
        char c = e.lexema[0];

        switch ( c ) {
            case LEX_ID:
            case LEX_LITERAL: {
                    if ( !needOperand ) return false;
                    char next = (c == LEX_ID && i + 1 < end) ? lt.table[i + 1].lexema[0] : 0;
                    switch ( next ) {
                        case LEX_LEFTHESIS:
                            if ( !push ( e, ST_CALL, i + 1 ) ) return false;
                            i++;
                            break;
                        case LEX_LBRACKET:
                            if ( !emit ( e ) || !push ( lt.table[i + 1], ST_INDEX, i + 1 ) ) return false;
                            i++;
                            break;
                        default:
                            if ( !emit ( e ) ) return false;
                            needOperand = false;
                            break;
                    }
                    break;
                }
            case LEX_NOT:
                if ( !needOperand || !push ( e, ST_OP, 0 ) ) return false;
                break;
            case LEX_LEFTHESIS:
                if ( !needOperand || !push ( e, ST_GROUP, 0 ) ) return false;
                break;
            case LEX_RIGHTHESIS: {
                    if ( !popOps ( ) ) return false;
                    Item& t = st[top - 1];
                    switch ( t.kind ) {
                        case ST_GROUP:
                            if ( needOperand ) return false;
                            top--;
                            break;
                        case ST_CALL: {
                                int n = (i == t.lpos + 1) ? 0 : t.args + 1;
                                if ( n > 0 && needOperand ) return false;
                                LT::Entry func = t.e;
                                top--;
                                if ( !emit ( func ) || !emitMark ( e, n ) ) return false;
                                break;
                            }
                        default:
                            return false;
                    }
                    needOperand = false;
                    break;
                }
            case LEX_COMMA:
                if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_CALL ) return false;
                st[top - 1].args++;
                needOperand = true;
                break;
            case LEX_RBRACKET:
                if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_INDEX ) return false;
                top--;
                if ( !emitMark ( e, 1 ) ) return false;                // a i @1
                needOperand = false;
                break;
            case LEX_LOGICOP:
            case LEX_COMPARE:
            case LEX_PLUS:
            case LEX_MINUS:
            case LEX_STAR:
            case LEX_DIRSLASH:
            case LEX_REMAINDER: {
                    if ( needOperand ) return false;
                    int p = OpPrio ( e );
                    while ( top > 0 && st[top - 1].kind == ST_OP && OpPrio ( st[top - 1].e ) >= p ) {
                        if ( p == 4 && OpPrio ( st[top - 1].e ) == 4 ) return false;   // сравнения неассоциативны
                        if ( !emit ( st[--top].e ) ) return false;
                    }
                    if ( !push ( e, ST_OP, 0 ) ) return false;
                    needOperand = true;
                    break;
                }
            default:
                return false;
        }
    }

    if ( needOperand ) return false;
    while ( top > 0 ) {                                            // остаток стека
        if ( st[top - 1].kind != ST_OP ) return false;             // незакрытая скобка
        if ( !emit ( st[--top].e ) ) return false;
    }
    if ( rn > end - pos ) return false;                            // ПОЛИЗ не длиннее исходного выражения

    if ( Polish::out ) {                                           // протокол: выражение / ПОЛИЗ
        std::string post;
        for ( int k = 0; k < rn; k++ ) { if ( k ) post += ' '; post += LexToStr ( res[k], it ); }
        *Polish::out << "Выражение: " << InfixToStr ( lt, it, pos, end ) << std::endl
            << "ПОЛИЗ:     " << post << std::endl;
    }

    for ( int k = 0; k < end - pos; k++ ) {
        if ( k < rn ) { res[k].sn = lt.table[pos + k].sn; res[k].pos = lt.table[pos + k].pos; lt.table[pos + k] = res[k]; }
        else {                                                     // заполнитель
            LT::Entry f = lt.table[pos + k];
            f.lexema[0] = LEX_FILLER; f.idxTI = (int)LT_TI_NULLIDX; f.sub = 0;
            lt.table[pos + k] = f;
        }
    }
    return true;
}

static void convert ( int pos, LT::LexTable& lt, IT::IdTable& it, int& count, int& end )
{
    end = PolishEnd ( pos, lt );
    if ( end < 0 || !PolishNotation ( pos, lt, it ) ) {
        int k = (pos >= 0 && pos < lt.size) ? pos : lt.size - 1;
        throw ERROR_THROW_IN ( 700, lt.table[k].sn, lt.table[k].pos );
    }
    count++;
}

int PolishAll ( LT::LexTable& lt, IT::IdTable& it )
{
    int count = 0, end = 0;
    for ( int k = 0; k < lt.size; k++ ) {
        char c = lt.table[k].lexema[0];
        switch ( c ) {
            case LEX_SPIN: case LEX_CHECK: case LEX_GIVE: case LEX_SHOW:
            case LEX_SHOWLINE: case LEX_CHOOSE:                    // <w E>  <k E>  <r E>  <p E>  <e E>  <z E>
                convert ( k + 1, lt, it, count, end );
                break;
            case LEX_SET:                                          // <s i = E>  <s i [ E ] = E>
                if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) {
                    convert ( k + 3, lt, it, count, end );         // индекс, end указывает на ]
                    convert ( end + 2, lt, it, count, end );       // после ] стоит =
                }
                else convert ( k + 3, lt, it, count, end );
                break;
            case LEX_VAR:                                          // <d t i = E>
                if ( lt.table[k + 3].lexema[0] == LEX_ASSIGN ) convert ( k + 4, lt, it, count, end );
                break;
            case LEX_LOOP:                                         // <q i h E j E>
                convert ( k + 3, lt, it, count, end );
                convert ( end + 1, lt, it, count, end );
                break;
            case LEX_ASK:                                          // <g i>  <g i [ E ]>
                if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) convert ( k + 3, lt, it, count, end );
                break;
            case LEX_RUN: {                                        // <x i ( E , E ... )>
                    int p = k + 3;
                    if ( lt.table[p].lexema[0] == LEX_RIGHTHESIS ) break;   // без аргументов
                    while ( true ) {
                        convert ( p, lt, it, count, end );
                        if ( lt.table[end].lexema[0] != LEX_COMMA ) break;
                        p = end + 1;
                    }
                    break;
                }
            default: break;
        }
    }
    return count;
}
```

</details>

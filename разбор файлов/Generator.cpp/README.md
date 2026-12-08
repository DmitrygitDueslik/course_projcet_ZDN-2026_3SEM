# Generator.cpp

Пишет текст MASM по готовым таблицам. В каждой функции `s` — рабочая структура генератора. Среди прочего она хранит текущую позицию, таблицы и текст будущего ASM.

[Открыть исходный файл](../../ZDN-2026/Project1/Generator.cpp)

Различай результаты на двух уровнях. `Expression` на C++ возвращает `true` или `false` генератору. Сгенерированный вызов `twice` получает число в `EAX` и кладёт его в стек для дальнейших действий.

[Посмотреть общий пример с массивом и функцией](../README.md#один-пример-для-всех-этапов)

## Функции файла

[`Lex`](#lex) · [`Take`](#take) · [`Id`](#id) · [`Label`](#label) · [`Mark`](#mark) · [`Width`](#width) · [`Reserve`](#reserve) · [`Frame`](#frame) · [`Slot`](#slot) · [`Number`](#number) · [`Literal`](#literal) · [`Load`](#load) · [`Store`](#store) · [`Index`](#index) · [`Arguments`](#arguments) · [`Call`](#call) · [`Binary`](#binary) · [`Expression`](#expression) · [`Evaluate`](#evaluate) · [`Body`](#body) · [`Statement`](#statement) · [`Block`](#block) · [`Preamble`](#preamble) · [`Generate`](#generate)

### `Lex`

Смотрит код текущей или соседней лексемы.

**Пример.** При позиции на имени `a` вызов `Lex(s, 1)` может увидеть `[`.

#### Что принимает и что возвращает

- **`s`** — состояние генератора.
- **`shift`** — смещение относительно текущей позиции.
- **Результат.** Код лексемы или нулевой байт за концом.

**Где используется.** Take, Statement и Expression смотрят код перед выбором действия.

#### Блок 1. Вычисляем, на сколько лексем надо заглянуть

```cpp
static char Lex ( const State& s, int shift = 0 )
{
    int i = s.pos + shift;
    return i < s.lt.size ? s.lt.table[i].lexema[0] : '\0';
}
```

`i = s.pos + shift` — номер лексемы, которую хотим посмотреть. При `shift = 0` это текущая, при 1 — следующая. Если номер дошёл до конца ТЛ, возвращается нулевой байт, и вызывающая проверка вроде `Take(s, '>')` не примет это за существующий знак.

[Строки 30–34 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L30-L34)

### `Take`

Проверяет ожидаемый код и при успехе проходит за него.

**Пример.** После выражения `Take(s, LEX_TAGCLOSE)` проверяет `>`.

#### Что принимает и что возвращает

- **`s`** — состояние с текущей позицией.
- **`lexeme`** — ожидаемый код.
- **Результат.** `true` и сдвиг позиции при совпадении. Иначе `false` без сдвига.

**Где используется.** Statement и Block применяют для скобок, знаков и заголовков.

#### Блок 1. Потребляем знак только при совпадении

```cpp
static bool Take ( State& s, char lexeme )
{
    if ( Lex ( s ) != lexeme ) return false;
    s.pos++;
    return true;
}
```

Если ожидается `>`, но текущий код иной, `false` сообщает об отказе и позиция остаётся на прежнем месте. При совпадении `s.pos++` проходит за знак, а `true` разрешает вызывающему коду читать следующий элемент.

[Строки 36–41 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L36-L41)

### `Id`

Берёт ссылку на ТИ из текущей лексемы.

**Пример.** По ссылке имени `a` можно узнать, что это массив из трёх элементов.

#### Что принимает и что возвращает

- **`s`** — состояние с позицией на имени или литерале.
- **Результат.** Номер строки ТИ из `idxTI`.

**Где используется.** Expression и Statement читают по этому номеру свойства имени или литерала.

#### Блок 1. Переходим от лексемы к сведениям об имени

```cpp
static int Id ( const State& s )
{
    return s.lt.table[s.pos].idxTI;
}
```

`s.pos` указывает на код имени или литерала в ТЛ. Поле `idxTI` даёт номер строки в ТИ. Например, по лексеме `a` можно получить номер записи, где хранятся вид массива, тип его элемента и длина.

[Строки 43–46 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L43-L46)

### `Label`

Выдаёт следующий номер метки.

**Пример.** После метки 2 следующая получит номер 3.

#### Что принимает и что возвращает

- **`s`** — состояние со счётчиком меток.
- **Результат.** Новый номер, а счётчик увеличен.

**Где используется.** Statement заводит метки циклов и развилок.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static int Label ( State& s )
{
    return ++s.label;
}
```

Префиксный ++ возвращает уже увеличенный номер. У каждой новой метки должен быть собственный номер, иначе переход мог бы вести к чужому блоку.

[Строки 48–51 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L48-L51)

### `Mark`

Делает текстовую метку из номера.

**Пример.** Одинаковый номер у перехода и цели даёт одинаковое имя.

#### Что принимает и что возвращает

- **`number`** — номер, который выдал Label.
- **Результат.** Строку вида `zdn_L3`.

**Где используется.** Statement вставляет строку в переход и в его цель.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static std::string Mark ( int number )
{
    return "zdn_L" + std::to_string ( number );
}
```

Возвращается полное имя метки в тексте MASM. Его можно одинаково использовать в объявлении метки и в командах перехода к ней.

[Строки 53–56 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L53-L56)

### `Width`

Определяет, сколько байтов занять под значение.

**Пример.** У `a[1]` типа digit смещение от начала равно 4.

#### Что принимает и что возвращает

- **`type`** — тип ZDN.
- **Результат.** Для letter 1, для text вместимость текста и нулевой байт, для прочих типов здесь 4.

**Где используется.** Index считает смещение элемента, Block и Statement размещают данные.

#### Блок 1. Имена меток и размер типа

```cpp
static int Width ( IT::IDDATATYPE type )
{
    switch ( type ) {
        case IT::LETTER: return 1;
        case IT::TEXT:   return TI_STR_MAXSIZE + 1;
        default:         return 4;
    }
}
```

Выбирает ветку по значению `type`. Здесь `type` — тип данных.

[Строки 58–65 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L58-L65)

### `Reserve`

Увеличивает место под локальные данные.

**Пример.** Первое место для целого может получить смещение −4.

#### Что принимает и что возвращает

- **`s`** — состояние с размером области под локальные данные.
- **`bytes`** — сколько байтов нужно.
- **Результат.** Отрицательное смещение от EBP, к которому можно обратиться за выделенным местом.

**Где используется.** Block и Statement сохраняют это смещение при размещении данных.

#### Блок 1. Резервируем место на четыре байта или больше

```cpp
static int Reserve ( State& s, int bytes )
{
    s.frame += (bytes + 3) & ~3;
    return -s.frame;
}
```

Запрашиваем байты через `bytes`. Округление до кратного четырём сохраняет удобное выравнивание соседних мест. `s.frame` — сколько всего уже занято под локальные данные. Возвращаем отрицательное смещение, поскольку новое место находится ниже `EBP`.

[Строки 67–71 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L67-L71)

### `Frame`

Строит текст адреса относительно EBP.

**Пример.** Параметр и локальная переменная обращаются к разным сторонам EBP.

#### Что принимает и что возвращает

- **`offset`** — смещение от EBP со знаком.
- **Результат.** Строку вроде `[ebp-4]` или `[ebp+8]`.

**Где используется.** Slot и другие функции вставляют её в выходной ASM.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static std::string Frame ( int offset )
{
    return "[ebp" + std::string ( offset < 0 ? "" : "+" ) + std::to_string ( offset ) + "]";
}
```

Смещение преобразуется в готовый операнд MASM, например [ebp−4] для локальной переменной и [ebp+8] для параметра.

[Строки 73–76 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L73-L76)

### `Slot`

Даёт адрес места, выделенного переменной.

**Пример.** Локальная переменная может иметь адрес `[ebp-4]`, глобальная — `[zdn_v3]`.

#### Что принимает и что возвращает

- **`s`** — состояние с местами и таблицами.
- **`id`** — номер записи имени.
- **Результат.** Текст адреса через EBP либо адрес с меткой вида `zdn_v3`.

**Где используется.** Expression читает значение, Statement записывает по адресу.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static std::string Slot ( const State& s, int id )
{
    if ( s.slots[id] != 0 ) return Frame ( s.slots[id] );
    return "[zdn_v" + std::to_string ( id ) + "]";
}
```

Проверяет условие `s.slots[id] != 0`. Завершает функцию, возвращая `Frame ( s.slots[id] )`. Запись с выделенным смещением лежит в кадре текущего вызова. Возвращаемый адрес берётся относительно ebp.

Если смещения нет, данные главного блока хранятся по метке из .data. Возвращается операнд с этой меткой.

[Строки 78–82 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L78-L82)

### `Number`

Достаёт число для генерации литерала.

**Пример.** У `'A'` получаем 65, у литерала `7` получаем 7.

#### Что принимает и что возвращает

- **`value`** — запись ТИ с содержимым литерала.
- **Результат.** Код байта для letter, числовое поле для digit и logic.

**Где используется.** Literal печатает число как операнд ASM.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static int Number ( const IT::Entry& value )
{
    return value.iddatatype == IT::LETTER ? (unsigned char)value.value.vstr.str[0] : value.value.vint;
}
```

Из letter нужен именно байт без знака, из digit и logic берётся целочисленное поле. Результат можно поместить в исполняемый код как число.

[Строки 84–87 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L84-L87)

### `Literal`

Записывает команду положить литерал на стек.

**Пример.** `7` даёт команду `push 7`. Строка даёт `push OFFSET ...`.

#### Что принимает и что возвращает

- **`s`** — куда дописывать код.
- **`id`** — номер константы в ТИ.
- **Результат.** `void`. Печатает `push` с числом или адресом текста.

**Где используется.** Expression вызывает для LEX_LITERAL.

#### Блок 1. Готовим значения и адреса для следующих команд

```cpp
static void Literal ( State& s, int id )
{
    const IT::Entry& value = s.it.table[id];
    if ( value.iddatatype == IT::TEXT ) s.body << "    push OFFSET zdn_text" << id << '\n';
    else s.body << "    push " << Number ( value ) << '\n';
}
```

- Объявляет `value` типа `IT::Entry`. `value` — значение, с которым работает текущий участок.
- Проверяет условие `value.iddatatype == IT::TEXT`. Добавляет фрагмент MASM в буфер `s.body`.
- Выполняет ветку при ложности предыдущего условия.

[Строки 89–94 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L89-L94)

### `Load`

Пишет код чтения значения по адресу.

**Пример.** Для letter берётся один байт, для digit целое слово.

#### Что принимает и что возвращает

- **`s`** — куда дописывать код.
- **`type`** — тип читаемого значения.
- **Результат.** `void`. Готовый ASM читает по адресу в EDX, результат оставляет в EAX.

**Где используется.** Expression вызывает при чтении переменной или элемента.

#### Блок 1. Чтение и запись значения

```cpp
static void Load ( State& s, IT::IDDATATYPE type )
{
    // EDX contains the address. EAX receives the value or the text address.
    switch ( type ) {
        case IT::LETTER: s.body << "    movzx eax, BYTE PTR [edx]\n"; break;
        case IT::TEXT:   s.body << "    mov eax, edx\n"; break;
        default:         s.body << "    mov eax, DWORD PTR [edx]\n"; break;
    }
}
```

Выбирает ветку по значению `type`. Здесь `type` — тип данных.

[Строки 96–104 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L96-L104)

### `Store`

Пишет код записи значения по адресу.

**Пример.** У `set a[i] = twice(4)` EDX указывает на элемент.

#### Что принимает и что возвращает

- **`s`** — куда дописывать код.
- **`type`** — тип места назначения.
- **Результат.** `void`. Готовый ASM записывает из EAX по адресу EDX или копирует текст.

**Где используется.** Statement использует при set и начальной инициализации.

#### Блок 1. Чтение и запись значения

```cpp
static void Store ( State& s, IT::IDDATATYPE type )
{
    // EDX contains the destination, EAX contains the value.
    switch ( type ) {
        case IT::LETTER: s.body << "    mov BYTE PTR [edx], al\n"; break;
        case IT::TEXT:   s.body << "    call zdn_copy_text\n"; break;
        default:         s.body << "    mov DWORD PTR [edx], eax\n"; break;
    }
}
```

Выбирает ветку по значению `type`. Здесь `type` — тип данных.

[Строки 106–114 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L106-L114)

### `Index`

Пишет проверку границ и вычисление адреса элемента.

**Пример.** Для `digit a[3]` и индекса 1 сдвиг составляет `1 × 4` байта. Если индекс 3, срабатывает переход к ошибке.

#### Что принимает и что возвращает

- **`s`** — куда писать ASM.
- **`id`** — номер массива в ТИ. В момент работы получившегося ASM в `EAX` лежит индекс, в `EDX` лежит начальный адрес массива.
- **Результат.** `void` в C++. В сгенерированном коде `EDX` получает адрес элемента. При неверном индексе выполняется переход к ошибке.

**Где используется.** `Expression` вызывает при чтении элемента. `Statement` вызывает при записи или вводе в элемент.

#### Блок 1. Проверяем индекс и получаем адрес элемента

```cpp
static void Index ( State& s, int id )
{
    // EAX is the index, EDX is the base address.
    const IT::Entry& array = s.it.table[id];
    s.body << "    cmp eax, 0\n    jl zdn_bad_index\n"
        << "    cmp eax, " << array.arrsize << "\n    jge zdn_bad_index\n"
        << "    lea edx, [edx+eax*" << Width ( array.iddatatype ) << "]\n";
}
```

Из ТИ читается длина `arrsize`. В написанных командах `EAX` содержит индекс, а `EDX` — начало массива. Сравнения отправляют к ошибке отрицательный индекс и индекс не меньше длины. Например, для `a[1]` типа `digit` команда `lea` добавляет к началу 4 байта.

[Строки 116–123 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L116-L123)

### `Arguments`

Переставляет аргументы под соглашение stdcall.

**Пример.** Для двух аргументов меняются местами две ячейки. Для одного менять нечего.

#### Что принимает и что возвращает

- **`s`** — куда писать ASM.
- **`count`** — сколько аргументов сейчас на стеке.
- **Результат.** `void`. В готовом коде первый аргумент оказывается сверху стека перед вызовом.

**Где используется.** Call вызывает перед командой call.

#### Блок 1. Ставим аргументы в порядок stdcall

```cpp
static void Arguments ( State& s, int count )
{
    // Expressions push arguments from left to right. stdcall expects the first on top.
    for ( int i = 0; i < count / 2; i++ ) {
        int left = i * 4;
        int right = (count - i - 1) * 4;
        s.body << "    mov eax, [esp+" << left << "]\n"
            << "    mov ecx, [esp+" << right << "]\n"
            << "    mov [esp+" << left << "], ecx\n"
            << "    mov [esp+" << right << "], eax\n";
    }
}
```

Аргументы сначала вычисляются слева направо. Перед вызовом первый должен оказаться сверху стека, поэтому пары меняются местами. `left` и `right` считаются в байтах от `ESP`, у аргумента четыре байта. При двух аргументах меняется одна пара, при одном переставлять нечего.

[Строки 125–136 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L125-L136)

### `Call`

Пишет вызов нужной подпрограммы.

**Пример.** `twice(4)` вызывает метку пользовательской подпрограммы, `length(name)` вызывает библиотечное имя length.

#### Что принимает и что возвращает

- **`s`** — состояние.
- **`id`** — номер подпрограммы в ТИ.
- **`count`** — сколько аргументов подготовлено.
- **Результат.** `void`. Пишет вызов по библиотечному имени или по метке. Строковый результат обрабатывает через память.

**Где используется.** Expression вызывает для функции. Statement вызывает для процедуры из run.

#### Блок 1. Вызов подпрограммы

```cpp
static void Call ( State& s, int id, int count )
{
    const IT::Entry& fn = s.it.table[id];
    Arguments ( s, count );
    if ( fn.lib ) {
        s.body << "    call " << fn.id << '\n';
        switch ( fn.iddatatype ) {
            case IT::LETTER: s.body << "    movzx eax, al\n"; break;
            case IT::TEXT:
                s.body << "    lea edx, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) )
                    << "\n    call zdn_copy_text\n";
                break;
```

- Объявляет `fn` типа `IT::Entry`.
- Вызывает `Arguments`. Меняет порядок вычисленных аргументов для соглашения stdcall.
- Проверяет условие `fn.lib`.
- Добавляет команды в текст ASM. Вызывает подпрограмму. Процессор запоминает адрес возврата.
- Выбирает ветку по значению `fn.iddatatype`. Здесь `iddatatype` — тип значения.
- Добавляет команды в текст ASM. Вычисляет адрес памяти и помещает его в регистр. Операнды `edx,`.
- Добавляет команды в текст ASM. Вызывает подпрограмму. Процессор запоминает адрес возврата. Операнды `zdn_copy_text`.

[Строки 138–149 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L138-L149)

#### Блок 2. Вызов подпрограммы

```cpp
            default: break;
        }
        return;
    }
    if ( fn.iddatatype == IT::TEXT ) {
        s.body << "    lea eax, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) ) << "\n    push eax\n";
    }
    s.body << "    call zdn_fn" << id << '\n';
}
```

- Завершает функцию. Библиотечная функция уже вызвана, её результат подготовлен. Call имеет тип void и заканчивает ветку, чтобы не выпустить следом вызов пользовательской функции.
- Проверяет условие `fn.iddatatype == IT::TEXT`. Здесь `iddatatype` — тип значения.
- Добавляет команды в текст ASM. Вычисляет адрес памяти и помещает его в регистр. Операнды `eax,`. Кладёт операнд на стек x86. Операнды `eax`.
- Добавляет команды в текст ASM. Вызывает подпрограмму. Процессор запоминает адрес возврата. Операнды `zdn_fn`.

[Строки 150–158 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L150-L158)

### `Binary`

Пишет одну операцию над двумя операндами.

**Пример.** Для `2 3 *` печатает умножение и оставляет его результат для следующей операции.

#### Что принимает и что возвращает

- **`s`** — куда писать код.
- **`op`** — код операции.
- **`sub`** — её уточнение.
- **`left`** — описание левого значения.
- **`result`** — описание правого и место для типа результата.
- **Результат.** `true` при обработанной операции. `false` при неподдержанном коде.

**Где используется.** Expression использует при обработке знака операции в ПОЛИЗ.

#### Блок 1. Двоичные операции

```cpp
static bool Binary ( State& s, char op, int sub, Value left, Value& result )
{
    s.body << "    pop ecx\n    pop eax\n";
    result = { left.type, -1 };
    switch ( op ) {
        case LEX_PLUS:  s.body << "    add eax, ecx\n"; break;
        case LEX_MINUS: s.body << "    sub eax, ecx\n"; break;
        case LEX_STAR:  s.body << "    imul eax, ecx\n"; break;
        case LEX_DIRSLASH:
```

- Добавляет команды в текст ASM. Снимает верхнее значение стека и записывает его в указанный операнд. Операнды `ecx`. Снимает верхнее значение стека и записывает его в указанный операнд. Операнды `eax`.
- Записывает `{ left.type, -1 }` в `result`.
- Выбирает ветку по значению `op`. Здесь `op` — операция.

[Строки 160–168 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L160-L168)

#### Блок 2. Ветка `LEX_REMAINDER`

```cpp
case LEX_REMAINDER: {
        int divide = Label ( s );
        int done = Label ( s );
        s.body << "    test ecx, ecx\n    jz zdn_divide_zero\n"
            << "    cmp eax, 80000000h\n    jne " << Mark ( divide )
            << "\n    cmp ecx, -1\n    jne " << Mark ( divide ) << '\n';
        if ( op == LEX_REMAINDER ) s.body << "    xor eax, eax\n";
        s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( divide )
            << ":\n    cdq\n    idiv ecx\n";
        if ( op == LEX_REMAINDER ) s.body << "    mov eax, edx\n";
        s.body << Mark ( done ) << ":\n";
        break;
    }
```

- **`divide`** — номер метки, чтобы нескольким переходам можно было указать одну цель.
- **`done`** — номер метки, чтобы нескольким переходам можно было указать одну цель.
- Добавляет команды в текст ASM. Проверяет биты и выставляет флаги. При одинаковых операндах обнаруживает ноль. Операнды `ecx, ecx`. Переходит к метке, если установлен флаг нуля. Операнды `zdn_divide_zero`.
- Добавляет команды в текст ASM. Сравнивает операнды и выставляет флаги, сохраняя исходные значения. Операнды `eax, 80000000h`. Переходит при неравенстве после cmp.
- Добавляет команды в текст ASM. Сравнивает операнды и выставляет флаги, сохраняя исходные значения. Операнды `ecx, -1`. Переходит при неравенстве после cmp.
- Проверяет условие `op == LEX_REMAINDER`. Добавляет фрагмент MASM в буфер `s.body`.
- Добавляет команды в текст ASM. Безусловно передаёт управление метке.
- Добавляет команды в текст ASM. Расширяет знак eax в edx и подготавливает делимое edx:eax. Делит edx:eax на указанный операнд. Частное получает eax, остаток получает edx. Операнды `ecx`.
- Добавляет фрагмент MASM в буфер `s.body`.

[Строки 169–181 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L169-L181)

#### Блок 3. Обрабатываем логическую операцию

```cpp
case LEX_LOGICOP:
    s.body << (sub == LT::OP_AND ? "    and eax, ecx\n" : "    or eax, ecx\n");
    break;
case LEX_COMPARE: {
        result = { IT::LOGIC, -1 };
        if ( left.type == IT::TEXT ) {
            s.body << "    invoke EqualText, eax, ecx\n";
            if ( sub == LT::OP_NOTEQ ) s.body << "    xor eax, 1\n";
            break;
        }
        s.body << "    cmp eax, ecx\n";
        switch ( sub ) {
            case LT::OP_EQUAL:  s.body << "    sete al\n"; break;
            case LT::OP_NOTEQ:  s.body << "    setne al\n"; break;
```

- Добавляет команды в текст ASM. Выполняет побитовое И. Для logic 0 и 1 это соответствует and. Операнды `eax, ecx`. Выполняет побитовое ИЛИ. Для logic 0 и 1 это соответствует or. Операнды `eax, ecx`.
- Записывает `{ IT::LOGIC, -1 }` в `result`.
- Проверяет условие `left.type == IT::TEXT`. Здесь `left` — левый операнд, `type` — тип данных.
- Добавляет команды в текст ASM. Директива MASM. Раскладывает аргументы согласно PROTO и выполняет вызов. Операнды `EqualText, eax, ecx`. Сравнивает строки по содержимому.
- Проверяет условие `sub == LT::OP_NOTEQ`. Добавляет фрагмент MASM в буфер `s.body`.
- Добавляет команды в текст ASM. Сравнивает операнды и выставляет флаги, сохраняя исходные значения. Операнды `eax, ecx`.
- Выбирает ветку по значению `sub`. Здесь `sub` — уточняющий код лексемы.

[Строки 182–195 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L182-L195)

#### Блок 4. Ветка `LT`

```cpp
                    case LT::OP_LESS:   s.body << "    setl al\n"; break;
                    case LT::OP_MORE:   s.body << "    setg al\n"; break;
                    case LT::OP_LESSEQ: s.body << "    setle al\n"; break;
                    case LT::OP_MOREEQ: s.body << "    setge al\n"; break;
                    default: return false;
                }
                s.body << "    movzx eax, al\n";
                break;
            }
        default: return false;
    }
    s.body << "    push eax\n";
    return true;
}
```

- Добавляет команды в текст ASM. Копирует меньший операнд с заполнением старших битов нулями. Операнды `eax, al`.
- Добавляет команды в текст ASM. Кладёт операнд на стек x86. Операнды `eax`.
- Операция закончена, вычисленный результат помещён в машинный стек. Expression может продолжить работу со следующим токеном.

[Строки 196–209 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L196-L209)

### `Expression`

Читает ПОЛИЗ и строит код, который вычисляет одно значение.

**Пример.** `4 twice @1` означает вызов с одним аргументом. В `a i @1` уже были получены адрес массива и индекс. Поэтому тот же маркер завершает чтение элемента.

#### Что принимает и что возвращает

- **`s`** — текущая позиция и таблицы.
- **`type`** — выходной параметр, в который записывается тип результата.
- **Результат.** `true`, если получено одно допустимое значение. Сгенерированный код оставляет вычисленное значение на стеке процессора. Инструкция снимает его в регистр, когда он нужен. При неподходящей цепочке возвращает `false`.

**Где используется.** `Statement` использует значение для вывода, присваивания и других инструкций. `Evaluate` также проверяет закрывающий знак.

#### Блок 1. Следим за типами и значениями отдельно

```cpp
static bool Expression ( State& s, IT::IDDATATYPE& type )
{
    std::vector<Value> stack;
    for ( ; s.pos < s.lt.size; s.pos++ ) {
        char lex = Lex ( s );
        const LT::Entry& token = s.lt.table[s.pos];
        switch ( lex ) {
            case LEX_TAGCLOSE: case LEX_TO: case LEX_COMMA: case LEX_RBRACKET: case LEX_RIGHTHESIS:
                if ( stack.size ( ) != 1 || stack.back ( ).array >= 0 ) return false;
                type = stack.back ( ).type;
                return true;
            case LEX_FILLER: break;
            case LEX_LITERAL:
                Literal ( s, Id ( s ) );
                stack.push_back ( { s.it.table[Id ( s )].iddatatype, -1 } );
                break;
```

Вектор `stack` хранит сведения о типах для транслятора. Значения готовая программа будет класть в свой стек через команды ASM. На разделителе нужен ровно один результат, причём целый массив нельзя оставить как значение. Поле `type` получает тип, а служебный `#` пропускается.

[Строки 211–226 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L211-L226)

#### Блок 2. Обрабатываем функцию, которую нашли по записи ТИ

```cpp
case LEX_ID: {
        int id = Id ( s );
        const IT::Entry& entry = s.it.table[id];
        switch ( entry.idtype ) {
            case IT::F: {
                    if ( Lex ( s, 1 ) != LEX_CALLMARK ) return false;
                    int count = s.lt.table[++s.pos].sub;
                    if ( count < 0 || count > ( int )stack.size ( ) || count != entry.nparams ) return false;
                    if ( entry.lib && std::strcmp ( entry.id, "size" ) == 0 ) {
                        if ( count != 1 || stack.back ( ).array < 0 ) return false;
                        s.body << "    add esp, 4\n    mov eax, "
                            << s.it.table[stack.back ( ).array].arrsize << '\n';
                    }
                    else Call ( s, id, count );
                    stack.resize ( stack.size ( ) - count );
                    stack.push_back ( { entry.iddatatype, -1 } );
                    s.body << "    push eax\n";
                    break;
                }
```

У имени вида `F` сразу после имени ждём маркер `@n`. Его `sub` показывает число аргументов. Затем генератор либо вызывает подпрограмму, либо подставляет размер массива для `size`. Прочитанные аргументы заменяются одним результатом.

[Строки 227–245 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L227-L245)

#### Блок 3. Кладём адрес массива или значение переменной

```cpp
        case IT::A:
            s.body << "    lea edx, " << Slot ( s, id ) << "\n    push edx\n";
            stack.push_back ( { entry.iddatatype, id } );
            break;
        case IT::V:
        case IT::P:
            s.body << "    lea edx, " << Slot ( s, id ) << '\n';
            Load ( s, entry.iddatatype );
            s.body << "    push eax\n";
            stack.push_back ( { entry.iddatatype, -1 } );
            break;
        default: return false;
    }
    break;
}
```

У строки типа `A` записывается адрес начала массива и сохраняется номер записи. У `V` и `P` сначала берётся адрес, потом `Load` выдаёт само значение. Разница важна, потому что адрес массива ещё понадобится для индекса.

[Строки 246–260 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L246-L260)

#### Блок 4. Снимаем индекс и адрес, затем читаем элемент

```cpp
case LEX_CALLMARK: {
        if ( token.sub != 1 || stack.size ( ) < 2 ) return false;
        stack.pop_back ( );
        Value array = stack.back ( );
        if ( array.array < 0 ) return false;
        s.body << "    pop eax\n    pop edx\n";
        Index ( s, array.array );
        Load ( s, array.type );
        s.body << "    push eax\n";
        stack.back ( ).array = -1;
        break;
    }
```

При отдельном `@1` индекс и адрес уже подготовлены. `pop eax` снимает индекс. `pop edx` снимает адрес. `Index` проверяет границы и получает адрес элемента, `Load` читает значение, `push eax` оставляет его на стеке для следующего действия.

[Строки 261–272 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L261-L272)

#### Блок 5. Обрабатываем отрицание

```cpp
            case LEX_NOT:
                if ( stack.empty ( ) ) return false;
                s.body << "    xor DWORD PTR [esp], 1\n";
                break;
            default: {
                    if ( stack.size ( ) < 2 ) return false;
                    stack.pop_back ( );
                    Value left = stack.back ( );
                    if ( !Binary ( s, lex, token.sub, left, stack.back ( ) ) ) return false;
                    break;
                }
        }
    }
    return false;
}
```

- Проверяет условие `stack.empty ( )`. Возвращает `false` как признак отказа. У not должен быть один операнд. При пустом стеке команда обратилась бы к значению, которого выражение не вычисляло.
- Добавляет команды в текст ASM. Выполняет исключающее ИЛИ. Два одинаковых регистра дают ноль. Операнды `DWORD PTR [esp], 1`.
- Проверяет условие `stack.size ( ) < 2`. Возвращает `false` как признак отказа. Бинарный оператор требует два готовых операнда. Одного значения недостаточно, чтобы безопасно испустить команды снятия со стека.
- Удаляет последнюю запись вектора. Операция `stack.pop_back`.
- **`left`** — левое значение операции или смещение левой ячейки стека.
- Проверяет условие `!Binary ( s, lex, token.sub, left, stack.back ( ) )`. Возвращает `false` как признак отказа. Binary уже сообщила, что не может сгенерировать операцию. Expression передаёт этот отказ выше, чтобы вызывающая инструкция не считала вычисление завершённым.
- Вход закончился до обнаружения разделителя, подтверждающего конец выражения. Такой результат нельзя считать полным.

[Строки 273–287 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L273-L287)

### `Evaluate`

Обрабатывает выражение и проверяет знак за ним.

**Пример.** При чтении индекса после выражения должно встретиться `]`.

#### Что принимает и что возвращает

- **`s`** — состояние.
- **`end`** — ожидаемый разделитель конца выражения.
- **Результат.** `true`, если сработали Expression и Take. Иначе `false`.

**Где используется.** Statement вызывает для условий, присваивания и индекса.

#### Блок 1. Передаём вызывающему коду результат проверки

```cpp
static bool Evaluate ( State& s, char end )
{
    IT::IDDATATYPE type;
    return Expression ( s, type ) && Take ( s, end );
}
```

**`type`** — тип значения, от которого зависит выбор команды ASM.

Объявляет `Expression`. Читает выражение в форме ПОЛИЗ и строит команды его вычисления. Аргументы `s, type`. Оба шага должны пройти: вычисление одного выражения и чтение нужного разделителя. Из-за короткого && при отказе Expression разделитель не потребляется.

[Строки 289–293 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L289-L293)

### `Body`

Последовательно обрабатывает инструкции блока.

**Пример.** У spin читаются инструкции до закрытия цикла.

#### Что принимает и что возвращает

- **`s`** — состояние.
- **`end`** — код ожидаемого закрытия.
- **Результат.** `true`, когда достигнута граница блока. `false`, если инструкция не обработана.

**Где используется.** Block и Statement используют для тел вложенных конструкций.

#### Блок 1. Граница выражения и последовательность инструкций

```cpp
static bool Body ( State& s, char end )
{
    while ( Lex ( s ) != end && !(Lex ( s ) == LEX_TAGOPEN &&
        (Lex ( s, 1 ) == LEX_OTHER || Lex ( s, 1 ) == LEX_WHEN)) )
        if ( !Statement ( s ) ) return false;
    return true;
}
```

- Повторяет действия при условии `Lex ( s ) != end && !(Lex ( s ) == LEX_TAGOPEN &&`. Здесь `end` — завершающая позиция или разделитель.
- Body останавливает обычный проход перед other или when, чтобы их заголовок обработала внешняя управляющая инструкция.
- Проверяет условие `!Statement ( s )`. Возвращает `false` как признак отказа. Если одна инструкция не сгенерирована, весь блок считается незавершённым. Он передаёт отказ внешней функции.
- Тело успешно прочитано до своей границы. Закрывающую лексему или начало другой ветки прочитает тот, кто вызвал Body.

[Строки 297–303 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L297-L303)

### `Statement`

Через `switch` выбирает, какой код писать для инструкции языка.

**Пример.** Для `showline` получает тип и значение выражения, затем выбирает `OutDigit`, `OutLetter`, `OutLogic` или `OutText` и добавляет перевод строки.

#### Что принимает и что возвращает

- **`s`** — позиция в таблице и выходной текст. По лексеме после `<` находит вид инструкции.
- **Результат.** `true`, если инструкция обработана. `false`, если ожидаемая цепочка не подошла или генерация невозможна.

**Где используется.** `Body` идёт по инструкциям и останавливается, если одна не обработалась.

#### Блок 1. Выбираем инструкцию, для которой пишем ASM

```cpp
static bool Statement ( State& s )
{
    if ( !Take ( s, LEX_TAGOPEN ) ) return false;
    char instruction = Lex ( s );
    s.pos++;
    switch ( instruction ) {
```

`Take(s, LEX_TAGOPEN)` проверяет `<` и проходит за него. Затем `Lex(s)` берёт код инструкции, например `set`, а `s.pos++` оставляет позицию на первом её операнде. Поэтому внутри ветки `set` можно сразу искать имя назначения.

[Строки 305–310 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L305-L310)

#### Блок 2. Выделяем и очищаем массив по объявлению

```cpp
case LEX_VAR: {
        if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
        int id = Id ( s );
        s.pos++;
        const IT::Entry& v = s.it.table[id];
        if ( Take ( s, LEX_LBRACKET ) ) {
            if ( !Take ( s, LEX_LITERAL ) || !Take ( s, LEX_RBRACKET ) ) return false;
            int bytes = Width ( v.iddatatype ) * v.arrsize;
            int again = Label ( s );
            s.body << "    lea edx, " << Slot ( s, id ) << "\n    mov ecx, " << bytes
                << "\n" << Mark ( again ) << ":\n    mov BYTE PTR [edx], 0\n"
                "    inc edx\n    dec ecx\n    jnz " << Mark ( again ) << '\n';
            return Take ( s, LEX_TAGCLOSE );
        }
```

После типа берём номер имени `id` и его строку `v` из ТИ. Для `a[3]` типа `digit` генератор получает `bytes = 4 × 3`. В готовой программе `EDX` идёт по памяти от начала массива, `ECX` считает оставшиеся байты, а `again` задаёт метку возврата цикла. Каждая итерация пишет один нулевой байт.

[Строки 311–324 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L311-L324)

#### Блок 3. Сохраняем начальное значение переменной

```cpp
    if ( Take ( s, LEX_ASSIGN ) ) {
        if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
        s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
        Store ( s, v.iddatatype );
        return true;
    }
    s.body << "    mov " << (Width ( v.iddatatype ) == 4 ? "DWORD" : "BYTE")
        << " PTR " << Slot ( s, id ) << ", 0\n";
    return Take ( s, LEX_TAGCLOSE );
}
```

При `=` выражение вычисляется до `>`. Команда `pop eax` снимает результат, `lea edx` берёт адрес переменной, `Store` сохраняет значение с учётом типа. Без начального значения генератор пишет ноль. Для однобайтового значения использует `BYTE PTR`, а для четырёхбайтового `DWORD PTR`.

[Строки 325–334 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L325-L334)

#### Блок 4. Находим адрес назначения до вычисления правой части

```cpp
case LEX_SET:
case LEX_ASK: {
        if ( Lex ( s ) != LEX_ID ) return false;
        int id = Id ( s );
        s.pos++;
        IT::IDDATATYPE type = s.it.table[id].iddatatype;
        if ( Take ( s, LEX_LBRACKET ) ) {
            if ( !Evaluate ( s, LEX_RBRACKET ) ) return false;
            s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
            Index ( s, id );
        }
        else s.body << "    lea edx, " << Slot ( s, id ) << '\n';

        if ( instruction == LEX_SET ) {
            s.body << "    push edx\n";
            if ( !Take ( s, LEX_ASSIGN ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
            s.body << "    pop eax\n    pop edx\n";
            Store ( s, type );
            return true;
```

В `<set a[i] = twice(4)>` сначала вычисляем `i` и находим адрес. `push edx` спасает этот адрес от изменений во время вызова `twice`. После вызова `pop eax` берёт результат, `pop edx` возвращает адрес, а `Store` сохраняет результат в нужном элементе.

[Строки 335–353 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L335-L353)

#### Блок 5. Выбираем библиотечное чтение по типу

```cpp
    }
    switch ( type ) {
        case IT::DIGIT:  s.body << "    push edx\n    invoke InDigit\n    pop edx\n    mov [edx], eax\n"; break;
        case IT::LETTER: s.body << "    push edx\n    invoke InLetter\n    pop edx\n    mov [edx], al\n"; break;
        case IT::TEXT:   s.body << "    invoke InText, edx\n"; break;
        default: return false;
    }
    return Take ( s, LEX_TAGCLOSE );
}
```

Для `ask` адрес назначения уже лежит в `EDX`. Ввод числа или символа требует вызова библиотеки, поэтому адрес временно сохраняется на стеке. Затем число из `EAX` или байт из `AL` записывается по восстановленному адресу. Для `text` передаётся сам адрес буфера в `InText`.

[Строки 354–362 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L354-L362)

#### Блок 6. Выводим уже вычисленное значение

```cpp
case LEX_SHOW:
case LEX_SHOWLINE: {
        IT::IDDATATYPE type;
        if ( !Expression ( s, type ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
        s.body << "    pop eax\n";
        switch ( type ) {
            case IT::DIGIT:  s.body << "    invoke OutDigit, eax\n"; break;
            case IT::LETTER: s.body << "    invoke OutLetter, eax\n"; break;
            case IT::LOGIC:  s.body << "    invoke OutLogic, eax\n"; break;
            case IT::TEXT:   s.body << "    invoke OutText, eax\n"; break;
            default: return false;
        }
        if ( instruction == LEX_SHOWLINE ) s.body << "    invoke OutLine\n";
        return true;
    }
```

`Expression` возвращает признак успеха и передаёт тип через `type`. Команда `pop eax` в готовой программе достаёт значение. Выбор из OutDigit, OutLetter, OutLogic и OutText зависит от типа. У `showline` после значения ещё вызывается `OutLine`.

[Строки 363–377 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L363-L377)

#### Блок 7. Читаем имя процедуры и её аргументы

```cpp
case LEX_RUN: {
        if ( Lex ( s ) != LEX_ID ) return false;
        int id = Id ( s );
        s.pos++;
        if ( !Take ( s, LEX_LEFTHESIS ) ) return false;
        int count = 0;
        if ( Lex ( s ) != LEX_RIGHTHESIS ) {
            do {
                IT::IDDATATYPE type;
                if ( !Expression ( s, type ) ) return false;
                count++;
            } while ( Take ( s, LEX_COMMA ) );
        }
```

Сначала `Id(s)` берёт номер процедуры в ТИ. Затем чтение входит в круглые скобки. Каждый аргумент отдельно генерируется через `Expression` и увеличивает счётчик `count`. В готовой программе его значение остаётся на стеке, где его ждёт код вызова.

[Строки 378–390 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L378-L390)

#### Блок 8. Закрываем вызов процедуры

```cpp
    if ( !Take ( s, LEX_RIGHTHESIS ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
    Call ( s, id, count );
    return true;
}
```

Перед вызовом проверяются `)` и `>`. `Call(s, id, count)` использует строку процедуры и число уже подготовленных аргументов. При `run` результат для выражения не нужен, поэтому готовый код просто продолжает следующую инструкцию после возврата.

[Строки 391–394 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L391-L394)

#### Блок 9. Возвращаем значение пользовательской функции

```cpp
case LEX_GIVE:
    if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
    s.body << "    pop eax\n";
    if ( s.textResult ) s.body << "    mov edx, [ebp+8]\n    call zdn_copy_text\n";
    s.body << "    jmp " << Mark ( s.returnLabel ) << '\n';
    return true;
```

При `give` проверяется выражение и закрывающий знак. Готовый ASM снимает результат в `EAX` и идёт к общей точке выхода функции. Вызвавшая сторона получает это значение по соглашению вызова.

[Строки 395–400 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L395-L400)

#### Блок 10. Готовим повторную проверку spin

```cpp
case LEX_SPIN: {
        int again = Label ( s );
        int done = Label ( s );
        s.body << Mark ( again ) << ":\n";
        if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
        s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( done ) << '\n';
        if ( !Body ( s, LEX_END_SPIN ) || !Take ( s, LEX_END_SPIN ) ) return false;
        s.body << "    jmp " << Mark ( again ) << '\n' << Mark ( done ) << ":\n";
        return true;
    }
```

`begin` обозначает место вычисления условия, `done` — выход. После вычисления готовый ASM снимает результат и при нуле переходит к `done`. Иначе выполняется тело и делается переход назад к `begin`. Так условие проверяется снова после каждой итерации.

[Строки 401–410 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L401-L410)

#### Блок 11. Выбираем ветку check и пропускаем другую

```cpp
case LEX_CHECK: {
        int otherwise = Label ( s );
        int done = Label ( s );
        if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
        s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( otherwise ) << '\n';
        if ( !Body ( s, LEX_END_CHECK ) ) return false;
        s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( otherwise ) << ":\n";
        if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
            s.pos += 2;
            if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHECK ) ) return false;
        }
        s.body << Mark ( done ) << ":\n";
        return Take ( s, LEX_END_CHECK );
    }
```

Нулевой результат условия ведёт к метке `other`. Истинная ветка выполняется первой и перепрыгивает к `done`, если присутствует альтернативная. Метки нужны, чтобы выполнение не провалилось из истинной ветки во вторую. Сам генератор при этом последовательно записывает обе ветки в ASM.

[Строки 411–424 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L411-L424)

#### Блок 12. Вычисляем начальное и конечное значения loop

```cpp
case LEX_LOOP: {
        if ( Lex ( s ) != LEX_ID ) return false;
        int id = Id ( s );
        s.pos++;
        if ( !Take ( s, LEX_FROM ) || !Evaluate ( s, LEX_TO ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
        std::string limit = Frame ( Reserve ( s, 4 ) );
        std::string counter = Slot ( s, id );
        int again = Label ( s );
        int done = Label ( s );
        s.body << "    pop ecx\n    pop eax\n    mov " << limit << ", ecx\n"
            << "    mov " << counter << ", eax\n" << Mark ( again ) << ":\n"
            << "    mov eax, " << counter << "\n    cmp eax, " << limit
            << "\n    jg " << Mark ( done ) << '\n';
```

После имени счётчика генератор ждёт `from`, затем вычисляет нижнюю границу, ждёт `to` и вычисляет верхнюю. Последняя сохраняется отдельно для повторных сравнений. Начальное значение кладётся в переменную-счётчик. Так границы вычисляются при входе в цикл, а не заново в каждой итерации.

[Строки 425–437 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L425-L437)

#### Блок 13. Возвращаемся к следующей итерации loop

```cpp
    if ( !Body ( s, LEX_END_LOOP ) || !Take ( s, LEX_END_LOOP ) ) return false;
    s.body << "    mov eax, " << counter << "\n    cmp eax, " << limit << "\n    je "
        << Mark ( done ) << "\n    inc DWORD PTR " << counter << "\n    jmp "
        << Mark ( again ) << '\n' << Mark ( done ) << ":\n";
    return true;
}
```

`Body` пишет команды до `</loop>`. После тела ASM увеличивает значение счётчика и возвращается к метке проверки. Если условие при следующем сравнении уже нарушено, выполнение идёт к метке выхода.

[Строки 438–443 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L438-L443)

#### Блок 14. Сохраняем значение, с которым сравниваются when

```cpp
case LEX_CHOOSE: {
        if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
        std::string value = Frame ( Reserve ( s, 4 ) );
        s.body << "    pop eax\n    mov " << value << ", eax\n";
        int done = Label ( s );
        while ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_WHEN ) {
            s.pos += 2;
            if ( Lex ( s ) != LEX_LITERAL ) return false;
            int key = Number ( s.it.table[Id ( s )] );
            s.pos++;
            int next = Label ( s );
            s.body << "    cmp DWORD PTR " << value << ", " << key << "\n    jne " << Mark ( next ) << '\n';
```

Выражение `choose` вычисляется один раз. Генератор сохраняет его во временное место и для каждой ветки пишет сравнение с её литералом. Литерал берётся из ТИ, а тип уже проверила семантика. Метка следующей попытки позволяет перейти к следующему `when`, если значение не подошло.

[Строки 444–455 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L444-L455)

#### Блок 15. Заканчиваем ветку и обрабатываем other

```cpp
                    if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
                    s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( next ) << ":\n";
                }
                if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
                    s.pos += 2;
                    if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
                }
                s.body << Mark ( done ) << ":\n";
                return Take ( s, LEX_END_CHOOSE );
            }
        default: return false;
    }
}
```

Совпавшая ветка после своего тела перепрыгивает к общему выходу. Несовпавшая ведёт к следующей метке. Если есть `other`, её команды идут после всех проверок. Поэтому выполняется одна подходящая ветка или ветка по умолчанию.

[Строки 456–468 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L456-L468)

### `Block`

Обрабатывает главный блок, функцию или процедуру.

**Пример.** У twice размещает параметр n и строит код тела до общего выхода.

#### Что принимает и что возвращает

- **`s`** — состояние с текущей лексемой, таблицами и будущим ASM.
- **Результат.** `true` после генерации блока. `false` при неподходящей конструкции.

**Где используется.** Generate вызывает для каждого верхнего блока.

#### Блок 1. Читаем заголовок верхнего блока

```cpp
static bool Block ( State& s )
{
    if ( !Take ( s, LEX_TAGOPEN ) ) return false;
    char block = Lex ( s );
    s.pos++;
```

Генератор проходит за `<` и узнаёт код `origin`, `unit` или `act`. Остальные инструкции обрабатываются внутри тела и сюда попасть не должны.

[Строки 470–474 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L470-L474)

#### Блок 2. Различаем глобальную точку запуска и подпрограмму

```cpp
if ( block != LEX_ORIGIN && block != LEX_UNIT && block != LEX_ACT ) return false;
bool main = block == LEX_ORIGIN;
s.body.str ( "" );
s.body.clear ( );
s.slots.assign ( s.it.size, 0 );
s.frame = 0;
s.returnLabel = Label ( s );
s.textResult = false;
int function = -1;
int bytes = 0;

if ( !main ) {
    if ( block == LEX_UNIT && !Take ( s, LEX_TYPE ) ) return false;
```

Для `origin` генератор готовит точку `main`. Для функции или процедуры готовятся имя, вид и сведения о возвращаемом типе. Это влияет на место хранения параметров и вид завершения блока.

[Строки 475–487 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L475-L487)

#### Блок 3. Готовим место для аргументов и локальных данных

```cpp
if ( Lex ( s ) != LEX_ID ) return false;
function = Id ( s );
s.pos++;
const IT::Entry& fn = s.it.table[function];
s.textResult = block == LEX_UNIT && fn.iddatatype == IT::TEXT;
bytes = s.textResult ? 4 : 0;
for ( int i = 0; i < s.it.size; i++ ) {
    const IT::Entry& local = s.it.table[i];
    if ( (local.idtype == IT::V || local.idtype == IT::A) && std::strcmp ( local.scope, fn.id ) == 0 )
        s.slots[i] = Reserve ( s, Width ( local.iddatatype ) * (local.idtype == IT::A ? local.arrsize : 1) );
}
if ( Take ( s, LEX_COLON ) ) {
    do {
```

По записи имени известны число параметров и тип результата. Значения аргументов находятся относительно `EBP`. Если возвращается строка, вызов также передаёт место, куда её положить, и обычные параметры начинаются с другого смещения.

[Строки 488–500 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L488-L500)

#### Блок 4. Запоминаем адрес каждого параметра

```cpp
if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
int param = Id ( s );
s.pos++;
if ( s.it.table[param].iddatatype == IT::TEXT ) {
    s.slots[param] = Reserve ( s, Width ( IT::TEXT ) );
    s.body << "    mov eax, " << Frame ( 8 + bytes ) << "\n    lea edx, "
        << Slot ( s, param ) << "\n    call zdn_copy_text\n";
}
```

Текущая лексема имени параметра даёт номер его строки ТИ. По этому номеру сохраняется смещение в `slots`. Позже `Slot` по номеру имени построит адрес для чтения. После каждого параметра смещение сдвигается на размер одной ячейки передачи.

[Строки 501–508 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L501-L508)

#### Блок 5. Передаём тело отдельному разбору

```cpp
            else s.slots[param] = 8 + bytes;
            bytes += 4;
        } while ( Take ( s, LEX_COMMA ) );
    }
}

char end = main ? LEX_END_ORIGIN : block == LEX_UNIT ? LEX_END_UNIT : LEX_END_ACT;
if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, end ) || !Take ( s, end ) ) return false;
if ( main ) s.program << "\nmain PROC C\n";
else s.program << "\nzdn_fn" << function << " LABEL NEAR\n";
s.program << "    push ebp\n    mov ebp, esp\n";
```

После заголовка рабочая позиция должна попасть на первую инструкцию. `Body` проходит до ожидаемого закрытия. Пока строится тело, генератор узнаёт, сколько места потребуется локальным данным и временным значениям.

[Строки 509–519 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L509-L519)

#### Блок 6. Пишем вход и выход подпрограммы

```cpp
    if ( s.frame > 0 ) {
        int init = Label ( s );
        s.program << "    mov ecx, " << s.frame / 4 << "\n" << Mark ( init )
            << ":\n    push 0\n    dec ecx\n    jnz " << Mark ( init ) << '\n';
    }
    s.program << s.body.str ( );
    if ( s.textResult )
        s.program << "    mov eax, [ebp+8]\n    mov BYTE PTR [eax], 0\n";
    else s.program << "    xor eax, eax\n";
    s.program << Mark ( s.returnLabel ) << ":\n    mov esp, ebp\n    pop ebp\n    ret";
    if ( bytes != 0 ) s.program << ' ' << bytes;
    s.program << '\n';
    if ( main ) s.program << "main ENDP\n";
    return true;
}
```

Выходной код собирается после разбора тела, когда известен размер области локальных данных. В шапке сохраняется прежний `EBP` и подготавливается место под переменные. Общая метка выхода восстанавливает стек. Для вызова аргументы освобождаются по размеру, рассчитанному из объявления.

[Строки 520–534 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L520-L534)

### `Preamble`

Пишет общие данные и вспомогательные подпрограммы MASM.

**Пример.** Служебная `zdn_copy_text` нужна при присваивании text.

#### Что принимает и что возвращает

- **`s`** — состояние, в котором собираются части ASM.
- **Результат.** `void`. Дописывает секции, прототипы и служебные метки.

**Где используется.** Generate вызывает до обработки входных блоков.

#### Блок 1. Секции и служебные команды MASM

```cpp
static void Preamble ( State& s )
{
    s.data << ".586\n.model flat, stdcall\noption casemap:none\noption nokeyword:<LENGTH>\n\n"
        "OutDigit PROTO STDCALL :DWORD\nOutLetter PROTO STDCALL :DWORD\n"
        "OutLogic PROTO STDCALL :DWORD\nOutText PROTO STDCALL :DWORD\nOutLine PROTO STDCALL\n"
        "InDigit PROTO STDCALL\nInLetter PROTO STDCALL\nInText PROTO STDCALL :DWORD\n"
        "EqualText PROTO STDCALL :DWORD, :DWORD\n"
        "ZDNDivideByZero PROTO STDCALL\nZDNRuntimeIndexError PROTO STDCALL\n";
    for ( int i = 0; i < s.it.size; i++ ) {
        const IT::Entry& fn = s.it.table[i];
        if ( !fn.lib || std::strcmp ( fn.id, "size" ) == 0 ) continue;
        s.data << fn.id << " PROTO STDCALL";
```

- Добавляет команды в текст ASM. Разрешает команды процессоров семейства 586 и совместимых x86. Выбирает плоскую 32-разрядную модель памяти и соглашение stdcall. Операнды `flat, stdcall`.
- Продолжает строковый литерал. В C++ соседние строковые литералы соединяются.
- Цикл начинает с `int i = 0`, проверяет `i < s.it.size` и выполняет после итерации `i++`.
- Объявляет `fn` типа `IT::Entry`.
- Проверяет условие `!fn.lib || std::strcmp ( fn.id, "size" ) == 0`. Переходит к следующей итерации цикла.
- Добавляет фрагмент MASM в буфер `s.data`.

[Строки 536–547 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L536-L547)

#### Блок 2. Перебираем исходные записи в порядке индексов

```cpp
    for ( int n = 0; n < fn.nparams; n++ ) s.data << (n ? ", :DWORD" : " :DWORD");
    s.data << '\n';
}
s.data << "\n.const\n";
for ( int i = 0; i < s.it.size; i++ ) {
    const IT::Entry& e = s.it.table[i];
    if ( e.idtype != IT::L || e.iddatatype != IT::TEXT ) continue;
    s.data << "zdn_text" << i << " BYTE ";
    for ( int j = 0; j < e.value.vstr.len; j++ ) s.data << (int)(unsigned char)e.value.vstr.str[j] << ',';
    s.data << "0\n";
}
s.data << "\n.data\n";
for ( int i = 0; i < s.it.size; i++ ) {
    const IT::Entry& e = s.it.table[i];
```

- Цикл начинает с `int n = 0`, проверяет `n < fn.nparams` и выполняет после итерации `n++`. Добавляет фрагмент MASM в буфер `s.data`.
- Добавляет фрагмент MASM в буфер `s.data`.
- Добавляет команды в текст ASM. Начинает секцию констант.
- Цикл начинает с `int i = 0`, проверяет `i < s.it.size` и выполняет после итерации `i++`.
- Проверяет условие `e.idtype != IT::L || e.iddatatype != IT::TEXT`. Переходит к следующей итерации цикла.
- Цикл начинает с `int j = 0`, проверяет `j < e.value.vstr.len` и выполняет после итерации `j++`. Добавляет фрагмент MASM в буфер `s.data`.
- Добавляет команды в текст ASM. Начинает секцию переменных.

[Строки 548–561 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L548-L561)

#### Блок 3. Вызываем подпрограмму с подготовленными данными

```cpp
        if ( (e.idtype != IT::V && e.idtype != IT::A) || std::strcmp ( e.scope, TI_SCOPE_ORIGIN ) != 0 ) continue;
        int width = Width ( e.iddatatype );
        int count = e.idtype == IT::A ? e.arrsize : 1;
        s.data << "zdn_v" << i << (width == 4 ? " SDWORD " : " BYTE ")
            << (width == 4 ? count : width * count) << " DUP (0)\n";
    }
    s.data << "\n.code\n"
        "zdn_copy_text LABEL NEAR\n    push edx\n"
        "zdn_copy_next:\n    mov cl, [eax]\n    mov [edx], cl\n    inc eax\n    inc edx\n"
        "    test cl, cl\n    jnz zdn_copy_next\n    pop eax\n    ret\n"
        "zdn_divide_zero LABEL NEAR\n    invoke ZDNDivideByZero\n    int 3\n"
        "zdn_bad_index LABEL NEAR\n    invoke ZDNRuntimeIndexError\n    int 3\n";
}
```

- Проверяет условие `(e.idtype != IT::V && e.idtype != IT::A) || std::strcmp ( e.scope, TI_SCOPE_ORIGIN ) != 0`. Переходит к следующей итерации цикла.
- Объявляет `width` типа `int`.
- **`count`** — число аргументов, подготовленных на стеке вызова.
- Добавляет фрагмент MASM в буфер `s.data`.
- Передаёт данные в поток ``.
- Добавляет команды в текст ASM. Начинает секцию исполняемого кода.
- Добавляет команды в текст ASM. Кладёт операнд на стек x86. Операнды `edx`.
- Добавляет команды в текст ASM. Копирует правый операнд в левый. Операнды `cl, [eax]`. Копирует правый операнд в левый. Операнды `[edx], cl`. Увеличивает значение на единицу. Операнды `eax`. Увеличивает значение на единицу. Операнды `edx`.
- Добавляет команды в текст ASM. Проверяет биты и выставляет флаги. При одинаковых операндах обнаруживает ноль. Операнды `cl, cl`. Переходит к метке, если флаг нуля сброшен. Операнды `zdn_copy_next`. Снимает верхнее значение стека и записывает его в указанный операнд. Операнды `eax`. Возвращает управление вызывающему. Числовой операнд дополнительно снимает байты аргументов со стека.
- Добавляет команды в текст ASM. Директива MASM. Раскладывает аргументы согласно PROTO и выполняет вызов. Операнды `ZDNDivideByZero`. Выдаёт ошибку времени выполнения при делении на ноль. Выполняет программное прерывание. int 3 оставлен после вызова аварийной функции. Операнды `3`.
- Добавляет команды в текст ASM. Директива MASM. Раскладывает аргументы согласно PROTO и выполняет вызов. Операнды `ZDNRuntimeIndexError`. Выдаёт ошибку времени выполнения при выходе индекса за границы. Выполняет программное прерывание. int 3 оставлен после вызова аварийной функции. Операнды `3`.

[Строки 562–574 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L562-L574)

### `Generate`

Собирает заголовок, данные и команды программы. Открывает выходной файл и пишет в него текст.

**Пример.** У проверенного примера с `a[i]` и `twice(4)` генерируется ASM с командами обращения к массиву и вызова функции.

#### Что принимает и что возвращает

- **`lt`** — ТЛ после ПОЛИЗ.
- **`it`** — ТИ с объявлениями.
- **`outPath`** — путь результата.
- **Результат.** `Success` при записи, `CannotWrite` при проблеме с файлом, `Unsupported` если встретилась неподдержанная конструкция.

**Где используется.** `wmain` решает, завершать ли трансляцию с ошибкой. Пользователь получает файл ASM.

#### Блок 1. Запись файла ASM

```cpp
Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath )
{
```

Вход в генератор получает обе таблицы только для чтения и имя выходного файла. Содержимое файла создаётся дальше из этих данных.

[Строки 576–577 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L576-L577)

#### Блок 2. Собираем и записываем ASM

```cpp
    State s{ lt, it };
    Preamble ( s );
    while ( s.pos < lt.size )
        if ( !Block ( s ) ) return Unsupported;
    std::ofstream out ( outPath );
    if ( !out ) return CannotWrite;
    out << s.data.str ( ) << s.program.str ( ) << "\nEND\n";
    out.close ( );
    return out ? Success : CannotWrite;
}
```

`State` хранит таблицы, позицию и части будущего файла. `Preamble` пишет общую часть, `Block` обрабатывает блоки. При неподдержанном блоке возвращается `Unsupported`. Только после обработки блоков генератор открывает `outPath` и записывает содержимое. Успех записи даёт `Success`.

[Строки 578–587 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L578-L587)

## Данные, типы и макросы файла

#### Блок 1. Подключения и рабочее состояние

```cpp
#include "Generator.h"
#include "PolishNotation.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace Generator
{
    struct Value
    {
        IT::IDDATATYPE type;
        int array;
    };
```

- Подключает `Generator.h`. Объявляет интерфейс генератора MASM и возможные результаты.
- Подключает `PolishNotation.h`. Описывает входные функции преобразования и специальные лексемы ПОЛИЗ.
- Подключает `fstream`. Предоставляет файловые потоки.
- Подключает `sstream`. Предоставляет текстовые потоки в памяти.
- Подключает `vector`. Предоставляет динамический массив записей.
- Объявляет тип, набор полей или псевдоним `struct Value`.
- **`type`** — тип значения, от которого зависит выбор команды ASM.
- Объявляет `array` типа `int`.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L1-L13)

#### Блок 2. Подключения и рабочее состояние

```cpp

struct State
{
    const LT::LexTable& lt;
    const IT::IdTable& it;
    std::ostringstream body;
    std::ostringstream program;
    std::ostringstream data;
    std::vector<int> slots;
    int pos = 0;
    int label = 0;
    int frame = 0;
    int returnLabel = 0;
```

- Объявляет тип, набор полей или псевдоним `struct State`.
- Объявляет `lt` типа `LT::LexTable`. `lt` — таблица лексем.
- Объявляет `it` типа `IT::IdTable`. `it` — таблица идентификаторов.
- Объявляет `body` типа `std::ostringstream`. `body` — тело литерала либо буфер ассемблерных команд тела.
- Объявляет `program` типа `std::ostringstream`. `program` — текст сгенерированных процедур.
- Объявляет `data` типа `std::ostringstream`. `data` — заголовок ASM, константы и данные.
- Объявляет `slots` типа `std::vector<int>`. `slots` — смещения переменных и параметров относительно ebp.
- Объявляет `pos` типа `int`. `pos` — текущая позиция.
- Объявляет `label` типа `int`.
- Объявляет `frame` типа `int`. `frame` — размер кадра стека в байтах.
- Объявляет `returnLabel` типа `int`. `returnLabel` — номер общей метки возврата. Вызывающий код получает `Label = 0`, чтобы использовать результат этой проверки или операции на следующем шаге.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L14-L26)

#### Блок 3. Готовим данные и выполняем следующий шаг

```cpp
    bool textResult = false;
};

```

Объявляет `textResult` типа `bool`. `textResult` — признак скрытого адреса результата типа text.

пустые строки для отделения частей кода.

[Строки 27–29 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L27-L29)

#### Блок 4. Граница выражения и последовательность инструкций

```cpp

static bool Statement ( State& s );

```

Объявляет `Statement`. Выбирает шаблон генерации для конкретной инструкции языка. Аргументы `State& s`.

[Строки 294–296 в исходнике](../../ZDN-2026/Project1/Generator.cpp#L294-L296)

## Имена и переменные

- **`body`** — тело литерала либо буфер ассемблерных команд тела.
- **`it`** — таблица идентификаторов.
- **`type`** — тип данных.
- **`pos`** — текущая позиция.
- **`iddatatype`** — тип значения.
- **`table`** — указатель на массив записей.
- **`done`** — метка завершения текущего действия.
- **`i`** — индекс прохода.
- **`count`** — число аргументов, подготовленных на стеке вызова.
- **`data`** — заголовок ASM, константы и данные.
- **`program`** — текст сгенерированных процедур.

- **`bytes`** — число байтов.
- **`again`** — метка повторного прохода.
- **`lt`** — таблица лексем.
- **`value`** — значение, с которым работает текущий участок.
- **`left`** — левый операнд.

- **`sub`** — уточняющий код лексемы.
- **`end`** — завершающая позиция или разделитель.
- **`frame`** — размер кадра стека в байтах.
- **`idtype`** — вид записи ТИ.
- **`slots`** — смещения переменных и параметров относительно ebp.
- **`textResult`** — признак скрытого адреса результата типа text.
- **`arrsize`** — размер массива в элементах.
- **`counter`** — ассемблерный адрес счётчика.
- **`divide`** — метка обычного деления.
- **`function`** — номер записи пользовательской функции или процедуры.
- **`instruction`** — код текущей инструкции.
- **`limit`** — ячейка конечной границы цикла.
- **`op`** — операция.
- **`returnLabel`** — номер общей метки возврата.

- **`lex`** — код текущей лексемы.

- **`otherwise`** — метка ветки other.
- **`result`** — результат функции или код завершения.
- **`right`** — правый операнд.
- **`key`** — ключ аргумента, литерал ветки или искомое значение.
- **`nparams`** — число параметров.
- **`offset`** — смещение от базового регистра.
- **`outPath`** — путь выходного файла MASM.
- **`scope`** — область видимости имени.
- **`shift`** — смещение относительно текущей позиции.
- **`vstr`** — поле строкового или символьного значения.
- **`idxTI`** — индекс записи в ТИ.

- **`len`** — длина цепочки.
- **`lexema`** — код лексемы.

- **`vint`** — числовое значение литерала.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Generator.h"
#include "PolishNotation.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace Generator
{
    struct Value
    {
        IT::IDDATATYPE type;
        int array;
    };

    struct State
    {
        const LT::LexTable& lt;
        const IT::IdTable& it;
        std::ostringstream body;
        std::ostringstream program;
        std::ostringstream data;
        std::vector<int> slots;
        int pos = 0;
        int label = 0;
        int frame = 0;
        int returnLabel = 0;
        bool textResult = false;
    };

    static char Lex ( const State& s, int shift = 0 )
    {
        int i = s.pos + shift;
        return i < s.lt.size ? s.lt.table[i].lexema[0] : '\0';
    }

    static bool Take ( State& s, char lexeme )
    {
        if ( Lex ( s ) != lexeme ) return false;
        s.pos++;
        return true;
    }

    static int Id ( const State& s )
    {
        return s.lt.table[s.pos].idxTI;
    }

    static int Label ( State& s )
    {
        return ++s.label;
    }

    static std::string Mark ( int number )
    {
        return "zdn_L" + std::to_string ( number );
    }

    static int Width ( IT::IDDATATYPE type )
    {
        switch ( type ) {
            case IT::LETTER: return 1;
            case IT::TEXT:   return TI_STR_MAXSIZE + 1;
            default:         return 4;
        }
    }

    static int Reserve ( State& s, int bytes )
    {
        s.frame += (bytes + 3) & ~3;
        return -s.frame;
    }

    static std::string Frame ( int offset )
    {
        return "[ebp" + std::string ( offset < 0 ? "" : "+" ) + std::to_string ( offset ) + "]";
    }

    static std::string Slot ( const State& s, int id )
    {
        if ( s.slots[id] != 0 ) return Frame ( s.slots[id] );
        return "[zdn_v" + std::to_string ( id ) + "]";
    }

    static int Number ( const IT::Entry& value )
    {
        return value.iddatatype == IT::LETTER ? (unsigned char)value.value.vstr.str[0] : value.value.vint;
    }

    static void Literal ( State& s, int id )
    {
        const IT::Entry& value = s.it.table[id];
        if ( value.iddatatype == IT::TEXT ) s.body << "    push OFFSET zdn_text" << id << '\n';
        else s.body << "    push " << Number ( value ) << '\n';
    }

    static void Load ( State& s, IT::IDDATATYPE type )
    {
        // EDX contains the address. EAX receives the value or the text address.
        switch ( type ) {
            case IT::LETTER: s.body << "    movzx eax, BYTE PTR [edx]\n"; break;
            case IT::TEXT:   s.body << "    mov eax, edx\n"; break;
            default:         s.body << "    mov eax, DWORD PTR [edx]\n"; break;
        }
    }

    static void Store ( State& s, IT::IDDATATYPE type )
    {
        // EDX contains the destination, EAX contains the value.
        switch ( type ) {
            case IT::LETTER: s.body << "    mov BYTE PTR [edx], al\n"; break;
            case IT::TEXT:   s.body << "    call zdn_copy_text\n"; break;
            default:         s.body << "    mov DWORD PTR [edx], eax\n"; break;
        }
    }

    static void Index ( State& s, int id )
    {
        // EAX is the index, EDX is the base address.
        const IT::Entry& array = s.it.table[id];
        s.body << "    cmp eax, 0\n    jl zdn_bad_index\n"
            << "    cmp eax, " << array.arrsize << "\n    jge zdn_bad_index\n"
            << "    lea edx, [edx+eax*" << Width ( array.iddatatype ) << "]\n";
    }

    static void Arguments ( State& s, int count )
    {
        // Expressions push arguments from left to right. stdcall expects the first on top.
        for ( int i = 0; i < count / 2; i++ ) {
            int left = i * 4;
            int right = (count - i - 1) * 4;
            s.body << "    mov eax, [esp+" << left << "]\n"
                << "    mov ecx, [esp+" << right << "]\n"
                << "    mov [esp+" << left << "], ecx\n"
                << "    mov [esp+" << right << "], eax\n";
        }
    }

    static void Call ( State& s, int id, int count )
    {
        const IT::Entry& fn = s.it.table[id];
        Arguments ( s, count );
        if ( fn.lib ) {
            s.body << "    call " << fn.id << '\n';
            switch ( fn.iddatatype ) {
                case IT::LETTER: s.body << "    movzx eax, al\n"; break;
                case IT::TEXT:
                    s.body << "    lea edx, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) )
                        << "\n    call zdn_copy_text\n";
                    break;
                default: break;
            }
            return;
        }
        if ( fn.iddatatype == IT::TEXT ) {
            s.body << "    lea eax, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) ) << "\n    push eax\n";
        }
        s.body << "    call zdn_fn" << id << '\n';
    }

    static bool Binary ( State& s, char op, int sub, Value left, Value& result )
    {
        s.body << "    pop ecx\n    pop eax\n";
        result = { left.type, -1 };
        switch ( op ) {
            case LEX_PLUS:  s.body << "    add eax, ecx\n"; break;
            case LEX_MINUS: s.body << "    sub eax, ecx\n"; break;
            case LEX_STAR:  s.body << "    imul eax, ecx\n"; break;
            case LEX_DIRSLASH:
            case LEX_REMAINDER: {
                    int divide = Label ( s );
                    int done = Label ( s );
                    s.body << "    test ecx, ecx\n    jz zdn_divide_zero\n"
                        << "    cmp eax, 80000000h\n    jne " << Mark ( divide )
                        << "\n    cmp ecx, -1\n    jne " << Mark ( divide ) << '\n';
                    if ( op == LEX_REMAINDER ) s.body << "    xor eax, eax\n";
                    s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( divide )
                        << ":\n    cdq\n    idiv ecx\n";
                    if ( op == LEX_REMAINDER ) s.body << "    mov eax, edx\n";
                    s.body << Mark ( done ) << ":\n";
                    break;
                }
            case LEX_LOGICOP:
                s.body << (sub == LT::OP_AND ? "    and eax, ecx\n" : "    or eax, ecx\n");
                break;
            case LEX_COMPARE: {
                    result = { IT::LOGIC, -1 };
                    if ( left.type == IT::TEXT ) {
                        s.body << "    invoke EqualText, eax, ecx\n";
                        if ( sub == LT::OP_NOTEQ ) s.body << "    xor eax, 1\n";
                        break;
                    }
                    s.body << "    cmp eax, ecx\n";
                    switch ( sub ) {
                        case LT::OP_EQUAL:  s.body << "    sete al\n"; break;
                        case LT::OP_NOTEQ:  s.body << "    setne al\n"; break;
                        case LT::OP_LESS:   s.body << "    setl al\n"; break;
                        case LT::OP_MORE:   s.body << "    setg al\n"; break;
                        case LT::OP_LESSEQ: s.body << "    setle al\n"; break;
                        case LT::OP_MOREEQ: s.body << "    setge al\n"; break;
                        default: return false;
                    }
                    s.body << "    movzx eax, al\n";
                    break;
                }
            default: return false;
        }
        s.body << "    push eax\n";
        return true;
    }

    static bool Expression ( State& s, IT::IDDATATYPE& type )
    {
        std::vector<Value> stack;
        for ( ; s.pos < s.lt.size; s.pos++ ) {
            char lex = Lex ( s );
            const LT::Entry& token = s.lt.table[s.pos];
            switch ( lex ) {
                case LEX_TAGCLOSE: case LEX_TO: case LEX_COMMA: case LEX_RBRACKET: case LEX_RIGHTHESIS:
                    if ( stack.size ( ) != 1 || stack.back ( ).array >= 0 ) return false;
                    type = stack.back ( ).type;
                    return true;
                case LEX_FILLER: break;
                case LEX_LITERAL:
                    Literal ( s, Id ( s ) );
                    stack.push_back ( { s.it.table[Id ( s )].iddatatype, -1 } );
                    break;
                case LEX_ID: {
                        int id = Id ( s );
                        const IT::Entry& entry = s.it.table[id];
                        switch ( entry.idtype ) {
                            case IT::F: {
                                    if ( Lex ( s, 1 ) != LEX_CALLMARK ) return false;
                                    int count = s.lt.table[++s.pos].sub;
                                    if ( count < 0 || count > ( int )stack.size ( ) || count != entry.nparams ) return false;
                                    if ( entry.lib && std::strcmp ( entry.id, "size" ) == 0 ) {
                                        if ( count != 1 || stack.back ( ).array < 0 ) return false;
                                        s.body << "    add esp, 4\n    mov eax, "
                                            << s.it.table[stack.back ( ).array].arrsize << '\n';
                                    }
                                    else Call ( s, id, count );
                                    stack.resize ( stack.size ( ) - count );
                                    stack.push_back ( { entry.iddatatype, -1 } );
                                    s.body << "    push eax\n";
                                    break;
                                }
                            case IT::A:
                                s.body << "    lea edx, " << Slot ( s, id ) << "\n    push edx\n";
                                stack.push_back ( { entry.iddatatype, id } );
                                break;
                            case IT::V:
                            case IT::P:
                                s.body << "    lea edx, " << Slot ( s, id ) << '\n';
                                Load ( s, entry.iddatatype );
                                s.body << "    push eax\n";
                                stack.push_back ( { entry.iddatatype, -1 } );
                                break;
                            default: return false;
                        }
                        break;
                    }
                case LEX_CALLMARK: {
                        if ( token.sub != 1 || stack.size ( ) < 2 ) return false;
                        stack.pop_back ( );
                        Value array = stack.back ( );
                        if ( array.array < 0 ) return false;
                        s.body << "    pop eax\n    pop edx\n";
                        Index ( s, array.array );
                        Load ( s, array.type );
                        s.body << "    push eax\n";
                        stack.back ( ).array = -1;
                        break;
                    }
                case LEX_NOT:
                    if ( stack.empty ( ) ) return false;
                    s.body << "    xor DWORD PTR [esp], 1\n";
                    break;
                default: {
                        if ( stack.size ( ) < 2 ) return false;
                        stack.pop_back ( );
                        Value left = stack.back ( );
                        if ( !Binary ( s, lex, token.sub, left, stack.back ( ) ) ) return false;
                        break;
                    }
            }
        }
        return false;
    }

    static bool Evaluate ( State& s, char end )
    {
        IT::IDDATATYPE type;
        return Expression ( s, type ) && Take ( s, end );
    }

    static bool Statement ( State& s );

    static bool Body ( State& s, char end )
    {
        while ( Lex ( s ) != end && !(Lex ( s ) == LEX_TAGOPEN &&
            (Lex ( s, 1 ) == LEX_OTHER || Lex ( s, 1 ) == LEX_WHEN)) )
            if ( !Statement ( s ) ) return false;
        return true;
    }

    static bool Statement ( State& s )
    {
        if ( !Take ( s, LEX_TAGOPEN ) ) return false;
        char instruction = Lex ( s );
        s.pos++;
        switch ( instruction ) {
            case LEX_VAR: {
                    if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
                    int id = Id ( s );
                    s.pos++;
                    const IT::Entry& v = s.it.table[id];
                    if ( Take ( s, LEX_LBRACKET ) ) {
                        if ( !Take ( s, LEX_LITERAL ) || !Take ( s, LEX_RBRACKET ) ) return false;
                        int bytes = Width ( v.iddatatype ) * v.arrsize;
                        int again = Label ( s );
                        s.body << "    lea edx, " << Slot ( s, id ) << "\n    mov ecx, " << bytes
                            << "\n" << Mark ( again ) << ":\n    mov BYTE PTR [edx], 0\n"
                            "    inc edx\n    dec ecx\n    jnz " << Mark ( again ) << '\n';
                        return Take ( s, LEX_TAGCLOSE );
                    }
                    if ( Take ( s, LEX_ASSIGN ) ) {
                        if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                        s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
                        Store ( s, v.iddatatype );
                        return true;
                    }
                    s.body << "    mov " << (Width ( v.iddatatype ) == 4 ? "DWORD" : "BYTE")
                        << " PTR " << Slot ( s, id ) << ", 0\n";
                    return Take ( s, LEX_TAGCLOSE );
                }
            case LEX_SET:
            case LEX_ASK: {
                    if ( Lex ( s ) != LEX_ID ) return false;
                    int id = Id ( s );
                    s.pos++;
                    IT::IDDATATYPE type = s.it.table[id].iddatatype;
                    if ( Take ( s, LEX_LBRACKET ) ) {
                        if ( !Evaluate ( s, LEX_RBRACKET ) ) return false;
                        s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
                        Index ( s, id );
                    }
                    else s.body << "    lea edx, " << Slot ( s, id ) << '\n';

                    if ( instruction == LEX_SET ) {
                        s.body << "    push edx\n";
                        if ( !Take ( s, LEX_ASSIGN ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                        s.body << "    pop eax\n    pop edx\n";
                        Store ( s, type );
                        return true;
                    }
                    switch ( type ) {
                        case IT::DIGIT:  s.body << "    push edx\n    invoke InDigit\n    pop edx\n    mov [edx], eax\n"; break;
                        case IT::LETTER: s.body << "    push edx\n    invoke InLetter\n    pop edx\n    mov [edx], al\n"; break;
                        case IT::TEXT:   s.body << "    invoke InText, edx\n"; break;
                        default: return false;
                    }
                    return Take ( s, LEX_TAGCLOSE );
                }
            case LEX_SHOW:
            case LEX_SHOWLINE: {
                    IT::IDDATATYPE type;
                    if ( !Expression ( s, type ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
                    s.body << "    pop eax\n";
                    switch ( type ) {
                        case IT::DIGIT:  s.body << "    invoke OutDigit, eax\n"; break;
                        case IT::LETTER: s.body << "    invoke OutLetter, eax\n"; break;
                        case IT::LOGIC:  s.body << "    invoke OutLogic, eax\n"; break;
                        case IT::TEXT:   s.body << "    invoke OutText, eax\n"; break;
                        default: return false;
                    }
                    if ( instruction == LEX_SHOWLINE ) s.body << "    invoke OutLine\n";
                    return true;
                }
            case LEX_RUN: {
                    if ( Lex ( s ) != LEX_ID ) return false;
                    int id = Id ( s );
                    s.pos++;
                    if ( !Take ( s, LEX_LEFTHESIS ) ) return false;
                    int count = 0;
                    if ( Lex ( s ) != LEX_RIGHTHESIS ) {
                        do {
                            IT::IDDATATYPE type;
                            if ( !Expression ( s, type ) ) return false;
                            count++;
                        } while ( Take ( s, LEX_COMMA ) );
                    }
                    if ( !Take ( s, LEX_RIGHTHESIS ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
                    Call ( s, id, count );
                    return true;
                }
            case LEX_GIVE:
                if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                s.body << "    pop eax\n";
                if ( s.textResult ) s.body << "    mov edx, [ebp+8]\n    call zdn_copy_text\n";
                s.body << "    jmp " << Mark ( s.returnLabel ) << '\n';
                return true;
            case LEX_SPIN: {
                    int again = Label ( s );
                    int done = Label ( s );
                    s.body << Mark ( again ) << ":\n";
                    if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                    s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( done ) << '\n';
                    if ( !Body ( s, LEX_END_SPIN ) || !Take ( s, LEX_END_SPIN ) ) return false;
                    s.body << "    jmp " << Mark ( again ) << '\n' << Mark ( done ) << ":\n";
                    return true;
                }
            case LEX_CHECK: {
                    int otherwise = Label ( s );
                    int done = Label ( s );
                    if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                    s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( otherwise ) << '\n';
                    if ( !Body ( s, LEX_END_CHECK ) ) return false;
                    s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( otherwise ) << ":\n";
                    if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
                        s.pos += 2;
                        if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHECK ) ) return false;
                    }
                    s.body << Mark ( done ) << ":\n";
                    return Take ( s, LEX_END_CHECK );
                }
            case LEX_LOOP: {
                    if ( Lex ( s ) != LEX_ID ) return false;
                    int id = Id ( s );
                    s.pos++;
                    if ( !Take ( s, LEX_FROM ) || !Evaluate ( s, LEX_TO ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                    std::string limit = Frame ( Reserve ( s, 4 ) );
                    std::string counter = Slot ( s, id );
                    int again = Label ( s );
                    int done = Label ( s );
                    s.body << "    pop ecx\n    pop eax\n    mov " << limit << ", ecx\n"
                        << "    mov " << counter << ", eax\n" << Mark ( again ) << ":\n"
                        << "    mov eax, " << counter << "\n    cmp eax, " << limit
                        << "\n    jg " << Mark ( done ) << '\n';
                    if ( !Body ( s, LEX_END_LOOP ) || !Take ( s, LEX_END_LOOP ) ) return false;
                    s.body << "    mov eax, " << counter << "\n    cmp eax, " << limit << "\n    je "
                        << Mark ( done ) << "\n    inc DWORD PTR " << counter << "\n    jmp "
                        << Mark ( again ) << '\n' << Mark ( done ) << ":\n";
                    return true;
                }
            case LEX_CHOOSE: {
                    if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
                    std::string value = Frame ( Reserve ( s, 4 ) );
                    s.body << "    pop eax\n    mov " << value << ", eax\n";
                    int done = Label ( s );
                    while ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_WHEN ) {
                        s.pos += 2;
                        if ( Lex ( s ) != LEX_LITERAL ) return false;
                        int key = Number ( s.it.table[Id ( s )] );
                        s.pos++;
                        int next = Label ( s );
                        s.body << "    cmp DWORD PTR " << value << ", " << key << "\n    jne " << Mark ( next ) << '\n';
                        if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
                        s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( next ) << ":\n";
                    }
                    if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
                        s.pos += 2;
                        if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
                    }
                    s.body << Mark ( done ) << ":\n";
                    return Take ( s, LEX_END_CHOOSE );
                }
            default: return false;
        }
    }

    static bool Block ( State& s )
    {
        if ( !Take ( s, LEX_TAGOPEN ) ) return false;
        char block = Lex ( s );
        s.pos++;
        if ( block != LEX_ORIGIN && block != LEX_UNIT && block != LEX_ACT ) return false;
        bool main = block == LEX_ORIGIN;
        s.body.str ( "" );
        s.body.clear ( );
        s.slots.assign ( s.it.size, 0 );
        s.frame = 0;
        s.returnLabel = Label ( s );
        s.textResult = false;
        int function = -1;
        int bytes = 0;

        if ( !main ) {
            if ( block == LEX_UNIT && !Take ( s, LEX_TYPE ) ) return false;
            if ( Lex ( s ) != LEX_ID ) return false;
            function = Id ( s );
            s.pos++;
            const IT::Entry& fn = s.it.table[function];
            s.textResult = block == LEX_UNIT && fn.iddatatype == IT::TEXT;
            bytes = s.textResult ? 4 : 0;
            for ( int i = 0; i < s.it.size; i++ ) {
                const IT::Entry& local = s.it.table[i];
                if ( (local.idtype == IT::V || local.idtype == IT::A) && std::strcmp ( local.scope, fn.id ) == 0 )
                    s.slots[i] = Reserve ( s, Width ( local.iddatatype ) * (local.idtype == IT::A ? local.arrsize : 1) );
            }
            if ( Take ( s, LEX_COLON ) ) {
                do {
                    if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
                    int param = Id ( s );
                    s.pos++;
                    if ( s.it.table[param].iddatatype == IT::TEXT ) {
                        s.slots[param] = Reserve ( s, Width ( IT::TEXT ) );
                        s.body << "    mov eax, " << Frame ( 8 + bytes ) << "\n    lea edx, "
                            << Slot ( s, param ) << "\n    call zdn_copy_text\n";
                    }
                    else s.slots[param] = 8 + bytes;
                    bytes += 4;
                } while ( Take ( s, LEX_COMMA ) );
            }
        }

        char end = main ? LEX_END_ORIGIN : block == LEX_UNIT ? LEX_END_UNIT : LEX_END_ACT;
        if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, end ) || !Take ( s, end ) ) return false;
        if ( main ) s.program << "\nmain PROC C\n";
        else s.program << "\nzdn_fn" << function << " LABEL NEAR\n";
        s.program << "    push ebp\n    mov ebp, esp\n";
        if ( s.frame > 0 ) {
            int init = Label ( s );
            s.program << "    mov ecx, " << s.frame / 4 << "\n" << Mark ( init )
                << ":\n    push 0\n    dec ecx\n    jnz " << Mark ( init ) << '\n';
        }
        s.program << s.body.str ( );
        if ( s.textResult )
            s.program << "    mov eax, [ebp+8]\n    mov BYTE PTR [eax], 0\n";
        else s.program << "    xor eax, eax\n";
        s.program << Mark ( s.returnLabel ) << ":\n    mov esp, ebp\n    pop ebp\n    ret";
        if ( bytes != 0 ) s.program << ' ' << bytes;
        s.program << '\n';
        if ( main ) s.program << "main ENDP\n";
        return true;
    }

    static void Preamble ( State& s )
    {
        s.data << ".586\n.model flat, stdcall\noption casemap:none\noption nokeyword:<LENGTH>\n\n"
            "OutDigit PROTO STDCALL :DWORD\nOutLetter PROTO STDCALL :DWORD\n"
            "OutLogic PROTO STDCALL :DWORD\nOutText PROTO STDCALL :DWORD\nOutLine PROTO STDCALL\n"
            "InDigit PROTO STDCALL\nInLetter PROTO STDCALL\nInText PROTO STDCALL :DWORD\n"
            "EqualText PROTO STDCALL :DWORD, :DWORD\n"
            "ZDNDivideByZero PROTO STDCALL\nZDNRuntimeIndexError PROTO STDCALL\n";
        for ( int i = 0; i < s.it.size; i++ ) {
            const IT::Entry& fn = s.it.table[i];
            if ( !fn.lib || std::strcmp ( fn.id, "size" ) == 0 ) continue;
            s.data << fn.id << " PROTO STDCALL";
            for ( int n = 0; n < fn.nparams; n++ ) s.data << (n ? ", :DWORD" : " :DWORD");
            s.data << '\n';
        }
        s.data << "\n.const\n";
        for ( int i = 0; i < s.it.size; i++ ) {
            const IT::Entry& e = s.it.table[i];
            if ( e.idtype != IT::L || e.iddatatype != IT::TEXT ) continue;
            s.data << "zdn_text" << i << " BYTE ";
            for ( int j = 0; j < e.value.vstr.len; j++ ) s.data << (int)(unsigned char)e.value.vstr.str[j] << ',';
            s.data << "0\n";
        }
        s.data << "\n.data\n";
        for ( int i = 0; i < s.it.size; i++ ) {
            const IT::Entry& e = s.it.table[i];
            if ( (e.idtype != IT::V && e.idtype != IT::A) || std::strcmp ( e.scope, TI_SCOPE_ORIGIN ) != 0 ) continue;
            int width = Width ( e.iddatatype );
            int count = e.idtype == IT::A ? e.arrsize : 1;
            s.data << "zdn_v" << i << (width == 4 ? " SDWORD " : " BYTE ")
                << (width == 4 ? count : width * count) << " DUP (0)\n";
        }
        s.data << "\n.code\n"
            "zdn_copy_text LABEL NEAR\n    push edx\n"
            "zdn_copy_next:\n    mov cl, [eax]\n    mov [edx], cl\n    inc eax\n    inc edx\n"
            "    test cl, cl\n    jnz zdn_copy_next\n    pop eax\n    ret\n"
            "zdn_divide_zero LABEL NEAR\n    invoke ZDNDivideByZero\n    int 3\n"
            "zdn_bad_index LABEL NEAR\n    invoke ZDNRuntimeIndexError\n    int 3\n";
    }

    Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath )
    {
        State s{ lt, it };
        Preamble ( s );
        while ( s.pos < lt.size )
            if ( !Block ( s ) ) return Unsupported;
        std::ofstream out ( outPath );
        if ( !out ) return CannotWrite;
        out << s.data.str ( ) << s.program.str ( ) << "\nEND\n";
        out.close ( );
        return out ? Success : CannotWrite;
    }
}
```

</details>

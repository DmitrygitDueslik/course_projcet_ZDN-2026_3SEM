# Mfst.cpp

Магазинный автомат сверяет порядок лексем с грамматикой. Лента — список кодов лексем. Стек — список символов, которые автомат ещё ждёт.

[Открыть исходный файл](../../ZDN-2026/Project1/Mfst.cpp)

## Функции файла

[`MfstState` — пустой снимок](#mfststate--пустой-снимок) · [`MfstState` — снимок разбора](#mfststate--снимок-разбора) · [`MfstDiagnosis` — пустая диагностика](#mfstdiagnosis--пустая-диагностика) · [`MfstDiagnosis` — заполненная диагностика](#mfstdiagnosis--заполненная-диагностика) · [`Mfst` — без ленты](#mfst--без-ленты) · [`Mfst` — с лентой и грамматикой](#mfst--с-лентой-и-грамматикой) · [`step`](#step) · [`push_chain`](#push_chain) · [`savestate`](#savestate) · [`reststate`](#reststate) · [`savediagnosis`](#savediagnosis) · [`start`](#start) · [`getCSt`](#getcst) · [`getCLenta`](#getclenta) · [`getDiagnosis`](#getdiagnosis)

### `MfstState` — пустой снимок

Готовит пустой снимок разбора.

**Пример.** Пока снимок пуст, возвращаться по нему некуда.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Позиция 0, пустой стек и номер альтернативы −1.

**Где используется.** reststate создаёт этот объект перед получением сохранённого снимка.

#### Блок 1. Завершаем работу функции

```cpp
MfstState::MfstState ( )
{
    lenta_position = 0;
    nrulechain = -1;
};
```

Записывает `0` в `lenta_position`.

После этой строки `nrulechain` получает `-1`. Дальше `nrulechain` читается как номер альтернативы, которую только что пробовали.

[Строки 39–43 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L39-L43)

### `MfstState` — снимок разбора

Копирует текущее состояние для возможного отката.

**Пример.** Снимок позиции 8 и альтернативы 1 позволяет начать следующий поиск на позиции 8 с альтернативы 2.

#### Что принимает и что возвращает

- **`pposition`** — позиция на ленте.
- **`pst`** — стек ожиданий.
- **`pnrulechain`** — номер выбранной альтернативы.
- **Результат.** Готовый снимок этих трёх значений.

**Где используется.** savestate складывает снимок в стек откатов, reststate забирает обратно.

#### Блок 1. Завершаем работу функции

```cpp
MfstState::MfstState ( short pposition, MFSTSTSTACK pst, short pnrulechain )
{
    lenta_position = pposition;
    st = pst;
    nrulechain = pnrulechain;
};
```

- Записывает `pposition` в `lenta_position`.
- Записывает `pst` в `st`.
- После этой строки `nrulechain` получает `pnrulechain`. Дальше `nrulechain` читается как номер альтернативы, которую только что пробовали.

[Строки 45–50 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L45-L50)

### `MfstDiagnosis` — пустая диагностика

Готовит ещё не заполненную запись диагноза.

**Пример.** Проверка позиции −1 позволяет понять, что сообщения для этой строки ещё нет.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Запись с позицией −1 и пустыми номерами правила и цепочки.

**Где используется.** Пустые записи используются до фиксации ошибок.

#### Блок 1. Сохранённое состояние и диагностика

```cpp
Mfst::MfstDiagnosis::MfstDiagnosis ( )
{
    lenta_position = -1;
    rc_step = SURPRISE;
    nrule = -1;
    nrule_chain = -1;
};
```

- Записывает `-1` в `lenta_position`.
- Записывает `SURPRISE` в `rc_step`.
- После этой строки `nrule` получает `-1`. Дальше `nrule` читается как номер правила для вершины стека.
- Записывает `-1` в `nrule_chain`.

[Строки 52–58 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L52-L58)

### `MfstDiagnosis` — заполненная диагностика

Сохраняет сведения об одной неудачной попытке.

**Пример.** Для NS_NORULECHAIN запись хранит позицию и правило, у которого закончились варианты.

#### Что принимает и что возвращает

- **`plenta_position`** — место на ленте.
- **`prc_step`** — причина.
- **`pnrule`** — правило.
- **`pnrule_chain`** — его вариант.
- **Результат.** Заполненная запись диагностики.

**Где используется.** savediagnosis сохраняет сведения, getDiagnosis готовит текст.

#### Блок 1. Сохранённое состояние и диагностика

```cpp
Mfst::MfstDiagnosis::MfstDiagnosis ( short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain )
{
    lenta_position = plenta_position;
    rc_step = prc_step;
    nrule = pnrule;
    nrule_chain = pnrule_chain;
};
```

- Записывает `plenta_position` в `lenta_position`.
- Записывает `prc_step` в `rc_step`.
- После этой строки `nrule` получает `pnrule`. Дальше `nrule` читается как номер правила для вершины стека.
- Записывает `pnrule_chain` в `nrule_chain`.

[Строки 60–66 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L60-L66)

### `Mfst` — без ленты

Создаёт пустой автомат без набора исходных лексем.

**Пример.** У пустого автомата нет ещё ни одной лексемы.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Нулевые позиции и пустую ленту, номера правила и варианта −1.

**Где используется.** Это начальное состояние для создания объекта без аргументов. wmain использует конструктор с таблицами.

#### Блок 1. Завершаем работу функции

```cpp
Mfst::Mfst ( ) { lenta = 0; lenta_size = lenta_position = 0; nrule = nrulechain = -1; };
```

Объявляет `Mfst`. Создаёт пустой автомат либо подготавливает рабочую ленту из ТЛ и начальный магазин.

[Строка 68 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L68)

### `Mfst` — с лентой и грамматикой

Готовит рабочий автомат для исходника.

**Пример.** На начале origin автомат ждёт стартовое правило S и смотрит первую лексему ленты.

#### Что принимает и что возвращает

- **`plex`** — таблицы лексера.
- **`pgrebach`** — готовая грамматика.
- **Результат.** Создаёт ленту из кодов ТЛ и ставит на стек стартовый символ с отметкой конца.

**Где используется.** wmain вызывает перед start.

#### Блок 1. Лента и начальный магазин

```cpp
Mfst::Mfst ( LEX::LEX plex, GRB::Greibach pgrebach )
{
    grebach = pgrebach;
    lex = plex;
    lenta = new short[lex.lextable.size + 1];
    lenta_size = 0;
    for ( int k = 0; k < lex.lextable.size; k++ )
        lenta[lenta_size++] = TS ( lex.lextable.table[k].lexema[0] );
```

- Записывает `pgrebach` в `grebach`.
- Записывает `plex` в `lex`.
- Выделяет ленту из кодов ТЛ и одно дополнительное место для маркера конца.
- Записывает `0` в `lenta_size`.
- Цикл начинает с `int k = 0`, проверяет `k < lex.lextable.size` и выполняет после итерации `k++`.
- Копирует первый байт лексемы как терминал ленты и увеличивает её длину.

[Строки 70–77 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L70-L77)

#### Блок 2. Готовим значения и адреса для следующих команд

```cpp
    if ( lenta_size == 0 || lenta[lenta_size - 1] != grebach.stbottomT )
        lenta[lenta_size++] = grebach.stbottomT;
    lenta_position = 0;
    nrule = -1;
    nrulechain = -1;
    st.push ( grebach.stbottomT );
    st.push ( grebach.startN );
};
```

- Проверяет, нужно ли дописать символ конца ленты.
- Добавляет концевой '$' из грамматики.
- Записывает `0` в `lenta_position`.
- После этой строки `nrule` получает `-1`. Дальше `nrule` читается как номер правила для вершины стека.
- После этой строки `nrulechain` получает `-1`. Дальше `nrulechain` читается как номер альтернативы, которую только что пробовали.
- Кладёт '$' на дно магазина.
- Кладёт S поверх '$': раскрытие начинается с целой программы.

[Строки 78–85 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L78-L85)

### `step`

Делает один шаг синтаксического разбора.

**Пример.** Стек ждёт O, лента показывает `>`. Один шаг заменяет O на терминал `>`, следующий сверяет его с лентой.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** Код шага. Например, NS_OK после применения правила, TS_OK после совпадения символа, LENTA_END в конце ленты.

**Где используется.** start вызывает снова и решает, когда закончить.

#### Блок 1. Один вызов step делает один шаг

```cpp
Mfst::RC_STEP Mfst::step ( )
{
    RC_STEP rc = SURPRISE;
    if ( lenta_position < lenta_size ) {
        if ( st.empty ( ) ) {
            MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" )
                rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN;
        }
        else if ( ISNS ( st.top ( ) ) ) {
            GRB::Rule rule;
            if ( (nrule = grebach.getRule ( st.top ( ), rule )) >= 0 ) {
                GRB::Rule::Chain chain;
```

`lenta_position` указывает на текущую лексему, `st.top()` — на символ, который ожидается. Если лента ещё есть, но стек опустел, автомат пробует вернуть сохранённое состояние. Иначе он выбирает между раскрытием правила и прямым сравнением терминала.

Когда сверху нетерминал, `getRule` находит его правило. В `getNextChain` подаётся текущий входной символ и номер `nrulechain + 1`, чтобы после отката не повторить тот же вариант. При успехе сохраняются позиция и стек, затем нетерминал заменяется найденной цепочкой.

[Строки 87–98 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L87-L98)

#### Блок 2. Пробуем вариант правила

```cpp
if ( (nrulechain = rule.getNextChain ( lenta[lenta_position], chain, nrulechain + 1 )) >= 0 ) {
    MFST_TRACE1
        savestate ( );
    st.pop ( );
    push_chain ( chain );
    rc = NS_OK;
    MFST_TRACE2
}
```

`getNextChain` берёт текущую лексему и начинает поиск после предыдущего варианта. Если цепочка подходит по первой лексеме, автомат сохраняет точку возврата, снимает ожидаемый нетерминал и кладёт его замену в стек. `NS_OK` означает, что правило применили.

[Строки 99–106 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L99-L106)

#### Блок 3. Пробуем другую сохранённую цепочку

```cpp
        else {
            MFST_TRACE4 ( "TNS_NORULECHAIN/NS_NORULE" )
                savediagnosis ( NS_NORULECHAIN );
            rc = reststate ( ) ? NS_NORULECHAIN : NS_NORULE;
        };
    }
    else rc = NS_ERROR;
}
```

Если у текущего правила не осталось вариантов, сохраняется диагноз и вызывается `reststate`. Например, для `<set a[0] = 1>` вариант `i=EO` после имени ждёт `=`, но получает `[`. После отката можно проверить `i[E]=EO`.

[Строки 107–114 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L107-L114)

#### Блок 4. Съедаем ровно один совпавший символ

```cpp
    else if ( st.top ( ) == lenta[lenta_position] ) {
        lenta_position++;
        st.pop ( );
        nrulechain = -1;
        rc = TS_OK;
        MFST_TRACE3
    }
    else { MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" ) rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN; };
}
else { rc = LENTA_END; MFST_TRACE4 ( "LENTA_END" ) };
```

Если верхушка стека равна текущей лексеме, автомат снимает символ, увеличивает позицию на ленте и возвращает `TS_OK`. При раскрытии нетерминала позиция не меняется. Например, первый шаг с `O → >` лишь кладёт знак на стек, а следующий потребляет `>` с ленты.

[Строки 115–124 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L115-L124)

#### Блок 5. Передаём вызывающему коду результат проверки

```cpp
    return rc;
};
```

step сообщает результат одного шага. start продолжает при ходе или откате и завершает разбор при конечном состоянии.

[Строки 125–126 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L125-L126)

### `push_chain`

Кладёт правую часть правила в стек ожиданий.

**Пример.** Если следующая цепочка `ab`, сначала кладётся `b`, потом `a`, поэтому первым читается `a`.

#### Что принимает и что возвращает

- **`chain`** — выбранная правая часть.
- **Результат.** `true` после записи. Стек изменяется.

**Где используется.** step вызывает после выбора правила.

#### Блок 1. Кладём символы справа налево

```cpp
bool Mfst::push_chain ( GRB::Rule::Chain chain )
{
    for ( int k = chain.size - 1; k >= 0; k-- ) st.push ( chain.nt[k] );
    return true;
};
```

Стек читается сверху. Для `i=EO` сначала кладём `O`, затем `E`, затем `=` и только потом `i`. Тогда `i` окажется на вершине и будет проверен первым. `true` означает, что цикл уже положил всю цепочку.

[Строки 128–132 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L128-L132)

### `savestate`

Запоминает точку возврата.

**Пример.** Если дальнейшая проверка отклонит цепочку, позиция и стек до выбора уже сохранены.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** `true` после помещения снимка в стек откатов.

**Где используется.** step вызывает перед тем, как заменить ожидаемый символ первой подходящей цепочкой.

#### Блок 1. Сохраняем место, с которого можно попробовать снова

```cpp
bool Mfst::savestate ( )
{
```

В снимок входят позиция на ленте, весь ожидающий стек и номер альтернативы. Без номера после отката автомат мог бы снова выбрать ту же цепочку.

[Строки 134–135 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L134-L135)

#### Блок 2. Запоминаем место, с которого можно попробовать снова

```cpp
    storestate.push ( MfstState ( lenta_position, st, nrulechain ) );
    MFST_TRACE6 ( "SAVESTATE:", storestate.size ( ) );
    return true;
};
```

Сохраняются позиция на ленте, весь ожидающий стек и номер выбранного варианта. Без номера после отката автомат мог бы снова выбрать ту же цепочку.

[Строки 136–139 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L136-L139)

### `reststate`

Возвращает автомат к последней сохранённой точке.

**Пример.** Восстановление позиции 8 возвращает чтение к той же лексеме, но поиск продолжится со следующего варианта правила.

#### Что принимает и что возвращает

- Параметров нет.
- **Результат.** `true`, если снимок нашёлся и восстановлен. Иначе `false`.

**Где используется.** step вызывает, когда выбранная цепочка перестаёт подходить.

#### Блок 1. Восстановление точки возврата

```cpp
bool Mfst::reststate ( )
{
    bool rc = false;
    MfstState state;
    if ( rc = (storestate.size ( ) > 0) ) {
```

- **`rc`** — код или признак результата операции автомата.
- **`state`** — сохранённая копия позиции, стека и номера цепочки.
- Проверяет наличие сохранённых снимков и записывает результат в rc.

[Строки 141–145 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L141-L145)

#### Блок 2. Возвращаем сохранённое состояние

```cpp
state = storestate.top ( );
lenta_position = state.lenta_position;
st = state.st;
nrulechain = state.nrulechain;
storestate.pop ( );
```

Восстанавливаем позицию, стек и номер варианта. Снимок снимается со стека откатов. Следующая попытка начнётся с `nrulechain + 1` и сможет попробовать другую цепочку.

[Строки 146–150 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L146-L150)

#### Блок 3. Передаём вызывающему коду результат проверки

```cpp
        MFST_TRACE5 ( "RESSTATE" )
            MFST_TRACE2
    };
    return rc;
};
```

Записывает событие работы автомата, когда задан поток трассировки.

rc показывает, был ли снимок для восстановления. По этому флагу step выбирает между продолжением перебора и состоянием, когда откат больше невозможен.

[Строки 151–155 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L151-L155)

### `savediagnosis`

Сохраняет место и причину сбоя, если запись годится для диагностики.

**Пример.** Возврат к более раннему месту не уничтожает информацию о дальней позиции, до которой автомат успел дойти.

#### Что принимает и что возвращает

- **`prc_step`** — код результата шага.
- **Результат.** `true`, если запись сохранена. Иначе `false`.

**Где используется.** step вызывает, когда подходящие цепочки закончились.

#### Блок 1. Храним диагностику ближе к месту сбоя

```cpp
bool Mfst::savediagnosis ( RC_STEP prc_step )
{
    bool rc = false;
    short k = 0;
    while ( k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position ) k++;
    if ( rc = (k < MFST_DIAGN_NUMBER) ) {
        diagnosis[k] = MfstDiagnosis ( lenta_position, prc_step, nrule, nrulechain );
        for ( short j = k + 1; j < MFST_DIAGN_NUMBER; j++ ) diagnosis[j].lenta_position = -1;
    };
    return rc;
};
```

Сравниваем позиции и оставляем впереди более далёкие попытки. Ранняя ошибка могла появиться лишь из-за неверной цепочки, которую автомат позже отбросил. `false` здесь говорит только о том, что запись не попала в отведённые места. Итог разбора определяет `start`.

[Строки 157–167 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L157-L167)

### `start`

Повторяет шаги разбора до успеха или ошибки.

**Пример.** На правильной ленте `step` продолжает применять правила и сверять символы до `LENTA_END`. Если все подходящие пути разбора закончились раньше, `start` вернёт `false`.

#### Что принимает и что возвращает

- Параметров нет. Использует ленту, стек и грамматику объекта.
- **Результат.** `true`, если лента разобрана. `false`, если продолжать не удалось.

**Где используется.** `wmain` запускает семантику при `true`. При ошибке запрашивает диагностику.

#### Блок 1. Повторяем шаги до конца разбора

```cpp
bool Mfst::start ( )
{
    bool rc = false;
    RC_STEP rc_step = SURPRISE;
    char buf[MFST_DIAGN_MAXSIZE];
    FST_TRACE_n = -1;
    rc_step = step ( );
    while ( rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK ) rc_step = step ( );

    int lines = (lex.lextable.size > 0) ? lex.lextable.table[lex.lextable.size - 1].sn : 0;

    switch ( rc_step ) {
```

`start` управляет циклом, а `step` делает одно действие. Коды вроде `NS_OK` и `TS_OK` позволяют двигаться дальше. Сообщение об успехе относится ко всей ленте и появляется только при `LENTA_END`.

[Строки 171–182 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L171-L182)

#### Блок 2. Сообщаем, дошла ли проверка до конца ленты

```cpp
case LENTA_END:      MFST_TRACE4 ( "------>LENTA_END" )
    std::cout << "-------------------------------------------------------------------------------------" << std::endl;
    std::cout << std::setw ( 4 ) << std::left << 0 << ": всего строк " << lines << ", синтаксический анализ выполнен без ошибок" << std::endl;
    rc = true;
    break;
case NS_NORULE:      MFST_TRACE4 ( "------>NS_NORULE" )
    std::cout << "-------------------------------------------------------------------------------------" << std::endl;
    std::cout << getDiagnosis ( 0, buf ) << std::endl;
    std::cout << getDiagnosis ( 1, buf ) << std::endl;
    std::cout << getDiagnosis ( 2, buf ) << std::endl;
    break;
case NS_NORULECHAIN: MFST_TRACE4 ( "------>NS_NORULECHAIN" ) break;
case NS_ERROR:       MFST_TRACE4 ( "------>NS_ERROR" ) break;
case SURPRISE:       MFST_TRACE4 ( "------>SURPRISE" ) break;
```

Когда `step` сообщает `LENTA_END`, `start` возвращает `true` главной программе. Другие итоговые коды означают, что разбор не смог продолжаться. Сохранённые позиции нужны для диагностик, которые печатаются после неудачи.

[Строки 183–196 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L183-L196)

#### Блок 3. Передаём вызывающему коду результат проверки

```cpp
        default: break;
    };
    return rc;
};
```

Для wmain это ответ на вопрос, прошёл ли синтаксис. При true запускается семантика, при false выводятся диагностические сообщения.

[Строки 197–200 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L197-L200)

### `getCSt`

Показывает, что осталось ждать в стеке.

**Пример.** Когда наверху O, его буква появляется в строке стека.

#### Что принимает и что возвращает

- **`buf`** — буфер для символов стека.
- **Результат.** Тот же буфер с читаемой строкой.

**Где используется.** Вывод трассы использует как снимок стека.

#### Блок 1. Текст магазина

```cpp
char* Mfst::getCSt ( char* buf )                       // содержимое стека, вершина - первая
{
    MFSTSTSTACK tmp = st;
    short k = 0;
    while ( !tmp.empty ( ) ) {
        buf[k++] = GRB::Rule::Chain::alphabet_to_char ( tmp.top ( ) );
        tmp.pop ( );
    }
    buf[k] = 0x00;
    return buf;
};
```

- Объявляет `tmp` типа `MFSTSTSTACK`.
- **`k`** — номер очередной записи в стеке, цепочке или списке диагностик.
- Повторяет действия при условии `!tmp.empty ( )`.
- Записывает `GRB::Rule::Chain::alphabet_to_char ( tmp.top ( ) )` в `buf[k++]`.
- Снимает верхний элемент стека. Операция `tmp.pop`.
- Записывает `0x00` в `buf[k]`.
- Возвращает тот же buf, в который уже записано представление стека. Это позволяет сразу передать его в выражение вывода трассы.

[Строки 204–214 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L204-L214)

### `getCLenta`

Показывает часть ленты для строки трассы.

**Пример.** Можно посмотреть несколько лексем от текущей позиции, не печатая всю таблицу.

#### Что принимает и что возвращает

- **`buf`** — куда писать.
- **`pos`** — откуда читать.
- **`n`** — сколько лексем показать.
- **Результат.** Тот же буфер с выбранным участком ленты.

**Где используется.** Макросы трассы показывают, что автомат читает в текущей точке.

#### Блок 1. Текст ленты

```cpp
char* Mfst::getCLenta ( char* buf, short pos, short n )
{
    short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
    for ( i = pos; i < k; i++ ) buf[i - pos] = GRB::Rule::Chain::alphabet_to_char ( lenta[i] );
    buf[(i - pos) > 0 ? i - pos : 0] = 0x00;
    return buf;
};
```

- Объявляет `i` типа `short`. Здесь же объявляются `k = (pos + n < lenta_size) ? pos + n : lenta_size`. `i` — индекс прохода.
- Цикл начинает с `i = pos`, проверяет `i < k` и выполняет после итерации `i++`. Записывает `GRB::Rule::Chain::alphabet_to_char ( lenta[i] )` в `buf[i - pos]`.
- Записывает `0x00` в `buf[(i - pos) > 0 ? i - pos : 0]`.
- Возвращает адрес уже заполненного буфера ленты для записи в поток трассы.

[Строки 216–222 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L216-L222)

### `getDiagnosis`

Готовит готовую строку сообщения о синтаксической ошибке.

**Пример.** Если запись пустая, в протокол для неё ничего не добавляется.

#### Что принимает и что возвращает

- **`n`** — номер сохранённой записи.
- **`buf`** — куда записать текст.
- **Результат.** Переданный буфер с сообщением и координатами либо пустой строкой.

**Где используется.** start и wmain используют его после неудачного разбора.

#### Блок 1. Сообщение об ошибке

```cpp
char* Mfst::getDiagnosis ( short n, char* buf )
{
    buf[0] = 0x00;
    int errid = 0;
    int lpos = -1;
```

- Записывает `0x00` в `buf[0]`.
- Объявляет `errid` типа `int`.
- Объявляет `lpos` типа `int`. `lpos` — позиция открывающей скобки в ТЛ.

[Строки 224–228 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L224-L228)

#### Блок 2. Передаём вызывающему коду результат проверки

```cpp
    if ( n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0 ) {
        errid = grebach.getRule ( diagnosis[n].nrule ).iderror;
        Error::ERROR err = Error::geterror ( errid );
        int idx = (lpos < lex.lextable.size) ? lpos : lex.lextable.size - 1;
        int line = (idx >= 0) ? lex.lextable.table[idx].sn : 0;
        int pos = (idx >= 0) ? lex.lextable.table[idx].pos : 0;
        snprintf ( buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, позиция %d, %s",
            err.id, line, pos, err.message );
    };
    return buf;
};
```

- Проверяет условие `n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0`.
- Записывает `grebach.getRule ( diagnosis[n].nrule ).iderror` в `errid`.
- Объявляет `err` типа `Error::ERROR`. `err` — структура ошибки.
- Объявляет `idx` типа `int`. `idx` — индекс найденной или новой записи.
- Объявляет `line` типа `int`. `line` — номер строки.
- Объявляет `pos` типа `int`. `pos` — текущая позиция.
- Форматирует строку с ограничением длины буфера.
- Возвращает адрес готового текста ошибки. start и wmain могут сразу вывести это сообщение.

[Строки 229–239 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L229-L239)

## Данные, типы и макросы файла

#### Блок 1. Трассировка автомата

```cpp
#include "Header.h"
#include "MFST.h"

int  FST_TRACE_n = -1;                                  // номер шага
char rbuf[205], sbuf[205], lbuf[1024];                  // буферы для печати
#define NS(n)   GRB::Rule::Chain::N(n)
#define TS(n)   GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)
#define MFST_OUT if (MFST::trace) *MFST::trace

// шаг с правилом: номер, правило, лента, стек
#define MFST_TRACE1 MFST_OUT << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
    << std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain)                   \
```

- Подключает `Header.h`. Общий заголовок рабочего транслятора. Большинство его `.cpp` подключают этот файл первой строкой.
- Подключает `MFST.h`. Предоставляет объявления этого заголовка.
- Объявляет `FST_TRACE_n` типа `int`. `FST_TRACE_n` — номер шага трассировки. О назначении в исходнике: номер шага
- Объявляет массив `rbuf[205]` с элементами типа `char`. О назначении в исходнике: буферы для печати
- Передаёт данные в поток ``.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L1-L13)

#### Блок 2. Трассировка автомата

```cpp
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

// состояние после шага (номер шага не меняется)
#define MFST_TRACE2 MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "      \
    << std::setw(20) << std::left << " "                                               \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

// новый шаг без правила (сдвиг ленты)
#define MFST_TRACE3 MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": "    \
```

Передаёт данные в поток ``.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L14-L26)

#### Блок 3. Подключаем объявления и правила для файла

```cpp
    << std::setw(20) << std::left << " "                                               \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

#define MFST_TRACE4(c)   MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE5(c)  MFST_OUT  << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE6(c, k) MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << k << std::endl;

namespace MFST
{
    std::ostream* trace = nullptr;
```

Передаёт данные в поток ``.

Объявляет `trace` типа `std::ostream`. `trace` — поток трассировки.

[Строки 27–38 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L27-L38)

#### Блок 4. Сохранение диагностик

```cpp

//  запуск автомата

```

`rc` показывает, записали ли диагностику в выделенное место. Если места для записи не нашлось, вызвавший код получает `false`.

[Строки 168–170 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L168-L170)

#### Блок 5. Готовим данные и выполняем следующий шаг

```cpp

// = вспомогательные функции для печати =

```

Ниже идут вспомогательные функции печати. Для трассировки они превращают состояние стека и ленты в текст.

[Строки 201–203 в исходнике](../../ZDN-2026/Project1/Mfst.cpp#L201-L203)

## Имена и переменные

- **`lenta_position`** — индекс ожидаемого входного терминала.
- **`rc`** — результат текущего шага.
- **`buf`** — временный буфер.
- **`left`** — левый операнд.

- **`st`** — рабочий стек.
- **`nrulechain`** — номер выбранной альтернативы правила.
- **`FST_TRACE_n`** — номер шага трассировки.
- **`lenta`** — входная лента магазинного автомата.
- **`lex`** — код текущей лексемы.

- **`grebach`** — грамматика Грейбах.
- **`lenta_size`** — длина ленты с концевым маркером.
- **`lextable`** — таблица лексем.
- **`nrule`** — номер рассматриваемого правила.

- **`pos`** — текущая позиция.
- **`rc_step`** — имя результата работы одного шага автомата.
- **`chain`** — одна правая часть правила.
- **`diagnosis`** — массив сохранённых диагностик.
- **`state`** — сохранённый снимок или состояние обработки.
- **`storestate`** — стек точек возврата.
- **`top`** — число элементов в стеке ПОЛИЗ или метод получения вершины.
- **`rule`** — правило с нетерминалом и альтернативами.
- **`table`** — указатель на массив записей.
- **`c`** — код текущего символа.
- **`i`** — индекс прохода.
- **`idx`** — индекс найденной или новой записи.
- **`lpos`** — позиция открывающей скобки в ТЛ.
- **`err`** — структура ошибки.
- **`line`** — номер строки.
- **`lines`** — число строк.
- **`sn`** — строка в исходнике.
- **`trace`** — поток трассировки.

- **`lexema`** — код лексемы.
- **`message`** — текст сообщения.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#include "Header.h"
#include "MFST.h"

int  FST_TRACE_n = -1;                                  // номер шага
char rbuf[205], sbuf[205], lbuf[1024];                  // буферы для печати
#define NS(n)   GRB::Rule::Chain::N(n)
#define TS(n)   GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)
#define MFST_OUT if (MFST::trace) *MFST::trace

// шаг с правилом: номер, правило, лента, стек
#define MFST_TRACE1 MFST_OUT << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
    << std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain)                   \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

// состояние после шага (номер шага не меняется)
#define MFST_TRACE2 MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "      \
    << std::setw(20) << std::left << " "                                               \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

// новый шаг без правила (сдвиг ленты)
#define MFST_TRACE3 MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": "    \
    << std::setw(20) << std::left << " "                                               \
    << std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
    << std::setw(20) << std::left << getCSt(sbuf)                                      \
    << std::endl;

#define MFST_TRACE4(c)   MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE5(c)  MFST_OUT  << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE6(c, k) MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << k << std::endl;

namespace MFST
{
    std::ostream* trace = nullptr;
    MfstState::MfstState ( )
    {
        lenta_position = 0;
        nrulechain = -1;
    };

    MfstState::MfstState ( short pposition, MFSTSTSTACK pst, short pnrulechain )
    {
        lenta_position = pposition;
        st = pst;
        nrulechain = pnrulechain;
    };

    Mfst::MfstDiagnosis::MfstDiagnosis ( )
    {
        lenta_position = -1;
        rc_step = SURPRISE;
        nrule = -1;
        nrule_chain = -1;
    };

    Mfst::MfstDiagnosis::MfstDiagnosis ( short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain )
    {
        lenta_position = plenta_position;
        rc_step = prc_step;
        nrule = pnrule;
        nrule_chain = pnrule_chain;
    };

    Mfst::Mfst ( ) { lenta = 0; lenta_size = lenta_position = 0; nrule = nrulechain = -1; };

    Mfst::Mfst ( LEX::LEX plex, GRB::Greibach pgrebach )
    {
        grebach = pgrebach;
        lex = plex;
        lenta = new short[lex.lextable.size + 1];
        lenta_size = 0;
        for ( int k = 0; k < lex.lextable.size; k++ )
            lenta[lenta_size++] = TS ( lex.lextable.table[k].lexema[0] );
        if ( lenta_size == 0 || lenta[lenta_size - 1] != grebach.stbottomT )
            lenta[lenta_size++] = grebach.stbottomT;
        lenta_position = 0;
        nrule = -1;
        nrulechain = -1;
        st.push ( grebach.stbottomT );
        st.push ( grebach.startN );
    };

    Mfst::RC_STEP Mfst::step ( )
    {
        RC_STEP rc = SURPRISE;
        if ( lenta_position < lenta_size ) {
            if ( st.empty ( ) ) {
                MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" )
                    rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN;
            }
            else if ( ISNS ( st.top ( ) ) ) {
                GRB::Rule rule;
                if ( (nrule = grebach.getRule ( st.top ( ), rule )) >= 0 ) {
                    GRB::Rule::Chain chain;
                    if ( (nrulechain = rule.getNextChain ( lenta[lenta_position], chain, nrulechain + 1 )) >= 0 ) {
                        MFST_TRACE1
                            savestate ( );
                        st.pop ( );
                        push_chain ( chain );
                        rc = NS_OK;
                        MFST_TRACE2
                    }
                    else {
                        MFST_TRACE4 ( "TNS_NORULECHAIN/NS_NORULE" )
                            savediagnosis ( NS_NORULECHAIN );
                        rc = reststate ( ) ? NS_NORULECHAIN : NS_NORULE;
                    };
                }
                else rc = NS_ERROR;
            }
            else if ( st.top ( ) == lenta[lenta_position] ) {
                lenta_position++;
                st.pop ( );
                nrulechain = -1;
                rc = TS_OK;
                MFST_TRACE3
            }
            else { MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" ) rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN; };
        }
        else { rc = LENTA_END; MFST_TRACE4 ( "LENTA_END" ) };
        return rc;
    };

    bool Mfst::push_chain ( GRB::Rule::Chain chain )
    {
        for ( int k = chain.size - 1; k >= 0; k-- ) st.push ( chain.nt[k] );
        return true;
    };

    bool Mfst::savestate ( )
    {
        storestate.push ( MfstState ( lenta_position, st, nrulechain ) );
        MFST_TRACE6 ( "SAVESTATE:", storestate.size ( ) );
        return true;
    };

    bool Mfst::reststate ( )
    {
        bool rc = false;
        MfstState state;
        if ( rc = (storestate.size ( ) > 0) ) {
            state = storestate.top ( );
            lenta_position = state.lenta_position;
            st = state.st;
            nrulechain = state.nrulechain;
            storestate.pop ( );
            MFST_TRACE5 ( "RESSTATE" )
                MFST_TRACE2
        };
        return rc;
    };

    bool Mfst::savediagnosis ( RC_STEP prc_step )
    {
        bool rc = false;
        short k = 0;
        while ( k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position ) k++;
        if ( rc = (k < MFST_DIAGN_NUMBER) ) {
            diagnosis[k] = MfstDiagnosis ( lenta_position, prc_step, nrule, nrulechain );
            for ( short j = k + 1; j < MFST_DIAGN_NUMBER; j++ ) diagnosis[j].lenta_position = -1;
        };
        return rc;
    };

    //  запуск автомата

    bool Mfst::start ( )
    {
        bool rc = false;
        RC_STEP rc_step = SURPRISE;
        char buf[MFST_DIAGN_MAXSIZE];
        FST_TRACE_n = -1;
        rc_step = step ( );
        while ( rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK ) rc_step = step ( );

        int lines = (lex.lextable.size > 0) ? lex.lextable.table[lex.lextable.size - 1].sn : 0;

        switch ( rc_step ) {
            case LENTA_END:      MFST_TRACE4 ( "------>LENTA_END" )
                std::cout << "-------------------------------------------------------------------------------------" << std::endl;
                std::cout << std::setw ( 4 ) << std::left << 0 << ": всего строк " << lines << ", синтаксический анализ выполнен без ошибок" << std::endl;
                rc = true;
                break;
            case NS_NORULE:      MFST_TRACE4 ( "------>NS_NORULE" )
                std::cout << "-------------------------------------------------------------------------------------" << std::endl;
                std::cout << getDiagnosis ( 0, buf ) << std::endl;
                std::cout << getDiagnosis ( 1, buf ) << std::endl;
                std::cout << getDiagnosis ( 2, buf ) << std::endl;
                break;
            case NS_NORULECHAIN: MFST_TRACE4 ( "------>NS_NORULECHAIN" ) break;
            case NS_ERROR:       MFST_TRACE4 ( "------>NS_ERROR" ) break;
            case SURPRISE:       MFST_TRACE4 ( "------>SURPRISE" ) break;
            default: break;
        };
        return rc;
    };

    // = вспомогательные функции для печати =

    char* Mfst::getCSt ( char* buf )                       // содержимое стека, вершина - первая
    {
        MFSTSTSTACK tmp = st;
        short k = 0;
        while ( !tmp.empty ( ) ) {
            buf[k++] = GRB::Rule::Chain::alphabet_to_char ( tmp.top ( ) );
            tmp.pop ( );
        }
        buf[k] = 0x00;
        return buf;
    };

    char* Mfst::getCLenta ( char* buf, short pos, short n )
    {
        short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
        for ( i = pos; i < k; i++ ) buf[i - pos] = GRB::Rule::Chain::alphabet_to_char ( lenta[i] );
        buf[(i - pos) > 0 ? i - pos : 0] = 0x00;
        return buf;
    };

    char* Mfst::getDiagnosis ( short n, char* buf )
    {
        buf[0] = 0x00;
        int errid = 0;
        int lpos = -1;
        if ( n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0 ) {
            errid = grebach.getRule ( diagnosis[n].nrule ).iderror;
            Error::ERROR err = Error::geterror ( errid );
            int idx = (lpos < lex.lextable.size) ? lpos : lex.lextable.size - 1;
            int line = (idx >= 0) ? lex.lextable.table[idx].sn : 0;
            int pos = (idx >= 0) ? lex.lextable.table[idx].pos : 0;
            snprintf ( buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, позиция %d, %s",
                err.id, line, pos, err.message );
        };
        return buf;
    };
};
```

</details>

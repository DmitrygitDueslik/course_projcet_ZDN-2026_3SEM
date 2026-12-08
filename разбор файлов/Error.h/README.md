# Error.h

Объявляет сообщение об ошибке и способы его создать.

[Открыть исходный файл](../../ZDN-2026/Project1/Error.h)

## Что объявляет этот файл

### ERROR и ERROR_THROW_IN

- **Что делает.** Сообщение объединяет код, текст и сведения о месте ошибки. Макрос подготавливает объект для `throw`.
- **Главные поля или параметры.** id — код. line и col — место в исходнике для сообщения с координатами.
- **Что получается.** Функции `geterror` и `geterrorin` возвращают готовый объект `ERROR`.
- **Где используют.** Лексер или семантика выбрасывает его, `wmain` передаёт объект в протокол.

## Функции файла

[`geterror`](#geterror) · [`geterrorin`](#geterrorin)

### `geterror`

Ищет текст сообщения по номеру.

**Пример.** Номер 102 используется для неизвестного параметра.

#### Что принимает и что возвращает

- **`id`** — номер ошибки.
- **Результат.** `ERROR` с номером и сообщением. Координаты можно добавить отдельно.

**Где используется.** Используется для ошибок общих настроек и подготовки.

#### Объявление

```cpp
ERROR geterror ( int id );
```

[Полный разбор реализации](../Error.cpp/README.md#geterror) · [Строка 36 в исходнике](../../ZDN-2026/Project1/Error.h#L36)

### `geterrorin`

Получает сообщение и дописывает место ошибки.

**Пример.** При неизвестном `x` ошибка 304 показывает, где встретилось имя.

#### Что принимает и что возвращает

- **`id`** — номер. line и col — строка и позиция.
- **Результат.** `ERROR` с координатами.

**Где используется.** Лексер и семантика передают его в обработчик через `ERROR_THROW_IN`.

#### Объявление

```cpp
ERROR geterrorin ( int id, int line = -1, int col = -1 );
```

[Полный разбор реализации](../Error.cpp/README.md#geterrorin) · [Строка 37 в исходнике](../../ZDN-2026/Project1/Error.h#L37)

## Данные, типы и макросы файла

#### Блок 1. Сообщаем, почему обработку нужно остановить

```cpp
#pragma once

#define ERROR_THROW(id) Error::geterror(id)
#define ERROR_THROW_IN(id, l, c) Error::geterrorin(id, l, c)
#define ERROR_ENTRY(id, m) {id, m, {-1, -1}}
#define ERROR_MAXSIZE_MESSAGE 200
#define ERROR_ENTRY_NODEF(id) ERROR_ENTRY(-id, "Неопределенная ошибка")

#define ERROR_ENTRY_NODEF10(id) \
    ERROR_ENTRY_NODEF(id+0), ERROR_ENTRY_NODEF(id+1), ERROR_ENTRY_NODEF(id+2), \
    ERROR_ENTRY_NODEF(id+3), ERROR_ENTRY_NODEF(id+4), ERROR_ENTRY_NODEF(id+5), \
    ERROR_ENTRY_NODEF(id+6), ERROR_ENTRY_NODEF(id+7), ERROR_ENTRY_NODEF(id+8), \
    ERROR_ENTRY_NODEF(id+9)
```

- Ограничивает включение заголовка одним разом в пределах одного компилируемого файла.
- Резервирует код 0 для неопределённой ошибки.
- Резервирует код 3 для неопределённой ошибки.
- Резервирует код 6 для неопределённой ошибки.
- Резервирует код 9 для неопределённой ошибки.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Error.h#L1-L13)

#### Блок 2. Подключаем объявления и правила для файла

```cpp

#define ERROR_ENTRY_NODEF100(id) \
    ERROR_ENTRY_NODEF10(id+0), ERROR_ENTRY_NODEF10(id+10), ERROR_ENTRY_NODEF10(id+20), \
    ERROR_ENTRY_NODEF10(id+30), ERROR_ENTRY_NODEF10(id+40), ERROR_ENTRY_NODEF10(id+50), \
    ERROR_ENTRY_NODEF10(id+60), ERROR_ENTRY_NODEF10(id+70), ERROR_ENTRY_NODEF10(id+80), \
    ERROR_ENTRY_NODEF10(id+90)

#define ERROR_MAX_ENTRY 1000

namespace Error
{
    struct ERROR
    {
```

Резервирует код 10 для неопределённой ошибки.

Объявляет тип, набор полей или псевдоним `struct ERROR`.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Error.h#L14-L26)

#### Блок 3. Задаём поля для следующих этапов

```cpp
    int id;
    char message[ERROR_MAXSIZE_MESSAGE];
    struct in
    {
        short line;
        short col;
    } inext;
};

```

- Объявляет `id` типа `int`.
- Объявляет массив `message[ERROR_MAXSIZE_MESSAGE]` с элементами типа `char`. `message` — текст сообщения.
- Объявляет тип, набор полей или псевдоним `struct in`.
- Объявляет `line` типа `short`. `line` — номер строки.
- Объявляет `col` типа `short`. `col` — номер столбца.
- пустые строки для отделения частей кода.

[Строки 27–35 в исходнике](../../ZDN-2026/Project1/Error.h#L27-L35)

## Имена и переменные

- **`col`** — номер столбца.
- **`line`** — номер строки.
- **`c`** — код текущего символа.
- **`in`** — прочитанный вход.
- **`inext`** — дополнительные координаты ошибки в исходнике.
- **`message`** — текст сообщения.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#pragma once

#define ERROR_THROW(id) Error::geterror(id)
#define ERROR_THROW_IN(id, l, c) Error::geterrorin(id, l, c)
#define ERROR_ENTRY(id, m) {id, m, {-1, -1}}
#define ERROR_MAXSIZE_MESSAGE 200
#define ERROR_ENTRY_NODEF(id) ERROR_ENTRY(-id, "Неопределенная ошибка")

#define ERROR_ENTRY_NODEF10(id) \
    ERROR_ENTRY_NODEF(id+0), ERROR_ENTRY_NODEF(id+1), ERROR_ENTRY_NODEF(id+2), \
    ERROR_ENTRY_NODEF(id+3), ERROR_ENTRY_NODEF(id+4), ERROR_ENTRY_NODEF(id+5), \
    ERROR_ENTRY_NODEF(id+6), ERROR_ENTRY_NODEF(id+7), ERROR_ENTRY_NODEF(id+8), \
    ERROR_ENTRY_NODEF(id+9)

#define ERROR_ENTRY_NODEF100(id) \
    ERROR_ENTRY_NODEF10(id+0), ERROR_ENTRY_NODEF10(id+10), ERROR_ENTRY_NODEF10(id+20), \
    ERROR_ENTRY_NODEF10(id+30), ERROR_ENTRY_NODEF10(id+40), ERROR_ENTRY_NODEF10(id+50), \
    ERROR_ENTRY_NODEF10(id+60), ERROR_ENTRY_NODEF10(id+70), ERROR_ENTRY_NODEF10(id+80), \
    ERROR_ENTRY_NODEF10(id+90)

#define ERROR_MAX_ENTRY 1000

namespace Error
{
    struct ERROR
    {
        int id;
        char message[ERROR_MAXSIZE_MESSAGE];
        struct in
        {
            short line;
            short col;
        } inext;
    };

    ERROR geterror ( int id );
    ERROR geterrorin ( int id, int line = -1, int col = -1 );
}
```

</details>

# Generator.h

Даёт главной программе интерфейс записи MASM.

[Открыть исходный файл](../../ZDN-2026/Project1/Generator.h)

## Что объявляет этот файл

### Generate и Result

- **Что делает.** Объявляют функцию и возможные результаты её работы.
- **Главные поля или параметры.** lt и it — готовые таблицы. outPath — путь выходного файла.
- **Что получается.** При успехе `Success`. При проблеме записи `CannotWrite`. При неподдержанном коде `Unsupported`.
- **Где используют.** `wmain` проверяет результат и выводит нужное сообщение.

## Функции файла

[`Generate`](#generate)

### `Generate`

Собирает заголовок, данные и команды программы. Открывает выходной файл и пишет в него текст.

**Пример.** У проверенного примера с `a[i]` и `twice(4)` генерируется ASM с командами обращения к массиву и вызова функции.

#### Что принимает и что возвращает

- **`lt`** — ТЛ после ПОЛИЗ.
- **`it`** — ТИ с объявлениями.
- **`outPath`** — путь результата.
- **Результат.** `Success` при записи, `CannotWrite` при проблеме с файлом, `Unsupported` если встретилась неподдержанная конструкция.

**Где используется.** `wmain` решает, завершать ли трансляцию с ошибкой. Пользователь получает файл ASM.

#### Объявление

```cpp
Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath );
```

[Полный разбор реализации](../Generator.cpp/README.md#generate) · [Строка 9 в исходнике](../../ZDN-2026/Project1/Generator.h#L9)

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#pragma once
#include "LT.h"
#include "IT.h"

namespace Generator
{
    enum Result { Success, Unsupported, CannotWrite };

```

- Ограничивает включение заголовка одним разом в пределах одного компилируемого файла.
- Подключает `LT.h`. Определяет коды лексем и форму одной строки ТЛ.
- Подключает `IT.h`. Объявляет запись ТИ, виды идентификаторов и представление их значений.
- Объявляет тип, набор полей или псевдоним `enum Result { Success, Unsupported, CannotWrite }`.

[Строки 1–8 в исходнике](../../ZDN-2026/Project1/Generator.h#L1-L8)

## Имена и переменные

- **`it`** — таблица идентификаторов.
- **`lt`** — таблица лексем.
- **`outPath`** — путь выходного файла MASM.

<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#pragma once
#include "LT.h"
#include "IT.h"

namespace Generator
{
    enum Result { Success, Unsupported, CannotWrite };

    Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath );
}
```

</details>

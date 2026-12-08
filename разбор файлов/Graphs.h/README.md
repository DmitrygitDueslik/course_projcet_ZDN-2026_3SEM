# Graphs.h

Собирает готовые переходы для распознавания слов, знаков и литералов.

[Открыть исходный файл](../../ZDN-2026/Project1/Graphs.h)

## Что объявляет этот файл

### Готовые графы и списки переходов

- **Что делает.** Задают правила перехода между узлами автомата.
- **Главные поля или параметры.** На переход влияют текущий узел и байт. У макросов наподобие `CHRCHARS(n)` параметр `n` задаёт номер следующего узла.
- **Что получается.** После подстановки макросы дают наборы `FST::RELATION` для построения автомата.
- **Где используют.** `Lexer.cpp` создаёт автоматы и проверяет найденный в тексте кусок.
- **Пример.** У `letter` разрешён переход после одного символа к закрывающей кавычке. `text` может принимать несколько символов подряд.

## Данные, типы и макросы файла

#### Блок 1. Подключаем объявления и правила для файла

```cpp
#pragma once

#include "FST.h"

// Допустимые байты Windows-1251 внутри символьного литерала.
#define CHRCHARS(n) \
    FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('\"', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), \
    FST::RELATION('&', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
    FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
    FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
    FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
    FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
    FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
```

- Ограничивает включение заголовка одним разом в пределах одного компилируемого файла.
- Подключает `FST.h`. Объявляет переход `RELATION`, узел `NODE` и целый автомат `FST`.
- Переходы по входным байтам `' '` → `n`, `'!'` → `n`, `'\"'` → `n`, `'#'` → `n`, `'$'` → `n`, `'%'` → `n`.
- Переходы по входным байтам `'&'` → `n`, `'('` → `n`, `')'` → `n`, `'*'` → `n`, `'+'` → `n`, `','` → `n`.
- Переходы по входным байтам `'-'` → `n`, `'.'` → `n`, `'/'` → `n`, `'0'` → `n`, `'1'` → `n`, `'2'` → `n`.
- Переходы по входным байтам `'3'` → `n`, `'4'` → `n`, `'5'` → `n`, `'6'` → `n`, `'7'` → `n`, `'8'` → `n`.
- Переходы по входным байтам `'9'` → `n`, `':'` → `n`, `'.'` → `n`, `'<'` → `n`, `'='` → `n`, `'>'` → `n`.
- Переходы по входным байтам `'?'` → `n`, `'@'` → `n`, `'A'` → `n`, `'B'` → `n`, `'C'` → `n`, `'D'` → `n`.
- Переходы по входным байтам `'E'` → `n`, `'F'` → `n`, `'G'` → `n`, `'H'` → `n`, `'I'` → `n`, `'J'` → `n`.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Graphs.h#L1-L13)

#### Блок 2. CHRCHARS(n)

```cpp
FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
```

- Переходы по входным байтам `'K'` → `n`, `'L'` → `n`, `'M'` → `n`, `'N'` → `n`, `'O'` → `n`, `'P'` → `n`.
- Переходы по входным байтам `'Q'` → `n`, `'R'` → `n`, `'S'` → `n`, `'T'` → `n`, `'U'` → `n`, `'V'` → `n`.
- Переходы по входным байтам `'W'` → `n`, `'X'` → `n`, `'Y'` → `n`, `'Z'` → `n`, `'['` → `n`, `'\\'` → `n`.
- Переходы по входным байтам `']'` → `n`, `'^'` → `n`, `'_'` → `n`, `'`'` → `n`, `'a'` → `n`, `'b'` → `n`.
- Переходы по входным байтам `'c'` → `n`, `'d'` → `n`, `'e'` → `n`, `'f'` → `n`, `'g'` → `n`, `'h'` → `n`.
- Переходы по входным байтам `'i'` → `n`, `'j'` → `n`, `'k'` → `n`, `'l'` → `n`, `'m'` → `n`, `'n'` → `n`.
- Переходы по входным байтам `'o'` → `n`, `'p'` → `n`, `'q'` → `n`, `'r'` → `n`, `'s'` → `n`, `'t'` → `n`.
- Переходы по входным байтам `'u'` → `n`, `'v'` → `n`, `'w'` → `n`, `'x'` → `n`, `'y'` → `n`, `'z'` → `n`.
- Переходы по входным байтам `'{'` → `n`, `'}'` → `n`, `'~'` → `n`, `'\x80'` → `n`, `'\x81'` → `n`, `'\x82'` → `n`.
- Переходы по входным байтам `'\x83'` → `n`, `'\x84'` → `n`, `'\x85'` → `n`, `'\x86'` → `n`, `'\x87'` → `n`, `'\x88'` → `n`.
- Переходы по входным байтам `'\x89'` → `n`, `'\x8A'` → `n`, `'\x8B'` → `n`, `'\x8C'` → `n`, `'\x8D'` → `n`, `'\x8E'` → `n`.
- Переходы по входным байтам `'\x8F'` → `n`, `'\x90'` → `n`, `'\x91'` → `n`, `'\x92'` → `n`, `'\x93'` → `n`, `'\x94'` → `n`.
- Переходы по входным байтам `'\x95'` → `n`, `'\x96'` → `n`, `'\x97'` → `n`, `'\x99'` → `n`, `'\x9A'` → `n`, `'\x9B'` → `n`.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Graphs.h#L14-L26)

#### Блок 3. CHRCHARS(n)

```cpp
FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
```

- Переходы по входным байтам `'\x9C'` → `n`, `'\x9D'` → `n`, `'\x9E'` → `n`, `'\x9F'` → `n`, `'\xA0'` → `n`, `'\xA1'` → `n`.
- Переходы по входным байтам `'\xA2'` → `n`, `'\xA3'` → `n`, `'\xA4'` → `n`, `'\xA5'` → `n`, `'\xA6'` → `n`, `'\xA7'` → `n`.
- Переходы по входным байтам `'\xA8'` → `n`, `'\xA9'` → `n`, `'\xAA'` → `n`, `'\xAB'` → `n`, `'\xAC'` → `n`, `'\xAD'` → `n`.
- Переходы по входным байтам `'\xAE'` → `n`, `'\xAF'` → `n`, `'\xB0'` → `n`, `'\xB1'` → `n`, `'\xB2'` → `n`, `'\xB3'` → `n`.
- Переходы по входным байтам `'\xB4'` → `n`, `'\xB5'` → `n`, `'\xB6'` → `n`, `'\xB7'` → `n`, `'\xB8'` → `n`, `'\xB9'` → `n`.
- Переходы по входным байтам `'\xBA'` → `n`, `'\xBB'` → `n`, `'\xBC'` → `n`, `'\xBD'` → `n`, `'\xBE'` → `n`, `'\xBF'` → `n`.
- Переходы по входным байтам `'\xC0'` → `n`, `'\xC1'` → `n`, `'\xC2'` → `n`, `'\xC3'` → `n`, `'\xC4'` → `n`, `'\xC5'` → `n`.
- Переходы по входным байтам `'\xC6'` → `n`, `'\xC7'` → `n`, `'\xC8'` → `n`, `'\xC9'` → `n`, `'\xCA'` → `n`, `'\xCB'` → `n`.
- Переходы по входным байтам `'\xCC'` → `n`, `'\xCD'` → `n`, `'\xCE'` → `n`, `'\xCF'` → `n`, `'\xD0'` → `n`, `'\xD1'` → `n`.
- Переходы по входным байтам `'\xD2'` → `n`, `'\xD3'` → `n`, `'\xD4'` → `n`, `'\xD5'` → `n`, `'\xD6'` → `n`, `'\xD7'` → `n`.
- Переходы по входным байтам `'\xD8'` → `n`, `'\xD9'` → `n`, `'\xDA'` → `n`, `'\xDB'` → `n`, `'\xDC'` → `n`, `'\xDD'` → `n`.
- Переходы по входным байтам `'\xDE'` → `n`, `'\xDF'` → `n`, `'\xE0'` → `n`, `'\xE1'` → `n`, `'\xE2'` → `n`, `'\xE3'` → `n`.
- Переходы по входным байтам `'\xE4'` → `n`, `'\xE5'` → `n`, `'\xE6'` → `n`, `'\xE7'` → `n`, `'\xE8'` → `n`, `'\xE9'` → `n`.

[Строки 27–39 в исходнике](../../ZDN-2026/Project1/Graphs.h#L27-L39)

#### Блок 4. Подключаем объявления и правила для файла

```cpp
    FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
    FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
    FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
    FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)

// Допустимые байты Windows-1251 внутри строкового литерала.
#define STRCHARS(n) \
    FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), FST::RELATION('&', n), \
    FST::RELATION('\'', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
    FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
    FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
    FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
    FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
```

- Переходы по входным байтам `'\xEA'` → `n`, `'\xEB'` → `n`, `'\xEC'` → `n`, `'\xED'` → `n`, `'\xEE'` → `n`, `'\xEF'` → `n`.
- Переходы по входным байтам `'\xF0'` → `n`, `'\xF1'` → `n`, `'\xF2'` → `n`, `'\xF3'` → `n`, `'\xF4'` → `n`, `'\xF5'` → `n`.
- Переходы по входным байтам `'\xF6'` → `n`, `'\xF7'` → `n`, `'\xF8'` → `n`, `'\xF9'` → `n`, `'\xFA'` → `n`, `'\xFB'` → `n`.
- Переходы по входным байтам `'\xFC'` → `n`, `'\xFD'` → `n`, `'\xFE'` → `n`, `'\xFF'` → `n`.
- пустые строки для отделения частей кода.
- Переходы по входным байтам `' '` → `n`, `'!'` → `n`, `'#'` → `n`, `'$'` → `n`, `'%'` → `n`, `'&'` → `n`.
- Переходы по входным байтам `'\''` → `n`, `'('` → `n`, `')'` → `n`, `'*'` → `n`, `'+'` → `n`, `','` → `n`.
- Переходы по входным байтам `'-'` → `n`, `'.'` → `n`, `'/'` → `n`, `'0'` → `n`, `'1'` → `n`, `'2'` → `n`.
- Переходы по входным байтам `'3'` → `n`, `'4'` → `n`, `'5'` → `n`, `'6'` → `n`, `'7'` → `n`, `'8'` → `n`.
- Переходы по входным байтам `'9'` → `n`, `':'` → `n`, `'.'` → `n`, `'<'` → `n`, `'='` → `n`, `'>'` → `n`.
- Переходы по входным байтам `'?'` → `n`, `'@'` → `n`, `'A'` → `n`, `'B'` → `n`, `'C'` → `n`, `'D'` → `n`.

[Строки 40–52 в исходнике](../../ZDN-2026/Project1/Graphs.h#L40-L52)

#### Блок 5. STRCHARS(n)

```cpp
FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
```

- Переходы по входным байтам `'E'` → `n`, `'F'` → `n`, `'G'` → `n`, `'H'` → `n`, `'I'` → `n`, `'J'` → `n`.
- Переходы по входным байтам `'K'` → `n`, `'L'` → `n`, `'M'` → `n`, `'N'` → `n`, `'O'` → `n`, `'P'` → `n`.
- Переходы по входным байтам `'Q'` → `n`, `'R'` → `n`, `'S'` → `n`, `'T'` → `n`, `'U'` → `n`, `'V'` → `n`.
- Переходы по входным байтам `'W'` → `n`, `'X'` → `n`, `'Y'` → `n`, `'Z'` → `n`, `'['` → `n`, `'\\'` → `n`.
- Переходы по входным байтам `']'` → `n`, `'^'` → `n`, `'_'` → `n`, `'`'` → `n`, `'a'` → `n`, `'b'` → `n`.
- Переходы по входным байтам `'c'` → `n`, `'d'` → `n`, `'e'` → `n`, `'f'` → `n`, `'g'` → `n`, `'h'` → `n`.
- Переходы по входным байтам `'i'` → `n`, `'j'` → `n`, `'k'` → `n`, `'l'` → `n`, `'m'` → `n`, `'n'` → `n`.
- Переходы по входным байтам `'o'` → `n`, `'p'` → `n`, `'q'` → `n`, `'r'` → `n`, `'s'` → `n`, `'t'` → `n`.
- Переходы по входным байтам `'u'` → `n`, `'v'` → `n`, `'w'` → `n`, `'x'` → `n`, `'y'` → `n`, `'z'` → `n`.
- Переходы по входным байтам `'{'` → `n`, `'}'` → `n`, `'~'` → `n`, `'\x80'` → `n`, `'\x81'` → `n`, `'\x82'` → `n`.
- Переходы по входным байтам `'\x83'` → `n`, `'\x84'` → `n`, `'\x85'` → `n`, `'\x86'` → `n`, `'\x87'` → `n`, `'\x88'` → `n`.
- Переходы по входным байтам `'\x89'` → `n`, `'\x8A'` → `n`, `'\x8B'` → `n`, `'\x8C'` → `n`, `'\x8D'` → `n`, `'\x8E'` → `n`.
- Переходы по входным байтам `'\x8F'` → `n`, `'\x90'` → `n`, `'\x91'` → `n`, `'\x92'` → `n`, `'\x93'` → `n`, `'\x94'` → `n`.

[Строки 53–65 в исходнике](../../ZDN-2026/Project1/Graphs.h#L53-L65)

#### Блок 6. STRCHARS(n)

```cpp
FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
```

- Переходы по входным байтам `'\x95'` → `n`, `'\x96'` → `n`, `'\x97'` → `n`, `'\x99'` → `n`, `'\x9A'` → `n`, `'\x9B'` → `n`.
- Переходы по входным байтам `'\x9C'` → `n`, `'\x9D'` → `n`, `'\x9E'` → `n`, `'\x9F'` → `n`, `'\xA0'` → `n`, `'\xA1'` → `n`.
- Переходы по входным байтам `'\xA2'` → `n`, `'\xA3'` → `n`, `'\xA4'` → `n`, `'\xA5'` → `n`, `'\xA6'` → `n`, `'\xA7'` → `n`.
- Переходы по входным байтам `'\xA8'` → `n`, `'\xA9'` → `n`, `'\xAA'` → `n`, `'\xAB'` → `n`, `'\xAC'` → `n`, `'\xAD'` → `n`.
- Переходы по входным байтам `'\xAE'` → `n`, `'\xAF'` → `n`, `'\xB0'` → `n`, `'\xB1'` → `n`, `'\xB2'` → `n`, `'\xB3'` → `n`.
- Переходы по входным байтам `'\xB4'` → `n`, `'\xB5'` → `n`, `'\xB6'` → `n`, `'\xB7'` → `n`, `'\xB8'` → `n`, `'\xB9'` → `n`.
- Переходы по входным байтам `'\xBA'` → `n`, `'\xBB'` → `n`, `'\xBC'` → `n`, `'\xBD'` → `n`, `'\xBE'` → `n`, `'\xBF'` → `n`.
- Переходы по входным байтам `'\xC0'` → `n`, `'\xC1'` → `n`, `'\xC2'` → `n`, `'\xC3'` → `n`, `'\xC4'` → `n`, `'\xC5'` → `n`.
- Переходы по входным байтам `'\xC6'` → `n`, `'\xC7'` → `n`, `'\xC8'` → `n`, `'\xC9'` → `n`, `'\xCA'` → `n`, `'\xCB'` → `n`.
- Переходы по входным байтам `'\xCC'` → `n`, `'\xCD'` → `n`, `'\xCE'` → `n`, `'\xCF'` → `n`, `'\xD0'` → `n`, `'\xD1'` → `n`.
- Переходы по входным байтам `'\xD2'` → `n`, `'\xD3'` → `n`, `'\xD4'` → `n`, `'\xD5'` → `n`, `'\xD6'` → `n`, `'\xD7'` → `n`.
- Переходы по входным байтам `'\xD8'` → `n`, `'\xD9'` → `n`, `'\xDA'` → `n`, `'\xDB'` → `n`, `'\xDC'` → `n`, `'\xDD'` → `n`.
- Переходы по входным байтам `'\xDE'` → `n`, `'\xDF'` → `n`, `'\xE0'` → `n`, `'\xE1'` → `n`, `'\xE2'` → `n`, `'\xE3'` → `n`.

[Строки 66–78 в исходнике](../../ZDN-2026/Project1/Graphs.h#L66-L78)

#### Блок 7. Подключаем объявления и правила для файла

```cpp
    FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
    FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
    FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
    FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
    FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)

// строчные латинские буквы (26 шт.)
#define LETTERS(n) \
    FST::RELATION('a', n), FST::RELATION('b', n), FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), \
    FST::RELATION('g', n), FST::RELATION('h', n), FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), \
    FST::RELATION('m', n), FST::RELATION('n', n), FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), \
    FST::RELATION('s', n), FST::RELATION('t', n), FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), \
    FST::RELATION('y', n), FST::RELATION('z', n)
```

- Переходы по входным байтам `'\xE4'` → `n`, `'\xE5'` → `n`, `'\xE6'` → `n`, `'\xE7'` → `n`, `'\xE8'` → `n`, `'\xE9'` → `n`.
- Переходы по входным байтам `'\xEA'` → `n`, `'\xEB'` → `n`, `'\xEC'` → `n`, `'\xED'` → `n`, `'\xEE'` → `n`, `'\xEF'` → `n`.
- Переходы по входным байтам `'\xF0'` → `n`, `'\xF1'` → `n`, `'\xF2'` → `n`, `'\xF3'` → `n`, `'\xF4'` → `n`, `'\xF5'` → `n`.
- Переходы по входным байтам `'\xF6'` → `n`, `'\xF7'` → `n`, `'\xF8'` → `n`, `'\xF9'` → `n`, `'\xFA'` → `n`, `'\xFB'` → `n`.
- Переходы по входным байтам `'\xFC'` → `n`, `'\xFD'` → `n`, `'\xFE'` → `n`, `'\xFF'` → `n`.
- пустые строки для отделения частей кода.
- Переходы по входным байтам `'a'` → `n`, `'b'` → `n`, `'c'` → `n`, `'d'` → `n`, `'e'` → `n`, `'f'` → `n`.
- Переходы по входным байтам `'g'` → `n`, `'h'` → `n`, `'i'` → `n`, `'j'` → `n`, `'k'` → `n`, `'l'` → `n`.
- Переходы по входным байтам `'m'` → `n`, `'n'` → `n`, `'o'` → `n`, `'p'` → `n`, `'q'` → `n`, `'r'` → `n`.
- Переходы по входным байтам `'s'` → `n`, `'t'` → `n`, `'u'` → `n`, `'v'` → `n`, `'w'` → `n`, `'x'` → `n`.
- Переходы по входным байтам `'y'` → `n`, `'z'` → `n`.

[Строки 79–91 в исходнике](../../ZDN-2026/Project1/Graphs.h#L79-L91)

#### Блок 8. Подключаем объявления и правила для файла

```cpp
// цифры 0..9 (10 шт.)
#define DIGITS(n) \
    FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), \
    FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// цифры 1..9 (9 шт.)
#define NZDIGITS(n) \
    FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), \
    FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// ---------- типы данных ----------
// digit
#define FST_DIGIT 6, \
    FST::NODE(1, FST::RELATION('d', 1)), \
    FST::NODE(1, FST::RELATION('i', 2)), \
```

- Переходы по входным байтам `'0'` → `n`, `'1'` → `n`, `'2'` → `n`, `'3'` → `n`, `'4'` → `n`, `'5'` → `n`.
- Переходы по входным байтам `'6'` → `n`, `'7'` → `n`, `'8'` → `n`, `'9'` → `n`.
- Переходы по входным байтам `'1'` → `n`, `'2'` → `n`, `'3'` → `n`, `'4'` → `n`, `'5'` → `n`, `'6'` → `n`.
- Переходы по входным байтам `'7'` → `n`, `'8'` → `n`, `'9'` → `n`.
- Начинает описание автомата `FST_DIGIT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'d'` → `1`.
- Переходы по входным байтам `'i'` → `2`.

[Строки 92–104 в исходнике](../../ZDN-2026/Project1/Graphs.h#L92-L104)

#### Блок 9. FST_DIGIT

```cpp
    FST::NODE(1, FST::RELATION('g', 3)), \
    FST::NODE(1, FST::RELATION('i', 4)), \
    FST::NODE(1, FST::RELATION('t', 5)), \
    FST::NODE()
// letter
#define FST_LETTER 7, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('r', 6)), \
    FST::NODE()
```

- Переходы по входным байтам `'g'` → `3`.
- Переходы по входным байтам `'i'` → `4`.
- Переходы по входным байтам `'t'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_LETTER`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'l'` → `1`.
- Переходы по входным байтам `'e'` → `2`.
- Переходы по входным байтам `'t'` → `3`.
- Переходы по входным байтам `'t'` → `4`.
- Переходы по входным байтам `'e'` → `5`.
- Переходы по входным байтам `'r'` → `6`.

[Строки 105–117 в исходнике](../../ZDN-2026/Project1/Graphs.h#L105-L117)

#### Блок 10. FST_LETTER

```cpp
// logic
#define FST_LOGIC 6, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('g', 3)), \
    FST::NODE(1, FST::RELATION('i', 4)), \
    FST::NODE(1, FST::RELATION('c', 5)), \
    FST::NODE()
// text
#define FST_TEXT 5, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('x', 3)), \
```

- Начинает описание автомата `FST_LOGIC`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'l'` → `1`.
- Переходы по входным байтам `'o'` → `2`.
- Переходы по входным байтам `'g'` → `3`.
- Переходы по входным байтам `'i'` → `4`.
- Переходы по входным байтам `'c'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_TEXT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'t'` → `1`.
- Переходы по входным байтам `'e'` → `2`.
- Переходы по входным байтам `'x'` → `3`.

[Строки 118–130 в исходнике](../../ZDN-2026/Project1/Graphs.h#L118-L130)

#### Блок 11. FST_TEXT

```cpp
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE()

// ---------- ключевые слова ----------
// unit
#define FST_UNIT 5, \
    FST::NODE(1, FST::RELATION('u', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE()
// act
#define FST_ACT 4, \
```

- Переходы по входным байтам `'t'` → `4`.
- Задаёт конечный узел автомата без исходящих переходов.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_UNIT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'u'` → `1`.
- Переходы по входным байтам `'n'` → `2`.
- Переходы по входным байтам `'i'` → `3`.
- Начинает описание автомата `FST_ACT`, его переходы перечислены в следующих строках.

[Строки 131–143 в исходнике](../../ZDN-2026/Project1/Graphs.h#L131-L143)

#### Блок 12. FST_ACT

```cpp
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('c', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()
// origin
#define FST_ORIGIN 7, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('g', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('n', 6)), \
    FST::NODE()
```

- Переходы по входным байтам `'a'` → `1`.
- Переходы по входным байтам `'c'` → `2`.
- Переходы по входным байтам `'t'` → `3`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ORIGIN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'o'` → `1`.
- Переходы по входным байтам `'r'` → `2`.
- Переходы по входным байтам `'i'` → `3`.
- Переходы по входным байтам `'g'` → `4`.
- Переходы по входным байтам `'i'` → `5`.
- Переходы по входным байтам `'n'` → `6`.

[Строки 144–156 в исходнике](../../ZDN-2026/Project1/Graphs.h#L144-L156)

#### Блок 13. FST_ORIGIN

```cpp
// var
#define FST_VAR 4, \
    FST::NODE(1, FST::RELATION('v', 1)), \
    FST::NODE(1, FST::RELATION('a', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE()
// set
#define FST_SET 4, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()
// run
```

- Начинает описание автомата `FST_VAR`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'v'` → `1`.
- Переходы по входным байтам `'a'` → `2`.
- Переходы по входным байтам `'r'` → `3`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_SET`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'s'` → `1`.
- Переходы по входным байтам `'e'` → `2`.
- Переходы по входным байтам `'t'` → `3`.

[Строки 157–169 в исходнике](../../ZDN-2026/Project1/Graphs.h#L157-L169)

#### Блок 14. FST_RUN

```cpp
#define FST_RUN 4, \
    FST::NODE(1, FST::RELATION('r', 1)), \
    FST::NODE(1, FST::RELATION('u', 2)), \
    FST::NODE(1, FST::RELATION('n', 3)), \
    FST::NODE()
// spin
#define FST_SPIN 5, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('p', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE()
// check
```

- Начинает описание автомата `FST_RUN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'r'` → `1`.
- Переходы по входным байтам `'u'` → `2`.
- Переходы по входным байтам `'n'` → `3`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_SPIN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'s'` → `1`.
- Переходы по входным байтам `'p'` → `2`.
- Переходы по входным байтам `'i'` → `3`.
- Переходы по входным байтам `'n'` → `4`.

[Строки 170–182 в исходнике](../../ZDN-2026/Project1/Graphs.h#L170-L182)

#### Блок 15. FST_CHECK

```cpp
#define FST_CHECK 6, \
    FST::NODE(1, FST::RELATION('c', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('e', 3)), \
    FST::NODE(1, FST::RELATION('c', 4)), \
    FST::NODE(1, FST::RELATION('k', 5)), \
    FST::NODE()
// other
#define FST_OTHER 6, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('t', 2)), \
    FST::NODE(1, FST::RELATION('h', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
```

- Начинает описание автомата `FST_CHECK`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'c'` → `1`.
- Переходы по входным байтам `'h'` → `2`.
- Переходы по входным байтам `'e'` → `3`.
- Переходы по входным байтам `'c'` → `4`.
- Переходы по входным байтам `'k'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_OTHER`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'o'` → `1`.
- Переходы по входным байтам `'t'` → `2`.
- Переходы по входным байтам `'h'` → `3`.
- Переходы по входным байтам `'e'` → `4`.

[Строки 183–195 в исходнике](../../ZDN-2026/Project1/Graphs.h#L183-L195)

#### Блок 16. FST_OTHER

```cpp
    FST::NODE(1, FST::RELATION('r', 5)), \
    FST::NODE()
// give
#define FST_GIVE 5, \
    FST::NODE(1, FST::RELATION('g', 1)), \
    FST::NODE(1, FST::RELATION('i', 2)), \
    FST::NODE(1, FST::RELATION('v', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
// ask
#define FST_ASK 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('s', 2)), \
```

- Переходы по входным байтам `'r'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_GIVE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'g'` → `1`.
- Переходы по входным байтам `'i'` → `2`.
- Переходы по входным байтам `'v'` → `3`.
- Переходы по входным байтам `'e'` → `4`.
- Начинает описание автомата `FST_ASK`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'a'` → `1`.
- Переходы по входным байтам `'s'` → `2`.

[Строки 196–208 в исходнике](../../ZDN-2026/Project1/Graphs.h#L196-L208)

#### Блок 17. FST_ASK

```cpp
    FST::NODE(1, FST::RELATION('k', 3)), \
    FST::NODE()
// show
#define FST_SHOW 5, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('w', 4)), \
    FST::NODE()
// showline
#define FST_SHOWLINE 9, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
```

- Переходы по входным байтам `'k'` → `3`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_SHOW`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'s'` → `1`.
- Переходы по входным байтам `'h'` → `2`.
- Переходы по входным байтам `'o'` → `3`.
- Переходы по входным байтам `'w'` → `4`.
- Начинает описание автомата `FST_SHOWLINE`, его переходы перечислены в следующих строках.

[Строки 209–221 в исходнике](../../ZDN-2026/Project1/Graphs.h#L209-L221)

#### Блок 18. FST_SHOWLINE

```cpp
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('w', 4)), \
    FST::NODE(1, FST::RELATION('l', 5)), \
    FST::NODE(1, FST::RELATION('i', 6)), \
    FST::NODE(1, FST::RELATION('n', 7)), \
    FST::NODE(1, FST::RELATION('e', 8)), \
    FST::NODE()
// loop
#define FST_LOOP 5, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('p', 4)), \
```

- Переходы по входным байтам `'o'` → `3`.
- Переходы по входным байтам `'w'` → `4`.
- Переходы по входным байтам `'l'` → `5`.
- Переходы по входным байтам `'i'` → `6`.
- Переходы по входным байтам `'n'` → `7`.
- Переходы по входным байтам `'e'` → `8`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_LOOP`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'l'` → `1`.
- Переходы по входным байтам `'o'` → `2`.
- Переходы по входным байтам `'p'` → `4`.

[Строки 222–234 в исходнике](../../ZDN-2026/Project1/Graphs.h#L222-L234)

#### Блок 19. FST_LOOP

```cpp
    FST::NODE()
// from
#define FST_FROM 5, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('m', 4)), \
    FST::NODE()
// to
#define FST_TO 3, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE()
```

- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_FROM`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'f'` → `1`.
- Переходы по входным байтам `'r'` → `2`.
- Переходы по входным байтам `'o'` → `3`.
- Переходы по входным байтам `'m'` → `4`.
- Начинает описание автомата `FST_TO`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'t'` → `1`.
- Переходы по входным байтам `'o'` → `2`.

[Строки 235–247 в исходнике](../../ZDN-2026/Project1/Graphs.h#L235-L247)

#### Блок 20. FST_TO

```cpp
// choose
#define FST_CHOOSE 7, \
    FST::NODE(1, FST::RELATION('c', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('o', 4)), \
    FST::NODE(1, FST::RELATION('s', 5)), \
    FST::NODE(1, FST::RELATION('e', 6)), \
    FST::NODE()
// when
#define FST_WHEN 5, \
    FST::NODE(1, FST::RELATION('w', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
```

- Начинает описание автомата `FST_CHOOSE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'c'` → `1`.
- Переходы по входным байтам `'h'` → `2`.
- Переходы по входным байтам `'o'` → `3`.
- Переходы по входным байтам `'o'` → `4`.
- Переходы по входным байтам `'s'` → `5`.
- Переходы по входным байтам `'e'` → `6`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_WHEN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'w'` → `1`.

[Строки 248–260 в исходнике](../../ZDN-2026/Project1/Graphs.h#L248-L260)

#### Блок 21. FST_WHEN

```cpp
    FST::NODE(1, FST::RELATION('e', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE()

// ---------- логические литералы ----------
// true
#define FST_TRUE 5, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
// false
```

- Переходы по входным байтам `'e'` → `3`.
- Переходы по входным байтам `'n'` → `4`.
- Задаёт конечный узел автомата без исходящих переходов.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_TRUE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'t'` → `1`.
- Переходы по входным байтам `'r'` → `2`.
- Переходы по входным байтам `'u'` → `3`.
- Переходы по входным байтам `'e'` → `4`.

[Строки 261–273 в исходнике](../../ZDN-2026/Project1/Graphs.h#L261-L273)

#### Блок 22. FST_FALSE

```cpp
#define FST_FALSE 6, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE(1, FST::RELATION('a', 2)), \
    FST::NODE(1, FST::RELATION('l', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE()

// ---------- операции сравнения и логические операции ----------
// equal
#define FST_EQUAL 6, \
    FST::NODE(1, FST::RELATION('e', 1)), \
    FST::NODE(1, FST::RELATION('q', 2)), \
```

- Начинает описание автомата `FST_FALSE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'f'` → `1`.
- Переходы по входным байтам `'a'` → `2`.
- Переходы по входным байтам `'l'` → `3`.
- Переходы по входным байтам `'s'` → `4`.
- Переходы по входным байтам `'e'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_EQUAL`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'e'` → `1`.
- Переходы по входным байтам `'q'` → `2`.

[Строки 274–286 в исходнике](../../ZDN-2026/Project1/Graphs.h#L274-L286)

#### Блок 23. FST_EQUAL

```cpp
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('a', 4)), \
    FST::NODE(1, FST::RELATION('l', 5)), \
    FST::NODE()
// noteq
#define FST_NOTEQ 6, \
    FST::NODE(1, FST::RELATION('n', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('q', 5)), \
    FST::NODE()
// less
```

- Переходы по входным байтам `'u'` → `3`.
- Переходы по входным байтам `'a'` → `4`.
- Переходы по входным байтам `'l'` → `5`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_NOTEQ`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'n'` → `1`.
- Переходы по входным байтам `'o'` → `2`.
- Переходы по входным байтам `'t'` → `3`.
- Переходы по входным байтам `'e'` → `4`.
- Переходы по входным байтам `'q'` → `5`.

[Строки 287–299 в исходнике](../../ZDN-2026/Project1/Graphs.h#L287-L299)

#### Блок 24. FST_LESS

```cpp
#define FST_LESS 5, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE()
// more
#define FST_MORE 5, \
    FST::NODE(1, FST::RELATION('m', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
```

- Начинает описание автомата `FST_LESS`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'l'` → `1`.
- Переходы по входным байтам `'e'` → `2`.
- Переходы по входным байтам `'s'` → `3`.
- Переходы по входным байтам `'s'` → `4`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_MORE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'m'` → `1`.
- Переходы по входным байтам `'o'` → `2`.
- Переходы по входным байтам `'r'` → `3`.
- Переходы по входным байтам `'e'` → `4`.

[Строки 300–312 в исходнике](../../ZDN-2026/Project1/Graphs.h#L300-L312)

#### Блок 25. FST_MORE

```cpp
// lesseq
#define FST_LESSEQ 7, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('q', 6)), \
    FST::NODE()
// moreeq
#define FST_MOREEQ 7, \
    FST::NODE(1, FST::RELATION('m', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
```

- Начинает описание автомата `FST_LESSEQ`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'l'` → `1`.
- Переходы по входным байтам `'e'` → `2`.
- Переходы по входным байтам `'s'` → `3`.
- Переходы по входным байтам `'s'` → `4`.
- Переходы по входным байтам `'e'` → `5`.
- Переходы по входным байтам `'q'` → `6`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_MOREEQ`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'m'` → `1`.
- Переходы по входным байтам `'o'` → `2`.

[Строки 313–325 в исходнике](../../ZDN-2026/Project1/Graphs.h#L313-L325)

#### Блок 26. FST_MOREEQ

```cpp
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('q', 6)), \
    FST::NODE()
// and
#define FST_AND 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('d', 3)), \
    FST::NODE()
// or
#define FST_OR 3, \
```

- Переходы по входным байтам `'r'` → `3`.
- Переходы по входным байтам `'e'` → `4`.
- Переходы по входным байтам `'e'` → `5`.
- Переходы по входным байтам `'q'` → `6`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_AND`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'a'` → `1`.
- Переходы по входным байтам `'n'` → `2`.
- Переходы по входным байтам `'d'` → `3`.
- Начинает описание автомата `FST_OR`, его переходы перечислены в следующих строках.

[Строки 326–338 в исходнике](../../ZDN-2026/Project1/Graphs.h#L326-L338)

#### Блок 27. FST_OR

```cpp
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE()
// not
#define FST_NOT 4, \
    FST::NODE(1, FST::RELATION('n', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()

// ---------- закрывающие инструкции ----------
// </unit>
#define FST_ENDUNIT 8, \
```

- Переходы по входным байтам `'o'` → `1`.
- Переходы по входным байтам `'r'` → `2`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_NOT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'n'` → `1`.
- Переходы по входным байтам `'o'` → `2`.
- Переходы по входным байтам `'t'` → `3`.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_ENDUNIT`, его переходы перечислены в следующих строках.

[Строки 339–351 в исходнике](../../ZDN-2026/Project1/Graphs.h#L339-L351)

#### Блок 28. FST_ENDUNIT

```cpp
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('t', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
// </act>
#define FST_ENDACT 7, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('a', 3)), \
```

- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'/'` → `2`.
- Переходы по входным байтам `'u'` → `3`.
- Переходы по входным байтам `'n'` → `4`.
- Переходы по входным байтам `'i'` → `5`.
- Переходы по входным байтам `'t'` → `6`.
- Переходы по входным байтам `'>'` → `7`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ENDACT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'a'` → `3`.

[Строки 352–364 в исходнике](../../ZDN-2026/Project1/Graphs.h#L352-L364)

#### Блок 29. FST_ENDACT

```cpp
    FST::NODE(1, FST::RELATION('c', 4)), \
    FST::NODE(1, FST::RELATION('t', 5)), \
    FST::NODE(1, FST::RELATION('>', 6)), \
    FST::NODE()
// </origin>
#define FST_ENDORIGIN 10, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('r', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('g', 6)), \
    FST::NODE(1, FST::RELATION('i', 7)), \
```

- Переходы по входным байтам `'c'` → `4`.
- Переходы по входным байтам `'t'` → `5`.
- Переходы по входным байтам `'>'` → `6`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ENDORIGIN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'/'` → `2`.
- Переходы по входным байтам `'o'` → `3`.
- Переходы по входным байтам `'r'` → `4`.
- Переходы по входным байтам `'i'` → `5`.
- Переходы по входным байтам `'g'` → `6`.
- Переходы по входным байтам `'i'` → `7`.

[Строки 365–377 в исходнике](../../ZDN-2026/Project1/Graphs.h#L365-L377)

#### Блок 30. FST_ENDORIGIN

```cpp
    FST::NODE(1, FST::RELATION('n', 8)), \
    FST::NODE(1, FST::RELATION('>', 9)), \
    FST::NODE()
// </spin>
#define FST_ENDSPIN 8, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('p', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('n', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
```

- Переходы по входным байтам `'n'` → `8`.
- Переходы по входным байтам `'>'` → `9`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ENDSPIN`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'/'` → `2`.
- Переходы по входным байтам `'s'` → `3`.
- Переходы по входным байтам `'p'` → `4`.
- Переходы по входным байтам `'i'` → `5`.
- Переходы по входным байтам `'n'` → `6`.
- Переходы по входным байтам `'>'` → `7`.

[Строки 378–390 в исходнике](../../ZDN-2026/Project1/Graphs.h#L378-L390)

#### Блок 31. FST_ENDSPIN

```cpp
// </check>
#define FST_ENDCHECK 9, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('c', 3)), \
    FST::NODE(1, FST::RELATION('h', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('c', 6)), \
    FST::NODE(1, FST::RELATION('k', 7)), \
    FST::NODE(1, FST::RELATION('>', 8)), \
    FST::NODE()
// </loop>
#define FST_ENDLOOP 8, \
```

- Начинает описание автомата `FST_ENDCHECK`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'/'` → `2`.
- Переходы по входным байтам `'c'` → `3`.
- Переходы по входным байтам `'h'` → `4`.
- Переходы по входным байтам `'e'` → `5`.
- Переходы по входным байтам `'c'` → `6`.
- Переходы по входным байтам `'k'` → `7`.
- Переходы по входным байтам `'>'` → `8`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ENDLOOP`, его переходы перечислены в следующих строках.

[Строки 391–403 в исходнике](../../ZDN-2026/Project1/Graphs.h#L391-L403)

#### Блок 32. FST_ENDLOOP

```cpp
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('l', 3)), \
    FST::NODE(1, FST::RELATION('o', 4)), \
    FST::NODE(1, FST::RELATION('o', 5)), \
    FST::NODE(1, FST::RELATION('p', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
// </choose>
#define FST_ENDCHOOSE 10, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('c', 3)), \
```

- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'/'` → `2`.
- Переходы по входным байтам `'l'` → `3`.
- Переходы по входным байтам `'o'` → `4`.
- Переходы по входным байтам `'o'` → `5`.
- Переходы по входным байтам `'p'` → `6`.
- Переходы по входным байтам `'>'` → `7`.
- Задаёт конечный узел автомата без исходящих переходов.
- Начинает описание автомата `FST_ENDCHOOSE`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'c'` → `3`.

[Строки 404–416 в исходнике](../../ZDN-2026/Project1/Graphs.h#L404-L416)

#### Блок 33. FST_ENDCHOOSE

```cpp
    FST::NODE(1, FST::RELATION('h', 4)), \
    FST::NODE(1, FST::RELATION('o', 5)), \
    FST::NODE(1, FST::RELATION('o', 6)), \
    FST::NODE(1, FST::RELATION('s', 7)), \
    FST::NODE(1, FST::RELATION('e', 8)), \
    FST::NODE(1, FST::RELATION('>', 9)), \
    FST::NODE()

// ---------- идентификатор: буква { буква | цифра } ----------
// 0 --буква--> 1 или 2;  1 --буква|цифра--> 1 или 2;  2 — конечное состояние
#define FST_ID 3, \
    FST::NODE(52, LETTERS(1), LETTERS(2)), \
    FST::NODE(72, LETTERS(1), DIGITS(1), LETTERS(2), DIGITS(2)), \
```

- Переходы по входным байтам `'h'` → `4`.
- Переходы по входным байтам `'o'` → `5`.
- Переходы по входным байтам `'o'` → `6`.
- Переходы по входным байтам `'s'` → `7`.
- Переходы по входным байтам `'e'` → `8`.
- Переходы по входным байтам `'>'` → `9`.
- Задаёт конечный узел автомата без исходящих переходов.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_ID`, его переходы перечислены в следующих строках.

[Строки 417–429 в исходнике](../../ZDN-2026/Project1/Graphs.h#L417-L429)

#### Блок 34. Подключаем объявления и правила для файла

```cpp
    FST::NODE()

// ---------- целочисленный литерал: 0 | цифра1..9 { цифра } ----------
// 0 --'0'--> 2;  0 --1..9--> 1 или 2;  1 --0..9--> 1 или 2;  2 — конечное состояние
#define FST_INTLIT 3, \
    FST::NODE(19, FST::RELATION('0', 2), NZDIGITS(1), NZDIGITS(2)), \
    FST::NODE(20, DIGITS(1), DIGITS(2)), \
    FST::NODE()

// ---------- границы инструкции, разделители и знаки операций ----------
#define FST_TAGOPEN 2, FST::NODE(1, FST::RELATION('<', 1)), FST::NODE()
#define FST_TAGCLOSE 2, FST::NODE(1, FST::RELATION('>', 1)), FST::NODE()
#define FST_ASSIGN 2, FST::NODE(1, FST::RELATION('=', 1)), FST::NODE()
```

- Задаёт конечный узел автомата без исходящих переходов.
- пустые строки для отделения частей кода.
- Начинает описание автомата `FST_INTLIT`, его переходы перечислены в следующих строках.
- Переходы по входным байтам `'0'` → `2`.
- Переходы по входным байтам `'<'` → `1`.
- Переходы по входным байтам `'>'` → `1`.
- Переходы по входным байтам `'='` → `1`.

[Строки 430–442 в исходнике](../../ZDN-2026/Project1/Graphs.h#L430-L442)

#### Блок 35. Подключаем объявления и правила для файла

```cpp
#define FST_COLON 2, FST::NODE(1, FST::RELATION(':', 1)), FST::NODE()
#define FST_COMMA 2, FST::NODE(1, FST::RELATION(',', 1)), FST::NODE()
#define FST_LEFTHESIS 2, FST::NODE(1, FST::RELATION('(', 1)), FST::NODE()
#define FST_RIGHTHESIS 2, FST::NODE(1, FST::RELATION(')', 1)), FST::NODE()
#define FST_LBRACKET 2, FST::NODE(1, FST::RELATION('[', 1)), FST::NODE()
#define FST_RBRACKET 2, FST::NODE(1, FST::RELATION(']', 1)), FST::NODE()
#define FST_PLUS 2, FST::NODE(1, FST::RELATION('+', 1)), FST::NODE()
#define FST_MINUS 2, FST::NODE(1, FST::RELATION('-', 1)), FST::NODE()
#define FST_STAR 2, FST::NODE(1, FST::RELATION('*', 1)), FST::NODE()
#define FST_DIRSLASH 2, FST::NODE(1, FST::RELATION('/', 1)), FST::NODE()
#define FST_REMAINDER 2, FST::NODE(1, FST::RELATION('%', 1)), FST::NODE()
```

- Переходы по входным байтам `':'` → `1`.
- Переходы по входным байтам `','` → `1`.
- Переходы по входным байтам `'('` → `1`.
- Переходы по входным байтам `')'` → `1`.
- Переходы по входным байтам `'['` → `1`.
- Переходы по входным байтам `']'` → `1`.
- Переходы по входным байтам `'+'` → `1`.
- Переходы по входным байтам `'-'` → `1`.
- Переходы по входным байтам `'*'` → `1`.
- Переходы по входным байтам `'/'` → `1`.
- Переходы по входным байтам `'%'` → `1`.

[Строки 443–453 в исходнике](../../ZDN-2026/Project1/Graphs.h#L443-L453)

## Имена и переменные


<details>
<summary>Весь исходный файл целиком</summary>

```cpp
#pragma once

#include "FST.h"

// Допустимые байты Windows-1251 внутри символьного литерала.
#define CHRCHARS(n) \
    FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('\"', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), \
    FST::RELATION('&', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
    FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
    FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
    FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
    FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
    FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
    FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
    FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
    FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
    FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
    FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
    FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
    FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
    FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
    FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
    FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
    FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
    FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
    FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
    FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
    FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
    FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
    FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
    FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
    FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
    FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
    FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
    FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
    FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
    FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
    FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
    FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
    FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
    FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
    FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
    FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)

// Допустимые байты Windows-1251 внутри строкового литерала.
#define STRCHARS(n) \
    FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), FST::RELATION('&', n), \
    FST::RELATION('\'', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
    FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
    FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
    FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
    FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
    FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
    FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
    FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
    FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
    FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
    FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
    FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
    FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
    FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
    FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
    FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
    FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
    FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
    FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
    FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
    FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
    FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
    FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
    FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
    FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
    FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
    FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
    FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
    FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
    FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
    FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
    FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
    FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
    FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
    FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
    FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)

// строчные латинские буквы (26 шт.)
#define LETTERS(n) \
    FST::RELATION('a', n), FST::RELATION('b', n), FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), \
    FST::RELATION('g', n), FST::RELATION('h', n), FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), \
    FST::RELATION('m', n), FST::RELATION('n', n), FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), \
    FST::RELATION('s', n), FST::RELATION('t', n), FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), \
    FST::RELATION('y', n), FST::RELATION('z', n)
// цифры 0..9 (10 шт.)
#define DIGITS(n) \
    FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), \
    FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// цифры 1..9 (9 шт.)
#define NZDIGITS(n) \
    FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), \
    FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// ---------- типы данных ----------
// digit
#define FST_DIGIT 6, \
    FST::NODE(1, FST::RELATION('d', 1)), \
    FST::NODE(1, FST::RELATION('i', 2)), \
    FST::NODE(1, FST::RELATION('g', 3)), \
    FST::NODE(1, FST::RELATION('i', 4)), \
    FST::NODE(1, FST::RELATION('t', 5)), \
    FST::NODE()
// letter
#define FST_LETTER 7, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('r', 6)), \
    FST::NODE()
// logic
#define FST_LOGIC 6, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('g', 3)), \
    FST::NODE(1, FST::RELATION('i', 4)), \
    FST::NODE(1, FST::RELATION('c', 5)), \
    FST::NODE()
// text
#define FST_TEXT 5, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('x', 3)), \
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE()

// ---------- ключевые слова ----------
// unit
#define FST_UNIT 5, \
    FST::NODE(1, FST::RELATION('u', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('t', 4)), \
    FST::NODE()
// act
#define FST_ACT 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('c', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()
// origin
#define FST_ORIGIN 7, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('g', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('n', 6)), \
    FST::NODE()
// var
#define FST_VAR 4, \
    FST::NODE(1, FST::RELATION('v', 1)), \
    FST::NODE(1, FST::RELATION('a', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE()
// set
#define FST_SET 4, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()
// run
#define FST_RUN 4, \
    FST::NODE(1, FST::RELATION('r', 1)), \
    FST::NODE(1, FST::RELATION('u', 2)), \
    FST::NODE(1, FST::RELATION('n', 3)), \
    FST::NODE()
// spin
#define FST_SPIN 5, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('p', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE()
// check
#define FST_CHECK 6, \
    FST::NODE(1, FST::RELATION('c', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('e', 3)), \
    FST::NODE(1, FST::RELATION('c', 4)), \
    FST::NODE(1, FST::RELATION('k', 5)), \
    FST::NODE()
// other
#define FST_OTHER 6, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('t', 2)), \
    FST::NODE(1, FST::RELATION('h', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('r', 5)), \
    FST::NODE()
// give
#define FST_GIVE 5, \
    FST::NODE(1, FST::RELATION('g', 1)), \
    FST::NODE(1, FST::RELATION('i', 2)), \
    FST::NODE(1, FST::RELATION('v', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
// ask
#define FST_ASK 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('s', 2)), \
    FST::NODE(1, FST::RELATION('k', 3)), \
    FST::NODE()
// show
#define FST_SHOW 5, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('w', 4)), \
    FST::NODE()
// showline
#define FST_SHOWLINE 9, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('w', 4)), \
    FST::NODE(1, FST::RELATION('l', 5)), \
    FST::NODE(1, FST::RELATION('i', 6)), \
    FST::NODE(1, FST::RELATION('n', 7)), \
    FST::NODE(1, FST::RELATION('e', 8)), \
    FST::NODE()
// loop
#define FST_LOOP 5, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('p', 4)), \
    FST::NODE()
// from
#define FST_FROM 5, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('m', 4)), \
    FST::NODE()
// to
#define FST_TO 3, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE()
// choose
#define FST_CHOOSE 7, \
    FST::NODE(1, FST::RELATION('c', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('o', 4)), \
    FST::NODE(1, FST::RELATION('s', 5)), \
    FST::NODE(1, FST::RELATION('e', 6)), \
    FST::NODE()
// when
#define FST_WHEN 5, \
    FST::NODE(1, FST::RELATION('w', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('e', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE()

// ---------- логические литералы ----------
// true
#define FST_TRUE 5, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
// false
#define FST_FALSE 6, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE(1, FST::RELATION('a', 2)), \
    FST::NODE(1, FST::RELATION('l', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE()

// ---------- операции сравнения и логические операции ----------
// equal
#define FST_EQUAL 6, \
    FST::NODE(1, FST::RELATION('e', 1)), \
    FST::NODE(1, FST::RELATION('q', 2)), \
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('a', 4)), \
    FST::NODE(1, FST::RELATION('l', 5)), \
    FST::NODE()
// noteq
#define FST_NOTEQ 6, \
    FST::NODE(1, FST::RELATION('n', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('q', 5)), \
    FST::NODE()
// less
#define FST_LESS 5, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE()
// more
#define FST_MORE 5, \
    FST::NODE(1, FST::RELATION('m', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()
// lesseq
#define FST_LESSEQ 7, \
    FST::NODE(1, FST::RELATION('l', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('s', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('q', 6)), \
    FST::NODE()
// moreeq
#define FST_MOREEQ 7, \
    FST::NODE(1, FST::RELATION('m', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('q', 6)), \
    FST::NODE()
// and
#define FST_AND 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('d', 3)), \
    FST::NODE()
// or
#define FST_OR 3, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE()
// not
#define FST_NOT 4, \
    FST::NODE(1, FST::RELATION('n', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()

// ---------- закрывающие инструкции ----------
// </unit>
#define FST_ENDUNIT 8, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('u', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('t', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
// </act>
#define FST_ENDACT 7, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('a', 3)), \
    FST::NODE(1, FST::RELATION('c', 4)), \
    FST::NODE(1, FST::RELATION('t', 5)), \
    FST::NODE(1, FST::RELATION('>', 6)), \
    FST::NODE()
// </origin>
#define FST_ENDORIGIN 10, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('r', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('g', 6)), \
    FST::NODE(1, FST::RELATION('i', 7)), \
    FST::NODE(1, FST::RELATION('n', 8)), \
    FST::NODE(1, FST::RELATION('>', 9)), \
    FST::NODE()
// </spin>
#define FST_ENDSPIN 8, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('s', 3)), \
    FST::NODE(1, FST::RELATION('p', 4)), \
    FST::NODE(1, FST::RELATION('i', 5)), \
    FST::NODE(1, FST::RELATION('n', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
// </check>
#define FST_ENDCHECK 9, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('c', 3)), \
    FST::NODE(1, FST::RELATION('h', 4)), \
    FST::NODE(1, FST::RELATION('e', 5)), \
    FST::NODE(1, FST::RELATION('c', 6)), \
    FST::NODE(1, FST::RELATION('k', 7)), \
    FST::NODE(1, FST::RELATION('>', 8)), \
    FST::NODE()
// </loop>
#define FST_ENDLOOP 8, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('l', 3)), \
    FST::NODE(1, FST::RELATION('o', 4)), \
    FST::NODE(1, FST::RELATION('o', 5)), \
    FST::NODE(1, FST::RELATION('p', 6)), \
    FST::NODE(1, FST::RELATION('>', 7)), \
    FST::NODE()
// </choose>
#define FST_ENDCHOOSE 10, \
    FST::NODE(1, FST::RELATION('<', 1)), \
    FST::NODE(1, FST::RELATION('/', 2)), \
    FST::NODE(1, FST::RELATION('c', 3)), \
    FST::NODE(1, FST::RELATION('h', 4)), \
    FST::NODE(1, FST::RELATION('o', 5)), \
    FST::NODE(1, FST::RELATION('o', 6)), \
    FST::NODE(1, FST::RELATION('s', 7)), \
    FST::NODE(1, FST::RELATION('e', 8)), \
    FST::NODE(1, FST::RELATION('>', 9)), \
    FST::NODE()

// ---------- идентификатор: буква { буква | цифра } ----------
// 0 --буква--> 1 или 2;  1 --буква|цифра--> 1 или 2;  2 — конечное состояние
#define FST_ID 3, \
    FST::NODE(52, LETTERS(1), LETTERS(2)), \
    FST::NODE(72, LETTERS(1), DIGITS(1), LETTERS(2), DIGITS(2)), \
    FST::NODE()

// ---------- целочисленный литерал: 0 | цифра1..9 { цифра } ----------
// 0 --'0'--> 2;  0 --1..9--> 1 или 2;  1 --0..9--> 1 или 2;  2 — конечное состояние
#define FST_INTLIT 3, \
    FST::NODE(19, FST::RELATION('0', 2), NZDIGITS(1), NZDIGITS(2)), \
    FST::NODE(20, DIGITS(1), DIGITS(2)), \
    FST::NODE()

// ---------- границы инструкции, разделители и знаки операций ----------
#define FST_TAGOPEN 2, FST::NODE(1, FST::RELATION('<', 1)), FST::NODE()
#define FST_TAGCLOSE 2, FST::NODE(1, FST::RELATION('>', 1)), FST::NODE()
#define FST_ASSIGN 2, FST::NODE(1, FST::RELATION('=', 1)), FST::NODE()
#define FST_COLON 2, FST::NODE(1, FST::RELATION(':', 1)), FST::NODE()
#define FST_COMMA 2, FST::NODE(1, FST::RELATION(',', 1)), FST::NODE()
#define FST_LEFTHESIS 2, FST::NODE(1, FST::RELATION('(', 1)), FST::NODE()
#define FST_RIGHTHESIS 2, FST::NODE(1, FST::RELATION(')', 1)), FST::NODE()
#define FST_LBRACKET 2, FST::NODE(1, FST::RELATION('[', 1)), FST::NODE()
#define FST_RBRACKET 2, FST::NODE(1, FST::RELATION(']', 1)), FST::NODE()
#define FST_PLUS 2, FST::NODE(1, FST::RELATION('+', 1)), FST::NODE()
#define FST_MINUS 2, FST::NODE(1, FST::RELATION('-', 1)), FST::NODE()
#define FST_STAR 2, FST::NODE(1, FST::RELATION('*', 1)), FST::NODE()
#define FST_DIRSLASH 2, FST::NODE(1, FST::RELATION('/', 1)), FST::NODE()
#define FST_REMAINDER 2, FST::NODE(1, FST::RELATION('%', 1)), FST::NODE()
```

</details>

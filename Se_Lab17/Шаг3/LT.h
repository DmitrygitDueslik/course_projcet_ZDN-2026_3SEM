#pragma once
#define LEXEMA_FIXSIZE   1            // фиксированный размер лексемы
#define LT_MAXSIZE       4096         // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX    0xffffffff   // нет элемента таблицы идентификаторов

// ---- лексемы ZDN-2026 ----
#define LEX_TYPE        't'   // digit, letter, logic, text
#define LEX_ID          'i'   // идентификатор
#define LEX_LITERAL     'l'   // литерал
#define LEX_UNIT        'f'   // unit   (функция)
#define LEX_ACT         'a'   // act    (процедура)
#define LEX_ORIGIN      'm'   // origin (главный блок)
#define LEX_VAR         'd'   // var
#define LEX_SET         's'   // set
#define LEX_RUN         'x'   // run
#define LEX_SPIN        'w'   // spin
#define LEX_CHECK       'k'   // check
#define LEX_OTHER       'o'   // other
#define LEX_GIVE        'r'   // give
#define LEX_ASK         'g'   // ask
#define LEX_SHOW        'p'   // show
#define LEX_SHOWLINE    'e'   // showline
#define LEX_LOOP        'q'   // loop
#define LEX_FROM        'h'   // from
#define LEX_TO          'j'   // to
#define LEX_CHOOSE      'z'   // choose
#define LEX_WHEN        'v'   // when
#define LEX_COMPARE     'c'   // equal, noteq, less, more, lesseq, moreeq
#define LEX_LOGICOP     'b'   // and, or
#define LEX_NOT         'n'   // not
#define LEX_END_UNIT    'U'   // </unit>
#define LEX_END_ACT     'A'   // </act>
#define LEX_END_ORIGIN  'M'   // </origin>
#define LEX_END_SPIN    'W'   // </spin>
#define LEX_END_CHECK   'K'   // </check>
#define LEX_END_LOOP    'Q'   // </loop>
#define LEX_END_CHOOSE  'Z'   // </choose>
#define LEX_TAGOPEN     '<'
#define LEX_TAGCLOSE    '>'
#define LEX_LBRACKET    '['
#define LEX_RBRACKET    ']'
#define LEX_ASSIGN      '='
#define LEX_COLON       ':'
#define LEX_COMMA       ','
#define LEX_LEFTHESIS   '('
#define LEX_RIGHTHESIS  ')'
#define LEX_PLUS        '+'
#define LEX_MINUS       '-'
#define LEX_STAR        '*'
#define LEX_DIRSLASH    '/'
#define LEX_REMAINDER   '%'

namespace LT                       // таблица лексем
{
    // уточнение для лексем c и b (поле sub)
    enum OPCODE { OP_NONE = 0, OP_EQUAL, OP_NOTEQ, OP_LESS, OP_MORE, OP_LESSEQ, OP_MOREEQ, OP_AND, OP_OR };

    struct Entry                   // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];   // лексема
        int  sn;                       // номер строки в исходном тексте
        int  pos;                      // позиция в строке
        int  idxTI;                    // индекс в таблице идентификаторов или LT_TI_NULLIDX
        int  sub;                      // для t – тип данных (IT::IDDATATYPE), для c и b – OPCODE
    };

    struct LexTable                // экземпляр таблицы лексем
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    LexTable Create(int size);                  // создать таблицу лексем
    void Add(LexTable& lextable, Entry entry);  // добавить строку
    Entry GetEntry(LexTable& lextable, int n);  // получить строку
    void Delete(LexTable& lextable);            // удалить таблицу лексем
}

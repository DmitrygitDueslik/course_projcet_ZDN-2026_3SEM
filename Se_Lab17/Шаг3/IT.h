#pragma once
#define ID_MAXSIZE      8              // максимальная длина идентификатора
#define TI_MAXSIZE      4096           // максимальное количество строк в таблице идентификаторов
#define TI_INT_DEFAULT  0x00000000     // значение по умолчанию для digit и logic
#define TI_STR_DEFAULT  0x00           // значение по умолчанию для letter и text
#define TI_NULLIDX      0xffffffff     // нет элемента таблицы идентификаторов
#define TI_STR_MAXSIZE  255            // максимальная длина строкового литерала
#define TI_MAX_PARAMS   5              // максимальное количество параметров подпрограммы
#define TI_SCOPE_ORIGIN "origin"       // область видимости главного блока

namespace IT                           // таблица идентификаторов
{
    enum IDDATATYPE { NODEF = 0, DIGIT = 1, LETTER = 2, LOGIC = 3, TEXT = 4 };
    enum IDTYPE
    {
        V = 1,   // переменная
        F = 2,   // функция
        P = 3,   // параметр
        L = 4,   // литерал
        A = 5,   // массив
        R = 6,   // процедура
        N = 7    // встретился, но не объявлен (проверяет семантический анализ)
    };

    struct Entry                       // строка таблицы идентификаторов
    {
        int         idxfirstLE;                // индекс первой строки в таблице лексем (-1 у библиотечных)
        char        id[ID_MAXSIZE + 1];        // имя ("" у литералов)
        char        scope[ID_MAXSIZE + 1];     // область видимости: имя подпрограммы, "origin" или ""
        IDDATATYPE  iddatatype;                // тип данных
        IDTYPE      idtype;                    // вид идентификатора
        bool        lib;                       // функция стандартной библиотеки
        int         arrsize;                   // размер массива
        int         nparams;                   // количество параметров подпрограммы
        IDDATATYPE  ptype[TI_MAX_PARAMS];      // типы параметров (NODEF у size – массив)
        union
        {
            int vint;                          // digit, logic
            struct
            {
                unsigned char len;             // длина строки
                char str[TI_STR_MAXSIZE + 1];  // символы (letter – один символ)
            } vstr;
        } value;
    };

    struct IdTable                     // экземпляр таблицы идентификаторов
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    IdTable Create(int size);                                    // создать таблицу
    int Add(IdTable& idtable, Entry entry);                      // добавить строку, вернуть ее номер
    Entry GetEntry(IdTable& idtable, int n);                     // получить строку
    int IsId(IdTable& idtable, const char* id, const char* scope); // номер строки или TI_NULLIDX
    void Delete(IdTable& idtable);                               // удалить таблицу
    Entry NewEntry();                                            // пустая строка (все поля обнулены)
}

#include "stdafx.h"

namespace LT
{
    LexTable Create(int size)
    {
        LexTable lt;
        lt.maxsize = size;
        lt.size = 0;
        lt.table = new Entry[size];
        return lt;
    }

    void Add(LexTable& lextable, Entry entry)
    {
        if (lextable.size >= lextable.maxsize) throw ERROR_THROW_IN(120, entry.sn, entry.pos);
        lextable.table[lextable.size++] = entry;
    }

    Entry GetEntry(LexTable& lextable, int n)
    {
        return lextable.table[n];
    }

    void Delete(LexTable& lextable)
    {
        delete[] lextable.table;
        lextable.table = nullptr;
        lextable.size = lextable.maxsize = 0;
    }
}

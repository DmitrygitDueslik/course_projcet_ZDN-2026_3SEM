#include "stdafx.h"

namespace IT
{
    IdTable Create(int size)
    {
        IdTable it;
        it.maxsize = size;
        it.size = 0;
        it.table = new Entry[size];
        return it;
    }

    int Add(IdTable& idtable, Entry entry)
    {
        if (idtable.size >= idtable.maxsize) throw ERROR_THROW(121);
        idtable.table[idtable.size] = entry;
        return idtable.size++;
    }

    Entry GetEntry(IdTable& idtable, int n)
    {
        return idtable.table[n];
    }

    int IsId(IdTable& idtable, const char* id, const char* scope)
    {
        for (int i = 0; i < idtable.size; i++)
        {
            Entry& e = idtable.table[i];
            if (e.idtype == L) continue;
            if (strcmp(e.id, id) == 0 && strcmp(e.scope, scope) == 0)
                return i;
        }
        return (int)TI_NULLIDX;
    }

    void Delete(IdTable& idtable)
    {
        delete[] idtable.table;
        idtable.table = nullptr;
        idtable.size = idtable.maxsize = 0;
    }

    Entry NewEntry()
    {
        Entry e;
        memset(&e, 0, sizeof(Entry));
        e.idxfirstLE = -1;
        e.iddatatype = NODEF;
        e.idtype = N;
        return e;
    }
}

#include "stdafx.h"

namespace FST
{
	RELATION::RELATION ( char c, short ns )
	{
		symbol = c;
		nnode = (char)ns;
	}

	NODE::NODE ( )
	{
		n_relation = 0;
		relations = nullptr;
	}

	NODE::NODE ( short n, RELATION rel, ... )
	{
		n_relation = n;
		relations = new RELATION[n_relation];
		va_list args;
		va_start ( args, rel );
		relations[0] = rel;
		for ( short i = 1; i < n_relation; i++ )
			relations[i] = va_arg ( args, RELATION );
		va_end ( args );
	}
	// Вспомогательный конструктор для больших узлов (без перегрузки стека x86)
	NODE::NODE ( short n, RELATION* relArray )
	{
		n_relation = n;
		relations = new RELATION[n_relation];
		memcpy ( relations, relArray, sizeof ( RELATION ) * n );
	}

	FST::FST ( char* s, short ns, NODE n, ... )
	{
		string = s;
		position = 0;
		nstates = ns;
		nodes = new NODE[nstates];
		va_list args;
		va_start ( args, n );
		nodes[0] = n;
		for ( short i = 1; i < nstates; i++ )
			nodes[i] = va_arg ( args, NODE );
		va_end ( args );
		rstates = new short[nstates];
		memset ( rstates, 0xFF, sizeof ( short ) * nstates );
	}

	// разбор цепочки на двух массивах (лекция 10):
	// cur – состояния на текущем шаге, nxt – на следующем; в элементе хранится число разобранных символов
	bool execute ( FST& fst )
	{
		int n = fst.nstates;
		int len = (int)strlen ( fst.string );
		short* cur = new short[n];
		short* nxt = new short[n];

		cur[0] = 0;
		for ( int i = 1; i < n; i++ ) cur[i] = -1;

		fst.position = 0;
		while ( fst.position < len ) {
			char ch = fst.string[fst.position];
			for ( int i = 0; i < n; i++ ) nxt[i] = -1;

			bool anyActive = false;
			for ( int s = 0; s < n; s++ ) {
				if ( cur[s] == -1 ) continue;
				NODE& node = fst.nodes[s];
				for ( int r = 0; r < node.n_relation; r++ ) {
					if ( node.relations[r].symbol == ch ) {
						nxt[node.relations[r].nnode] = cur[s] + 1;
						anyActive = true;
					}
				}
			}
			short* tmp = cur; cur = nxt; nxt = tmp;
			fst.position++;
			if ( !anyActive ) break;
		}

		// результат копируем в rstates (массив из конструктора), временные массивы освобождаем
		memcpy ( fst.rstates, cur, sizeof ( short ) * n );
		delete[] cur;
		delete[] nxt;
		return fst.rstates[n - 1] == len;
	}
	// Конструктор по умолчанию для создания пустых объектов
	FST::FST ( )
	{
		string = nullptr;
		position = 0;
		nstates = 0;
		nodes = nullptr;
		rstates = nullptr;
	}
}
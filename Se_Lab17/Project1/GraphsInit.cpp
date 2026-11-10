#include "stdafx.h"
#include "Graphs.h"
#include <cstring>

namespace Lexer
{
	static char EMPTY[] = "";

	static const FST::RELATION g_symChars[] = { CHRCHARS ( 2 ) };       // 220 элементов
	static const FST::RELATION g_textChars[] = { STRCHARS ( 1 ), STRCHARS ( 2 ), FST::RELATION ( '"', 3 ) }; // 441 элемент

	// Глобальные объекты FST (определения для линковки)
	FST::FST fSymLit;
	FST::FST fTextLit;

	static bool initialized = false;

	void InitHeavyFSTs ( )
	{
		if ( initialized ) return;

		// --- fSymLit ---
		FST::NODE symNodes[4];
		symNodes[0] = FST::NODE ( 1, FST::RELATION ( '\'', 1 ) );
		symNodes[1] = FST::NODE ( 220, (FST::RELATION*)g_symChars ); // Новый конструктор!
		symNodes[2] = FST::NODE ( 1, FST::RELATION ( '\'', 3 ) );
		symNodes[3] = FST::NODE ( );

		fSymLit.string = EMPTY;
		fSymLit.position = 0;
		fSymLit.nstates = 4;
		fSymLit.nodes = new FST::NODE[4];
		memcpy ( fSymLit.nodes, symNodes, sizeof ( FST::NODE ) * 4 );
		fSymLit.rstates = new short[4];
		memset ( fSymLit.rstates, 0xFF, sizeof ( short ) * 4 );

		// --- fTextLit ---
		FST::NODE textNodes[4];
		textNodes[0] = FST::NODE ( 1, FST::RELATION ( '"', 1 ) );
		textNodes[1] = FST::NODE ( 441, (FST::RELATION*)g_textChars ); // Новый конструктор!
		textNodes[2] = FST::NODE ( 1, FST::RELATION ( '"', 3 ) );
		textNodes[3] = FST::NODE ( );

		fTextLit.string = EMPTY;
		fTextLit.position = 0;
		fTextLit.nstates = 4;
		fTextLit.nodes = new FST::NODE[4];
		memcpy ( fTextLit.nodes, textNodes, sizeof ( FST::NODE ) * 4 );
		fTextLit.rstates = new short[4];
		memset ( fTextLit.rstates, 0xFF, sizeof ( short ) * 4 );

		initialized = true;
	}

	// Автоинициализация перед main()
	struct AutoInit { AutoInit ( ) { InitHeavyFSTs ( ); } } autoInit;
}
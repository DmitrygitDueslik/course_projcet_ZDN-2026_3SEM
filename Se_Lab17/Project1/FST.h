#pragma once
#include "stdafx.h"
namespace FST
{
	struct RELATION
	{
		char symbol;
		char nnode;
		RELATION (
			char c = 0x00,
			short ns = NULL
		);
	};

	struct NODE
	{
		short n_relation;
		RELATION* relations;
		NODE ( );
		NODE (
			short n,
			RELATION rel, ...
		);
		NODE ( short n, RELATION* relArray );
	};

	struct FST
	{
		char* string;
		short position;
		short nstates;
		NODE* nodes;
		short* rstates;
		FST (
			char* s,
			short ns,
			NODE n, ...
		);
		FST ( );
	};
	bool execute (
		FST& fst
	);
};

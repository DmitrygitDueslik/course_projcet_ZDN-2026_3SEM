#include "Generator.h"
#include "PolishNotation.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace Generator
{
	struct Value
	{
		IT::IDDATATYPE type;
		int array;
	};

	struct State
	{
		const LT::LexTable& lt;
		const IT::IdTable& it;
		std::ostringstream body;
		std::ostringstream program;
		std::ostringstream data;
		std::vector<int> slots;
		int pos = 0;
		int label = 0;
		int frame = 0;
		int returnLabel = 0;
		bool textResult = false;
	};

	static char Lex ( const State& s, int shift = 0 )
	{
		int i = s.pos + shift;
		return i < s.lt.size ? s.lt.table[i].lexema[0] : '\0';
	}

	static bool Take ( State& s, char lexeme )
	{
		if ( Lex ( s ) != lexeme ) return false;
		s.pos++;
		return true;
	}

	static int Id ( const State& s )
	{
		return s.lt.table[s.pos].idxTI;
	}

	static int Label ( State& s )
	{
		return ++s.label;
	}

	static std::string Mark ( int number )
	{
		return "zdn_L" + std::to_string ( number );
	}

	static int Width ( IT::IDDATATYPE type )
	{
		switch ( type ) {
			case IT::LETTER: return 1;
			case IT::TEXT:   return TI_STR_MAXSIZE + 1;
			default:         return 4;
		}
	}

	static int Reserve ( State& s, int bytes )
	{
		s.frame += (bytes + 3) & ~3;
		return -s.frame;
	}

	static std::string Frame ( int offset )
	{
		return "[ebp" + std::string ( offset < 0 ? "" : "+" ) + std::to_string ( offset ) + "]";
	}

	static std::string Slot ( const State& s, int id )
	{
		if ( s.slots[id] != 0 ) return Frame ( s.slots[id] );
		return "[zdn_v" + std::to_string ( id ) + "]";
	}

	static int Number ( const IT::Entry& value )
	{
		return value.iddatatype == IT::LETTER ? (unsigned char)value.value.vstr.str[0] : value.value.vint;
	}

	static void Literal ( State& s, int id )
	{
		const IT::Entry& value = s.it.table[id];
		if ( value.iddatatype == IT::TEXT ) s.body << "    push OFFSET zdn_text" << id << '\n';
		else s.body << "    push " << Number ( value ) << '\n';
	}

	static void Load ( State& s, IT::IDDATATYPE type )
	{
		switch ( type ) {
			case IT::LETTER: s.body << "    movzx eax, BYTE PTR [edx]\n"; break;
			case IT::TEXT:   s.body << "    mov eax, edx\n"; break;
			default:         s.body << "    mov eax, DWORD PTR [edx]\n"; break;
		}
	}

	static void Store ( State& s, IT::IDDATATYPE type )
	{
		switch ( type ) {
			case IT::LETTER: s.body << "    mov BYTE PTR [edx], al\n"; break;
			case IT::TEXT:   s.body << "    call zdn_copy_text\n"; break;
			default:         s.body << "    mov DWORD PTR [edx], eax\n"; break;
		}
	}

	static void Index ( State& s, int id )
	{
		const IT::Entry& array = s.it.table[id];
		s.body << "    cmp eax, 0\n    jl zdn_bad_index\n"
			<< "    cmp eax, " << array.arrsize << "\n    jge zdn_bad_index\n"
			<< "    lea edx, [edx+eax*" << Width ( array.iddatatype ) << "]\n";
	}

	static void Arguments ( State& s, int count )
	{
		for ( int i = 0; i < count / 2; i++ ) {
			int left = i * 4;
			int right = (count - i - 1) * 4;
			s.body << "    mov eax, [esp+" << left << "]\n"
				<< "    mov ecx, [esp+" << right << "]\n"
				<< "    mov [esp+" << left << "], ecx\n"
				<< "    mov [esp+" << right << "], eax\n";
		}
	}

	static void Call ( State& s, int id, int count )
	{
		const IT::Entry& fn = s.it.table[id];
		Arguments ( s, count );
		if ( fn.lib ) {
			s.body << "    call " << fn.id << '\n';
			switch ( fn.iddatatype ) {
				case IT::LETTER: s.body << "    movzx eax, al\n"; break;
				case IT::TEXT:
					s.body << "    lea edx, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) )
						<< "\n    call zdn_copy_text\n";
					break;
				default: break;
			}
			return;
		}
		if ( fn.iddatatype == IT::TEXT ) {
			s.body << "    lea eax, " << Frame ( Reserve ( s, Width ( IT::TEXT ) ) ) << "\n    push eax\n";
		}
		s.body << "    call zdn_fn" << id << '\n';
	}

	static bool Binary ( State& s, char op, int sub, Value left, Value& result )
	{
		s.body << "    pop ecx\n    pop eax\n";
		result = { left.type, -1 };
		switch ( op ) {
			case LEX_PLUS:  s.body << "    add eax, ecx\n"; break;
			case LEX_MINUS: s.body << "    sub eax, ecx\n"; break;
			case LEX_STAR:  s.body << "    imul eax, ecx\n"; break;
			case LEX_DIRSLASH:
			case LEX_REMAINDER: {
					int divide = Label ( s );
					int done = Label ( s );
					s.body << "    test ecx, ecx\n    jz zdn_divide_zero\n"
						<< "    cmp eax, 80000000h\n    jne " << Mark ( divide )
						<< "\n    cmp ecx, -1\n    jne " << Mark ( divide ) << '\n';
					if ( op == LEX_REMAINDER ) s.body << "    xor eax, eax\n";
					s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( divide )
						<< ":\n    cdq\n    idiv ecx\n";
					if ( op == LEX_REMAINDER ) s.body << "    mov eax, edx\n";
					s.body << Mark ( done ) << ":\n";
					break;
				}
			case LEX_LOGICOP:
				s.body << (sub == LT::OP_AND ? "    and eax, ecx\n" : "    or eax, ecx\n");
				break;
			case LEX_COMPARE: {
					result = { IT::LOGIC, -1 };
					if ( left.type == IT::TEXT ) {
						s.body << "    invoke EqualText, eax, ecx\n";
						if ( sub == LT::OP_NOTEQ ) s.body << "    xor eax, 1\n";
						break;
					}
					s.body << "    cmp eax, ecx\n";
					switch ( sub ) {
						case LT::OP_EQUAL:  s.body << "    sete al\n"; break;
						case LT::OP_NOTEQ:  s.body << "    setne al\n"; break;
						case LT::OP_LESS:   s.body << "    setl al\n"; break;
						case LT::OP_MORE:   s.body << "    setg al\n"; break;
						case LT::OP_LESSEQ: s.body << "    setle al\n"; break;
						case LT::OP_MOREEQ: s.body << "    setge al\n"; break;
						default: return false;
					}
					s.body << "    movzx eax, al\n";
					break;
				}
			default: return false;
		}
		s.body << "    push eax\n";
		return true;
	}

	static bool Expression ( State& s, IT::IDDATATYPE& type )
	{
		std::vector<Value> stack;
		for ( ; s.pos < s.lt.size; s.pos++ ) {
			char lex = Lex ( s );
			const LT::Entry& token = s.lt.table[s.pos];
			switch ( lex ) {
				case LEX_TAGCLOSE: case LEX_TO: case LEX_COMMA: case LEX_RBRACKET: case LEX_RIGHTHESIS:
					if ( stack.size ( ) != 1 || stack.back ( ).array >= 0 ) return false;
					type = stack.back ( ).type;
					return true;
				case LEX_FILLER: break;
				case LEX_LITERAL:
					Literal ( s, Id ( s ) );
					stack.push_back ( { s.it.table[Id ( s )].iddatatype, -1 } );
					break;
				case LEX_ID: {
						int id = Id ( s );
						const IT::Entry& entry = s.it.table[id];
						switch ( entry.idtype ) {
							case IT::F: {
									if ( Lex ( s, 1 ) != LEX_CALLMARK ) return false;
									int count = s.lt.table[++s.pos].sub;
									if ( count < 0 || count > ( int )stack.size ( ) || count != entry.nparams ) return false;
									if ( entry.lib && std::strcmp ( entry.id, "size" ) == 0 ) {
										if ( count != 1 || stack.back ( ).array < 0 ) return false;
										s.body << "    add esp, 4\n    mov eax, "
											<< s.it.table[stack.back ( ).array].arrsize << '\n';
									}
									else Call ( s, id, count );
									stack.resize ( stack.size ( ) - count );
									stack.push_back ( { entry.iddatatype, -1 } );
									s.body << "    push eax\n";
									break;
								}
							case IT::A:
								s.body << "    lea edx, " << Slot ( s, id ) << "\n    push edx\n";
								stack.push_back ( { entry.iddatatype, id } );
								break;
							case IT::V:
							case IT::P:
								s.body << "    lea edx, " << Slot ( s, id ) << '\n';
								Load ( s, entry.iddatatype );
								s.body << "    push eax\n";
								stack.push_back ( { entry.iddatatype, -1 } );
								break;
							default: return false;
						}
						break;
					}
				case LEX_CALLMARK: {
						if ( token.sub != 1 || stack.size ( ) < 2 ) return false;
						stack.pop_back ( );
						Value array = stack.back ( );
						if ( array.array < 0 ) return false;
						s.body << "    pop eax\n    pop edx\n";
						Index ( s, array.array );
						Load ( s, array.type );
						s.body << "    push eax\n";
						stack.back ( ).array = -1;
						break;
					}
				case LEX_NOT:
					if ( stack.empty ( ) ) return false;
					s.body << "    xor DWORD PTR [esp], 1\n";
					break;
				default: {
						if ( stack.size ( ) < 2 ) return false;
						stack.pop_back ( );
						Value left = stack.back ( );
						if ( !Binary ( s, lex, token.sub, left, stack.back ( ) ) ) return false;
						break;
					}
			}
		}
		return false;
	}

	static bool Evaluate ( State& s, char end )
	{
		IT::IDDATATYPE type;
		return Expression ( s, type ) && Take ( s, end );
	}

	static bool Statement ( State& s );

	static bool Body ( State& s, char end )
	{
		while ( Lex ( s ) != end && !(Lex ( s ) == LEX_TAGOPEN &&
			(Lex ( s, 1 ) == LEX_OTHER || Lex ( s, 1 ) == LEX_WHEN)) )
			if ( !Statement ( s ) ) return false;
		return true;
	}

	static bool Statement ( State& s )
	{
		if ( !Take ( s, LEX_TAGOPEN ) ) return false;
		char instruction = Lex ( s );
		s.pos++;
		switch ( instruction ) {
			case LEX_VAR: {
					if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
					int id = Id ( s );
					s.pos++;
					const IT::Entry& v = s.it.table[id];
					if ( Take ( s, LEX_LBRACKET ) ) {
						if ( !Take ( s, LEX_LITERAL ) || !Take ( s, LEX_RBRACKET ) ) return false;
						int bytes = Width ( v.iddatatype ) * v.arrsize;
						int again = Label ( s );
						s.body << "    lea edx, " << Slot ( s, id ) << "\n    mov ecx, " << bytes
							<< "\n" << Mark ( again ) << ":\n    mov BYTE PTR [edx], 0\n"
							"    inc edx\n    dec ecx\n    jnz " << Mark ( again ) << '\n';
						return Take ( s, LEX_TAGCLOSE );
					}
					if ( Take ( s, LEX_ASSIGN ) ) {
						if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
						s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
						Store ( s, v.iddatatype );
						return true;
					}
					s.body << "    mov " << (Width ( v.iddatatype ) == 4 ? "DWORD" : "BYTE")
						<< " PTR " << Slot ( s, id ) << ", 0\n";
					return Take ( s, LEX_TAGCLOSE );
				}
			case LEX_SET:
			case LEX_ASK: {
					if ( Lex ( s ) != LEX_ID ) return false;
					int id = Id ( s );
					s.pos++;
					IT::IDDATATYPE type = s.it.table[id].iddatatype;
					if ( Take ( s, LEX_LBRACKET ) ) {
						if ( !Evaluate ( s, LEX_RBRACKET ) ) return false;
						s.body << "    pop eax\n    lea edx, " << Slot ( s, id ) << '\n';
						Index ( s, id );
					}
					else s.body << "    lea edx, " << Slot ( s, id ) << '\n';

					if ( instruction == LEX_SET ) {
						s.body << "    push edx\n";
						if ( !Take ( s, LEX_ASSIGN ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
						s.body << "    pop eax\n    pop edx\n";
						Store ( s, type );
						return true;
					}
					switch ( type ) {
						case IT::DIGIT:  s.body << "    push edx\n    invoke InDigit\n    pop edx\n    mov [edx], eax\n"; break;
						case IT::LETTER: s.body << "    push edx\n    invoke InLetter\n    pop edx\n    mov [edx], al\n"; break;
						case IT::TEXT:   s.body << "    invoke InText, edx\n"; break;
						default: return false;
					}
					return Take ( s, LEX_TAGCLOSE );
				}
			case LEX_SHOW:
			case LEX_SHOWLINE: {
					IT::IDDATATYPE type;
					if ( !Expression ( s, type ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
					s.body << "    pop eax\n";
					switch ( type ) {
						case IT::DIGIT:  s.body << "    invoke OutDigit, eax\n"; break;
						case IT::LETTER: s.body << "    invoke OutLetter, eax\n"; break;
						case IT::LOGIC:  s.body << "    invoke OutLogic, eax\n"; break;
						case IT::TEXT:   s.body << "    invoke OutText, eax\n"; break;
						default: return false;
					}
					if ( instruction == LEX_SHOWLINE ) s.body << "    invoke OutLine\n";
					return true;
				}
			case LEX_RUN: {
					if ( Lex ( s ) != LEX_ID ) return false;
					int id = Id ( s );
					s.pos++;
					if ( !Take ( s, LEX_LEFTHESIS ) ) return false;
					int count = 0;
					if ( Lex ( s ) != LEX_RIGHTHESIS ) {
						do {
							IT::IDDATATYPE type;
							if ( !Expression ( s, type ) ) return false;
							count++;
						} while ( Take ( s, LEX_COMMA ) );
					}
					if ( !Take ( s, LEX_RIGHTHESIS ) || !Take ( s, LEX_TAGCLOSE ) ) return false;
					Call ( s, id, count );
					return true;
				}
			case LEX_GIVE:
				if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
				s.body << "    pop eax\n";
				if ( s.textResult ) s.body << "    mov edx, [ebp+8]\n    call zdn_copy_text\n";
				s.body << "    jmp " << Mark ( s.returnLabel ) << '\n';
				return true;
			case LEX_SPIN: {
					int again = Label ( s );
					int done = Label ( s );
					s.body << Mark ( again ) << ":\n";
					if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
					s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( done ) << '\n';
					if ( !Body ( s, LEX_END_SPIN ) || !Take ( s, LEX_END_SPIN ) ) return false;
					s.body << "    jmp " << Mark ( again ) << '\n' << Mark ( done ) << ":\n";
					return true;
				}
			case LEX_CHECK: {
					int otherwise = Label ( s );
					int done = Label ( s );
					if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
					s.body << "    pop eax\n    test eax, eax\n    jz " << Mark ( otherwise ) << '\n';
					if ( !Body ( s, LEX_END_CHECK ) ) return false;
					s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( otherwise ) << ":\n";
					if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
						s.pos += 2;
						if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHECK ) ) return false;
					}
					s.body << Mark ( done ) << ":\n";
					return Take ( s, LEX_END_CHECK );
				}
			case LEX_LOOP: {
					if ( Lex ( s ) != LEX_ID ) return false;
					int id = Id ( s );
					s.pos++;
					if ( !Take ( s, LEX_FROM ) || !Evaluate ( s, LEX_TO ) || !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
					std::string limit = Frame ( Reserve ( s, 4 ) );
					std::string counter = Slot ( s, id );
					int again = Label ( s );
					int done = Label ( s );
					s.body << "    pop ecx\n    pop eax\n    mov " << limit << ", ecx\n"
						<< "    mov " << counter << ", eax\n" << Mark ( again ) << ":\n"
						<< "    mov eax, " << counter << "\n    cmp eax, " << limit
						<< "\n    jg " << Mark ( done ) << '\n';
					if ( !Body ( s, LEX_END_LOOP ) || !Take ( s, LEX_END_LOOP ) ) return false;
					s.body << "    mov eax, " << counter << "\n    cmp eax, " << limit << "\n    je "
						<< Mark ( done ) << "\n    inc DWORD PTR " << counter << "\n    jmp "
						<< Mark ( again ) << '\n' << Mark ( done ) << ":\n";
					return true;
				}
			case LEX_CHOOSE: {
					if ( !Evaluate ( s, LEX_TAGCLOSE ) ) return false;
					std::string value = Frame ( Reserve ( s, 4 ) );
					s.body << "    pop eax\n    mov " << value << ", eax\n";
					int done = Label ( s );
					while ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_WHEN ) {
						s.pos += 2;
						if ( Lex ( s ) != LEX_LITERAL ) return false;
						int key = Number ( s.it.table[Id ( s )] );
						s.pos++;
						int next = Label ( s );
						s.body << "    cmp DWORD PTR " << value << ", " << key << "\n    jne " << Mark ( next ) << '\n';
						if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
						s.body << "    jmp " << Mark ( done ) << '\n' << Mark ( next ) << ":\n";
					}
					if ( Lex ( s ) == LEX_TAGOPEN && Lex ( s, 1 ) == LEX_OTHER ) {
						s.pos += 2;
						if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, LEX_END_CHOOSE ) ) return false;
					}
					s.body << Mark ( done ) << ":\n";
					return Take ( s, LEX_END_CHOOSE );
				}
			default: return false;
		}
	}

	static bool Block ( State& s )
	{
		if ( !Take ( s, LEX_TAGOPEN ) ) return false;
		char block = Lex ( s );
		s.pos++;
		if ( block != LEX_ORIGIN && block != LEX_UNIT && block != LEX_ACT ) return false;
		bool main = block == LEX_ORIGIN;
		s.body.str ( "" );
		s.body.clear ( );
		s.slots.assign ( s.it.size, 0 );
		s.frame = 0;
		s.returnLabel = Label ( s );
		s.textResult = false;
		int function = -1;
		int bytes = 0;

		if ( !main ) {
			if ( block == LEX_UNIT && !Take ( s, LEX_TYPE ) ) return false;
			if ( Lex ( s ) != LEX_ID ) return false;
			function = Id ( s );
			s.pos++;
			const IT::Entry& fn = s.it.table[function];
			s.textResult = block == LEX_UNIT && fn.iddatatype == IT::TEXT;
			bytes = s.textResult ? 4 : 0;
			for ( int i = 0; i < s.it.size; i++ ) {
				const IT::Entry& local = s.it.table[i];
				if ( (local.idtype == IT::V || local.idtype == IT::A) && std::strcmp ( local.scope, fn.id ) == 0 )
					s.slots[i] = Reserve ( s, Width ( local.iddatatype ) * (local.idtype == IT::A ? local.arrsize : 1) );
			}
			if ( Take ( s, LEX_COLON ) ) {
				do {
					if ( !Take ( s, LEX_TYPE ) || Lex ( s ) != LEX_ID ) return false;
					int param = Id ( s );
					s.pos++;
					if ( s.it.table[param].iddatatype == IT::TEXT ) {
						s.slots[param] = Reserve ( s, Width ( IT::TEXT ) );
						s.body << "    mov eax, " << Frame ( 8 + bytes ) << "\n    lea edx, "
							<< Slot ( s, param ) << "\n    call zdn_copy_text\n";
					}
					else s.slots[param] = 8 + bytes;
					bytes += 4;
				} while ( Take ( s, LEX_COMMA ) );
			}
		}

		char end = main ? LEX_END_ORIGIN : block == LEX_UNIT ? LEX_END_UNIT : LEX_END_ACT;
		if ( !Take ( s, LEX_TAGCLOSE ) || !Body ( s, end ) || !Take ( s, end ) ) return false;
		if ( main ) s.program << "\nmain PROC C\n";
		else s.program << "\nzdn_fn" << function << " LABEL NEAR\n";
		s.program << "    push ebp\n    mov ebp, esp\n";
		if ( s.frame > 0 ) {
			int init = Label ( s );
			s.program << "    mov ecx, " << s.frame / 4 << "\n" << Mark ( init )
				<< ":\n    push 0\n    dec ecx\n    jnz " << Mark ( init ) << '\n';
		}
		s.program << s.body.str ( );
		if ( s.textResult )
			s.program << "    mov eax, [ebp+8]\n    mov BYTE PTR [eax], 0\n";
		else s.program << "    xor eax, eax\n";
		s.program << Mark ( s.returnLabel ) << ":\n    mov esp, ebp\n    pop ebp\n    ret";
		if ( bytes != 0 ) s.program << ' ' << bytes;
		s.program << '\n';
		if ( main ) s.program << "main ENDP\n";
		return true;
	}

	static void Preamble ( State& s )
	{
		s.data << ".586\n.model flat, stdcall\noption casemap:none\noption nokeyword:<LENGTH>\n\n"
			"OutDigit PROTO STDCALL :DWORD\nOutLetter PROTO STDCALL :DWORD\n"
			"OutLogic PROTO STDCALL :DWORD\nOutText PROTO STDCALL :DWORD\nOutLine PROTO STDCALL\n"
			"InDigit PROTO STDCALL\nInLetter PROTO STDCALL\nInText PROTO STDCALL :DWORD\n"
			"EqualText PROTO STDCALL :DWORD, :DWORD\n"
			"ZDNDivideByZero PROTO STDCALL\nZDNRuntimeIndexError PROTO STDCALL\n";
		for ( int i = 0; i < s.it.size; i++ ) {
			const IT::Entry& fn = s.it.table[i];
			if ( !fn.lib || std::strcmp ( fn.id, "size" ) == 0 ) continue;
			s.data << fn.id << " PROTO STDCALL";
			for ( int n = 0; n < fn.nparams; n++ ) s.data << (n ? ", :DWORD" : " :DWORD");
			s.data << '\n';
		}
		s.data << "\n.const\n";
		for ( int i = 0; i < s.it.size; i++ ) {
			const IT::Entry& e = s.it.table[i];
			if ( e.idtype != IT::L || e.iddatatype != IT::TEXT ) continue;
			s.data << "zdn_text" << i << " BYTE ";
			const int len = e.value.vstr.len;

			if ( len == 0 ) {
				s.data << "0\n";
				continue;
			}

			const int chunkSize = 80;
			for ( int offset = 0; offset < len; offset += chunkSize ) {
				const int remaining = len - offset;
				const int count = remaining > chunkSize ? chunkSize : remaining;

				if ( offset != 0 ) s.data << "    BYTE ";

				s.data << '"';
				s.data.write ( e.value.vstr.str + offset, count );
				s.data << '"';
				s.data << (count == remaining ? ", 0\n" : "\n");
			}
		}
		s.data << "\n.data\n";
		for ( int i = 0; i < s.it.size; i++ ) {
			const IT::Entry& e = s.it.table[i];
			if ( (e.idtype != IT::V && e.idtype != IT::A) || std::strcmp ( e.scope, TI_SCOPE_ORIGIN ) != 0 ) continue;
			int width = Width ( e.iddatatype );
			int count = e.idtype == IT::A ? e.arrsize : 1;
			s.data << "zdn_v" << i << (width == 4 ? " SDWORD " : " BYTE ")
				<< (width == 4 ? count : width * count) << " DUP (0)\n";
		}
		s.data << "\n.code\n"
			"zdn_copy_text LABEL NEAR\n    push edx\n"
			"zdn_copy_next:\n    mov cl, [eax]\n    mov [edx], cl\n    inc eax\n    inc edx\n"
			"    test cl, cl\n    jnz zdn_copy_next\n    pop eax\n    ret\n"
			"zdn_divide_zero LABEL NEAR\n    invoke ZDNDivideByZero\n    int 3\n"
			"zdn_bad_index LABEL NEAR\n    invoke ZDNRuntimeIndexError\n    int 3\n";
	}

	Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath )
	{
		State s{ lt, it };
		Preamble ( s );
		while ( s.pos < lt.size )
			if ( !Block ( s ) ) return Unsupported;
		std::ofstream out ( outPath );
		if ( !out ) return CannotWrite;
		out << s.data.str ( ) << s.program.str ( ) << "\nEND\n";
		out.close ( );
		return out ? Success : CannotWrite;
	}
}
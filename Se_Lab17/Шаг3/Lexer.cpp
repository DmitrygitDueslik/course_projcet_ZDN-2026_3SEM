#include "stdafx.h"
#include "Graphs.h"

namespace Lexer
{
    static char EMPTY[] = "";

    // ---------------- конечные автоматы ----------------
    // создаются один раз при запуске программы
    static FST::FST fDigit(EMPTY, FST_DIGIT),       fLetter(EMPTY, FST_LETTER),
                    fLogic(EMPTY, FST_LOGIC),       fText(EMPTY, FST_TEXT),
                    fUnit(EMPTY, FST_UNIT),         fAct(EMPTY, FST_ACT),
                    fOrigin(EMPTY, FST_ORIGIN),     fVar(EMPTY, FST_VAR),
                    fSet(EMPTY, FST_SET),           fRun(EMPTY, FST_RUN),
                    fSpin(EMPTY, FST_SPIN),         fCheck(EMPTY, FST_CHECK),
                    fOther(EMPTY, FST_OTHER),       fGive(EMPTY, FST_GIVE),
                    fAsk(EMPTY, FST_ASK),           fShow(EMPTY, FST_SHOW),
                    fShowline(EMPTY, FST_SHOWLINE), fLoop(EMPTY, FST_LOOP),
                    fFrom(EMPTY, FST_FROM),         fTo(EMPTY, FST_TO),
                    fChoose(EMPTY, FST_CHOOSE),     fWhen(EMPTY, FST_WHEN),
                    fTrue(EMPTY, FST_TRUE),         fFalse(EMPTY, FST_FALSE),
                    fEqual(EMPTY, FST_EQUAL),       fNoteq(EMPTY, FST_NOTEQ),
                    fLess(EMPTY, FST_LESS),         fMore(EMPTY, FST_MORE),
                    fLesseq(EMPTY, FST_LESSEQ),     fMoreeq(EMPTY, FST_MOREEQ),
                    fAnd(EMPTY, FST_AND),           fOr(EMPTY, FST_OR),
                    fNot(EMPTY, FST_NOT),
                    fEndUnit(EMPTY, FST_ENDUNIT),   fEndAct(EMPTY, FST_ENDACT),
                    fEndOrigin(EMPTY, FST_ENDORIGIN), fEndSpin(EMPTY, FST_ENDSPIN),
                    fEndCheck(EMPTY, FST_ENDCHECK), fEndLoop(EMPTY, FST_ENDLOOP),
                    fEndChoose(EMPTY, FST_ENDCHOOSE),
                    fId(EMPTY, FST_ID),             fIntLit(EMPTY, FST_INTLIT),
                    fSymLit(EMPTY, FST_SYMLIT),     fTextLit(EMPTY, FST_TEXTLIT),
                    fTagOpen(EMPTY, FST_TAGOPEN),   fTagClose(EMPTY, FST_TAGCLOSE),
                    fAssign(EMPTY, FST_ASSIGN),     fColon(EMPTY, FST_COLON),
                    fComma(EMPTY, FST_COMMA),       fLeftHesis(EMPTY, FST_LEFTHESIS),
                    fRightHesis(EMPTY, FST_RIGHTHESIS), fLBracket(EMPTY, FST_LBRACKET),
                    fRBracket(EMPTY, FST_RBRACKET), fPlus(EMPTY, FST_PLUS),
                    fMinus(EMPTY, FST_MINUS),       fStar(EMPTY, FST_STAR),
                    fDirSlash(EMPTY, FST_DIRSLASH), fRemainder(EMPTY, FST_REMAINDER);

    struct Rule { FST::FST* fst; char lexema; int sub; };

    // ключевые слова (порядок важен: ключевые слова проверяются раньше идентификатора)
    static Rule WORDS[] = {
        { &fDigit, LEX_TYPE, IT::DIGIT },   { &fLetter, LEX_TYPE, IT::LETTER },
        { &fLogic, LEX_TYPE, IT::LOGIC },   { &fText, LEX_TYPE, IT::TEXT },
        { &fUnit, LEX_UNIT, 0 },            { &fAct, LEX_ACT, 0 },
        { &fOrigin, LEX_ORIGIN, 0 },        { &fVar, LEX_VAR, 0 },
        { &fSet, LEX_SET, 0 },              { &fRun, LEX_RUN, 0 },
        { &fSpin, LEX_SPIN, 0 },            { &fCheck, LEX_CHECK, 0 },
        { &fOther, LEX_OTHER, 0 },          { &fGive, LEX_GIVE, 0 },
        { &fAsk, LEX_ASK, 0 },              { &fShow, LEX_SHOW, 0 },
        { &fShowline, LEX_SHOWLINE, 0 },    { &fLoop, LEX_LOOP, 0 },
        { &fFrom, LEX_FROM, 0 },            { &fTo, LEX_TO, 0 },
        { &fChoose, LEX_CHOOSE, 0 },        { &fWhen, LEX_WHEN, 0 },
        { &fEqual, LEX_COMPARE, LT::OP_EQUAL },   { &fNoteq, LEX_COMPARE, LT::OP_NOTEQ },
        { &fLess, LEX_COMPARE, LT::OP_LESS },     { &fMore, LEX_COMPARE, LT::OP_MORE },
        { &fLesseq, LEX_COMPARE, LT::OP_LESSEQ }, { &fMoreeq, LEX_COMPARE, LT::OP_MOREEQ },
        { &fAnd, LEX_LOGICOP, LT::OP_AND },       { &fOr, LEX_LOGICOP, LT::OP_OR },
        { &fNot, LEX_NOT, 0 }
    };
    // закрывающие инструкции
    static Rule ENDS[] = {
        { &fEndUnit, LEX_END_UNIT, 0 },     { &fEndAct, LEX_END_ACT, 0 },
        { &fEndOrigin, LEX_END_ORIGIN, 0 }, { &fEndSpin, LEX_END_SPIN, 0 },
        { &fEndCheck, LEX_END_CHECK, 0 },   { &fEndLoop, LEX_END_LOOP, 0 },
        { &fEndChoose, LEX_END_CHOOSE, 0 }
    };
    // односимвольные лексемы: лексема совпадает с символом
    static Rule SYMBOLS[] = {
        { &fTagOpen, LEX_TAGOPEN, 0 },      { &fTagClose, LEX_TAGCLOSE, 0 },
        { &fAssign, LEX_ASSIGN, 0 },        { &fColon, LEX_COLON, 0 },
        { &fComma, LEX_COMMA, 0 },          { &fLeftHesis, LEX_LEFTHESIS, 0 },
        { &fRightHesis, LEX_RIGHTHESIS, 0 },{ &fLBracket, LEX_LBRACKET, 0 },
        { &fRBracket, LEX_RBRACKET, 0 },    { &fPlus, LEX_PLUS, 0 },
        { &fMinus, LEX_MINUS, 0 },          { &fStar, LEX_STAR, 0 },
        { &fDirSlash, LEX_DIRSLASH, 0 },    { &fRemainder, LEX_REMAINDER, 0 }
    };

    static bool check(FST::FST& fst, char* str)
    {
        fst.string = str;
        return FST::execute(fst);
    }

    static const Rule* find(Rule* rules, int count, char* str)
    {
        for (int k = 0; k < count; k++)
            if (check(*rules[k].fst, str)) return &rules[k];
        return nullptr;
    }

    // копирование имени длиной не больше ID_MAXSIZE (без strcpy – он запрещен проверками SDL)
    static void copyStr(char* dst, const char* src)
    {
        int k = 0;
        while (k < ID_MAXSIZE && src[k] != '\0') { dst[k] = src[k]; k++; }
        dst[k] = '\0';
    }

    // ---------------- функции стандартной библиотеки ----------------
    struct LibFunc { const char* name; IT::IDDATATYPE type; int n; IT::IDDATATYPE p1, p2; };
    static const LibFunc LIB[] = {
        { "random",   IT::DIGIT,  1, IT::DIGIT, IT::NODEF },
        { "absolute", IT::DIGIT,  1, IT::DIGIT, IT::NODEF },
        { "min",      IT::DIGIT,  2, IT::DIGIT, IT::DIGIT },
        { "max",      IT::DIGIT,  2, IT::DIGIT, IT::DIGIT },
        { "power",    IT::DIGIT,  2, IT::DIGIT, IT::DIGIT },
        { "code",     IT::DIGIT,  1, IT::LETTER, IT::NODEF },
        { "sign",     IT::LETTER, 1, IT::DIGIT, IT::NODEF },
        { "length",   IT::DIGIT,  1, IT::TEXT, IT::NODEF },
        { "symbolat", IT::LETTER, 2, IT::TEXT, IT::DIGIT },
        { "concat",   IT::TEXT,   2, IT::TEXT, IT::TEXT },
        { "size",     IT::DIGIT,  1, IT::NODEF, IT::NODEF }   // параметр – массив любого типа
    };

    static void addLibrary(IT::IdTable& it)
    {
        for (const LibFunc& f : LIB)
        {
            IT::Entry e = IT::NewEntry();
            copyStr(e.id, f.name);
            e.idtype = IT::F;
            e.iddatatype = f.type;
            e.lib = true;
            e.nparams = f.n;
            e.ptype[0] = f.p1;
            e.ptype[1] = f.p2;
            IT::Add(it, e);
        }
    }

    // ---------------- вспомогательное ----------------
    static bool isLetter(unsigned char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
    static bool isDigit(unsigned char c)  { return c >= '0' && c <= '9'; }

    // литерал уже есть в таблице? (одинаковые литералы хранятся один раз)
    static int findLiteral(IT::IdTable& it, IT::IDDATATYPE type, int vint, const char* str, int len)
    {
        for (int i = 0; i < it.size; i++)
        {
            IT::Entry& e = it.table[i];
            if (e.idtype != IT::L || e.iddatatype != type) continue;
            if (type == IT::DIGIT || type == IT::LOGIC)
            {
                if (e.value.vint == vint) return i;
            }
            else if (e.value.vstr.len == len && memcmp(e.value.vstr.str, str, len) == 0)
                return i;
        }
        return (int)TI_NULLIDX;
    }

    static void addLexema(LT::LexTable& lt, char lexema, int line, int pos, int idx = (int)LT_TI_NULLIDX, int sub = 0)
    {
        LT::Entry e;
        e.lexema[0] = lexema;
        e.sn = line;
        e.pos = pos;
        e.idxTI = idx;
        e.sub = sub;
        LT::Add(lt, e);
    }

    // ---------------- лексический анализ ----------------
    void Scan(In::IN& in, LT::LexTable& lt, IT::IdTable& it)
    {
        unsigned char* text = in.text;
        int size = in.size;
        char buf[TI_STR_MAXSIZE + 64];

        addLibrary(it);

        char scope[ID_MAXSIZE + 1] = "";   // текущая область видимости
        int  curSub = -1;                  // строка ТИ текущей подпрограммы
        bool inHeader = false;             // внутри заголовка unit/act (до >)
        int  pendingVar = -1;              // только что объявленная переменная (может стать массивом)
        int  pendingSize = -1;             // массив, для которого ждем размер

        int i = 0, line = 1, lineStart = 0;
        while (i < size)
        {
            unsigned char c = text[i];
            int pos = i - lineStart + 1;

            if (c == IN_CODE_SEP) { line++; i++; lineStart = i; continue; }   // конец строки
            if (c == ' ') { i++; continue; }                                    // пробел

            // комментарий // до конца строки
            if (c == '/' && i + 1 < size && text[i + 1] == '/')
            {
                while (i < size && text[i] != IN_CODE_SEP) i++;
                continue;
            }

            int lexBefore = lt.size;

            // ---- закрывающая инструкция </имя> ----
            if (c == '<' && i + 1 < size && text[i + 1] == '/')
            {
                int j = i + 2, len = 2;
                buf[0] = '<'; buf[1] = '/';
                while (j < size && isLetter(text[j]) && len < 60) buf[len++] = (char)text[j++];
                if (j < size && text[j] == '>') { buf[len++] = '>'; j++; }
                buf[len] = '\0';
                const Rule* r = find(ENDS, sizeof(ENDS) / sizeof(Rule), buf);
                if (!r) throw ERROR_THROW_IN(122, line, pos);
                addLexema(lt, r->lexema, line, pos);
                if (r->lexema == LEX_END_UNIT || r->lexema == LEX_END_ACT || r->lexema == LEX_END_ORIGIN)
                {
                    scope[0] = '\0';
                    curSub = -1;
                }
                i = j;
            }
            // ---- слово: ключевое слово или идентификатор ----
            else if (isLetter(c))
            {
                int j = i, len = 0;
                while (j < size && (isLetter(text[j]) || isDigit(text[j])))
                {
                    if (len < 60) buf[len] = (char)text[j];
                    len++; j++;
                }
                buf[len < 60 ? len : 60] = '\0';

                const Rule* r = find(WORDS, sizeof(WORDS) / sizeof(Rule), buf);
                if (r)
                {
                    addLexema(lt, r->lexema, line, pos, (int)LT_TI_NULLIDX, r->sub);
                    if (r->lexema == LEX_ORIGIN && lt.size >= 2 && lt.table[lt.size - 2].lexema[0] == LEX_TAGOPEN)
                    {
                        copyStr(scope, TI_SCOPE_ORIGIN);
                        curSub = -1;
                    }
                }
                else if (check(fTrue, buf) || check(fFalse, buf))      // логический литерал
                {
                    int v = check(fTrue, buf) ? 1 : 0;
                    int idx = findLiteral(it, IT::LOGIC, v, nullptr, 0);
                    if (idx == (int)TI_NULLIDX)
                    {
                        IT::Entry e = IT::NewEntry();
                        e.idtype = IT::L;
                        e.iddatatype = IT::LOGIC;
                        e.value.vint = v;
                        e.idxfirstLE = lt.size;
                        idx = IT::Add(it, e);
                    }
                    addLexema(lt, LEX_LITERAL, line, pos, idx);
                }
                else if (check(fId, buf))                  // идентификатор
                {
                    if (len > ID_MAXSIZE) throw ERROR_THROW_IN(123, line, pos);

                    int n = lt.size;
                    char l1 = n >= 1 ? lt.table[n - 1].lexema[0] : 0;
                    char l2 = n >= 2 ? lt.table[n - 2].lexema[0] : 0;
                    IT::IDDATATYPE type = (l1 == LEX_TYPE) ? (IT::IDDATATYPE)lt.table[n - 1].sub : IT::NODEF;
                    int idx;

                    if (l1 == LEX_TYPE && l2 == LEX_UNIT)              // <unit тип ИМЯ
                    {
                        IT::Entry e = IT::NewEntry();
                        copyStr(e.id, buf);
                        e.idtype = IT::F;
                        e.iddatatype = type;
                        e.idxfirstLE = lt.size;
                        idx = IT::Add(it, e);
                        copyStr(scope, buf);
                        curSub = idx;
                        inHeader = true;
                    }
                    else if (l1 == LEX_ACT)                            // <act ИМЯ
                    {
                        IT::Entry e = IT::NewEntry();
                        copyStr(e.id, buf);
                        e.idtype = IT::R;
                        e.idxfirstLE = lt.size;
                        idx = IT::Add(it, e);
                        copyStr(scope, buf);
                        curSub = idx;
                        inHeader = true;
                    }
                    else if (l1 == LEX_TYPE && inHeader)              // параметр: тип ИМЯ
                    {
                        IT::Entry e = IT::NewEntry();
                        copyStr(e.id, buf);
                        copyStr(e.scope, scope);
                        e.idtype = IT::P;
                        e.iddatatype = type;
                        e.idxfirstLE = lt.size;
                        idx = IT::Add(it, e);
                        if (curSub >= 0)
                        {
                            IT::Entry& f = it.table[curSub];
                            if (f.nparams < TI_MAX_PARAMS) f.ptype[f.nparams] = type;
                            f.nparams++;
                        }
                    }
                    else if (l1 == LEX_TYPE && l2 == LEX_VAR)          // <var тип ИМЯ
                    {
                        IT::Entry e = IT::NewEntry();
                        copyStr(e.id, buf);
                        copyStr(e.scope, scope);
                        e.idtype = IT::V;
                        e.iddatatype = type;
                        e.idxfirstLE = lt.size;
                        idx = IT::Add(it, e);
                        pendingVar = idx;
                    }
                    else                                               // использование имени
                    {
                        idx = IT::IsId(it, buf, scope);                // в своей области
                        if (idx == (int)TI_NULLIDX)
                            idx = IT::IsId(it, buf, "");               // среди подпрограмм
                        if (idx == (int)TI_NULLIDX)                    // не объявлен
                        {
                            IT::Entry e = IT::NewEntry();
                            copyStr(e.id, buf);
                            copyStr(e.scope, scope);
                            e.idtype = IT::N;
                            e.idxfirstLE = lt.size;
                            idx = IT::Add(it, e);
                        }
                    }
                    addLexema(lt, LEX_ID, line, pos, idx);
                }
                else throw ERROR_THROW_IN(122, line, pos);             // например, заглавные буквы
                i = j;
            }
            // ---- целочисленный литерал ----
            else if (isDigit(c))
            {
                int j = i, len = 0;
                bool onlyDigits = true;
                while (j < size && (isDigit(text[j]) || isLetter(text[j])))
                {
                    if (!isDigit(text[j])) onlyDigits = false;
                    if (len < 60) buf[len] = (char)text[j];
                    len++; j++;
                }
                buf[len < 60 ? len : 60] = '\0';
                if (!onlyDigits) throw ERROR_THROW_IN(122, line, pos);
                if (len > 1 && buf[0] == '0') throw ERROR_THROW_IN(129, line, pos);
                if (len > 10 || (len == 10 && strcmp(buf, "2147483647") > 0)) throw ERROR_THROW_IN(128, line, pos);
                if (!check(fIntLit, buf)) throw ERROR_THROW_IN(122, line, pos);

                int v = atoi(buf);
                int idx = findLiteral(it, IT::DIGIT, v, nullptr, 0);
                if (idx == (int)TI_NULLIDX)
                {
                    IT::Entry e = IT::NewEntry();
                    e.idtype = IT::L;
                    e.iddatatype = IT::DIGIT;
                    e.value.vint = v;
                    e.idxfirstLE = lt.size;
                    idx = IT::Add(it, e);
                }
                if (pendingSize >= 0)                                  // <var тип имя [РАЗМЕР]
                {
                    it.table[pendingSize].arrsize = v;
                    pendingSize = -1;
                }
                addLexema(lt, LEX_LITERAL, line, pos, idx);
                i = j;
            }
            // ---- символьный литерал 'x' и строковый литерал "..." ----
            else if (c == '\'' || c == '"')
            {
                IT::IDDATATYPE type = (c == '\'') ? IT::LETTER : IT::TEXT;
                int j = i + 1;
                while (j < size && text[j] != c && text[j] != IN_CODE_SEP) j++;
                if (j >= size || text[j] != c)                         // нет закрывающей кавычки в строке
                    throw ERROR_THROW_IN(type == IT::LETTER ? 124 : 125, line, pos);
                int len = j - i - 1;                                   // длина без кавычек
                if (type == IT::LETTER && len != 1) throw ERROR_THROW_IN(126, line, pos);
                if (type == IT::TEXT && len > TI_STR_MAXSIZE) throw ERROR_THROW_IN(127, line, pos);

                memcpy(buf, text + i, len + 2);                        // вместе с кавычками
                buf[len + 2] = '\0';
                if (!check(type == IT::LETTER ? fSymLit : fTextLit, buf)) throw ERROR_THROW_IN(122, line, pos);

                const char* body = (const char*)(text + i + 1);
                int idx = findLiteral(it, type, 0, body, len);
                if (idx == (int)TI_NULLIDX)
                {
                    IT::Entry e = IT::NewEntry();
                    e.idtype = IT::L;
                    e.iddatatype = type;
                    e.value.vstr.len = (unsigned char)len;
                    memcpy(e.value.vstr.str, body, len);
                    e.value.vstr.str[len] = '\0';
                    e.idxfirstLE = lt.size;
                    idx = IT::Add(it, e);
                }
                addLexema(lt, LEX_LITERAL, line, pos, idx);
                i = j + 1;
            }
            // ---- односимвольные лексемы ----
            else
            {
                buf[0] = (char)c; buf[1] = '\0';
                const Rule* r = find(SYMBOLS, sizeof(SYMBOLS) / sizeof(Rule), buf);
                if (!r) throw ERROR_THROW_IN(122, line, pos);          // например, русская буква вне литерала
                addLexema(lt, r->lexema, line, pos);
                if (r->lexema == LEX_TAGCLOSE) inHeader = false;
                if (r->lexema == LEX_LBRACKET && pendingVar >= 0 &&
                    lt.size >= 2 && lt.table[lt.size - 2].idxTI == pendingVar)
                {
                    it.table[pendingVar].idtype = IT::A;               // <var тип имя [ – массив
                    pendingSize = pendingVar;
                }
                i++;
            }

            // «ожидания» живут ровно одну лексему:
            // после имени в <var тип имя ждем [, после [ ждем размер
            if (lt.size > lexBefore)
            {
                char last = lt.table[lt.size - 1].lexema[0];
                if (last != LEX_ID && last != LEX_LBRACKET) pendingVar = -1;
                if (last != LEX_LBRACKET) pendingSize = -1;
            }
        }
    }
}

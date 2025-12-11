#include "ampCore.h"
#include "base\baseStrings.h"
#include "base\baseThreads.h"

BASE_CREATE_LL_DEFS(AmpTokList, AmpTok);

AmpTokArray AmpTokArraySkip(AmpTokArray arr, u64 amount)
{
    return (arr.len > 0) ? (AmpTokArray){.data = arr.data + amount, .len = arr.len - amount} : arr;
}

void AmpTokChunkListPushLast(Arena *arena, AmpTokChunkList *l, AmpTok tok)
{
    if(!BASE_ANY_PTR(l) || (l->last->chunk.len >= l->last->cap))
    {
        AmpTokChunkListNode *n = arenaPushType(arena, AmpTokChunkListNode);
        n->cap = 255;
        n->chunk.data = arenaPushArray(arena, AmpTok, n->cap);
        n->chunk.len = 0;

        BasePtrListNodePushLast(l, n);
    }
    
    l->last->chunk.data[l->last->chunk.len] = tok;
    l->last->chunk.len += 1;
    l->totalLen += 1;
}
AmpTokArray AmpTokChunkListFlattenToArray(Arena *arena, AmpTokChunkList *l)
{
    AmpTokArray flattened = {0};

    if (!BASE_ANY_PTR(l))
    {
        return flattened;
    }

    flattened.data = arenaPushArray(arena, AmpTok, l->totalLen);
    flattened.len = l->totalLen;

    u64 i = 0;
    BASE_PTR_LIST_FOREACH(AmpTokChunkListNode, chunk, l)
    {
        for(u64 j = 0; j < chunk->chunk.len; j++)
        {
            flattened.data[i++] = chunk->chunk.data[j];
        }
    }

    return flattened;
}

i64 ampGetEscapeCharValue(str8 escapeCharString)
{
    if(escapeCharString.data[0] != '\\')
    {
        return -1;
    }

    if(escapeCharString.len == 2)
    {
        i8 ch = escapeCharString.data[1];

        switch(ch)
        {
            case '\'': return ch;
            case '\"': return ch;
            case '\\': return ch;
            case '0': return '\0';
            case 'r': return '\r';
            case 'n': return '\n';
            case 'a': return '\a';
            case 'b': return '\b';
            case 'f': return '\f';
            case 't': return '\t';
            case 'v': return '\v';
            default: return -1;
        }
    }
    else if(escapeCharString.len == 6) 
    {
        // length six for unicode chars when tht is done eg \uxxxx where xxxx is a hex number
    }

    return -1;
}
str8 ampGetStr8RepFromTokLexeme(Arena *arena, AmpTok tok)
{
    str8 ret = {0};
    ArenaTemp temp = baseTempBegin(&arena, 1);
    {
        // '""
        tok.lexeme.data++;

        // the speech marks
        tok.lexeme.len -= 2;

        str8 t = {0}; 
        t.data = arenaPushArray(temp.arena, u8, tok.lexeme.len);
        t.len = 0;

        for(u64 i = 0; i < tok.lexeme.len; i++)
        {
            u8 ch = tok.lexeme.data[i];
            u8 toWrite = ch;

            if (ch == '\\')
            {
                str8 charLitStr = {0};
                charLitStr.data = tok.lexeme.data + i;
                charLitStr.len = 2;

                i64 ev = ampGetEscapeCharValue(charLitStr);
                toWrite = (u8) ev;

                i++;
            }

            t.data[t.len++] = toWrite;
        }

        ret = Str8PushCopy(arena, t);

    }
    arenaTempEnd(temp);

    return ret;
}

void ampPrintTokenRange(AmpTok start, AmpTok end)
{
    const i64 NUM_CONTEXT_LINES = 3;
    
    u64 endTokLen = (start.kind != AMP_TOK_END_INPUT)  ? end.lexeme.len : 1;
    i64 currLine = 0;
    i8 *currCh = (i8 *)start.pos.tokRange.data;
    int colnum = 0;

    i8 *bufStart = (i8 *)start.pos.ownerLexer->buffer.data;
    i8 *bufEnd = (i8 *)(bufStart + start.pos.ownerLexer->buffer.len);

    while( (currLine != -NUM_CONTEXT_LINES) && (currCh != bufStart)) 
    {
        while((currCh != bufStart) && (*(--currCh) != '\n'));

        if(*currCh == '\n') 
        {
            currLine--;
            if(currLine != -NUM_CONTEXT_LINES) currCh--;
        }
    }

    i64 numLinesFromStartTokToEndTok = (i64)(end.pos.line - start.pos.line);

    for(; currLine < NUM_CONTEXT_LINES + numLinesFromStartTokToEndTok; currLine++)
    {
        fprintf(stderr, "%7lld | ", start.pos.line + currLine);

        while((*currCh != '\n') && (currCh != bufEnd))
        {
            if(currLine == 0) colnum++;

            if((currCh >= (i8 *)start.pos.tokRange.data) && (currCh < ((i8 *)end.pos.tokRange.data) + endTokLen))
            {
                if(isspace(*currCh))
                {
                    baseColEPrintf("{ur}%c", (*currCh));
                }
                else
                {
                    baseColEPrintf("{r}%c", (*currCh));
                }
            }
            else
            {
                baseColEPrintf("%c", (*currCh));
            }

            currCh++;
        }
        
        if(currCh != bufEnd) currCh++;
        else break;
        fputc('\n', stderr);
    }
}
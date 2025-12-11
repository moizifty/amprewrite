#ifndef AMP_LEXER_H
#define AMP_LEXER_H

#include "ampCore.h"

AmpLexerState *ampLexerInitFromFile(Arena *arena, str8 filePath, bool lexWhole);
bool ampLexerLexWholeBuffer(Arena *arena, AmpLexerState *lexer);

bool ampLexerAdvanceChar(AmpLexerState *lexerState);
bool ampLexerAdvanceCharEx(AmpLexerState *lexerState, u64 amount);

u8 ampLexerPeekChar(AmpLexerState *lexerState);
u8 ampLexerPeekCharEx(AmpLexerState *lexerState, u64 amount);

AmpTok ampLexerNextFromBuffer(AmpLexerState *lexerState);
AmpTok ampLexerNext(AmpLexerState *lexerState);
AmpTok ampLexerPeekEx(AmpLexerState *lexerState, u64 amount);
AmpTok ampLexerPeek(AmpLexerState *lexerState);

void ampLexerError(AmpLexerState *lexerState, char *fmt, ...);
#endif
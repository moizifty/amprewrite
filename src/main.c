#include "base\base.h"
#include "os\core\osCore.h"

#include "ampCore.h"
#include "ampLexer.h"
#include "ampParser.h"

#include "base\base.c"
#include "os\core\osCore.c"
#include "os\core\osEntrypoint.c"

#include "ampCore.c"
#include "ampLexer.c"
#include "ampParser.c"
#include "ampAST.c"

void ProgramMain(CmdLineHashMap *cmdline)
{
    Arena *arena = arenaAllocDefault();
    AmpParserState *ps = ampParserInitFromFile(arena,
                                               STR8("C:\\Users\\moizi\\OneDrive\\Documents\\Programming\\C\\amp_v4\\test\\simple3.amp"),
                                               true);

    basePrintf("Hello\n");
}
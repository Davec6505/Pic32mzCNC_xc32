#include "utils.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    TokenArray tokens;

    // Split G-code words and stop at comments without reporting overflow.
    assert(UTILS_TokenizeGcodeLine("G90G1 X10 Y-2 A3 F100 M3 S500; comment", &tokens) == 3);
    assert(!tokens.overflow);
    assert(strcmp(tokens.tokens[0], "G90") == 0);
    assert(strcmp(tokens.tokens[1], "G1 X10 Y-2 A3 F100 ") == 0);
    assert(strcmp(tokens.tokens[2], "M3 S500") == 0);
    assert(UTILS_TokenizeGcodeLine("F+25 X-2 (ignored) G1", &tokens) == 2);
    assert(strcmp(tokens.tokens[0], "F+25") == 0);
    assert(strcmp(tokens.tokens[1], "X-2") == 0);
    assert(UTILS_TokenizeGcodeLine(" \t; comment", &tokens) == 0);
    assert(!tokens.overflow);

    // A token at the length limit fits; a longer token clears the result.
    char long_token[MAX_TOKEN_LENGTH + 1U];
    memset(long_token, '1', sizeof(long_token));
    long_token[0] = 'G';
    long_token[MAX_TOKEN_LENGTH - 1U] = '\0';
    assert(UTILS_TokenizeGcodeLine(long_token, &tokens) == 1);
    long_token[MAX_TOKEN_LENGTH - 1U] = '1';
    long_token[MAX_TOKEN_LENGTH] = '\0';
    assert(UTILS_TokenizeGcodeLine(long_token, &tokens) == 0);
    assert(tokens.overflow && tokens.count == 0);

    // The maximum number of tokens fits; an additional token overflows.
    assert(UTILS_TokenizeGcodeLine("G0G0G0G0G0G0G0G0G0G0G0G0G0G0G0G0", &tokens) == MAX_TOKENS);
    assert(UTILS_TokenizeGcodeLine("G0G0G0G0G0G0G0G0G0G0G0G0G0G0G0G0G0", &tokens) == 0);
    assert(tokens.overflow && tokens.count == 0);

    // Check line length and null-input handling, plus basic string helpers.
    char long_line[UTILS_GCODE_LINE_MAX_LENGTH + 2U];
    memset(long_line, ' ', sizeof(long_line));
    long_line[UTILS_GCODE_LINE_MAX_LENGTH] = '\0';
    assert(UTILS_TokenizeGcodeLine(long_line, &tokens) == 0 && !tokens.overflow);
    long_line[UTILS_GCODE_LINE_MAX_LENGTH] = ' ';
    long_line[UTILS_GCODE_LINE_MAX_LENGTH + 1U] = '\0';
    assert(UTILS_TokenizeGcodeLine(long_line, &tokens) == 0 && tokens.overflow);
    assert(UTILS_TokenizeGcodeLine(NULL, &tokens) == 0 && tokens.overflow);
    assert(UTILS_IsEmptyString(" \t\r\n"));
    assert(UTILS_IsComment("; comment"));
    assert(UTILS_SafeStrlen("abcd", 2) == 2);

    // Bouncing inputs generate edges only after the stable interval.
    UTILS_DebounceState limit;
    UTILS_DebounceReset(&limit, false);
    assert(UTILS_DebounceUpdate(&limit, true, 10, 5) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, false, 12, 5) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, true, 13, 5) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, true, 17, 5) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, true, 18, 5) == UTILS_EDGE_RISING);
    assert(UTILS_DebounceUpdate(&limit, true, 19, 5) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, false, 20, 0) == UTILS_EDGE_FALLING);
    // Elapsed-time calculation also works across a 32-bit counter wrap.
    UTILS_DebounceReset(&limit, false);
    assert(UTILS_DebounceUpdate(&limit, true, 0xfffffff0U, 32) == UTILS_EDGE_NONE);
    assert(UTILS_DebounceUpdate(&limit, true, 0x10U, 32) == UTILS_EDGE_RISING);

    puts("Utility tests passed");
    return 0;
}

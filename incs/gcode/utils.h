#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_TOKENS 16U
#define MAX_TOKEN_LENGTH 80U
#define UTILS_GCODE_LINE_MAX_LENGTH 255U

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    uint32_t count;
    bool overflow;
} TokenArray;

/** Tokenize a G-code line. On invalid input or overflow, return zero, clear
 * the token count, and set overflow when token_array is non-null.
 */
uint32_t UTILS_TokenizeGcodeLine(const char* str, TokenArray* token_array);
/** Return true when token starts with a supported comment marker. */
bool UTILS_IsComment(const char* token);
/** Return true for a null, empty, or whitespace-only string. */
bool UTILS_IsEmptyString(const char* str);
/** Return the string length up to max_len, or zero for a null string. */
uint32_t UTILS_SafeStrlen(const char* str, uint32_t max_len);

typedef struct {
    bool stable;
    bool candidate;
    bool pending;
    uint32_t last_sample;
    uint64_t elapsed_ticks;
} UTILS_DebounceState;

typedef enum {
    UTILS_EDGE_NONE,
    UTILS_EDGE_RISING,
    UTILS_EDGE_FALLING
} UTILS_Edge;

/** Reset a debounce state to the supplied stable input level. */
void UTILS_DebounceReset(UTILS_DebounceState* state, bool initial);
/** Sample an input and return an edge after it remains stable for debounce_ticks.
 * now is a free-running 32-bit counter sampled at least once per wrap.
 */
UTILS_Edge UTILS_DebounceUpdate(UTILS_DebounceState* state, bool input,
                                uint32_t now, uint64_t debounce_ticks);

#endif

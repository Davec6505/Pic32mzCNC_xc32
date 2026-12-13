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

/* On overflow, no tokens are returned and overflow is set. */
uint32_t UTILS_TokenizeGcodeLine(const char* str, TokenArray* token_array);
bool UTILS_IsComment(const char* token);
bool UTILS_IsEmptyString(const char* str);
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

/* now is a free-running 32-bit counter sampled at least once per wrap. */
void UTILS_DebounceReset(UTILS_DebounceState* state, bool initial);
UTILS_Edge UTILS_DebounceUpdate(UTILS_DebounceState* state, bool input,
                                uint32_t now, uint64_t debounce_ticks);

#endif

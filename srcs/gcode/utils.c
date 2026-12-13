#include "utils.h"

#include <stddef.h>
#include <string.h>

uint32_t UTILS_SafeStrlen(const char* str, uint32_t max_len)
{
    uint32_t len = 0;
    if (str == NULL) return 0;
    while (len < max_len && str[len] != '\0') len++;
    return len;
}

bool UTILS_IsEmptyString(const char* str)
{
    if (str == NULL) return true;
    while (*str != '\0') {
        if (*str != ' ' && *str != '\t' && *str != '\n' && *str != '\r') {
            return false;
        }
        str++;
    }
    return true;
}

bool UTILS_IsComment(const char* token)
{
    return token != NULL &&
           (token[0] == '(' || token[0] == '#' || token[0] == ';');
}

static bool is_number_char(char c)
{
    return (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+';
}

static bool is_line_end(char c)
{
    return c == '\0' || c == '\r' || c == '\n' ||
           c == '(' || c == '#' || c == ';';
}

uint32_t UTILS_TokenizeGcodeLine(const char* str, TokenArray* token_array)
{
    uint32_t pos = 0;
    uint32_t len;

    if (token_array == NULL) return 0;
    token_array->count = 0;
    token_array->overflow = false;
    if (str == NULL) {
        token_array->overflow = true;
        return 0;
    }

    len = UTILS_SafeStrlen(str, UTILS_GCODE_LINE_MAX_LENGTH + 1U);
    if (len > UTILS_GCODE_LINE_MAX_LENGTH) {
        token_array->overflow = true;
        return 0;
    }

    while (pos < len) {
        uint32_t start;
        uint32_t token_len;
        char first;

        while (pos < len && (str[pos] == ' ' || str[pos] == '\t')) pos++;
        if (pos == len || is_line_end(str[pos])) break;
        if (token_array->count == MAX_TOKENS) {
            token_array->count = 0;
            token_array->overflow = true;
            return 0;
        }

        start = pos++;
        first = str[start];
        if (first == 'G' || first == 'M') {
            while (pos < len && str[pos] != 'G' && str[pos] != 'M' &&
                   !is_line_end(str[pos])) pos++;
        } else if (first == 'F' || first == 'S' || first == 'T' ||
                   first == 'P' || first == 'X' || first == 'Y' ||
                   first == 'Z' || first == 'A') {
            while (pos < len && is_number_char(str[pos])) pos++;
        } else {
            while (pos < len && str[pos] != ' ' && str[pos] != '\t' &&
                   !is_line_end(str[pos])) pos++;
        }

        token_len = pos - start;
        if (token_len >= MAX_TOKEN_LENGTH) {
            token_array->count = 0;
            token_array->overflow = true;
            return 0;
        }
        memcpy(token_array->tokens[token_array->count], &str[start], token_len);
        token_array->tokens[token_array->count][token_len] = '\0';
        token_array->count++;
    }
    return token_array->count;
}

void UTILS_DebounceReset(UTILS_DebounceState* state, bool initial)
{
    state->stable = initial;
    state->candidate = initial;
    state->pending = false;
    state->last_sample = 0;
    state->elapsed_ticks = 0;
}

UTILS_Edge UTILS_DebounceUpdate(UTILS_DebounceState* state, bool input,
                                uint32_t now, uint64_t debounce_ticks)
{
    if (input == state->stable) {
        state->pending = false;
        return UTILS_EDGE_NONE;
    }

    if (!state->pending || input != state->candidate) {
        state->pending = true;
        state->candidate = input;
        state->last_sample = now;
        state->elapsed_ticks = 0;
    } else {
        uint32_t delta = now - state->last_sample;
        state->last_sample = now;
        if (UINT64_MAX - state->elapsed_ticks < delta) {
            state->elapsed_ticks = UINT64_MAX;
        } else {
            state->elapsed_ticks += delta;
        }
    }

    if (state->elapsed_ticks < debounce_ticks) return UTILS_EDGE_NONE;
    state->stable = state->candidate;
    state->pending = false;
    return state->stable ? UTILS_EDGE_RISING : UTILS_EDGE_FALLING;
}

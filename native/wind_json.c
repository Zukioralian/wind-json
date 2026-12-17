#include "wind_json.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char g_out[4096];
static char g_obj[8192];
static char g_build[8192];
static int  g_has_item = 0;
static char g_arr[8192];
static int  g_arr_has = 0;

static const char *find_key(const char *json, const char *key) {
    if (!json || !key) return NULL;
    char pat[128];
    snprintf(pat, sizeof pat, "\"%s\"", key);
    const char *p = json;
    while ((p = strstr(p, pat)) != NULL) {
        p += strlen(pat);
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
        if (*p == ':') {
            p++;
            while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
            return p;
        }
    }
    return NULL;
}

const char *wjson_get_str(const char *json, const char *key) {
    g_out[0] = '\0';
    const char *p = find_key(json, key);
    if (!p || *p != '"') return g_out;
    p++;
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < sizeof g_out) {
        if (*p == '\\' && p[1]) {
            p++;
            if (*p == 'n') g_out[i++] = '\n';
            else if (*p == 't') g_out[i++] = '\t';
            else if (*p == 'r') g_out[i++] = '\r';
            else g_out[i++] = *p;
            p++;
        } else {
            g_out[i++] = *p++;
        }
    }
    g_out[i] = '\0';
    return g_out;
}

int wjson_get_int(const char *json, const char *key) {
    const char *p = find_key(json, key);
    if (!p || (!isdigit((unsigned char)*p) && *p != '-')) return 0;
    return atoi(p);
}

double wjson_get_frac(const char *json, const char *key) {
    const char *p = find_key(json, key);
    if (!p || (!isdigit((unsigned char)*p) && *p != '-')) return 0.0;
    return atof(p);
}

const char *wjson_get_obj(const char *json, const char *key) {
    g_obj[0] = '\0';
    const char *p = find_key(json, key);
    if (!p || (*p != '{' && *p != '[')) return g_obj;
    char open = *p, close = (open == '{') ? '}' : ']';
    int depth = 0, in_str = 0;
    size_t i = 0;
    while (*p && i + 1 < sizeof g_obj) {
        char c = *p++;
        g_obj[i++] = c;
        if (c == '"' && (i < 2 || g_obj[i - 2] != '\\')) in_str = !in_str;
        if (!in_str) {
            if (c == open) depth++;
            else if (c == close && --depth == 0) break;
        }
    }
    g_obj[i] = '\0';
    return g_obj;
}

int wjson_get_bool(const char *json, const char *key) {
    const char *p = find_key(json, key);
    if (!p) return -1;
    if (!strncmp(p, "true", 4)) return 1;
    if (!strncmp(p, "false", 5)) return 0;
    return -1;
}

int wjson_has(const char *json, const char *key) {
    return find_key(json, key) ? 1 : 0;
}

static void esc_str(const char *src, char *dst, size_t sz) {
    size_t j = 0;
    for (size_t i = 0; src && src[i] && j + 3 < sz; i++) {
        char c = src[i];
        if (c == '"' || c == '\\') { dst[j++] = '\\'; dst[j++] = c; }
        else if (c == '\n') { dst[j++] = '\\'; dst[j++] = 'n'; }
        else if (c == '\r') continue;
        else dst[j++] = c;
    }
    dst[j] = '\0';
}

void wjson_new(void) {
    strcpy(g_build, "{");
    g_has_item = 0;
}

void wjson_add_str(const char *key, const char *val) {
    if (!key || !val) return;
    char ek[256], ev[2048], item[2400];
    esc_str(key, ek, sizeof ek);
    esc_str(val, ev, sizeof ev);
    snprintf(item, sizeof item, "%s\"%s\":\"%s\"", g_has_item ? "," : "", ek, ev);
    strncat(g_build, item, sizeof g_build - strlen(g_build) - 2);
    g_has_item = 1;
}

void wjson_add_int(const char *key, int val) {
    if (!key) return;
    char ek[256], item[320];
    esc_str(key, ek, sizeof ek);
    snprintf(item, sizeof item, "%s\"%s\":%d", g_has_item ? "," : "", ek, val);
    strncat(g_build, item, sizeof g_build - strlen(g_build) - 2);
    g_has_item = 1;
}

void wjson_add_frac(const char *key, double val) {
    if (!key) return;
    char ek[256], item[320];
    esc_str(key, ek, sizeof ek);
    snprintf(item, sizeof item, "%s\"%s\":%g", g_has_item ? "," : "", ek, val);
    strncat(g_build, item, sizeof g_build - strlen(g_build) - 2);
    g_has_item = 1;
}

void wjson_add_bool(const char *key, int val) {
    if (!key) return;
    char ek[256], item[320];
    esc_str(key, ek, sizeof ek);
    snprintf(item, sizeof item, "%s\"%s\":%s", g_has_item ? "," : "", ek, val ? "true" : "false");
    strncat(g_build, item, sizeof g_build - strlen(g_build) - 2);
    g_has_item = 1;
}

void wjson_add_raw(const char *key, const char *raw_json) {
    if (!key || !raw_json) return;
    char ek[256], item[4096];
    esc_str(key, ek, sizeof ek);
    snprintf(item, sizeof item, "%s\"%s\":%s", g_has_item ? "," : "", ek, raw_json);
    strncat(g_build, item, sizeof g_build - strlen(g_build) - 2);
    g_has_item = 1;
}

const char *wjson_build(void) {
    static char res[8196];
    snprintf(res, sizeof res, "%s}", g_build[0] ? g_build : "{");
    return res;
}

static const char *arr_elem(const char *json, int idx) {
    if (!json) return NULL;
    const char *p = strchr(json, '[');
    if (!p) return NULL;
    p++;
    int cur = 0, depth = 0, in_str = 0;
    while (*p && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) p++;
    if (*p == ']') return NULL;
    if (idx == 0) return p;
    while (*p) {
        char c = *p++;
        if (c == '"' && p[-2] != '\\') in_str = !in_str;
        if (!in_str) {
            if (c == '{' || c == '[') depth++;
            else if (c == '}' || c == ']') {
                if (depth == 0) break;
                depth--;
            } else if (c == ',' && depth == 0) {
                cur++;
                while (*p && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) p++;
                if (cur == idx) return p;
            }
        }
    }
    return NULL;
}

int wjson_arr_len(const char *json) {
    if (!json) return 0;
    const char *p = strchr(json, '[');
    if (!p) return 0;
    p++;
    while (*p && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) p++;
    if (*p == ']') return 0;
    int count = 1, depth = 0, in_str = 0;
    while (*p) {
        char c = *p++;
        if (c == '"' && p[-2] != '\\') in_str = !in_str;
        if (!in_str) {
            if (c == '{' || c == '[') depth++;
            else if (c == '}' || c == ']') {
                if (depth == 0) break;
                depth--;
            } else if (c == ',' && depth == 0) {
                count++;
            }
        }
    }
    return count;
}

const char *wjson_arr_str(const char *json, int idx) {
    g_out[0] = '\0';
    const char *p = arr_elem(json, idx);
    if (!p || *p != '"') return g_out;
    p++;
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < sizeof g_out) {
        if (*p == '\\' && p[1]) { p++; g_out[i++] = (*p == 'n') ? '\n' : *p; p++; }
        else g_out[i++] = *p++;
    }
    g_out[i] = '\0';
    return g_out;
}

int wjson_arr_int(const char *json, int idx) {
    const char *p = arr_elem(json, idx);
    if (!p || (!isdigit((unsigned char)*p) && *p != '-')) return 0;
    return atoi(p);
}

double wjson_arr_frac(const char *json, int idx) {
    const char *p = arr_elem(json, idx);
    if (!p || (!isdigit((unsigned char)*p) && *p != '-')) return 0.0;
    return atof(p);
}

int wjson_arr_bool(const char *json, int idx) {
    const char *p = arr_elem(json, idx);
    if (!p) return -1;
    if (strncmp(p, "true", 4) == 0) return 1;
    if (strncmp(p, "false", 5) == 0) return 0;
    return -1;
}

const char *wjson_arr_obj(const char *json, int idx) {
    g_obj[0] = '\0';
    const char *p = arr_elem(json, idx);
    if (!p || (*p != '{' && *p != '[')) return g_obj;
    char open = *p, close = (open == '{') ? '}' : ']';
    int depth = 0, in_str = 0;
    size_t i = 0;
    while (*p && i + 1 < sizeof g_obj) {
        char c = *p++;
        g_obj[i++] = c;
        if (c == '"' && (i < 2 || g_obj[i - 2] != '\\')) in_str = !in_str;
        if (!in_str) {
            if (c == open) depth++;
            else if (c == close && --depth == 0) break;
        }
    }
    g_obj[i] = '\0';
    return g_obj;
}

void wjson_arr_new(void) {
    strcpy(g_arr, "[");
    g_arr_has = 0;
}

void wjson_arr_add_str(const char *val) {
    if (!val) return;
    char ev[2048], item[2100];
    esc_str(val, ev, sizeof ev);
    snprintf(item, sizeof item, "%s\"%s\"", g_arr_has ? "," : "", ev);
    strncat(g_arr, item, sizeof g_arr - strlen(g_arr) - 2);
    g_arr_has = 1;
}

void wjson_arr_add_int(int val) {
    char item[64];
    snprintf(item, sizeof item, "%s%d", g_arr_has ? "," : "", val);
    strncat(g_arr, item, sizeof g_arr - strlen(g_arr) - 2);
    g_arr_has = 1;
}

void wjson_arr_add_frac(double val) {
    char item[64];
    snprintf(item, sizeof item, "%s%g", g_arr_has ? "," : "", val);
    strncat(g_arr, item, sizeof g_arr - strlen(g_arr) - 2);
    g_arr_has = 1;
}

void wjson_arr_add_bool(int val) {
    char item[16];
    snprintf(item, sizeof item, "%s%s", g_arr_has ? "," : "", val ? "true" : "false");
    strncat(g_arr, item, sizeof g_arr - strlen(g_arr) - 2);
    g_arr_has = 1;
}

void wjson_arr_add_raw(const char *raw_json) {
    if (!raw_json) return;
    char item[4096];
    snprintf(item, sizeof item, "%s%s", g_arr_has ? "," : "", raw_json);
    strncat(g_arr, item, sizeof g_arr - strlen(g_arr) - 2);
    g_arr_has = 1;
}

const char *wjson_arr_build(void) {
    static char res[8196];
    snprintf(res, sizeof res, "%s]", g_arr[0] ? g_arr : "[");
    return res;
}

int wjson_is_valid(const char *json) {
    if (!json) return 0;
    const char *p = json;
    while (*p && isspace((unsigned char)*p)) p++;
    if (*p != '{' && *p != '[') return 0;

    char stack[256];
    int top = 0;
    int in_str = 0;
    int esc = 0;

    while (*p) {
        char c = *p++;
        if (in_str) {
            if (esc) {
                esc = 0;
            } else if (c == '\\') {
                esc = 1;
            } else if (c == '"') {
                in_str = 0;
            }
            continue;
        }
        if (c == '"') {
            in_str = 1;
        } else if (c == '{' || c == '[') {
            if (top >= (int)sizeof(stack)) return 0;
            stack[top++] = (c == '{') ? '}' : ']';
        } else if (c == '}' || c == ']') {
            if (top == 0 || stack[top - 1] != c) return 0;
            top--;
            if (top == 0) {
                while (*p && isspace((unsigned char)*p)) p++;
                return *p == '\0' ? 1 : 0;
            }
        }
    }
    return (!in_str && top == 0) ? 1 : 0;
}

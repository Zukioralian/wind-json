#ifndef WIND_JSON_H
#define WIND_JSON_H

const char *wjson_get_str(const char *json, const char *key);
int         wjson_get_int(const char *json, const char *key);
double      wjson_get_frac(const char *json, const char *key);
int         wjson_get_bool(const char *json, const char *key);
const char *wjson_get_obj(const char *json, const char *key);
int         wjson_has(const char *json, const char *key);
int         wjson_is_valid(const char *json);

void        wjson_new(void);
void        wjson_add_str(const char *key, const char *val);
void        wjson_add_int(const char *key, int val);
void        wjson_add_frac(const char *key, double val);
void        wjson_add_bool(const char *key, int val);
void        wjson_add_raw(const char *key, const char *raw_json);
const char *wjson_build(void);

int         wjson_arr_len(const char *json);
const char *wjson_arr_str(const char *json, int idx);
int         wjson_arr_int(const char *json, int idx);
double      wjson_arr_frac(const char *json, int idx);
int         wjson_arr_bool(const char *json, int idx);
const char *wjson_arr_obj(const char *json, int idx);

void        wjson_arr_new(void);
void        wjson_arr_add_str(const char *val);
void        wjson_arr_add_int(int val);
void        wjson_arr_add_frac(double val);
void        wjson_arr_add_bool(int val);
void        wjson_arr_add_raw(const char *raw_json);
const char *wjson_arr_build(void);

#endif

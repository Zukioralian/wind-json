# Документация wind-json

Подключение в `.wnd`:

```wind
c.import <wind_json>
```

## Чтение JSON

- `wjson_get_str(json, key) -> str` - получить строковое значение по ключу.
- `wjson_get_int(json, key) -> int` - получить целое число по ключу.
- `wjson_get_frac(json, key) -> frac` - получить дробное число по ключу.
- `wjson_get_bool(json, key) -> int` - получить булево значение (`1` / `0` / `-1` если нет).
- `wjson_get_obj(json, key) -> str` - получить вложенный объект или массив строкой.
- `wjson_has(json, key) -> int` - проверить наличие ключа (`1` / `0`).
- `wjson_is_valid(json) -> int` - проверить базовую структуру JSON (скобки и кавычки, `1` / `0`).

## Сборка JSON

- `wjson_new()` - начать новый JSON-объект.
- `wjson_add_str(key, val)` - добавить строковое поле.
- `wjson_add_int(key, val)` - добавить числовое поле.
- `wjson_add_frac(key, val)` - добавить дробное число.
- `wjson_add_bool(key, val)` - добавить булево поле (`1` / `0`).
- `wjson_add_raw(key, raw_json)` - вставить готовый JSON-объект или массив.
- `wjson_build() -> str` - вернуть готовую JSON-строку.

## Массивы

- `wjson_arr_len(json) -> int` - длина массива.
- `wjson_arr_str(json, idx) -> str` - строка по индексу.
- `wjson_arr_int(json, idx) -> int` - целое число по индексу.
- `wjson_arr_frac(json, idx) -> frac` - дробное число по индексу.
- `wjson_arr_bool(json, idx) -> int` - булево значение по индексу (`1` / `0` / `-1` если нет).
- `wjson_arr_obj(json, idx) -> str` - вложенный объект или массив по индексу.
- `wjson_arr_new()`, `wjson_arr_add_str(val)`, `wjson_arr_add_int(val)`, `wjson_arr_add_frac(val)`, `wjson_arr_add_bool(val)`, `wjson_arr_add_raw(raw_json)`, `wjson_arr_build() -> str` - сборка массива.

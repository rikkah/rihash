/*
 * rihash
 *
 * A simple, easy-to-use hash table library in C with a clear and
 * understandable API. This is a single-header library.
 *
 * Features:
 *   - Single-header, easy to integrate
 *   - Standards compliance
 *   - Portability
 *   - Minimal dependencies
 *
 * License:
 * MIT License
 *
 * Disclaimer:
 *
 * This library is the author's first attempt at a data structure library in C.
 * As a beginner, the author cannot guarantee the absence of bugs or defects.
 * The software is provided "as is", without warranty of any kind, express or
 * implied. Use at your own risk. Feedback and discussion are welcome.
 *
 * Usage:
 *
 * #define HASH_TABLE_IMPLEMENTATION
 * #include "hash_table.h"
 *
 * int main(void) {
 *     hash_table table;
 *     hash_table_init(&table);
 *
 *     hash_table_insert("score", 100, &table);
 *     int *value = hash_table_get_int("score", table);
 *     if (value) {
 *         printf("%d\n", *value);
 *     }
 *     printf("%zu\n", table.size);
 *
 *     // Re-inserting an existing key overwrites its value.
 *     hash_table_insert("score", 10.0, &table);
 *     double *d = hash_table_get_double("score", table);
 *     if (d) {
 *         printf("%lf\n", *d);
 *     }
 *
 *     hash_table_delete("score", &table);
 *     printf("%zu\n", table.size);
 *
 *     return 0;
 * }
 */

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

#define INIT_CAPACITY 64
#define LOAD_FACTOR 0.75

#define hash_table_insert(key, value, table) _Generic((value), \
    int: hash_table_insert_int, \
    long: hash_table_insert_long, \
    float: hash_table_insert_float, \
    double: hash_table_insert_double, \
    char*: hash_table_insert_string, \
    default: hash_table_insert_int \
    )(key, value, table)

typedef enum {SLOT_EMPTY, SLOT_OCCUPIED, SLOT_TOMB} slot_state;

typedef struct {
    size_t size;
    size_t capacity;
    size_t tomb_number;
    char **key;
    void **value;
    slot_state *state;
} hash_table;

static int check_capacity(hash_table *table);

int hash_table_init(hash_table *table);

static size_t hash_function(const char *string, size_t capacity);

int hash_table_insert_int(const char *key, int value, hash_table *table);
int hash_table_insert_long(const char *key, int value, hash_table *table);
int hash_table_insert_float(const char *key, float value, hash_table *table);
int hash_table_insert_double(const char *key, double value, hash_table *table);
int hash_table_insert_string(const char *key, char *value, hash_table *table);

int *hash_table_get_int(const char *key, hash_table table);
long *hash_table_get_long(const char *key, hash_table table);
float *hash_table_get_float(const char *key, hash_table table);
double *hash_table_get_double(const char *key, hash_table table);
char **hash_table_get_string(const char *key, hash_table table);

int hash_table_contain(char *key, hash_table table);
int hash_table_size(hash_table table);

int hash_table_delete(char *key, hash_table *table);
int hash_table_free(hash_table *table);

#endif

#ifdef HASH_TABLE_IMPLEMENTATION
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>

int hash_table_init(hash_table *table) {
    table->size = 0;
    table->capacity = INIT_CAPACITY;
    table->tomb_number = 0;
    table->key = calloc(table->capacity, sizeof(char*));
    table->value = calloc(table->capacity, sizeof(void*));
    table->state = calloc(table->capacity, sizeof(slot_state));

    if (!table->key || !table->value || !table->state) {
        free(table->key); free(table->value); free(table->state);
        fprintf(stderr, "Function: hash_table_init.\n"
                        "info: Malloc failed!\n"
                        "errno = %d: %s\n", errno, strerror(errno));
        return -1;
    }
    return 0;
}

int hash_table_insert_int(const char *key, int value, hash_table *table) {
    check_capacity(table);
    size_t index = hash_function(key, table->capacity);
    if (table->state[index] == SLOT_EMPTY) {
        table->key[index] = malloc(strlen(key) + 1);
        strcpy(table->key[index], key);
        table->value[index] = malloc(sizeof(int));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_int.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }
        *(int *)table->value[index] = value;
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
    }
    else if (table->state[index] == SLOT_OCCUPIED && !strcmp(table->key[index], key)) {
        *(int *)table->value[index] = value;
    }
    else {
        index++;
        while (table->state[index] != SLOT_EMPTY) {
            index++;
        }
        if (table->state[index] == SLOT_EMPTY) {
            table->key[index] = malloc(strlen(key) + 1);
            strcpy(table->key[index], key);
            table->value[index] = malloc(sizeof(int));
            if (!table->key[index] || !table->value[index]) {
                free(table->key[index]); free(table->value[index]);
                fprintf(stderr, "Function: hash_table_insert_int.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -1;
            }
            *(int *)table->value[index] = value;
            table->state[index] = SLOT_OCCUPIED;
            table->size++;
        }
    }
    return 0;
}

int hash_table_insert_long(const char *key, int value, hash_table *table) {
    check_capacity(table);
    size_t index = hash_function(key, table->capacity);
    if (table->state[index] == SLOT_EMPTY) {
        table->key[index] = malloc(strlen(key) + 1);
        strcpy(table->key[index], key);
        table->value[index] = malloc(sizeof(long));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_long.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }
        *(long *)table->value[index] = value;
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
    }
    else if (table->state[index] == SLOT_OCCUPIED && !strcmp(table->key[index], key)) {
        *(long *)table->value[index] = value;
    }
    else {
        index++;
        while (table->state[index] != SLOT_EMPTY) {
            index++;
        }
        if (table->state == SLOT_EMPTY) {
            table->key[index] = malloc(strlen(key) + 1);
            strcpy(table->key[index], key);
            table->value[index] = malloc(sizeof(long));
            if (!table->key[index] || !table->value[index]) {
                free(table->key[index]); free(table->value[index]);
                fprintf(stderr, "Function: hash_table_insert_long.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -1;
            }
            *(long *)table->value[index] = value;
            table->state[index] = SLOT_OCCUPIED;
            table->size++;
        }
    }
    return 0;
}
int hash_table_insert_float(const char *key, float value, hash_table *table) {
    check_capacity(table);
    size_t index = hash_function(key, table->capacity);
    if (table->state[index] == SLOT_EMPTY) {
        table->key[index] = malloc(strlen(key) + 1);
        strcpy(table->key[index], key);
        table->value[index] = malloc(sizeof(float));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_float.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }
        *(float *)table->value[index] = value;
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
    }
    else if (table->state[index] == SLOT_OCCUPIED && !strcmp(table->key[index], key)) {
        *(float *)table->value[index] = value;
    }
    else {
        index++;
        while (table->state[index] != SLOT_EMPTY) {
            index++;
        }
        if (table->state[index] == SLOT_EMPTY) {
            table->key[index] = malloc(strlen(key) + 1);
            strcpy(table->key[index], key);
            table->value[index] = malloc(sizeof(float));
            if (!table->key[index] || !table->value[index]) {
                free(table->key[index]); free(table->value[index]);
                fprintf(stderr, "Function: hash_table_insert_float.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -1;
            }
            *(float *)table->value[index] = value;
            table->state[index] = SLOT_OCCUPIED;
            table->size++;
        }
    }
    return 0;
}


int hash_table_insert_double(const char *key, double value, hash_table *table) {
    check_capacity(table);
    size_t index = hash_function(key, table->capacity);
    if (table->state[index] == SLOT_EMPTY) {
        table->key[index] = malloc(strlen(key) + 1);
        strcpy(table->key[index], key);
        table->value[index] = malloc(sizeof(double));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_double.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }
        *(double *)table->value[index] = value;
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
    }
    else if (table->state[index] == SLOT_OCCUPIED && !strcmp(table->key[index], key)) {
        *(double *)table->value[index] = value;
    }
    else {
        index++;
        while (table->state[index] != SLOT_EMPTY) {
            index++;
        }
        if (table->state[index] == SLOT_EMPTY) {
            table->key[index] = malloc(strlen(key) + 1);
            strcpy(table->key[index], key);
            table->value[index] = malloc(sizeof(double));
            if (!table->key[index] || !table->value[index]) {
                free(table->key[index]); free(table->value[index]);
                fprintf(stderr, "Function: hash_table_insert_double.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -1;
            }
            *(double *)table->value[index] = value;
            table->state[index] = SLOT_OCCUPIED;
            table->size++;
        }
    }
    return 0;
}

int hash_table_insert_string(const char *key, char *value, hash_table *table) {
    check_capacity(table);
    size_t index = hash_function(key, table->capacity);
    if (table->state[index] == SLOT_EMPTY) {
        table->key[index] = malloc(strlen(key) + 1);
        strcpy(table->key[index], key);
        table->value[index] = malloc(sizeof(char*));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_string.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }
        *(char **)table->value[index] = value;
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
    }
    else if (table->state[index] == SLOT_OCCUPIED && !strcmp(table->key[index], key)) {
        *(char **)table->value[index] = value;
    }
    else {
        index++;
        while (table->state[index] != SLOT_EMPTY) {
            index++;
        }
        if (table->state[index] == SLOT_EMPTY) {
            table->key[index] = malloc(strlen(key) + 1);
            strcpy(table->key[index], key);
            table->value[index] = malloc(sizeof(char*));
            if (!table->key[index] || !table->value[index]) {
                free(table->key[index]); free(table->value[index]);
                fprintf(stderr, "Function: hash_table_insert_string.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -1;
            }
            *(char **)table->value[index] = value;
            table->state[index] = SLOT_OCCUPIED;
            table->size++;
        }
    }
    return 0;
}

static size_t hash_function(const char *key, size_t capacity) {
    size_t hash = 0;
    while (*key) {
        hash = (hash * 31 + *key) % capacity;
        key++;
    }
    return hash;
}

// 检查是否需要扩容。
static int check_capacity(hash_table *table) {
    if ((float)(table->size + table->tomb_number) / table->capacity > LOAD_FACTOR) {
        size_t old_capacity = table->capacity;

        char **key_ptr = malloc(sizeof(char*) * table->capacity);
        void **value_ptr = malloc(sizeof(void*) * table->capacity);
        slot_state *state_ptr = calloc(table->capacity, sizeof(slot_state));

        if (!key_ptr || !value_ptr || !state_ptr) {
            free(key_ptr); free(value_ptr); free(state_ptr);
            fprintf(stderr, "Function: check_capacity.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }

        for (size_t i = 0; i < old_capacity; i++) {
            if (table->state[i] == SLOT_EMPTY || table->state[i] == SLOT_TOMB) {
                continue;
            }
            size_t index;

            index = hash_function(table->key[i], table->capacity);
            key_ptr[index] = (char*)malloc(sizeof(char) * (strlen(table->key[i]) + 1));

            if (!key_ptr[index]) {
                free(key_ptr[index]);
                fprintf(stderr, "Function: check_capacity.\n"
                                "info: Malloc failed!\n"
                                "errno = %d: %s\n", errno, strerror(errno));
                return -2;
            }

            strcpy(key_ptr[index], table->key[i]);
            value_ptr[index] = table->value[i];
            state_ptr[index] = table->state[i];

            free(table->key[i]);
            free(table->value[i]);
        }

        table->capacity *= 2;
        table->tomb_number = 0;

        free(table->key);
        free(table->value);
        free(table->state);
    }
    return 0;
}

int *hash_table_get_int(const char *key, hash_table table) {
    size_t index = hash_function(key, table.capacity);
    return table.value[index];
}

long *hash_table_get_long(const char *key, hash_table table) {
    size_t index = hash_function(key, table.capacity);
    return table.value[index];
}

float *hash_table_get_float(const char *key, hash_table table) {
    size_t index = hash_function(key, table.capacity);
    return table.value[index];
}

double *hash_table_get_double(const char *key, hash_table table) {
    size_t index = hash_function(key, table.capacity);
    return table.value[index];
}

char **hash_table_get_string(const char *key, hash_table table) {
    size_t index = hash_function(key, table.capacity);
    return table.value[index];
}

int hash_table_contain(char *key, hash_table table) {
    size_t index= hash_function(key, table.capacity);
    if (!strcmp(key, table.key[index])) {
        return 1;
    }
    else {
        return 0;
    }
}

int hash_table_size(hash_table table) {
    return table.size;
}

int hash_table_delete(char *key, hash_table *table) {
    size_t index = hash_function(key, table->capacity);
    free(table->key[index]);
    free(table->value[index]);
    table->size--;
    table->state[index] = SLOT_TOMB;
    return 0;
}
int hash_table_free(hash_table *table) {
    for (int i = 0; i < table->capacity; i++) {
        free(table->key[i]);
        free(table->value[i]);
    }
    free(table->state);
    free(table->key);
    free(table->value);
    return 0;
}
#endif

// rikkah will always be by your side!

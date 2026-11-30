#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    char *data;
    int length;
    int size;
} String;

void string_print(String string);

String allocate_string_sized(int size);
String allocate_string();
String connected_string(char src[], int length);

void free_string_data(String string);

void resize(String *string, int size);

void reset_string(String *string);

char get_char(String string, int index);
String get_chunck(String string, int index, int length);



void set_string(String *string, char chars[]);
void set(String *string, int index, char chars[]);

void cat(String *string, char chars[]);

void update_length(String *string);
void fix_length(String *string);

String allocate_input_simpel(char question[]);

void append_char(String *string, char character);

void input_sized(String *string, int size, char question[]);
void input(String *string, char question[]);

String allocate_input_sized(char question[], int size);
String allocate_input(char question[]);
String allocate_copy(String string);

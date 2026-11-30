#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    int length;
    int size;
} String;

void string_print(String string) {
    printf("Length: %zu, Size: %zu, ", string.length, string.size);
    printf("Array:");
    for (int i = 0; i < string.size; ++i) {
        if (string.length == i) printf(" |");
        printf(" %c", string.data[i]);
    }
    printf("\n");

}

static void make_null_terminated(String *string) {
    memset(string->data + string->length * sizeof(char), 0, (string->size - string->length) * sizeof(char));
}

String allocate_string() {
    String string = { 0 };
    string.data = malloc(sizeof(char));
    string.length = 0;
    string.size = 1;

    make_null_terminated(&string);

    return string;
}

String connected_string(char src[], int length) {
    String string = { 0 };
    string.data = src;
    string.length = length;
    string.size = length + 1;

    return string;
}

void free_string_data(String string) {
    free(string.data);
}

static void change_size_var(String *string, int size) {
    if (size < 1) string->size = 1;
    else string->size = size;

    if (string->size < string->length + 1) string->length = string->size - 1;
}

void resize(String *string, int size) {
    change_size_var(string, size);
    char *data = realloc(string->data, string->size * sizeof(char));
    if (data == NULL) {
        perror("Reallocation failed");
        exit(EXIT_FAILURE);
    }

    string->data = data;
    make_null_terminated(string);
}

void make_bigger_if_needed(String *string) {
    if (string->size < string->length + 1) {
        resize(string, string->length + 1);
    }
}

static void fix_length(String *string) {
    if (string->length < 0) string->length = 0;
    make_bigger_if_needed(string);
}

char get_char(String string, int index) {
    return string.data[index];
}

// This is past as reference. Do not edit this string without making a copy.
String get_chunck(String string, int index, int length) {
    String new_string = connected_string(string.data + index * sizeof(char), length);
    return new_string;
}

String allocate_copy(String string) {
    String new_string = allocate_string();
    new_string.length = string.length;
    resize(&new_string, string.size);
    memcpy(new_string.data, string.data, string.size * sizeof(char));
    make_null_terminated(&new_string);
    return new_string;
}

void set_string(String *string, char chars[]) {
    string->length = (int)strlen(chars);
    fix_length(string);
    strcpy(string->data, chars);
}

void set(String *string, int index, char chars[]) {
    int length = (int)strlen(chars);
    if (string->length < index + length) {
        string->length = index + length;
        fix_length(string);
    }
    strcpy(string->data + index * sizeof(char), chars);
}

void cat(String *string, char chars[]) {
    string->length += (int)strlen(chars);
    fix_length(string);
    strcat(string->data, chars);
}

// If there is raw editing on the string
void update_length(String *string) {
    string->length = (int)strlen(string->data);
    fix_length(string);
}

String allocate_input_simpel(char question[]) {
    printf("%s", question);
    String string = allocate_string();
    resize(&string, 200);
    fgets(string.data, 200, stdin);
    string.data[strlen(string.data) - 1] = 0;
    update_length(&string);
    resize(&string, string.length + 1);

    return string;
}

void append_char(String *string, char character) {
    string->length++;
    fix_length(string);
    string->data[string->length - 1] = character;
}

String allocate_input(char question[]) {
    String string = allocate_string();
    printf("%s", question);
    while (1) {
        char character = (char)fgetc(stdin);
        if (character == EOF || character == '\n') break;
        if (999999 < string.length) exit(EXIT_FAILURE);

        append_char(&string, character);

    }

    return string;
}

int main(void) {
    String hello = allocate_input("Name: ");
    string_print(hello);

    free_string_data(hello);

    return 0;
}

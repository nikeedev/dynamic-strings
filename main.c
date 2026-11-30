#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {
    char *data;
    size_t length;
    size_t size;
} String;

// Prints the string for debugging.
void string_print(String string) {
    printf("Length: %zu, Size: %zu, ", string.length, string.size);
    printf("Array:");
    for (int i = 0; i < string.size; ++i) {
        if (string.length == i) printf(" |");
        printf(" %c", string.data[i]);
    }
    printf("\n");

}

// Internal usage. No need to use.
// It make all chars behind the length to 0.
// This is so that strlen() will work.
static void make_null_terminated(String *string) {
    memset(string->data + string->length * sizeof(char), 0, (string->size - string->length) * sizeof(char));
}

// Allocates a new string. Remember to use free_string_data.
String allocate_string() {
    String string = { 0 };
    string.data = malloc(sizeof(char));
    string.length = 0;
    string.size = 1;

    make_null_terminated(&string);

    return string;
}

// A string chuck of a char array.
// Changes to the returned string will also change the src char array.
// Careful that this is not null-terminated, so some string operations won't work.
// Use allocate_copy if you want it as a new string.
String connected_string(char src[], int length) {
    String string = { 0 };
    string.data = src;
    string.length = length;
    string.size = length + 1;

    return string;
}

// To free the allocated strings.
void free_string_data(String string) {
    free(string.data);
}

// Internal usage. Don't use this.
static void change_size_var(String *string, int size) {
    if (size < 1) string->size = 1;
    else string->size = size;

    if (string->size < string->length + 1) string->length = string->size - 1;
}

// Changes the size of the string.
// The size can't be less than 1.
// The length will be shorten to size-1 if needed.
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

// Internal usage. Don't use this.
static void make_bigger_if_needed(String *string) {
    if (string->size < string->length + 1) {
        resize(string, string->length + 1);
    }
}

// Mostly internal usage.
// If you manually change the length variable, you can use this to fix potential issues with doing so.
static void fix_length(String *string) {
    if (string->length < 0) string->length = 0;
    make_bigger_if_needed(string);
    make_null_terminated(string); // If it got smaller
}

// Gets a single char from the string.
char get_char(String string, int index) {
    return string.data[index];
}

// Gets a chuck of a string.
// Can be useful if you want a part of the string, example for printing.
// Careful that this is not null-terminated, so some string operations won't work.
// This is past as reference.
// Do not edit this string without making a copy (allocate_copy), as that will edit the src string.
String get_chunck(String string, int index, int length) {
    String new_string = connected_string(string.data + index * sizeof(char), length);
    return new_string;
}

// Used for making a copy of the src string.
// Useful if you want to give the string as copy or want to make new string from a connected string.
String allocate_copy(String string) {
    String new_string = allocate_string();
    new_string.length = string.length;
    resize(&new_string, string.size);
    memcpy(new_string.data, string.data, string.size * sizeof(char));
    make_null_terminated(&new_string);
    return new_string;
}

// Sets the string to the char array.
// Changes the length, not the size.
void set_string(String *string, char chars[]) {
    string->length = (int)strlen(chars);
    fix_length(string);
    strcpy(string->data, chars);
}

// Set a part of the string the char array at a specific index.
void set(String *string, int index, char chars[]) {
    int length = (int)strlen(chars);
    if (string->length < index + length) {
        string->length = index + length;
        fix_length(string);
    }
    strcpy(string->data + index * sizeof(char), chars);
}

// Appends the char array to the end of the string.
void cat(String *string, char chars[]) {
    string->length += (int)strlen(chars);
    fix_length(string);
    strcat(string->data, chars);
}

// If there is raw editing on the string.
// This will change the length to the first instance of 0
void update_length(String *string) {
    string->length = (int)strlen(string->data);
    fix_length(string);
}

// Old input handler. Has max capacity of 200.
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

// Appends a char at the end of the string
void append_char(String *string, char character) {
    string->length++;
    fix_length(string);
    string->data[string->length - 1] = character;
}

<<<<<<< Updated upstream

// Mostly safe input handler.
int input(String* string, char question[]) {
=======
int allocate_input(String* string, char question[]) {
>>>>>>> Stashed changes
    *string = allocate_string();
    printf("%s", question);
    while (1) {
        char character = (char)fgetc(stdin);
        if (character == EOF || character == '\n') break;
<<<<<<< Updated upstream
        if (SIZE_MAX < string->length) return 1;
=======
        if (999999 < string->length) return NULL;
>>>>>>> Stashed changes

        append_char(string, character);

    }

    return 0;
}

// Mostly safe input handler.
// If you know the input is going to be big, you can use this so that realloc is used less.
int input_sized(String* string, char question[], int size) {
    *string = allocate_string();
    resize(string, size);
    printf("%s", question);
    while (1) {
        char character = (char)fgetc(stdin);
        if (character == EOF || character == '\n') break;
        if (SIZE_MAX < string->length) return 1;

        append_char(string, character);
    }

    return 0;
}


int main(void) {
    String hello;
<<<<<<< Updated upstream
    int success = input(&hello, "Name: ");
    
    if (success != 0) {
        printf("Something went wrong while allocating the string!");
        return 0;
    }

=======
    
    int success = allocate_input(&hello, "Name: ");
    
    if (success != NULL) {
        printf("Something went wrong while allocating the string!");
        return 0;
    }
    
>>>>>>> Stashed changes
    string_print(hello);

    free_string_data(hello);

    return 0;
}

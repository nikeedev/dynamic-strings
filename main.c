#include "string.h"

int main(void) {
    String hello = allocate_input_sized("Name: ", 20);
    string_print(hello);

    input(&hello, "Hi: ");
    string_print(hello);

    free_string_data(hello);

    return 0;
}

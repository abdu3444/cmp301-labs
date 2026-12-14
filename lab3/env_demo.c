#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *path = getenv("PATH");
    const char *home = getenv("HOME");
    const char *myvar = getenv("MY_COURSE");
    const char *student = getenv("STUDENT_ID");

    printf("PATH = %s\n", path ? path : "(not set)");
    printf("HOME = %s\n", home ? home : "(not set)");
    printf("MY_COURSE = %s\n", myvar ? myvar : "(not set)");
    printf("STUDENT_ID = %s\n", student ? student : "(not set)");
    return 0;
}

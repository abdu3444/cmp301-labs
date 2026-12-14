#include <unistd.h>
#include <string.h>

int main(void) {
    const char *msg = "Hello via write()\n";
    write(1, msg, strlen(msg));
    return 0;
}

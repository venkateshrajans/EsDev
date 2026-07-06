#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char buffer[100];

    int fd = open("/dev/CharDriver", O_RDWR);

    if (fd < 0)
    {
        perror("Open");
        return 1;
    }

    write(fd, "Hello Kernel", 12);

    read(fd, buffer, sizeof(buffer));

    close(fd);

    return 0;
}

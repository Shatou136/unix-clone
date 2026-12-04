#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int fd;
    char buffer[1024];
    ssize_t bytes_read;

    if (argc != 2)
    {
        write(2, "Usage: ./mycat filename\n", 24);
        return 1;
    }

    fd = open(argv[1], O_RDONLY);

    if (fd == -1)
    {
        perror("Error opening file");
        return 1;
    }

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0)
    {
        write(1, buffer, bytes_read);
    }

    if (bytes_read == -1)
    {
        perror("Error reading file");
        close(fd);
        return 1;
    }

    close(fd);

    return 0;
}

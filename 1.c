#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int fd;
    char buffer[100];
    int bytesRead;

    // -------- System Call --------
    fd = open("system.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("Error opening file");
        return 1;
    }

    if (write(fd, "Hello using system calls\n",
              strlen("Hello using system calls\n")) == -1)
    {
        perror("Error writing to file");
        close(fd);
        return 1;
    }

    lseek(fd, 0, SEEK_SET);
    bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead == -1)
    {
        perror("Error reading file");
        close(fd);
        return 1;
    }

    buffer[bytesRead] = '\0';
    printf("System Call Output: %s\n", buffer);
    close(fd);

    // -------- C API --------
    FILE *fp = fopen("api.txt", "w+");
    if (fp == NULL)
    {
        perror("Error opening API file");
        return 1;
    }

    fprintf(fp, "Hello using C API\n");
    rewind(fp);

    if (fgets(buffer, sizeof(buffer), fp) == NULL)
    {
        perror("Error reading API file");
        fclose(fp);
        return 1;
    }

    printf("API Output: %s", buffer);
    fclose(fp);

    return 0;
}

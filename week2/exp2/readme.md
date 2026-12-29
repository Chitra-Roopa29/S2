### exp2
## UNIX OPERATING SYSTEM CALLS
## Source Code
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

void print_permissions(mode_t mode)
{
    printf("Permissions: ");

    printf("%c", (mode & S_IRUSR) ? 'r' : '-');
    printf("%c", (mode & S_IWUSR) ? 'w' : '-');
    printf("%c", (mode & S_IXUSR) ? 'x' : '-');

    printf("%c", (mode & S_IRGRP) ? 'r' : '-');
    printf("%c", (mode & S_IWGRP) ? 'w' : '-');
    printf("%c", (mode & S_IXGRP) ? 'x' : '-');

    printf("%c", (mode & S_IROTH) ? 'r' : '-');
    printf("%c", (mode & S_IWOTH) ? 'w' : '-');
    printf("%c\n", (mode & S_IXOTH) ? 'x' : '-');
}

void list_directory(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);

    if (dir == NULL)
    {
        perror("opendir failed");
        return;
    }

    printf("\nDirectory contents:\n");

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

int main()
{
    pid_t pid;
    int status;
    int fd;
    struct stat file_info;
    const char *message = "Hello, this is a test file!";

    // Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0)
    {
        // Child process
        printf("Child Process ID: %d\n", getpid());
        printf("Child lists directory contents:\n");

        execlp("ls", "ls", NULL);

        perror("exec failed");
        exit(1);
    }
    else
    {
        // Parent process
        printf("Parent Process ID: %d\n", getpid());

        // Wait for child process
        if (wait(&status) == -1)
        {
            perror("wait failed");
            exit(1);
        }

        if (WIFEXITED(status))
        {
            printf("Child exit status: %d\n",
                   WEXITSTATUS(status));
        }

        // Get file information
        if (stat("example.txt", &file_info) == 0)
        {
            printf("\nFile exists: example.txt\n");

            printf("File size: %ld bytes\n",
                   (long)file_info.st_size);

            print_permissions(file_info.st_mode);
        }
        else
        {
            perror("stat failed");
        }

        // List parent directory
        list_directory("..");

        // Create and write into file
        fd = open("testfile.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd == -1)
        {
            perror("open failed");
            exit(1);
        }

        if (write(fd, message, sizeof(message) - 1) == -1)
        {
            perror("write failed");
            close(fd);
            exit(1);
        }

        // Close file
        close(fd);

        printf("\nFile created and written successfully.\n");

        exit(0);
    }

    return 0;
}
![output](xp2.png)

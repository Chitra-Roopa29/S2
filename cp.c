#include <stdio.h>

int main()
{
    FILE *fp1, *fp2;
    int ch;
    char source[50], destination[50];

    printf("Enter source file name: ");
    scanf("%s", source);

    printf("Enter destination file name: ");
    scanf("%s", destination);

    fp1 = fopen(source, "r");
    if (fp1 == NULL)
    {
        printf("Source file not found");
        return 1;
    }

    fp2 = fopen(destination, "w");

    while ((ch = fgetc(fp1)) != EOF)
    {
        fputc(ch, fp2);
    }

    fclose(fp1);
    fclose(fp2);

    printf("File copied successfully");

    return 0;
}


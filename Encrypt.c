#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp, *temp;
    char filename[100], password[100];
    int ch, choice, len, i = 0;

    printf("1. Encrypt File\n2. Decrypt File\nEnter choice: ");
    scanf("%d", &choice);

    printf("Enter file name: ");
    scanf("%s", filename);
    printf("Enter password: ");
    scanf("%s", password);

    fp = fopen(filename, "rb");
    temp = fopen("temp.bin", "wb");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    len = strlen(password);

    while ((ch = fgetc(fp)) != EOF) {
        if (choice == 1)
            fputc(ch + password[i % len], temp);
        else if (choice == 2)
            fputc(ch - password[i % len], temp);
        i++;
    }

    fclose(fp);
    fclose(temp);

    // Replace original file with the processed file
    remove(filename);
    rename("temp.bin", filename);

    printf("File updated successfully!\n");
    return 0;
}

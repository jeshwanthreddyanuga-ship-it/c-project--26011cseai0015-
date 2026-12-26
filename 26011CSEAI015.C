
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char originals[30][100];
char converted[30][100];
char modes[30][20];
int count = 0;

void convertString(char str[], char result[], int choice)
{
    int i;
    int newWord = 1;

    for (i = 0; str[i] != '\0'; i++)
    {
        if (choice == 1)
            result[i] = toupper((unsigned char)str[i]);

        else if (choice == 2)
            result[i] = tolower((unsigned char)str[i]);

        else if (choice == 3)
        {
            if (isalpha((unsigned char)str[i]))
            {
                if (newWord)
                    result[i] = toupper((unsigned char)str[i]);
                else
                    result[i] = tolower((unsigned char)str[i]);

                newWord = 0;
            }
            else
            {
                result[i] = str[i];

                if (isspace((unsigned char)str[i]))
                    newWord = 1;
            }
        }
    }

    result[i] = '\0';
}

int main()
{
    int choice, i;

    printf("Enter number of strings (1-30): ");
    scanf("%d", &count);
    getchar();

    if (count < 1 || count > 30)
    {
        printf("Invalid count!");
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        printf("\nEnter string %d: ", i + 1);
        fgets(originals[i], 100, stdin);

        originals[i][strcspn(originals[i], "\n")] = '\0';

        printf("1. UPPERCASE\n");
        printf("2. lowercase\n");
        printf("3. Title Case\n");
        printf("Choose conversion: ");
        scanf("%d", &choice);
        getchar();

        if (choice < 1 || choice > 3)
        {
            printf("Invalid choice. Try again.\n");
            i--;
            continue;
        }

        convertString(originals[i], converted[i], choice);

        if (choice == 1)
            strcpy(modes[i], "UPPERCASE");
        else if (choice == 2)
            strcpy(modes[i], "lowercase");
        else
            strcpy(modes[i], "Title Case");
    }

    printf("\n--- STRING CONVERSION RESULTS ---\n");
    printf("%-25s %-20s %-25s\n",
           "Original", "Mode", "Converted");

    for (i = 0; i < count; i++)
    {
        printf("%-25s %-20s %-25s\n",
               originals[i], modes[i], converted[i]);
    }

    return 0;
}

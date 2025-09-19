#include <stdio.h>
#include <string.h>

int main() 
{
    char input[101];

    // Input string
    printf("Enter a string : ");
    scanf("%[^\n]", input);
    getchar();

    // Constraint check
    if (strlen(input) < 2 || strlen(input) >= 100) 
	{
        printf("Invalid input length\n");
        return 0;
    }

    // Reverse the string
    int length = strlen(input);
    int i;
    for (i = 0; i < length / 2; i++) 
	{
        char temp = input[i];
        input[i] = input[length - i - 1];
        input[length - i - 1] = temp;
    }

    // Inverse capitalize characters
    for (i = 0; i < length; i++) 
	{
        if (input[i] >= 'a' && input[i] <= 'z') 
		{
            // Convert lowercase to uppercase
            input[i] = input[i] - 'a' + 'A';
        } 
		else if (input[i] >= 'A' && input[i] <= 'Z') 
		{
            // Convert uppercase to lowercase
            input[i] = input[i] - 'A' + 'a';
        }
    }

    // Display the final converted string
    printf("Converted String: %s\n", input);

    return 0;
}


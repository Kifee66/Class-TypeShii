#include <stdio.h>

int main()
{
    int startYear, endYear, year;

    // Ask user for range
    printf("Enter starting year: ");
    scanf("%d", &startYear);

    printf("Enter ending year: ");
    scanf("%d", &endYear);

    printf("\nLeap years between %d and %d are:\n", startYear, endYear);

    for (year = startYear; year <= endYear; year++)
    {
        if (year % 4 == 0)
        {
            printf("%d\n", year);
        }
    }

    return 0;
}

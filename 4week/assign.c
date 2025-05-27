#include <stdio.h>
int main()
{
    char idn[20];
    char name[20];

    printf("Identity Number: ");
    scanf("%s", idn);

    printf("Name: ");
    scanf("%s", name);

    printf("Identity Number: %s, Name: %s\n", idn, name);

    // printf("Hello TOPSTD3!\n");
    return 0;
}
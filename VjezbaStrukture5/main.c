#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include "dictionary.h"

int readWord(FILE* fd, char* buffer)
{
	int c;
	do {
		c = fgetc(fd);
		if (c == EOF)
			return 0;
	} while (!isalpha(c));

	do {
		*buffer = tolower(c);
		buffer++;
		c = fgetc(fd);
		if (c == 146)
			c = '\'';
	} while (isalpha(c) || c == '\'');

	*buffer = '\0';
	return 1;
}

void main()
{
	FILE* fd;
	char buffer[1024];
	Dictionary dict, copy, good, rest;

	srand((unsigned)time(NULL));

	fd = fopen("liar.txt", "rt");
	if (fd == NULL)
	{
		printf("Error opening file.\n");
		return;
	}

	dict = create();
	while (readWord(fd, buffer)) {
		add(dict, buffer);
	}
		
	fclose(fd);

	printf("=== Originalni rjecnik ===\n");
	print(dict);
	copy = copyDictionary(dict);
	shuffleDictionary(copy);
	printf("\n=== Promijesana kopija ===\n");
	print(copy);

	filterDictionary(copy, filter);
	printf("\n=== Filtrirana kopija (5-10 pojavljivanja, duljina > 3) ===\n");
	print(copy);

	splitDictionary(dict, filter, &good, &rest);
	printf("\n=== Podjela: filter == 1 ===\n");
	print(good);
	printf("\n=== Podjela: filter == 0 ===\n");
	print(rest);

	destroy(good);
	destroy(rest);
	destroy(copy);
	destroy(dict);
}
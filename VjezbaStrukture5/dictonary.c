#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dictionary.h"

static Word* newWord(const char* str, int count)
{
	Word* w = (Word*)malloc(sizeof(Word));
	if (w == NULL) {
		return NULL;
	}
	w->word = (char*)malloc(strlen(str) + 1);
	if (w->word == NULL)
	{
		free(w);
		return NULL;
	}

	strcpy(w->word, str);
	w->count = count;
	w->next = NULL;
	return w;
}

static void freeWord(Word* w)
{
	free(w->word);
	free(w);
}

Dictionary create()
{
	Dictionary d = (Dictionary)malloc(sizeof(Word));
	if (d == NULL) {
		return NULL;
	}
	d->word = NULL;
	d->count = 0;
	d->next = NULL;
	return d;
}

void add(Dictionary dict, char* str)
{
	Word* prev = dict;
	Word* cur = dict->next;
	Word* w;
	while (cur != NULL && strcmp(cur->word, str) < 0)
	{
		prev = cur;
		cur = cur->next;
	}
	if (cur != NULL && strcmp(cur->word, str) == 0)
	{
		cur->count++;
		return;
	}
	w = newWord(str, 1);
	if (w == NULL) {
		return;
	}
	w->next = cur;
	prev->next = w;
}

void print(Dictionary dict)
{
	Word* p;
	for (p = dict->next; p != NULL; p = p->next) {
		printf("%s: %d\n", p->word, p->count);
	}
}

void destroy(Dictionary dict)
{
	Word* cur = dict;
	while (cur != NULL)
	{
		Word* next = cur->next;
		freeWord(cur);
		cur = next;
	}
}

int filter(Word* w)
{
	return w->count >= 5 && w->count <= 10 && strlen(w->word) > 3;
}

void filterDictionary(Dictionary indict, int (*filter)(Word* w))
{
	Word* prev = indict;
	Word* cur = indict->next;

	while (cur != NULL)
	{
		if (filter(cur))
		{
			prev = cur;
			cur = cur->next;
		}
		else
		{
			prev->next = cur->next;
			freeWord(cur);
			cur = prev->next;
		}
	}
}

void splitDictionary(Dictionary indict, int (*filter)(Word* w),
	Dictionary* outTrue, Dictionary* outFalse)
{
	Dictionary a = create();
	Dictionary b = create();
	Word* tailA = a;
	Word* tailB = b;
	Word* cur = indict->next;

	indict->next = NULL;

	while (cur != NULL)
	{
		Word* next = cur->next;
		cur->next = NULL;

		if (filter(cur))
		{
			tailA->next = cur;
			tailA = cur;
		}
		else
		{
			tailB->next = cur;
			tailB = cur;
		}
		cur = next;
	}

	*outTrue = a;
	*outFalse = b;
}

Dictionary copyDictionary(Dictionary indict)
{
	Dictionary copy = create();
	Word* tail = copy;
	Word* p;

	for (p = indict->next; p != NULL; p = p->next)
	{
		Word* w = newWord(p->word, p->count);
		if (w == NULL)
		{
			destroy(copy);
			return NULL;
		}
		tail->next = w;
		tail = w;
	}
	return copy;
}

void shuffleDictionary(Dictionary indict)
{
	Word** arr;
	int n = 0, i;
	Word* p;
	for (p = indict->next; p != NULL; p = p->next){
		n++;
	}	
	if (n < 2) {
		return;
	}
	arr = (Word**)malloc(n * sizeof(Word*));
	if (arr == NULL) {
		return;
	}
	for (i = 0, p = indict->next; p != NULL; p = p->next) {
		arr[i++] = p;
	}
	for (i = n - 1; i > 0; i--)
	{
		int j = rand() % (i + 1);
		Word* tmp = arr[i];
		arr[i] = arr[j];
		arr[j] = tmp;
	}
	indict->next = arr[0];
	for (i = 0; i < n - 1; i++)
		arr[i]->next = arr[i + 1];
	arr[n - 1]->next = NULL;

	free(arr);
}

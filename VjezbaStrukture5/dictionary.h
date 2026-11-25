#pragma once

#ifndef DICTIONARY_H
#define DICTIONARY_H

typedef struct Word {
	char* word;
	int count;
	struct Word* next;
} Word;

typedef Word* Dictionary;

Dictionary create();
void add(Dictionary dict, char* str);
void print(Dictionary dict);
void destroy(Dictionary dict);
int filter(Word* w);
void filterDictionary(Dictionary indict, int (*filter)(Word* w));
void splitDictionary(Dictionary indict, int (*filter)(Word* w),Dictionary* outTrue, Dictionary* outFalse);
Dictionary copyDictionary(Dictionary indict);
void shuffleDictionary(Dictionary indict);

#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"

char *replace_all(const char *input, const char *old, const char *new)
{
	size_t oldlen = strlen(old);
	size_t newlen = strlen(new);
	if (oldlen == 0)
	{
		return strdup(input);
	}

	size_t cap = strlen(input) + 1;
	char *out = malloc(cap);
	if (!out)
	{
		return NULL;
	}
	size_t outlen = 0;
	const char *p = input;

	while (42)
	{
		const char *found = strstr(p, old);
		if (!found)
		{
			size_t rest = strlen(p);
			if (outlen + rest + 1 > cap)
			{
				cap = outlen + rest + 1;
				char *tmp = realloc(out, cap);
				if (!tmp)
				{
					free(out);
					return NULL;
				}
				out = tmp;
			}
			
			for (size_t i = 0; i < rest; i++)
			{
				out[outlen + i] = p[i];
			}

			outlen += rest;
			break;
		}

		size_t prefix = found - p;
		if (outlen + prefix + newlen + 1 > cap)
		{
			cap = outlen + prefix + newlen + 1;
			char *tmp = realloc(out, cap);
			if (!tmp)
			{
				free(out);
				return NULL;
			}
			out = tmp;
		}

		// копируем старый кусок он же префикс
		for (size_t i = 0; i < prefix; i++)
		{
			out[outlen + i] = p[i];
		}
		outlen += prefix; // сдвигаем счётчик

		// копируем новую строку
		for (size_t i = 0; i < prefix; i++)
		{
			out[outlen + i] = new[i];
		}
		outlen += newlen; // сдвиг на дл новой стр
		p = found + oldlen; // сдвиг указ на дл найд слова old
	}
	out[outlen] = '\0';
	return out;
}

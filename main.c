#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"

int main(int argc, char *argv[])
{
	// сразу проверяем что минимум аргументов предоставлен
	if (argc < 3)
	{
		fprintf(stderr, "Ошибка: недостаточное количество вводных команд\n");
		return 1;	
	}

	const char *path = argv[1];
	const char *cmd = argv[2];

	// проверяем кол-вол арг для каждой команды
	if (strcmp(cmd, "-r") == 0)
	{
		if (argc != 5)
		{
			fprintf(stderr, "Ошибка: -r требует два значения: старое и новое\n");
			return 1;
		}
	}
	else if (strcmp(cmd, "-d") == 0 || 
		strcmp(cmd, "-p") == 0 ||
		strcmp(cmd, "-s") == 0)
	{
		if (argc != 4)
		{
			fprintf(stderr, "Ошибка: %s требует один аргумент\n", cmd);
			return 1;
		}
	}
	else
	{
		fprintf(stderr, "Ошибка: неизвестная команда %s\n", cmd);
		return 1;
	}

	// извлекаеем аргументы, если не _ то пустое знач
	const char *arg1 = (argc >= 4) ? argv[3] : NULL;
	const char *arg2 = (argc >= 5) ? argv[4] : NULL;
	
	// считываем файл
	FILE *inputfile = fopen(path, "r");
	if (!inputfile)
	{
		fprintf(stderr, "Ошибка при открытии файлa\n");
		return 1;
	}
	// создаем временный файл
	size_t path_len = strlen(path);
	char *vr_path = malloc(path_len + 5); // +5 с учетом .tmp иии пустого \0
	if (!vr_path)
	{
		fclose(inputfile);
		return 1;
	}
	sprintf(vr_path, "%s.tmp", path);
	// подготавливаем временный файл к запи$и
	FILE *out = fopen(vr_path, "w");
	if (!out)
	{
		fprintf(stderr, "Ошибка с временным файлом\n");
		fclose(inputfile);
		free(vr_path);
		return 1;
	}
	
	char line[4096];
	while (fgets(line, sizeof(line), inputfile) != NULL)
	{
		// убираем \n
		size_t cont_len = strcspn(line, "\n");
		int has_newline = (line[cont_len] == '\n');
		line[cont_len] = '\0';
		// убираем \r
		if (cont_len > 0 && line[cont_len - 1] == '\r')
		{
			line[cont_len - 1] = '\0';
		}
		
		// блок выполнения -d (DELETE)
		if (strcmp(cmd, "-d") == 0)
		{
			if (strstr(line, arg1) == NULL)
			{
				fputs(line, out);
				if (has_newline)
				{
					fputc('\n', out);
				}
			}
		}
		//блок выполнения -p (PASTE)
		else if (strcmp(cmd, "-p") == 0)
		{
			fputs(arg1, out);
			fputs(line, out);
			if (has_newline)
			{
				fputc('\n', out);
			}
		}
		// блок выполнения -s (SPATE)
		else if (strcmp(cmd, "-s") == 0)
		{
			fputs(line, out);
			fputs(arg1, out);
			if (has_newline)
			{
				fputc('\n', out);
			}
		}
		// блок выполнения -r (REPLACE)
		else if (strcmp(cmd, "-r") == 0)
		{
			char *replaced = replace_all(line, arg1, arg2);
			if (!replaced)
			{
				fprintf(stderr, "Ошибка при замене\n");
				fclose(inputfile);
				fclose(out);
				remove(vr_path);
				free(vr_path);
				return 1;
			}
			fputs(replaced, out);
			if (has_newline)
			{
				fputc('\n', out);
			}
			free(replaced);
		}
	}

	// заканчиваем с временным файлом + переименовываем
	fclose(inputfile);
	fclose(out);
	remove(path);
	if (rename(vr_path, path) != 0)
	{
		fprintf(stderr, "Ошибка при переименовании файла\n");
		remove(vr_path);
		free(vr_path);
		return 1;
	}
	free(vr_path);

	return 0;
}

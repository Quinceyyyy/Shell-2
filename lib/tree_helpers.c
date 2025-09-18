/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** tree_helpers
*/

#include "../include/my.h"

int which_sep(char *data)
{
    if (data[0] == '>')
        if (data[1] == '>')
            return DOUTPUT;
        else
            return OUTPUT;
    if (data[0] == '<')
        if (data[1] == '<')
            return DREVOUTPUT;
        else
            return REVOUTPUT;
    if (data[0] == '|')
        return PIPE;
    return VOID;
}

char *trim_leafs(char *data)
{
    int i = 0;
    int j = my_strlen(data) - 1;
    char *clean_str = NULL;

    for (; data[i] == ' '; i++);
    for (; data[j] == ' ' || data[j] == '\n'; j--);
    clean_str = my_strdup_idx(data, i, j);
    return clean_str;
}

bool is_sep(char *line, int idx)
{
    if (line[idx] == '|')
        return true;
    if (line[idx] == '>')
        return true;
    if (line[idx] == '<')
        return true;
    if (line[idx] == ';')
        return true;
    return false;
}

bool more_seps(char *line, int idx)
{
    for (int i = 0; i != idx; i++) {
        if (is_sep(line, i)) {
            return true;
        }
    }
    return false;
}

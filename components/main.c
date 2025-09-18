/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** main
*/

#include "../include/my.h"

static void isatty_check(data_t *data)
{
    if (isatty(0) == 1)
        my_putstr("$> ");
    if (isatty(0) == 0 && (data->return_save != 0))
        exit(data->return_save);
}

static void set_to(data_t *data)
{
    if (data == NULL)
        exit(84);
    data->env_clone = NULL;
    data->user_input = NULL;
    data->PATH_var = NULL;
    data->PATH_backup = NULL;
    data->HOME_backup = NULL;
    data->command = NULL;
    data->cmnd_path = NULL;
    data->current_pwd = NULL;
    data->new_oldpwd = NULL;
    data->found = 0;
    data->len_user_input = 0;
    data->status = 0;
    data->return_save = 0;
    data->islegit = false;
    data->env_twins = false;
    data->clone_malloc = false;
}

static int inf_loop(data_t *data, char *line, char **env, int tmp_rtrn)
{
    tmp_rtrn = handle_termline(line, data, env);
    post_exec_free(data);
    return tmp_rtrn;
}

static char *trim_end(char *line)
{
    size_t length = (my_strlen(line) - 1);

    if (*line && line[length] == '\n')
        line[length] = '\0';
    return line;
}

char *if_get_line(char *line, size_t len, data_t *data, int tmp_return)
{
    if (getline(&line, &len, stdin) == -1) {
        getline_fail(data, tmp_return);
    }
    return line;
}

int main(int argc, char **argv, char **env)
{
    char *line = NULL;
    int tmp_return = 0;
    size_t len = 0;
    data_t *data = malloc(sizeof(data_t));

    set_to(data);
    for (; 1;) {
        isatty_check(data);
        line = if_get_line(line, len, data, tmp_return);
        line = trim_end(line);
        if (my_strlen(line) == 0)
            continue;
        tmp_return = inf_loop(data, line, env, tmp_return);
        free(line);
    }
    return tmp_return;
}

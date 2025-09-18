/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** handle_termline
*/

#include "../include/my.h"

int is_it_valide(data_t *data, int idx, char *line)
{
    if (data->user_input[idx + 1] != NULL &&
        is_sep(data->user_input[0], 0) == false) {
        grow_tree(data, line);
        return 0;
    }
    if (data->user_input[idx][0] == '|')
        my_putstr("Invalid null command.\n");
    if (data->user_input[idx][0] == '>' || data->user_input[idx][0] == '<')
        my_putstr("Missing name for redirect.\n");
    data->return_save = 1;
    return -1;
}

static int plante_tree(data_t *data, char *line)
{
    for (int i = 0; data->user_input[i] != NULL; i++) {
        if (data->user_input[i][0] == '<' || data->user_input[i][0] == '>' ||
            data->user_input[i][0] == '|' || data->user_input[i][0] == ';') {
            is_it_valide(data, i, line);
            return 0;
        }
    }
    return 5;
}

static int len_user_input(char *user_input)
{
    int nbr_args = 0;
    char *temp_input = my_strdup(user_input);
    char *args_input = NULL;

    if (temp_input == NULL) {
        free(temp_input);
        exit(84);
    }
    args_input = strtok(temp_input, " ");
    for (; args_input != NULL;) {
        nbr_args++;
        args_input = strtok(NULL, " ");
    }
    free(temp_input);
    return nbr_args;
}

static int parse_user_input(data_t *data, char *line)
{
    int size = 0;
    char *temp_line = my_strdup(line);
    char *command_line = strtok(temp_line, " \t");

    for (; command_line != NULL;) {
        data->user_input[size] = my_strdup(command_line);
        command_line = strtok(NULL, " \t");
        size++;
    }
    data->user_input[size] = NULL;
    data->command = my_strdup(data->user_input[0]);
    free(temp_line);
    return 0;
}

static void if_exit(data_t *data, char *line)
{
    int return_value = data->return_save;

    exit_free_mallocs(data, line);
    exit(return_value);
}

int env_commands(data_t *data, char *line)
{
    if (my_strncmp(data->command, "env", my_strlen("env")) == 0 ||
    my_strncmp(data->command, "setenv", my_strlen("setenv")) == 0 ||
    my_strncmp(data->command, "unsetenv", my_strlen("unsetenv")) == 0) {
        handle_env(data);
        return 0;
    }
    return 5;
}

int assign_info(char *line, data_t *data, char **env)
{
    data->len_user_input = len_user_input(line);
    prepare_env_cloning(data, env);
    data->user_input = malloc(sizeof(char *) * (data->len_user_input + 1));
    user_input_malloc_fail(data);
    parse_user_input(data, line);
    return 0;
}

int handle_termline(char *line, data_t *data, char **env)
{
    assign_info(line, data, env);
    if (my_strncmp(data->command, "exit", my_strlen("exit")) == 0 &&
    my_strlen(data->command) == my_strlen("exit"))
        if_exit(data, line);
    if (my_strncmp(data->command, "cd", my_strlen("cd")) == 0) {
        my_cd(data);
        return data->return_save;
    }
    if (env_commands(data, line) == 0)
        return 0;
    if (plante_tree(data, line) == 0)
        return 0;
    handle_commands(data);
    if (data->return_save != 0)
        return data->return_save;
    return 0;
}

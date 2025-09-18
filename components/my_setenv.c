/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my_setenv
*/

#include "../include/my.h"

static int check_nbr_args(data_t *data)
{
    int nbr_args = 0;

    for (int j = 0; data->user_input[j] != NULL; j++) {
        nbr_args = nbr_args + 1;
    }
    if (nbr_args > 3) {
        my_putstr("setenv: Too many arguments.\n");
        data->return_save = 1;
        return -1;
    }
    return 0;
}

static char *if_data_null(data_t *data, char *new_str, char *new_line)
{
    if (data->user_input[2] != NULL) {
        new_str = my_strcat_mal(new_line, data->user_input[2]);
        free(new_line);
        return new_str;
    }
    return new_line;
}

void free_old_env(data_t *data, char **new_env)
{
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        free(data->env_clone[i]);
        data->env_clone[i] = NULL;
    }
    free(data->env_clone);
    data->env_clone = new_env;
    return;
}

static char **add_element(data_t *data, int env_len)
{
    char *new_env_str = NULL;
    char *new_env_key = NULL;
    char **new_env_copy = malloc(sizeof(char *) * (env_len + 2));

    check_env_mallocs(new_env_copy);
    for (int x = 0; x < env_len; x++) {
        new_env_copy[x] = my_strdup(data->env_clone[x]);
    }
    new_env_key = my_strcat_mal(data->user_input[1], "=");
    if (data->user_input[2] != NULL) {
        new_env_str = my_strcat_mal(new_env_key, data->user_input[2]);
        new_env_copy[env_len] = new_env_str;
        new_env_copy[env_len + 1] = NULL;
        free(new_env_key);
        return new_env_copy;
    }
    new_env_copy[env_len] = new_env_key;
    new_env_copy[env_len + 1] = NULL;
    return new_env_copy;
}

static char **check_duplicate(data_t *data)
{
    char *new_line = NULL;
    char *new_data = NULL;
    char *new_key = my_strdup(data->user_input[1]);

    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], new_key, my_strlen(new_key)) == 0) {
            new_line = my_strcat_mal(new_key, "=");
            new_line = if_data_null(data, new_data, new_line);
            free(data->env_clone[i]);
            data->env_clone[i] = my_strdup(new_line);
            data->env_twins = true;
            free(new_line);
            free(new_key);
            return data->env_clone;
        }
    }
    free(new_key);
    return data->env_clone;
}

int new_env_len(data_t *data)
{
    int env_len = 0;

    for (int i = 0; data->env_clone[i] != NULL; i++)
        env_len++;
    return env_len;
}

int my_setenv(data_t *data)
{
    char **new_env = NULL;
    int env_len = new_env_len(data);

    if (check_nbr_args(data) == -1)
        return 84;
    if (handle_cases(data) == 84)
        return 84;
    is_clone_null(data);
    data->env_clone = check_duplicate(data);
    if (data->env_twins == false) {
        new_env = add_element(data, env_len);
        free_old_env(data, new_env);
        return 0;
    }
    data->env_twins = false;
    return 0;
}

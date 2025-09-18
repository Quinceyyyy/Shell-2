/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my_unsetenv
*/

#include "../include/my.h"

static int too_few_args(data_t *data)
{
    int nbr_args = 0;

    for (int j = 0; data->user_input[j] != NULL; j++) {
        nbr_args = nbr_args + 1;
    }
    if (nbr_args == 1) {
        my_putstr("unsetenv: Too few arguments.\n");
        data->return_save = 1;
        return 84;
    }
    return 0;
}

static int env_length(data_t *data)
{
    int len = 0;

    for (int i = 0; data->env_clone[i] != NULL; i++) {
        len++;
    }
    return len;
}

int free_copy(data_t *data, char **new_env_copy)
{
    if (data->env_clone == NULL)
        return 84;
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        free(data->env_clone[i]);
        data->env_clone[i] = NULL;
    }
    free(data->env_clone);
    data->env_clone = new_env_copy;
    return 0;
}

static int find_var(data_t *data, char *key)
{
    int found = 0;

    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], key, my_strlen(key)) == 0) {
            found++;
            break;
        }
    }
    return found;
}

static int delete_env_var(data_t *data, char **new_env_copy, char *key)
{
    int k = 0;
    int found = 0;

    for (int j = 0; data->env_clone[j] != NULL; j++) {
        if (my_strncmp(data->env_clone[j], key, my_strlen(key)) == 0) {
            continue;
        }
        new_env_copy[k] = my_strdup(data->env_clone[j]);
        k++;
    }
    new_env_copy[k] = NULL;
    return 0;
}

int my_unsetenv(data_t *data, char *user_input)
{
    int found_checker = 0;
    int env_len = env_length(data);
    char *key = user_input;
    char **new_env_copy = malloc(sizeof(char *) * env_len);

    if (too_few_args(data) == 84)
        return 84;
    if (check_del_env_key(data) == -1) {
        free(new_env_copy);
        return 84;
    }
    found_checker = find_var(data, key);
    if (found_checker == 0) {
        free(new_env_copy);
        return 84;
    }
    delete_env_var(data, new_env_copy, key);
    free_copy(data, new_env_copy);
    return 0;
}

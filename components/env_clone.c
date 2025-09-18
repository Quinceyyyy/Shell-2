/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** env_clone
*/

#include "../include/my.h"

static void checking_malloc(data_t *data)
{
    if (data->env_clone == NULL) {
        perror("ENV CLONE MALLOC FAILED\n");
        free(data->env_clone);
        free(data);
        exit(84);
    }
}

static int env_len(data_t *data, char **env)
{
    int env_len = 0;

    for (int i = 0; env[i] != NULL; i++) {
        env_len++;
    }
    return env_len;
}

int clone_env(data_t *data, char **env)
{
    int i = 0;

    for (; env[i] != NULL; i++) {
        if (my_strncmp(env[i], "HOME=", my_strlen("HOME=")) == 0)
            data->HOME_backup = my_strdup(env[i]);
        if (my_strncmp(env[i], "PATH=", my_strlen("PATH=")) == 0)
            data->PATH_backup = my_strdup(env[i]);
        data->env_clone[i] = my_strdup(env[i]);
    }
    data->env_clone[i] = NULL;
    data->clone_malloc = true;
    return 0;
}

int prepare_env_cloning(data_t *data, char **env)
{
    int env_length = env_len(data, env);

    if (data->env_clone == NULL) {
        data->env_clone = malloc(sizeof(char *) * (env_length + 1));
        checking_malloc(data);
        clone_env(data, env);
    }
    return 0;
}

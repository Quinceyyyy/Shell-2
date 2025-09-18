/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** create_old_pwd
*/

#include "../include/my.h"

static char **new_oldpwd(data_t *data, int len_env_oldpwd)
{
    char **env_oldpwd = NULL;
    char *new_oldpwd = "OLDPWD=";

    env_oldpwd = malloc(sizeof(char *) * (len_env_oldpwd + 2));
    if (env_oldpwd == NULL) {
        perror("MALLOC FAIL IN CREATE OLDPWD\n");
        free(env_oldpwd);
        exit(84);
    }
    for (int i = 0; i < len_env_oldpwd; i++) {
        env_oldpwd[i] = my_strdup(data->env_clone[i]);
    }
    new_oldpwd = my_strcat_mal(new_oldpwd, data->current_pwd);
    env_oldpwd[len_env_oldpwd] = new_oldpwd;
    env_oldpwd[len_env_oldpwd + 1] = NULL;
    return env_oldpwd;
}

void create_oldpwd(data_t *data)
{
    int len_env_oldpwd = new_env_len(data);
    char **new_env_oldpwd = NULL;

    new_env_oldpwd = new_oldpwd(data, len_env_oldpwd);
    if (new_env_oldpwd == NULL) {
        perror("NEW_ENV_OLDPWD IS NULL");
        exit(84);
    }
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        free(data->env_clone[i]);
    }
    free(data->env_clone);
    data->env_clone = new_env_oldpwd;
}

static int check_existance(data_t *data)
{
    int found_oldpwd = 0;

    for (int x = 0; data->env_clone[x] != NULL; x++) {
        if (my_strncmp(data->env_clone[x], "OLDPWD=",
            my_strlen("OLDPWD=")) == 0) {
            found_oldpwd = 1;
            break;
        }
    }
    if (found_oldpwd == 0) {
        create_oldpwd(data);
        return 0;
    }
    return 1;
}

int modify_oldpwd(data_t *data)
{
    char *new_oldpwd = NULL;

    if (check_existance(data) == 0)
        return 0;
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], "OLDPWD=",
            my_strlen("OLDPWD=")) == 0) {
            free(data->env_clone[i]);
            new_oldpwd = my_strcat_mal("OLDPWD=", data->current_pwd);
            data->env_clone[i] = new_oldpwd;
            return 0;
        }
    }
    return -1;
}

int get_current_pwd(data_t *data)
{
    char *temp_PWD = NULL;
    char buffer_cwd[PATH_MAX];

    if (data->current_pwd != NULL)
        free(data->current_pwd);
    if (getcwd(buffer_cwd, sizeof(buffer_cwd)) == NULL)
        exit(84);
    data->current_pwd = my_strdup(buffer_cwd);
    if (data->current_pwd == NULL) {
        perror("STRDUP FAIL IN GET_CURRENT_PWD\n");
        exit(84);
    }
    return 0;
}

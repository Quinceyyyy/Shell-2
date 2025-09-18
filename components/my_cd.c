/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my_cd
*/

#include "../include/my.h"

static int my_cd_args(data_t *data)
{
    my_putstr(data->command);
    my_putstr(": Too many arguments.\n");
    data->return_save = 1;
}

int handle_cds(data_t *data)
{
    int args = 0;

    if (my_strncmp(data->user_input[1], "-", my_strlen("-")) == 0) {
        past_dir(data);
        return 0;
    }
    if (my_strncmp(data->user_input[1], "/", my_strlen("/")) == 0) {
        my_abs_dir(data);
        return 0;
    }
    for (args = 1; data->user_input[args] != NULL;) {
        args++;
    }
    if (args != 2)
        my_cd_args(data);
    move_to_dir(data);
    return 0;
}

static void go_to_home(data_t *data, char *temp_path)
{
    get_current_pwd(data);
    chdir(temp_path);
    modify_oldpwd(data);
}

static int check_dir(char *temp_path)
{
    struct stat dir_check;

    if (stat(temp_path, &dir_check) == 0) {
        return S_ISDIR(dir_check.st_mode);
    }
    return 84;
}

char *if_homeless(data_t *data, char *temp_path)
{
    if (temp_path == NULL) {
        temp_path = my_strdup(data->HOME_backup + my_strlen("HOME="));
        checks_dups_cd(temp_path);
        return temp_path;
    }
    return temp_path;
}

static int go_home(data_t *data)
{
    char *temp_path = NULL;

    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], "HOME=", my_strlen("HOME=")) == 0) {
            temp_path = my_strdup(data->env_clone[i] + my_strlen("HOME="));
            checks_dups_cd(temp_path);
            break;
        }
    }
    temp_path = if_homeless(data, temp_path);
    if (check_dir(temp_path) == 1) {
        go_to_home(data, temp_path);
        free(temp_path);
        return 0;
    }
    my_putstr(data->command);
    my_putstr(": Can't change to home directory.\n");
    data->return_save = 1;
    free(temp_path);
    return 84;
}

int my_cd(data_t *data)
{
    if ((my_strncmp(data->user_input[0], "cd", my_strlen("cd")) == 0)
    && data->user_input[1] == NULL ||
    my_strncmp(data->user_input[1], "~", my_strlen("~")) == 0) {
        go_home(data);
        return 0;
    }
    if ((my_strncmp(data->user_input[0], "cd", my_strlen("cd")) == 0)
    && (data->user_input[1] != NULL)) {
        handle_cds(data);
        return 0;
    }
    return 0;
}

/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** past_directory
*/

#include "../include/my.h"

static void not_past(data_t *data, char *old_pos)
{
    my_putstr(old_pos);
    my_putstr(": No such file or directory.\n");
    data->return_save = 1;
}

static void change_directories(data_t *data, char *old_pos, char *current_dir)
{
    get_current_pwd(data);
    chdir(old_pos);
    modify_oldpwd(data);
}

static int check_path(char *old_pos)
{
    struct stat dir_checker;

    if (stat(old_pos, &dir_checker) == 0) {
        return S_ISDIR(dir_checker.st_mode);
    }
    return 84;
}

int past_dir(data_t *data)
{
    char *old_pos = NULL;
    char *current_dir = NULL;

    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], "OLDPWD=",
            my_strlen("OLDPWD=")) == 0) {
            old_pos = my_strdup(data->env_clone[i] + my_strlen("OLDPWD="));
            checks_dups_cd(old_pos);
            break;
        }
    }
    if (check_path(old_pos) == 1) {
        change_directories(data, old_pos, current_dir);
        free(old_pos);
        return 0;
    }
    not_past(data, old_pos);
    free(old_pos);
    return 84;
}

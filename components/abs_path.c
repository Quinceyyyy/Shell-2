/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** abs_path
*/

#include "../include/my.h"

static void error_print(data_t *data, char *abs_path)
{
    my_putstr(abs_path);
    my_putstr(": No such file or directory.\n");
}

static int check_path(char *abs_path)
{
    struct stat dir_path;

    if (stat(abs_path, &dir_path) == 0)
        return S_ISDIR(dir_path.st_mode);
    return -1;
}

int my_abs_dir(data_t *data)
{
    int check_dir = 0;
    char *abs_path = my_strdup(data->user_input[1]);

    check_dir = check_path(abs_path);
    if (check_dir == 1) {
        get_current_pwd(data);
        chdir(abs_path);
        modify_oldpwd(data);
        data->return_save = 0;
        free(abs_path);
        return 0;
    } else {
        error_print(data, abs_path);
        data->return_save = 1;
    }
    free(abs_path);
    return 0;
}

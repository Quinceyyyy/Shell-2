/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** new_directory
*/

#include "../include/my.h"

static int change_dir(data_t *data, char *dir_parth)
{
    get_current_pwd(data);
    chdir(dir_parth);
    modify_oldpwd(data);
    return 0;
}

static void opendir_check(DIR *directory)
{
    if (directory == NULL) {
        perror("Cannot open directory");
        exit(84);
    }
}

static void error_msg(char *dir_path, data_t *data)
{
    if (data->found == 0) {
        my_putstr(dir_path);
        my_putstr(": No such file or directory.\n");
        data->return_save = 1;
    } else {
        my_putstr(dir_path);
        my_putstr(": Not a directory.\n");
        data->return_save = 1;
    }
}

static int is_directory(char *dir_path)
{
    struct stat dir_stat;

    if (stat(dir_path, &dir_stat) == 0)
        return S_ISDIR(dir_stat.st_mode);
    return 84;
}

int check_current_dir(char *dir_path, data_t *data, int dir_check)
{
    DIR *directory;
    struct dirent *dEntry;

    directory = opendir(".");
    opendir_check(directory);
    dEntry = readdir(directory);
    for (; dEntry != NULL; dEntry = readdir(directory)) {
        if (my_strncmp(dEntry->d_name, dir_path, my_strlen(dir_path)) == 0) {
            data->found = 1;
            dir_check = is_directory(dir_path);
            break;
        }
    }
    closedir(directory);
    if (dir_check == 1 && data->found == 1) {
        change_dir(data, dir_path);
        return 0;
    }
    return 84;
}

int move_to_dir(data_t *data)
{
    char *dir_path = NULL;
    char *cd_path_copy = my_strdup(data->user_input[1]);
    int dir_check = 0;

    data->found = 0;
    if (cd_path_copy == NULL)
        exit(84);
    dir_path = strtok(cd_path_copy, " /");
    for (; dir_path != NULL;) {
        if (check_current_dir(dir_path, data, dir_check) == 84) {
            error_msg(dir_path, data);
            data->return_save = 1;
        }
        dir_path = strtok(NULL, " /");
    }
    free(cd_path_copy);
    return 0;
}

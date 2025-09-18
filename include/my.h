/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my
*/

#ifndef INCLUDED_MY_H
    #define INCLUDED_MY_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <string.h>
    #include <stdbool.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <sys/stat.h>
    #include <signal.h>
    #include <dirent.h>
    #include <linux/limits.h>
    #include <fcntl.h>
    #include <elf.h>
    #include <errno.h>

typedef struct data {
    char **env_clone;
    char **user_input;
    char *PATH_backup;
    char *HOME_backup;
    char *command;
    char *cmnd_path;
    char *PATH_var;
    char *current_pwd;
    char *new_oldpwd;
    int len_user_input;
    int return_save;
    int status;
    int found;
    bool islegit;
    bool env_twins;
    bool clone_malloc;
} data_t;

typedef struct Tree {
    int node_id;
    char **orders;
    char *data;
    struct Tree *left;
    struct Tree *right;
} tree_t;

typedef enum {
    VOID = 0,
    PIPE = 1,
    OUTPUT = 2,
    REVOUTPUT = 3,
    AND = 4,
    DOUTPUT = 5,
    DREVOUTPUT = 6,
} tree_enum_t;


//HANDLE MALLOCS

void checks_dups_cd(char *temps);
void user_input_malloc_fail(data_t *data);
int getline_fail(data_t *data, int tmp_return);
void exit_free_mallocs(data_t *data, char *line);
int post_exec_free(data_t *data);

//HANDLE TREE ERRORS

bool is_sep(char *line, int idx);

//HANDLE TREE FUNCTIONS

int my_pipe(tree_t *tree, data_t *data);
int handle_output(tree_t *tree, data_t *data);
void print_tree(tree_t *node, int level, const char *prefix);
char *check_leaf_validity(data_t *data, char *command_path, char *lineline);
int run_solo_leaf(char **command, data_t *data);
int handle_leaf_commands(data_t *data, char *lineline);
int which_sep(char *data);
void check_validity(data_t *data, char *command_path);
int run_leaf(char *command, char **child_cmd, data_t *data);
int exec_trees(tree_t *tree, data_t *data);
char *trim_leafs(char *data);
tree_t *create_trees(char *line);
tree_t *grow_tree(data_t *data, char *line);
bool more_seps(char *line, int idx);
bool is_sep(char *line, int idx);
//void print_tree(tree_t *node, int level, const char *prefix);

//HANDLE ENV FUNCTIONS

int new_env_len(data_t *data);
int check_del_env_key(data_t *data);
int my_setenv(data_t *data);
int my_unsetenv(data_t *data, char *user_input);
int prepare_env_cloning(data_t *data, char **env);
int handle_cases(data_t *data);
void check_env_mallocs(char **new_env_copies);
void is_clone_null(data_t *data);
void print_env(data_t *data);

//HANDLE CD FUNCTIONS

int past_dir(data_t *data);
int move_to_dir(data_t *data);
int modify_oldpwd(data_t *data);
int get_current_pwd(data_t *data);
int my_abs_dir(data_t *data);
int my_cd(data_t *data);

//HANDLE COMMANDS

/**
* @param data: structure
*/
int check_status(data_t *data);
int run_path(data_t *data);
int is_it_an_elf(data_t *data);
int run_commands(data_t *data);

//HANDLE COMMAND LINE FUNCTIONS

int handle_commands(data_t *data);
int handle_env(data_t *data);
int handle_termline(char *line, data_t *data, char **env);

//HELPER FUNCTIONS

int my_putstr(char const *str);
int my_strlen(char const *str);
int my_strncmp(char const *s1, char const *s2, int n);

char **my_str_to_word_array(char *str, char *delim);
char *my_strdup_idx(char *line, int start, int end);
char *strdup_char(char c);
char *my_strdup(char const *src);
char *my_strcpy(char *dest, char const *src);
char *my_strcat(char *dest, char const *src);
char *my_strcpy(char *dest, char const *src);
char *my_strcat_mal(char *dest, char *const src);

void my_putchar(char c);

#endif

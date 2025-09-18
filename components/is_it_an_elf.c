/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** is_it_an_elf
*/

#include "../include/my.h"

void isnt_elf(data_t *data)
{
    my_putstr(data->command);
    my_putstr(": Exec format error. Binary file not executable.\n");
    data->return_save = 1;
}

static int read_check(void)
{
    perror("READ FAILED IN IS IT AN ELF\n");
    return 84;
}

static int calc_elf(data_t *data, unsigned char magic_BUFFER[4])
{
    int magic_nbr = 0;

    for (int i = 0; magic_BUFFER[i] != '\0'; i++) {
        magic_nbr = magic_BUFFER[i] * ((16) * 1) + 8 *((16) * 0);
        magic_nbr = magic_nbr + magic_nbr;
    }
    if (magic_nbr == 2240) {
        run_commands(data);
        return 0;
    } else {
        isnt_elf(data);
    }
    return 0;
}

int is_it_an_elf(data_t *data)
{
    int file = 0;
    int magic_checker = 0;
    unsigned char magic_BUFFER[4];
    int magic_nbr = 0;
    int ELF_nbr = 342;

    file = open(data->command, O_RDONLY);
    if (read(file, &magic_BUFFER, 4) == -1)
        read_check();
    close(file);
    calc_elf(data, magic_BUFFER);
    return 0;
}

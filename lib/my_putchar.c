/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_putchar
*/

#include "../include/my.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}

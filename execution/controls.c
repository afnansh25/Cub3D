/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashaheen <ashaheen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 00:00:00 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/21 20:32:10 by ashaheen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void rotate_left(t_game *game)
{
    float old_dir_x;
    float old_plane_x;

    old_dir_x = game->player.dir_x;
    game->player.dir_x = game->player.dir_x * cos(ROT_SPEED)
        - game->player.dir_y * sin(ROT_SPEED);
    game->player.dir_y = old_dir_x * sin(ROT_SPEED)
        + game->player.dir_y * cos(ROT_SPEED);

    old_plane_x = game->player.plane_x;
    game->player.plane_x = game->player.plane_x * cos(ROT_SPEED)
        - game->player.plane_y * sin(ROT_SPEED);
    game->player.plane_y = old_plane_x * sin(ROT_SPEED)
        + game->player.plane_y * cos(ROT_SPEED);
}

static void rotate_right(t_game *game)
{
    float old_dir_x;
    float old_plane_x;

    old_dir_x = game->player.dir_x;
    game->player.dir_x = game->player.dir_x * cos(-ROT_SPEED)
        - game->player.dir_y * sin(-ROT_SPEED);
    game->player.dir_y = old_dir_x * sin(-ROT_SPEED)
        + game->player.dir_y * cos(-ROT_SPEED);

    old_plane_x = game->player.plane_x;
    game->player.plane_x = game->player.plane_x * cos(-ROT_SPEED)
        - game->player.plane_y * sin(-ROT_SPEED);
    game->player.plane_y = old_plane_x * sin(-ROT_SPEED)
        + game->player.plane_y * cos(-ROT_SPEED);
}

int key_press(int keycode, t_game *game)
{
    if (keycode == KEY_ESC)
        close_window(game);
    else if (keycode == KEY_W)
        move_forward(game);
    else if (keycode == KEY_S)
        move_backward(game);
    else if (keycode == KEY_A)
        move_left(game);
    else if (keycode == KEY_D)
        move_right(game);
    else if (keycode == KEY_LEFT)
        rotate_left(game);
    else if (keycode == KEY_RIGHT)
        rotate_right(game);
    return (0);
}

int close_window(t_game *game)
{
    cleanup_game(game);
    exit(0);
    return (0);
}

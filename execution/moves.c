/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashaheen <ashaheen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 20:31:41 by ashaheen          #+#    #+#             */
/*   Updated: 2025/12/21 20:32:35 by ashaheen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int can_move(t_game *game, float new_x, float new_y)
{
    int map_x;
    int map_y;

    map_x = (int)new_x;
    map_y = (int)new_y;

    if (map_y < 0 || map_y >= game->map.h)
        return (0);
    if (map_x < 0 || map_x >= (int)line_len(game->map.map[map_y]))
        return (0);
    if (game->map.map[map_y][map_x] == '1')
        return (0);
    return (1);
}

void move_forward(t_game *game)
{
    float new_x;
    float new_y;

    new_x = game->player.x + game->player.dir_x * MOVE_SPEED;
    new_y = game->player.y + game->player.dir_y * MOVE_SPEED;

    if (can_move(game, new_x, game->player.y))
        game->player.x = new_x;
    if (can_move(game, game->player.x, new_y))
        game->player.y = new_y;
}

void move_backward(t_game *game)
{
    float new_x;
    float new_y;

    new_x = game->player.x - game->player.dir_x * MOVE_SPEED;
    new_y = game->player.y - game->player.dir_y * MOVE_SPEED;

    if (can_move(game, new_x, game->player.y))
        game->player.x = new_x;
    if (can_move(game, game->player.x, new_y))
        game->player.y = new_y;
}

void move_left(t_game *game)
{
    float new_x;
    float new_y;

    new_x = game->player.x - game->player.plane_x * MOVE_SPEED;
    new_y = game->player.y - game->player.plane_y * MOVE_SPEED;

    if (can_move(game, new_x, game->player.y))
        game->player.x = new_x;
    if (can_move(game, game->player.x, new_y))
        game->player.y = new_y;
}

void move_right(t_game *game)
{
    float new_x;
    float new_y;

    new_x = game->player.x + game->player.plane_x * MOVE_SPEED;
    new_y = game->player.y + game->player.plane_y * MOVE_SPEED;

    if (can_move(game, new_x, game->player.y))
        game->player.x = new_x;
    if (can_move(game, game->player.x, new_y))
        game->player.y = new_y;
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashaheen <ashaheen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 19:19:19 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/21 20:34:12 by ashaheen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int is_wall(t_game *game, int mx, int my)
{
    if (my < 0 || my >= game->map.h)
        return (1);
    if (mx < 0 || mx >= (int)line_len(game->map.map[my]))
        return (1);
    return (game->map.map[my][mx] == '1');
}

void perform_dda(t_game *game, t_ray *ray)
{
    while (ray->hit == 0)
    {
        if (ray->side_dist_x < ray->side_dist_y)
        {
            ray->side_dist_x += ray->delta_dist_x;
            ray->map_x += ray->step_x;
            ray->side = 0;
        }
        else
        {
            ray->side_dist_y += ray->delta_dist_y;
            ray->map_y += ray->step_y;
            ray->side = 1;
        }
        if (is_wall(game, ray->map_x, ray->map_y))
            ray->hit = 1;
    }
}

double	get_perp_wall_dist(t_game *game, t_ray *ray)
{
	double	dist;

	dist = 0.0;
	if (ray->side == 0)
	{
		if (ray->ray_dir_x == 0)
			dist = DBL_MAX;
		else
			dist = (ray->map_x - game->player.x
					+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	}
	else
	{
		if (ray->ray_dir_y == 0)
			dist = DBL_MAX;
		else
			dist = (ray->map_y - game->player.y
					+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	}
	return (dist);
}

void	calculate_wall(t_game *game, t_ray *ray)
{
	double	perp_wall_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;

	perp_wall_dist = get_perp_wall_dist(game, ray);
	line_height = (int)(WIN_H / perp_wall_dist);
	draw_start = -line_height / 2 + WIN_H / 2;
	if (draw_start < 0)
		draw_start = 0;
	draw_end = line_height / 2 + WIN_H / 2;
	if (draw_end >= WIN_H)
		draw_end = WIN_H - 1;
	ray->draw_start = draw_start;
	ray->draw_end = draw_end;
	ray->line_height = line_height;
}


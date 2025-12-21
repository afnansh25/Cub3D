/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashaheen <ashaheen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 20:17:19 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/21 20:34:19 by ashaheen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void render_floor_ceiling(t_game *game)
{
    int x;
    int y;
    unsigned int color;
    char *dst;

    y = 0;
    while (y < WIN_H)
    {
        x = 0;
        while (x < WIN_W)
        {
            if (y < WIN_H / 2)
                color = game->ceiling_color;
            else
                color = game->floor_color;

            dst = game->img_addr
                + (y * game->line_len)
                + (x * (game->bpp / 8));

            *(unsigned int *)dst = color;
            x++;
        }
        y++;
    }
}

void	init_ray_steps(t_game *game, t_ray *ray)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (game->player.x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - game->player.x) * ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (game->player.y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - game->player.y) * ray->delta_dist_y;
	}
	ray->hit = 0;
	ray->side = 0;
}

void	init_ray(t_game *game, t_ray *ray, int x)
{
	ray->camera_x = 2.0 * x / (double)WIN_W - 1.0;
	ray->ray_dir_x = game->player.dir_x + game->player.plane_x * ray->camera_x;
	ray->ray_dir_y = game->player.dir_y + game->player.plane_y * ray->camera_x;
	ray->map_x = (int)game->player.x;
	ray->map_y = (int)game->player.y;
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = DBL_MAX;
	else
		ray->delta_dist_x = fabs(1.0 / ray->ray_dir_x);
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = DBL_MAX;
	else
		ray->delta_dist_y = fabs(1.0 / ray->ray_dir_y);
	init_ray_steps(game, ray);
}

void render_walls(t_game *game)
{
    t_ray   ray;
    int     x;

    x = 0;
    while (x < WIN_W)
    {
        init_ray(game, &ray, x);
        perform_dda(game, &ray);
        calculate_wall(game, &ray);
        draw_wall_stripe(game, &ray, x);
        x++;
    }
}

int render_frame(t_game *game)
{
    game->img = mlx_new_image(game->mlx, WIN_W, WIN_H);
    game->img_addr = mlx_get_data_addr(
        game->img,
        &game->bpp,
        &game->line_len,
        &game->endian
    );
    if (!game->img || !game->img_addr)
        return (1);
    render_floor_ceiling(game);
    render_walls(game);
    mlx_put_image_to_window(game->mlx, game->window, game->img, 0, 0);
    mlx_destroy_image(game->mlx, game->img);
    return (0);
}

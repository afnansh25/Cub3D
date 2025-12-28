/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 19:20:15 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:51:20 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_texture	*get_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (&game->tex_east);
		return (&game->tex_west);
	}
	if (ray->ray_dir_y > 0)
		return (&game->tex_south);
	return (&game->tex_north);
}

double	get_wall_x(t_game *game, t_ray *ray)
{
	double	wall_x;
	double	dist;

	wall_x = 0.0;
	dist = 0.0;
	if (ray->side == 0)
	{
		dist = (ray->map_x - game->player.x + (1 - ray->step_x) / 2.0)
			/ ray->ray_dir_x;
		wall_x = game->player.y + dist * ray->ray_dir_y;
	}
	else
	{
		dist = (ray->map_y - game->player.y + (1 - ray->step_y) / 2.0)
			/ ray->ray_dir_y;
		wall_x = game->player.x + dist * ray->ray_dir_x;
	}
	return (wall_x - floor(wall_x));
}

void	set_tex_x(t_ray *ray, t_texture *tex, double wall_x)
{
	int	tex_x;

	tex_x = (int)(wall_x * (double)tex->width);
	if ((ray->side == 0 && ray->ray_dir_x < 0)
		|| (ray->side == 1 && ray->ray_dir_y > 0))
		tex_x = tex->width - tex_x - 1;
	ray->tex_x = tex_x;
}

void	draw_tex_stripe(t_game *game, t_ray *ray, t_texture *tex, int x)
{
	double	step;
	double	tex_pos;
	int		y;
	int		tex_y;
	char	*dst;

	step = 1.0 * tex->height / ray->line_height;
	tex_pos = (ray->draw_start - WIN_H / 2 + ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		tex_y = (int)tex_pos & (tex->height - 1);
		tex_pos += step;
		dst = game->img_addr + (y * game->line_len + x * (game->bpp / 8));
		*(unsigned int *)dst = *(unsigned int *)(tex->addr
				+ (tex_y * tex->line_len + ray->tex_x * (tex->bpp / 8)));
		y++;
	}
}

void	draw_wall_stripe(t_game *game, t_ray *ray, int x)
{
	t_texture	*tex;
	double		wall_x;

	tex = get_wall_texture(game, ray);
	wall_x = get_wall_x(game, ray);
	set_tex_x(ray, tex, wall_x);
	draw_tex_stripe(game, ray, tex, x);
}

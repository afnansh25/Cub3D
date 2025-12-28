/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_game.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 15:41:11 by maram             #+#    #+#             */
/*   Updated: 2025/12/26 17:06:07 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	destroy_textures(t_game *game)
{
	if (game->tex_north.img)
		mlx_destroy_image(game->mlx, game->tex_north.img);
	if (game->tex_south.img)
		mlx_destroy_image(game->mlx, game->tex_south.img);
	if (game->tex_east.img)
		mlx_destroy_image(game->mlx, game->tex_east.img);
	if (game->tex_west.img)
		mlx_destroy_image(game->mlx, game->tex_west.img);
}

static void	cleanup_mlx(t_game *game)
{
	if (!game->mlx)
		return ;
	destroy_textures(game);
	if (game->window)
		mlx_destroy_window(game->mlx, game->window);
	free(game->mlx);
	game->mlx = NULL;
}

static void	free_texture_paths(t_game *game)
{
	free(game->tex_no_path);
	free(game->tex_so_path);
	free(game->tex_ea_path);
	free(game->tex_we_path);
}

static void	free_map_array(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
		free(map[i++]);
	free(map);
}

void	cleanup_game(t_game *game)
{
	if (!game)
		return ;
	cleanup_mlx(game);
	free_texture_paths(game);
	free_map_array(game->map.map);
}

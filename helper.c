/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:27:08 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:17:25 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	error_msg(char *msg)
{
	printf("Error\n%s\n", msg);
	return (1);
}

int	free_textures(t_parse *parser)
{
	if (parser->tex_no)
		free(parser->tex_no);
	if (parser->tex_so)
		free(parser->tex_so);
	if (parser->tex_we)
		free(parser->tex_we);
	if (parser->tex_ea)
		free(parser->tex_ea);
	parser->tex_no = NULL;
	parser->tex_so = NULL;
	parser->tex_we = NULL;
	parser->tex_ea = NULL;
	return (1);
}

int	free_map(char **to_free, char *msg)
{
	int	i;

	i = 0;
	if (to_free)
	{
		while (to_free[i])
		{
			free(to_free[i]);
			i++;
		}
		free(to_free);
	}
	return (error_msg(msg));
}

void	cleanup_parser(t_parse *parser)
{
	int	i;

	if (parser->tex_no)
		free(parser->tex_no);
	if (parser->tex_so)
		free(parser->tex_so);
	if (parser->tex_we)
		free(parser->tex_we);
	if (parser->tex_ea)
		free(parser->tex_ea);
	if (parser->map.map)
	{
		i = 0;
		while (parser->map.map[i])
		{
			free(parser->map.map[i]);
			i++;
		}
		free(parser->map.map);
	}
}

// void cleanup_game(t_game *game)
// {
//     if (!game)
//         return;

//     if (game->window)
//         mlx_destroy_window(game->mlx, game->window);
// #ifdef __linux__
//     mlx_destroy_display(game->mlx);
//     free(game->mlx);
// #endif
// }

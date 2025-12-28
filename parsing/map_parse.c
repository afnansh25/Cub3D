/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 16:18:51 by maram             #+#    #+#             */
/*   Updated: 2025/12/24 16:51:23 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	open_file(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		error_msg("File not found");
	return (fd);
}

static int	load_map(char *path, t_parse *parser)
{
	int	fd;

	fd = open_file(path);
	if (fd < 0)
		return (1);
	if (count_map(fd, parser))
	{
		close(fd);
		return (1);
	}
	close(fd);
	fd = open_file(path);
	if (fd < 0)
		return (1);
	if (store_map(fd, parser))
	{
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

static void	free_m(char **map)
{
	int	i;

	i = 0;
	while (map && map[i])
		free(map[i++]);
	free(map);
}

int	parse_map(char *path, t_parse *parser)
{
	if (load_map(path, parser))
		return (1);
	if (validate_map(parser->map.map))
	{
		free_m(parser->map.map);
		parser->map.map = NULL;
		return (1);
	}
	return (0);
}

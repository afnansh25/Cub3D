/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 12:58:41 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:45:53 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	line_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	return (i);
}

static char	*skip_to_map(int fd)
{
	char	*line;
	int		i;

	line = get_next_line(fd);
	while (line)
	{
		i = 0;
		while (line[i] == ' ' || line[i] == '\t')
			i++;
		if (line[i] == '1')
			return (line);
		free(line);
		line = get_next_line(fd);
	}
	return (NULL);
}

int	count_map(int fd, t_parse *parser)
{
	char	*line;
	int		len;

	parser->map.h = 0;
	parser->map.w = 0;
	line = skip_to_map(fd);
	if (!line)
		return (error_msg("No map found in file"));
	while (line)
	{
		parser->map.h++;
		len = line_len(line);
		if (len > parser->map.w)
			parser->map.w = len;
		free(line);
		line = get_next_line(fd);
	}
	return (0);
}

int	store_map(int fd, t_parse *parser)
{
	char	*line;
	int		i;

	parser->map.map = ft_calloc(parser->map.h + 1, sizeof(char *));
	if (!parser->map.map)
		return (error_msg("Memory allocation failed"));
	i = 0;
	line = skip_to_map(fd);
	if (!line)
	{
		free(parser->map.map);
		parser->map.map = NULL;
		return (error_msg("No map found in file"));
	}
	while (line)
	{
		parser->map.map[i++] = line;
		line = get_next_line(fd);
	}
	parser->map.map[i] = NULL;
	return (0);
}

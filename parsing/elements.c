/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:31:26 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:46:56 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	drain_gnl(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

static void	init_parser(t_parse *parser)
{
	init_el(&parser->el);
	parser->tex_no = NULL;
	parser->tex_so = NULL;
	parser->tex_we = NULL;
	parser->tex_ea = NULL;
}

static int	handle_parse_error(int fd, t_parse *parser)
{
	drain_gnl(fd);
	return (free_textures(parser));
}

int	parse_elements(int fd, t_parse *parser)
{
	char	*line;
	int		ret;

	init_parser(parser);
	line = get_next_line(fd);
	while (line)
	{
		if (is_empty_line(line))
		{
			free(line);
			line = get_next_line(fd);
			continue ;
		}
		ret = process_line(line, parser);
		free(line);
		if (ret == 1)
			return (handle_parse_error(fd, parser));
		if (ret == 2)
			break ;
		line = get_next_line(fd);
	}
	if (!all_elements_present(&parser->el))
		return (handle_parse_error(fd, parser));
	return (0);
}

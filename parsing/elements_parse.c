/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements_parse.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:31:26 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:46:56 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_parser(t_parse *parser)
{
	parser->el.no = -1;
	parser->el.so = -1;
	parser->el.we = -1;
	parser->el.ea = -1;
	parser->el.f = -1;
	parser->el.c = -1;
	parser->tex_no = NULL;
	parser->tex_so = NULL;
	parser->tex_we = NULL;
	parser->tex_ea = NULL;
}

int	check_element(int value, char *msg)
{
	if (value == -1)
	{
		error_msg(msg);
		return (0);
	}
	return (1);
}

static int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

static int	handle_parse_error(int fd, t_parse *parser)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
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

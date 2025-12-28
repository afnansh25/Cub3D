/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parse.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 15:56:52 by maram             #+#    #+#             */
/*   Updated: 2025/12/24 16:58:43 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	skip_spaces(char *value, int *i)
{
	while (value[*i] == ' ')
		(*i)++;
	if (value[*i] == '\0')
		return (error_msg("Empty texture path"));
	return (0);
}

static int	check_extension(char *value, int *i, int *start)
{
	int	end;

	*start = *i;
	while (value[*i] && value[*i] != ' ' && value[*i] != '\n')
		(*i)++;
	end = *i;
	if (end - *start < 5
		|| ft_strncmp(value + end - 4, ".xpm", 4) != 0)
	{
		error_msg("Texture must be a .xpm file");
		return (-1);
	}
	return (end);
}

static int	check_trailing_chars(char *value, int i)
{
	while (value[i] == ' ')
		i++;
	if (value[i] != '\0' && value[i] != '\n')
		return (error_msg("Invalid texture path"));
	return (0);
}

static int	check_texture_file(char *value, int start, int end)
{
	int		fd;
	char	tmp;

	tmp = value[end];
	value[end] = '\0';
	fd = open(value + start, O_RDONLY);
	value[end] = tmp;
	if (fd < 0)
		return (error_msg("Cannot open texture file"));
	close(fd);
	return (0);
}

int	parse_texture(char *value)
{
	int	i;
	int	start;
	int	end;

	i = 0;
	if (skip_spaces(value, &i))
		return (1);
	end = check_extension(value, &i, &start);
	if (end < 0)
		return (1);
	if (check_trailing_chars(value, i))
		return (1);
	if (check_texture_file(value, start, end))
		return (1);
	return (0);
}
